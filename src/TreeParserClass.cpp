// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Class parsing functions
// Date:     23 August 2025
// Author:   J. S. Lindberg
//
// Copyright (C) 2026 Jon S. Lindberg
//
// This file is part of cppuml.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
//
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "CPPStereotypes.h"
#include "TreeParser.h"
#include "TreeParserClass.h"
#include "TreeParserComments.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "NameIdentity.h"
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

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG

#include <clang/AST/Decl.h>			// for Decl, NamedDecl
#include <clang/AST/DeclCXX.h>			// for CXXRecordDecl, ClassTemplateDecl, etc.
#include <clang/Lex/Lexer.h>			// for Lexer

#define DEBUG_TYPE "TreeParserClass"

static bool hasFriendStereotype(const UML::CommonStructure::Element & element)
{
	for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : element.getStereotype())
		if (dynamic_cast<StereotypeFriend *>(stereotype.get()))
			return true;

	return false;
}

static std::string buildFriendCommentBody(const std::string & functionName)
{
	return std::string("<<friend>>\n") + functionName;
}

static std::shared_ptr<ClassImpl> ensureClassFromDecl(const clang::CXXRecordDecl * declaration,
  TreeParserVisitor * treeParser)
{
	if (!declaration)
		return std::shared_ptr<ClassImpl>();

	std::string			fullyQualifiedName(getPseudoQualifiedName(declaration));
	std::shared_ptr<ClassRecord>	classRecord(treeParser->findClass(fullyQualifiedName));

	if (!classRecord->node)
	{
		std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());
		std::string			name(declaration->getNameAsString());

		if (name.empty())
			name	= fullyQualifiedName;

		newClass->setName(name);
		classRecord->node		= newClass;
	}

	return classRecord->node;
}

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

	LLVM_DEBUG({llvm::dbgs() << "\t\t" << declaration->getNumBases() << " base classes";});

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

static void collectEnclosingTemplateParameterLists(const clang::DeclContext * dc,
  std::vector<const clang::TemplateParameterList *> &out)
{
	if (!dc)
		return;

	collectEnclosingTemplateParameterLists(dc->getParent(), out);

	if (const clang::CXXRecordDecl * record = clang::dyn_cast<clang::CXXRecordDecl>(dc))
	{
		if (const clang::ClassTemplateDecl * ctd = record->getDescribedClassTemplate())
			out.push_back(ctd->getTemplateParameters());
	}
	else if (const clang::FunctionDecl * func = clang::dyn_cast<clang::FunctionDecl>(dc))
	{
		if (const clang::FunctionTemplateDecl * ftd = func->getDescribedFunctionTemplate())
			out.push_back(ftd->getTemplateParameters());
	}
}

//
// Versions of these two functions would also be needed for VisitTypeAliasTemplateDecl and VisitVarTemplateDecl
// if TreeParserVisitor were expanded to implement those visit functions.  The current implementation finds
// type aliases by other means.
//
static void collectTemplateParameterLists(const clang::ClassTemplateDecl * decl,
  std::vector<const clang::TemplateParameterList *> &out)
{
	if (!decl)
		return;

	decl	= decl->getCanonicalDecl();

	collectEnclosingTemplateParameterLists(decl->getDeclContext(), out);

	if (decl->getTemplateParameters())
		out.push_back(decl->getTemplateParameters());
}

void collectTemplateParameterLists(const clang::FunctionTemplateDecl * decl,
  std::vector<const clang::TemplateParameterList *> &out)
{
	if (!decl)
		return;

	decl	= decl->getCanonicalDecl();

	collectEnclosingTemplateParameterLists(decl->getDeclContext(), out);

	if (decl->getTemplateParameters())
		out.push_back(decl->getTemplateParameters());
}

