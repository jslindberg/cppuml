// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Class parsing functions
// Date:     23 August 2025
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "CPPStereotypes.h"
#include "TreeParser.h"
#include "TreeParserClass.h"
#include "TreeParserComments.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "UMLConfig.h"
#include "UMLImplementations.h"
#include "UtilityFunctions.h"

#include <Class.h>
#include <Comment.h>
#include <CommonStructureEnumerations.h>
#include <Interaction.h>
#include <Stereotype.h>
#include <TemplateableElement.h>
#include <Type.h>

#include <log4cxx/logger.h>
#include <log4cxx/logmanager.h>

#include <clang/AST/Decl.h>
#include <clang/AST/DeclCXX.h>

using namespace log4cxx;

static LoggerPtr	logger(LogManager::getLogger("TreeParserClass"));


void initializeClassOwnership(std::shared_ptr<ClassImpl> newClass,
  const std::vector<std::string> & fqn,
  TreeParserVisitor * treeParser,
  bool imagineLocation)
{
	std::shared_ptr<PackageImpl> containingNS(std::dynamic_pointer_cast<PackageImpl>(treeParser->findContainingNamespace(fqn)));

	if (containingNS)
	{
		newClass->setOwner(containingNS);
		newClass->setNamespaceKW(containingNS);
		containingNS->addOwnedType(newClass);

		//
		// The imagineLocation blocks are for use of this function in imagineClass, which has an integrated
		// and abbreviated form of location comment initialization from the more complete class creators.
		//
		if (imagineLocation)
		{
			std::shared_ptr<UML::CommonStructure::Comment>	ownerComment(getLocationComment(containingNS));
			ownerComment->addAnnotatedElement(newClass);
		}
	}
	else
	{
		std::shared_ptr<ClassImpl>
		  containingClass(std::dynamic_pointer_cast<ClassImpl>(treeParser->findContainingClass(fqn)));

		if (containingClass)
		{
			newClass->setOwner(containingClass);
			newClass->setNamespaceKW(containingClass);
			containingClass->addNestedClassifier(newClass);

			if (imagineLocation)
			{
				std::shared_ptr<UML::CommonStructure::Comment>	ownerComment(getLocationComment(containingClass));
				ownerComment->addAnnotatedElement(newClass);
			}
		}
	}
}

static void makeGeneralization(std::shared_ptr<ClassImpl> newClass,
  std::shared_ptr<ClassImpl> baseClass,
  UML::CommonStructure::VisibilityKind visibility,
  bool isVirtual)
{
	std::shared_ptr<GeneralizationImpl>	newGeneralization(std::make_shared<GeneralizationImpl>());

	newGeneralization->setGeneral(baseClass);
	newGeneralization->setSpecific(newClass);
	newGeneralization->setIsSubstitutable(true);
	if (isVirtual)
		newGeneralization->addStereotype(std::make_shared<StereotypeVirtual>());
	newGeneralization->addStereotype(std::make_shared<StereotypeVisibility>(visibility));
	newClass->addGeneralization(newGeneralization);
}

static UML::CommonStructure::VisibilityKind getVisibilityFromAccessSpecifier(clang::AccessSpecifier aSpec)
{
	switch(aSpec)
	{
	case clang::AS_protected:
		return UML::CommonStructure::PROTECTED;
	case clang::AS_private:
		return UML::CommonStructure::PRIVATE;
	// case clang::AS_public:
	// case clang::AS_none:
	default:
		return UML::CommonStructure::PUBLIC;
	}
}

void addGeneralizations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser)
{
	if (!declaration->hasDefinition())
	{
		// This class is only declared, i.e., a forward declaration only.
		// No base class data is available in this case.
		return;
	}

	LOG4CXX_TRACE(logger, "\t\t" << declaration->getNumBases() << " base classes");

	for (const clang::CXXBaseSpecifier & base : declaration->bases())
	{
		auto [baseClass, baseClassName]		= getClassFromType(base.getType(), treeParser);
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(base.getAccessSpecifier()));
		bool					isVirtual(base.isVirtual());

		makeGeneralization(newClass, std::dynamic_pointer_cast<ClassImpl>(baseClass), visibility, isVirtual);

		if (!baseClass)
			treeParser->saveGeneralizationForLater(baseClassName,
			  std::dynamic_pointer_cast<GeneralizationImpl>(newClass->getGeneralization().back()));
	}
}

static clang::CXXRecordDecl * getTypeDeclaration(const clang::TemplateSpecializationType * type)
{
	if (type->isTypeAlias())
	{
		switch(type->getAliasedType()->getTypeClass())
		{
		case clang::Type::TemplateSpecialization:
			return getTypeDeclaration
			  (static_cast<const clang::TemplateSpecializationType *>(type->getAliasedType().getTypePtr()));
		case clang::Type::Elaborated:
		{
			auto	elaboratedType(static_cast<const clang::ElaboratedType *>(type->getAliasedType().getTypePtr()));

			switch(elaboratedType->getNamedType()->getTypeClass())
			{
			case clang::Type::TemplateSpecialization:
				return getTypeDeclaration(static_cast<const clang::TemplateSpecializationType *>
				  (elaboratedType->getNamedType().getTypePtr()));
			default:
				assert(false && "Unexpected elaborated type in type declaration search.");
			}
		}
		default:
			return nullptr;
		}
	}
	else
	{
		const clang::TemplateDecl *	templateDecl(type->getTemplateName().getAsTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));

		return templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr;
	}
}

void addTemplateParameters(std::shared_ptr<UML::StructuredClassifiers::Class> newClass, clang::ClassTemplateDecl * declaration)
{
	if (!declaration || !(declaration = declaration->getCanonicalDecl()))
		return;

	clang::TemplateParameterList *	parameterList(declaration->getTemplateParameters());

	if (!parameterList)
		return;

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

	newClass->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(newClass);

	for (clang::NamedDecl * parameter : parameterList->asArray())
	{
		std::string				name(parameter->getNameAsString());

		LOG4CXX_TRACE(logger, "\t\tTemplate Parameter:  " << name << " in " << newClass->getName());

		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(!name.empty() ? name : "<anonymous>");
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setOwnedParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);
	}
}

void addFriends(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser)
{
	if (!declaration->hasDefinition() || !declaration->hasFriends())
		return;

	for (clang::FriendDecl * frnd : declaration->friends())
	{
		if (clang::TypeSourceInfo * friendType = frnd->getFriendType())
		{
			//
			// These appear to be references to friend classes.
			//
			auto [friendClass, friendClassName]	= getClassFromType(friendType->getType(), treeParser);

			LOG4CXX_TRACE(logger, __FUNCTION__ << ":  Friend declaration with type " << friendClassName);

			if (friendClass)
				addDependencyToClass(newClass, friendClass, std::make_shared<StereotypeFriend>());
			else
				treeParser->insertPendingFriend(friendClassName, newClass, std::make_shared<StereotypeFriend>());
		}
		else if (clang::NamedDecl * friendDecl = frnd->getFriendDecl())
		{
#if (0)  // Uncomment this in the future for parsing out function friends, but not now since there isn't a ready way to show this in PlantUML.
			if (clang::CXXMethodDecl * funcDecl = dyn_cast<clang::CXXMethodDecl>(friendDecl))
			{
			}
			else if (clang::FunctionDecl * funcDecl = dyn_cast<clang::FunctionDecl>(friendDecl))
			{
			}
			else if (clang::FunctionTemplateDecl * funcDecl = dyn_cast<clang::FunctionTemplateDecl>(friendDecl))
			{
				// Use addTemplateParameters here.
				clang::FunctionDecl *	templateDecl(funcDecl->getTemplatedDecl());
				clang::FunctionDecl *	specialization(funcDecl->findSpecialization());
			}
			else
				LOG4CXX_TRACE(logger, __FUNCTION__ << ":  Unknown friend declaration " << friendDecl->getNameAsString());
#endif
		}
		else if (frnd->getFriendTypeNumTemplateParameterLists() > 0)
		{
			assert(false && "Unexpected friend template parameter lists found.");
		}
		else
			assert(false && "Unexpectedly found friend declaration with no friend information.");
	}
}