std::shared_ptr<PropertyImpl> buildTemplateParameterElement(const clang::NamedDecl * parameter,
  std::shared_ptr<TemplateParameterImpl> umlTemplateParameter,
  TreeParserVisitor * treeParser)
{
	std::shared_ptr<PropertyImpl>	parameteredElement(std::make_shared<PropertyImpl>());

	if (const clang::TemplateTypeParmDecl * typeParameter = clang::dyn_cast<clang::TemplateTypeParmDecl>(parameter))
	{
		std::string	name(typeParameter->getNameAsString());
		std::shared_ptr<UML::CommonStructure::Type>	defaultType;
		std::string					defaultTypeName;

		if (typeParameter->hasDefaultArgument())
		{
			const clang::TemplateArgumentLoc	defaultArgument(typeParameter->getDefaultArgument());

			if (defaultArgument.getArgument().getKind() == clang::TemplateArgument::Type)
			{
				auto [parsedDefaultType, parsedDefaultTypeName, defaultCardinality] =
				  buildType(defaultArgument.getArgument().getAsType(),
				    std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

				defaultType	= parsedDefaultType;
				defaultTypeName	= parsedDefaultTypeName;

				if (defaultType)
					umlTemplateParameter->setDefaultKW(defaultType);
			}
			else
			{
				std::string	defaultName("<default>");

				if (treeParser && treeParser->getContext())
				{
					clang::CharSourceRange	range(clang::Lexer::getAsCharRange(defaultArgument.getSourceRange(),
					  treeParser->getContext()->getSourceManager(), clang::LangOptions()));
					std::string		text(clang::Lexer::getSourceText(range,
					  treeParser->getContext()->getSourceManager(), clang::LangOptions()).str());

					if (!text.empty())
						defaultName	= text;
				}

				std::shared_ptr<DataTypeImpl>	defaultValue(std::make_shared<DataTypeImpl>());

				defaultValue->setName(defaultName);
				umlTemplateParameter->setDefaultKW(defaultValue);
			}
		}

		if (name.empty() && !defaultTypeName.empty())
			name	= defaultTypeName;

		if (name.empty() && treeParser && treeParser->getContext())
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(typeParameter->getSourceRange(),
			  treeParser->getContext()->getSourceManager(), clang::LangOptions()));
			std::string		text(clang::Lexer::getSourceText(range,
			  treeParser->getContext()->getSourceManager(), clang::LangOptions()).str());

			if (!text.empty())
				name	= text;
		}

		if (name.empty())
			name	= (typeParameter->wasDeclaredWithTypename() ? "typename" : "class");

		if (typeParameter->isParameterPack() && !name.ends_with("..."))
			name += "...";

		parameteredElement->setName(name);
		parameteredElement->setType(makeSimpleType("typename"));
	}
	else if (const clang::NonTypeTemplateParmDecl * nonTypeParameter =
	  clang::dyn_cast<clang::NonTypeTemplateParmDecl>(parameter))
	{
		std::string	name(nonTypeParameter->getNameAsString());

		if (name.empty())
			name	= "value";

		if (nonTypeParameter->isParameterPack())
			name += "...";

		parameteredElement->setName(name);

		if (!nonTypeParameter->getType().isNull())
		{
			auto [parameterType, parameterTypeName, parameterCardinality] =
			  buildType(nonTypeParameter->getType(), std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

			if (parameterType)
				parameteredElement->setType(parameterType);
		}
	}
	else if (const clang::TemplateTemplateParmDecl * templateParameter =
	  clang::dyn_cast<clang::TemplateTemplateParmDecl>(parameter))
	{
		std::string	name(templateParameter->getNameAsString());

		if (name.empty())
			name	= "template";

		if (templateParameter->isParameterPack())
			name += "...";

		parameteredElement->setName(name);
		parameteredElement->setType(makeSimpleType("template"));
	}
	else
	{
		std::string	name(parameter->getNameAsString());

		parameteredElement->setName(!name.empty() ? name : "_");
	}

	return parameteredElement;
}