void addDependencyToClass(std::shared_ptr<UML::CommonStructure::Type> containerType,
  std::shared_ptr<UML::CommonStructure::Type> dependentType,
  std::shared_ptr<UML::Packages::Stereotype> stereotype)
{
	//
	// Exclude trivial self-dependency.
	//
	if (!containerType || containerType == dependentType)
		return;

	std::shared_ptr<DependencyImpl>	dependency(std::make_shared<DependencyImpl>());

	//
	// Exclude duplicate types.
	//
	for (const std::shared_ptr<UML::CommonStructure::Dependency> oldDep : containerType->getClientDependency())
		for (const std::shared_ptr<UML::CommonStructure::NamedElement> oldSupplier : oldDep->getSupplier())
			if (oldSupplier->getName() == dependentType->getName())
				return;

	dependency->addClient(containerType);
	dependency->addSupplier(dependentType);

	if (stereotype)
		dependency->addStereotype(stereotype);

	if (std::shared_ptr<ClassImpl> c = std::dynamic_pointer_cast<ClassImpl>(containerType))
		c->addClientDependency(dependency);
	else if (std::shared_ptr<ClassifierImpl> c = std::dynamic_pointer_cast<ClassifierImpl>(containerType))
		c->addClientDependency(dependency);
}

void addAttributes(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser)
{
	if (declaration->field_empty())
		return;

	for (clang::FieldDecl * attrDecl : declaration->fields())
	{
		attrDecl				= attrDecl->getCanonicalDecl();
		std::string				name((attrDecl->isBitField() && attrDecl->isUnnamedBitfield()) ?
							  "<unnamed>" : attrDecl->getNameAsString());
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(attrDecl->getAccess()));
		clang::QualType				fieldQualType(attrDecl->getType());
		auto [fieldType, fullTypeName, cardinality]	= buildType(fieldQualType, newClass, treeParser);

		LOG4CXX_TRACE(logger, "\t\tAdding attribute:  '" << name << "' : '" <<
		  fullTypeName << "' <" << cardinality << "> = " <<
		  fieldType.get());

		std::shared_ptr<AttributeImpl>	attribute(std::make_shared<AttributeImpl>());

		//
		// I don't think that we care about this...
		//
		// bool					isAnonymous(attrDecl->isAnonymousStructOrUnion());

		if (attrDecl->isMutable())
		{
			attribute->addStereotype(std::make_shared<StereotypeMutable>());
		}

		if (attrDecl->isBitField())
		{
			std::stringstream	expression;

			expression << " : ";
			buildExpression(newClass, expression, attrDecl->getBitWidth(), treeParser);

			fieldType->setName(fieldType->getName() + expression.str());
		}

		attribute->setName(name);

		if (fieldType)
		{
			attribute->setType(fieldType);
		}
		else
			attribute->setType(makeSimpleType("<anonymous_type>"));

		if (attrDecl->hasInClassInitializer())
		{
			std::stringstream	expression;

			buildExpression(newClass, expression, attrDecl->getInClassInitializer(), treeParser);
			attribute->setDefaultValue(std::make_shared<StringValueSpecification>(expression.str()));
		}

		attribute->setVisibility(visibility);
		attribute->setClassKW(newClass);
		newClass->addOwnedAttributeRedefined(attribute);
		attribute->setLower(cardinality == "*" ? 0 : 1);
		attribute->setUpper
		  (cardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(cardinality.c_str()));
	}
}