void addTemplateParameters(std::shared_ptr<UML::CommonStructure::TemplateableElement> newClass,
  clang::ClassTemplateDecl * declaration,
  TreeParserVisitor * treeParser)
{
	if (!declaration || !(declaration = declaration->getCanonicalDecl()))
		return;

	std::vector<const clang::TemplateParameterList *>	parameterLists;

	collectTemplateParameterLists(declaration, parameterLists);

	if (parameterLists.empty())
		return;

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

	newClass->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(newClass);

	for (const clang::TemplateParameterList * parameterList : parameterLists)
		for (const clang::NamedDecl * parameter : parameterList->asArray())
		{
			std::string				name(parameter->getNameAsString());
			std::shared_ptr<UML::CommonStructure::NamedElement>
			  namedElement(std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(newClass));

			LLVM_DEBUG({llvm::dbgs() << "\t\tTemplate Parameter:  " << name << " in " <<
			  (namedElement ? namedElement->getName() : "<templateable>");});

			std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
			std::shared_ptr<PropertyImpl>
			  parameteredElement(buildTemplateParameterElement(parameter, umlTemplateParameter, treeParser));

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

			LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ":  Friend declaration with type " << friendClassName;});

			if (friendClass)
				addDependencyToClass(newClass, friendClass, std::make_shared<StereotypeFriend>());
			else
				treeParser->insertPendingFriend(friendClassName, newClass, std::make_shared<StereotypeFriend>());
		}
		else if (clang::NamedDecl * friendDecl = frnd->getFriendDecl())
		{
			if (clang::CXXMethodDecl * funcDecl = clang::dyn_cast<clang::CXXMethodDecl>(friendDecl))
			{
				std::shared_ptr<ClassImpl>	friendOwner(ensureClassFromDecl(funcDecl->getParent(), treeParser));

				addDependencyToClass(friendOwner, newClass, std::make_shared<StereotypeFriend>(),
				  buildFriendCommentBody(getPseudoQualifiedName(funcDecl)));
			}
			else if (clang::FunctionDecl * funcDecl = clang::dyn_cast<clang::FunctionDecl>(friendDecl))
			{
				std::shared_ptr<ClassRecord>	friendRecord(treeParser->findClass(UTILITY_CLASS_LABEL));

				if (!friendRecord->node)
				{
					friendRecord->node	= std::make_shared<ClassImpl>();
					friendRecord->node->setName(UTILITY_CLASS_LABEL);
				}

				addDependencyToClass(friendRecord->node, newClass, std::make_shared<StereotypeFriend>(),
				  buildFriendCommentBody(getPseudoQualifiedName(funcDecl)));
			}
			else if (clang::FunctionTemplateDecl * funcDecl = clang::dyn_cast<clang::FunctionTemplateDecl>(friendDecl))
			{
				clang::FunctionDecl *	templateDecl(funcDecl->getTemplatedDecl());
				std::shared_ptr<ClassImpl>	friendOwner;

				if (clang::CXXMethodDecl * methodDecl = clang::dyn_cast<clang::CXXMethodDecl>(templateDecl))
					friendOwner	= ensureClassFromDecl(methodDecl->getParent(), treeParser);
				else
				{
					std::shared_ptr<ClassRecord>	friendRecord(treeParser->findClass(UTILITY_CLASS_LABEL));

					if (!friendRecord->node)
					{
						friendRecord->node	= std::make_shared<ClassImpl>();
						friendRecord->node->setName(UTILITY_CLASS_LABEL);
					}

					friendOwner	= friendRecord->node;
				}

				addDependencyToClass(friendOwner, newClass, std::make_shared<StereotypeFriend>(),
				  buildFriendCommentBody(getPseudoQualifiedName(templateDecl)));
			}
			else
				LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ":  Unknown friend declaration " <<
				  friendDecl->getNameAsString();});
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
  std::shared_ptr<UML::Packages::Stereotype> stereotype,
  const std::string & commentBody)
{
	//
	// Exclude trivial self-dependency.
	//
	if (!containerType || containerType == dependentType)
		return;

	std::shared_ptr<DependencyImpl>	dependency(std::make_shared<DependencyImpl>());
	bool				newIsFriend(stereotype && dynamic_cast<StereotypeFriend *>(stereotype.get()));

	//
	// Exclude duplicate types.
	//
	for (const std::shared_ptr<UML::CommonStructure::Dependency> oldDep : containerType->getClientDependency())
		for (const std::shared_ptr<UML::CommonStructure::NamedElement> oldSupplier : oldDep->getSupplier())
			if (oldSupplier->getName() == dependentType->getName())
			{
				bool	sameFriendKind(hasFriendStereotype(*oldDep) == newIsFriend);
				bool	sameComment(true);

				if (!commentBody.empty() || !oldDep->getOwnedComment().empty())
				{
					sameComment	= oldDep->getOwnedComment().size() == 1 &&
					  oldDep->getOwnedComment().front()->getBody() == commentBody;
				}

				if (sameFriendKind && sameComment)
					return;
			}

	dependency->addClient(containerType);
	dependency->addSupplier(dependentType);

	if (stereotype)
		dependency->addStereotype(stereotype);

	if (!commentBody.empty())
	{
		std::shared_ptr<UML::CommonStructure::Comment>	comment(std::make_shared<UML::CommonStructure::Comment>());

		comment->setBody(commentBody);
		dependency->addOwnedComment(comment);
	}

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
		std::string				name((attrDecl->isBitField() && !attrDecl->getIdentifier()) ?
							  "<unnamed>" : attrDecl->getNameAsString());
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(attrDecl->getAccess()));
		clang::QualType				fieldQualType(attrDecl->getType());
		auto [fieldType, fullTypeName, cardinality]	= buildType(fieldQualType, newClass, treeParser);

		LLVM_DEBUG({llvm::dbgs() << "\t\tAdding attribute:  '" << name << "' : '" <<
		  fullTypeName << "' <" << cardinality << "> = " <<
		  fieldType.get();});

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
		std::string			signatureKey(buildOperationSignatureKey(*op));
		std::shared_ptr<OperationImpl>	existingOperation(treeParser->findOperationBySignature(newClass, signatureKey));

		if (existingOperation && existingOperation.get() != op.get())
		{
			clang::FullSourceLoc	fullLocation(treeParser->getContext()->getFullLoc(methodDecl->getBeginLoc()));

			treeParser->reportWarning(fullLocation, __FUNCTION__, ":  ",
			  "Duplicate operation signature in ", newClass->getName(), "::", signatureKey);
		}

		treeParser->indexOperationDecl(methodDecl, op);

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
//void	imagineClass(std::shared_ptr<ClassRecord> imaginedRecord);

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
				LLVM_DEBUG({llvm::dbgs() << "C1 Elaborated " << "<unknown>" << " contains " <<
				  elaboratedType->getNamedType()->getTypeClassName();});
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
void TreeParserVisitor::imagineClass(std::shared_ptr<ClassRecord> imaginedRecord)
{
	std::shared_ptr<ClassImpl>	newClass(new ClassImpl);
	imaginedRecord->node		= newClass;
	newClass->setName(imaginedRecord->nameParts.back());
	initializeClassOwnership(newClass, imaginedRecord->nameParts);
}
#endif