void addOperations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser)
{
	//
	// Go back to CXXRecordDecl to find constructors and destructor if not found in methods().
	// Also test defaultedDestructorIsDeleted(), etc., to add/remove defaulted constructors.
	//
	for (clang::CXXMethodDecl * methodDecl : declaration->methods())
	{
		bool	isStatic(methodDecl->isStatic());
		bool	isInstance(methodDecl->isInstance());
		bool	isConst(methodDecl->isConst());
		bool	isVolatile(methodDecl->isVolatile());
		bool	isVirtual(methodDecl->isPureVirtual());
		bool	isDefined(methodDecl->isDefined());

		methodDecl	= methodDecl->getCanonicalDecl();

		treeParser->extractConfigurationFromComments(methodDecl);

		std::string	functionName(methodDecl->getNameAsString());
		size_t		templateStart(functionName.find('<'));

		//
		// [Some?] templated methods ALWAYS have their template parameters appended to the name string.  Remove that.
		//
		if (templateStart != std::string::npos)
			functionName	= functionName.substr(0, templateStart);

		auto [resultType, resultTypeName, resultCardinality]	= buildType(methodDecl->getReturnType(), newClass, treeParser);

		std::shared_ptr<OperationImpl>	op(buildOperation(functionName, resultType, newClass, methodDecl, treeParser));

		op->setVisibility(getVisibilityFromAccessSpecifier(methodDecl->getAccess()));
		op->setLower(resultCardinality == "*" ? 0 : 1);
		op->setIsAbstract(isVirtual);
		op->setUpper
		  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));

		//
		// Someday if there are more stereotypes than this, modify UMLExporter::addStereotypeComments to
		// examine all of them and tell them apart and generate a single, more complex comment for all of them.
		//
		if (declaration->isImplicit())
			op->addStereotype(std::make_shared<StereotypeImplicit>());

//		buildFunctionBody(newClass, op, methodDecl);
//		addExpressions(methodDecl (??), std::string());
	}
}

#if (0)
//
// Apparently no longer used...
//
//std::tuple<const std::string, clang::CXXRecordDecl *>	decipherNestedNameSpecifier(const clang::NestedNameSpecifier * nnSpec);
//
// Make up a fake class for places where a template parameter is used in the place of an actual class definition.
// The referenced class may be substituted later with an actual class.
// The imagined class wili exist in the namespace of the class that uses the template parameter, and normally
// be just a name with no members defined.
//
//void	imagineClass(std::shared_ptr<ClassTuple> imaginedClass);

static const std::string getTypeQualifiedName(const clang::TemplateSpecializationType * type, TreeParserVisitor * treeParser)
{
	//
	// May need to eventually test type->isCurrentInstaniation() and do something different, also in getTypeDeclaration.
	//
	if (type->isTypeAlias())
	{
		switch(type->getAliasedType()->getTypeClass())
		{
		case clang::Type::TemplateSpecialization:
			return getTypeQualifiedName
			  (static_cast<const clang::TemplateSpecializationType *>(type->getAliasedType().getTypePtr()), treeParser);
		case clang::Type::Elaborated:
		{
			auto	elaboratedType(static_cast<const clang::ElaboratedType *>(type->getAliasedType().getTypePtr()));

			switch(elaboratedType->getNamedType()->getTypeClass())
			{
			case clang::Type::TemplateSpecialization:
				return getTypeQualifiedName(static_cast<const clang::TemplateSpecializationType *>
				  (elaboratedType->getNamedType().getTypePtr()), treeParser);
			default:
				LOG4CXX_TRACE(logger, "C1 Elaborated " << "<unknown>" << " contains " <<
				  elaboratedType->getNamedType()->getTypeClassName());
				assert(false && "Unexpected elaborated type in qualified name search.");
			}
		}
		default:
			return "UnknownTemplateSpecialization";
		}
	}
	else
	{
		const clang::TemplateDecl *	templateDecl(type->getTemplateName().getAsTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
		const clang::CXXRecordDecl *	templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);

		//
		// This string needs to be copied for some reason.  It doesn't persist, even though the object returning it does(?).
		//
		return treeParser->getPseudoQualifiedName(templateClass);
	}
}

std::tuple<const std::string, clang::CXXRecordDecl *>
  TreeParserVisitor::decipherNestedNameSpecifier(const clang::NestedNameSpecifier * nnSpec) const
{
	switch(nnSpec->getKind())
	{
	case clang::NestedNameSpecifier::Identifier:
		return std::make_tuple("Identifier", nullptr);
	case clang::NestedNameSpecifier::Namespace:
		return std::make_tuple("Namespace", nullptr);
	case clang::NestedNameSpecifier::NamespaceAlias:
		return std::make_tuple("NamespaceAlias", nullptr);
	case clang::NestedNameSpecifier::TypeSpec:
	case clang::NestedNameSpecifier::TypeSpecWithTemplate:
		switch(nnSpec->getAsType()->getTypeClass())
		{
		case clang::Type::TemplateSpecialization:
			return std::make_tuple
			  (getTypeQualifiedName(static_cast<const clang::TemplateSpecializationType *>(nnSpec->getAsType()), this),
			  getTypeDeclaration(static_cast<const clang::TemplateSpecializationType *>(nnSpec->getAsType())));
		case clang::Type::DependentTemplateSpecialization:
			return decipherNestedNameSpecifier
			  (static_cast<const clang::DependentTemplateSpecializationType *>(nnSpec->getAsType())->getQualifier());
		case clang::Type::Typedef:
		{
			clang::QualType		canonicalType
			  (nnSpec->getAsType()->getAs<clang::TypedefType>()->getDecl()->getUnderlyingType().getCanonicalType());

			if (canonicalType->isClassType() ||
			  canonicalType->isRecordType() ||
			  canonicalType->isUnionType() ||
			  canonicalType->isStructureType())
			{
				clang::CXXRecordDecl *	decl(canonicalType->getAsCXXRecordDecl());
				return std::make_tuple(getPseudoQualifiedName(decl), decl);
			}
			else if (canonicalType->getTypeClass() == clang::Type::TemplateSpecialization)
			{
				const clang::TemplateSpecializationType *
				  tsType(canonicalType->getAs<clang::TemplateSpecializationType>());
				clang::TemplateDecl *		templateDecl(tsType->getTemplateName().getAsTemplateDecl());
				clang::ClassTemplateDecl *
				  templateClassDecl(dynamic_cast<clang::ClassTemplateDecl *>(templateDecl));
				clang::CXXRecordDecl *	templateClass(templateClassDecl ?
				  templateClassDecl->getTemplatedDecl() : nullptr);

				return std::make_tuple(getPseudoQualifiedName(templateClass), templateClass);
			}
			else
				return std::make_tuple(std::string("Undeclared typedef ") + nnSpec->getAsType()->getTypeClassName(),
				  nullptr);
		}
		default:
			return std::make_tuple(std::string("TypeSpec ") + nnSpec->getAsType()->getTypeClassName(), nullptr);
		}
	case clang::NestedNameSpecifier::Global:
		return std::make_tuple("Global", nullptr);
	case clang::NestedNameSpecifier::Super:
		return std::make_tuple("Super", nullptr);
	}
}

//
// WHen this function is eventually removed also remove the imagineLocation content in initializeClassOwnership.
//
void TreeParserVisitor::imagineClass(std::shared_ptr<ClassTuple> imaginedClass)
{
	std::shared_ptr<ClassImpl>	newClass(new ClassImpl);
	std::get<2>(*imaginedClass)	= newClass;
	newClass->setName(std::get<1>(*imaginedClass).back());
	initializeClassOwnership(newClass, std::get<1>(*imaginedClass));
}
#endif
