// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for gcc tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "TreeParser.h"
#include <tree-iterator.h>

#include <Package.h>
#include <Stereotype.h>
#include <Interface.h>
#include <DataType.h>
#include <Type.h>
#include <Class.h>
#include <Generalization.h>
#include <Comment.h>
#include <Property.h>
#include <TemplateParameter.h>
#include <TemplateSignature.h>
#include <Property.h>
#include <Dependency.h>
#include <Operation.h>
#include <Parameter.h>

#include <log4cxx/logger.h>
#include <log4cxx/basicconfigurator.h>
#include <log4cxx/logmanager.h>

#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <limits>

using namespace log4cxx;

auto getLogger(const std::string & name) -> LoggerPtr
{
	static struct log4cxx_initializer
	{
		log4cxx_initializer()
		{
			log4cxx::BasicConfigurator::configure();
		}
		~log4cxx_initializer()
		{
			log4cxx::LogManager::shutdown();
		}

	} initAndShutdown;

	return name.empty() ? log4cxx::LogManager::getRootLogger() : log4cxx::LogManager::getLogger(name);
}

static LoggerPtr	logger(getLogger("TreeParser"));
//static LoggerPtr	logger(Logger::getLogger("TreeParser"));

// TODO:  Initialize basic type members.
class PackageImpl : public virtual UML::Packages::Package
{
public: 
	using UML::CommonStructure::Element::setOwner;
	using UML::Packages::Package::addNestedPackage;
	using UML::Packages::Package::addOwnedType;
};
class ClassImpl : public virtual UML::StructuredClassifiers::Class
{
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::CommonStructure::NamedElement::setNamespaceKW;
	using UML::CommonStructure::NamedElement::addClientDependency;
	using UML::StructuredClassifiers::Class::addOwnedOperation;
};
class GeneralizationImpl : public virtual UML::Classification::Generalization
{
public:
};
class CommentImpl : public virtual UML::CommonStructure::Comment
{
public:
};
class TemplateSignatureImpl : public virtual UML::CommonStructure::TemplateSignature
{
public:
};
class TemplateParameterImpl : public virtual UML::CommonStructure::TemplateParameter
{
public:
};
class TypeImpl : public virtual UML::CommonStructure::Type
{
public:
	using UML::CommonStructure::NamedElement::addClientDependency;
};
class PropertyImpl : public virtual UML::Classification::Property
{
public:
};
class AttributeImpl : public virtual UML::Classification::Property
{
public:
	virtual bool	isAttribute(void) const	{ return true; }
	using UML::CommonStructure::MultiplicityElement::setLower;
	using UML::CommonStructure::MultiplicityElement::clearLower;
	using UML::CommonStructure::MultiplicityElement::setUpper;
	using UML::CommonStructure::MultiplicityElement::clearUpper;
};
class DependencyImpl : public virtual UML::CommonStructure::Dependency
{
public:
};
class OperationImpl : public virtual UML::Classification::Operation
{
public:
	using UML::Classification::Operation::setType;
	using UML::Classification::Operation::setLower;
	using UML::Classification::Operation::clearLower;
	using UML::Classification::Operation::setUpper;
	using UML::Classification::Operation::clearUpper;
};
class ParameterImpl : public virtual UML::Classification::Parameter
{
public:
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void TreeParser::collect(tree ns)
{
	cp_binding_level *	level(NAMESPACE_LEVEL(ns));

	for (tree decl = level->names; decl != nullptr; decl = TREE_CHAIN(decl))
	{
		if (TREE_CODE(decl) == NAMESPACE_DECL)
			collect(decl);
		else
			print_decl(decl);
	}
}

void TreeParser::print_decl(tree decl)
{
	tree		type(TREE_TYPE(decl));
	tree_code	dc(TREE_CODE(decl));

	if (type)
	{
		tree_code	tc(TREE_CODE(type));

		if (dc == TYPE_DECL && tc == RECORD_TYPE)
			if (DECL_ARTIFICIAL(decl))
			{
				print_class(type);
				return;
			}
	}

	//
	// Non-type declarations
	//
	tree		id(DECL_NAME(decl));
	const char *	name(id ? IDENTIFIER_POINTER(id) : "<unnamed>");

	std::cerr << get_tree_code_name(dc) << " " << name << "::" << decl_scope(decl);

	if (type)
		std::cerr << " type " << get_tree_code_name(TREE_CODE(type));	// tc == TREE_CODE(type)

	std::cerr << " at " << DECL_SOURCE_FILE(decl) << ":" << DECL_SOURCE_LINE(decl) << std::endl;
}

std::string TreeParser::decl_scope(tree decl)
{
	std::stringstream	ss;

	for (tree scope(CP_DECL_CONTEXT(decl)); scope != global_namespace; scope = CP_DECL_CONTEXT(scope))
	{
		if (TREE_CODE(scope) == RECORD_TYPE)
			scope	= TYPE_NAME(scope);
		else if (TREE_CODE(scope) != NAMESPACE_DECL)
		{
			std::cerr << "Skipping non-scoping declaration " << get_tree_code_name(TREE_CODE(scope)) << "." <<std::endl;
			continue;
		}

		tree	id(DECL_NAME(scope));

		ss << (id ? IDENTIFIER_POINTER(id) : "<unnamed>") << "::";
	}

	return ss.str();
}

void TreeParser::print_class(tree type)
{
	type	= TYPE_MAIN_VARIANT(type);

	tree		decl(TYPE_NAME(type));
	tree		id(DECL_NAME(decl));
	const char *	name(IDENTIFIER_POINTER(id));

	std::cerr << "class " << name << "::" << decl_scope(decl) << " at " <<
	  DECL_SOURCE_FILE(decl) << ":" << DECL_SOURCE_LINE(decl) << std::endl;

	if (!COMPLETE_TYPE_P(type))
	{
		std::cerr << "\tIncomplete type." << std::endl;
		return;
	}

	tree			biv(TYPE_BINFO(type));
	size_t			n(biv ? BINFO_N_BASE_BINFOS(biv) : 0);
	enum class		Access_Spec : int { as_public, as_protected, as_private };
	static const char *	access_spec_str[]	= { "public", "protected", "private" };

	for (size_t i = 0; i < n; i++)
	{
		tree		bi(BINFO_BASE_BINFO(biv, i));
		Access_Spec	a(Access_Spec::as_public);

		if (BINFO_BASE_ACCESSES(biv))
		{
			tree	ac(BINFO_BASE_ACCESS(biv, i));

			if (ac == nullptr || ac == access_public_node)
				a	= Access_Spec::as_public;
			else if (ac == nullptr || ac == access_protected_node)
				a	= Access_Spec::as_protected;
			else
				a	= Access_Spec::as_private;
		}

		bool		virt(BINFO_VIRTUAL_P(bi));
		tree		b_type(TYPE_MAIN_VARIANT(BINFO_TYPE(bi)));
		tree		b_decl(TYPE_NAME(b_type));
		tree		b_id(DECL_NAME(b_decl));
		const char *	b_name(IDENTIFIER_POINTER(b_id));

		std::cerr << "\t" << access_spec_str[static_cast<int>(a)] <<
		  (virt ? " virtual" : "") << " base " << b_name << "::" << decl_scope(b_decl) << std::endl;
	}

	for (tree d = TYPE_FIELDS(type); d != nullptr; d = TREE_CHAIN(d))
	{
		switch(TREE_CODE(d))
		{
		case TYPE_DECL:
			if (!DECL_SELF_REFERENCE_P(d))
				print_decl(d);
			break;
		case FIELD_DECL:
			if (!DECL_ARTIFICIAL(d))
				print_decl(d);
			break;
		// case VAR_DECL for static member variables
		// FUNCTION_DECL for methods
		// See tree.def:305
		default:
			print_decl(d);
			break;
		}
	}

//	for (tree d = TYPE_METHODS(type); d != nullptr; TREE_CHAIN(d))
//		print_decl(d);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void TreeParser::collectClassesAndNS(tree ns)
{
	collectClassesAndNS(ns, m_classList, std::shared_ptr<PackageImpl>());
}

void TreeParser::collectClassesAndNS(tree ns, ClassList & classList, std::shared_ptr<PackageImpl> nestingPackage)
{
	std::shared_ptr<PackageImpl>	newPackage(std::make_shared<PackageImpl>());
	std::vector<std::string>	nameParts(buildNameStringVector(ns));
	std::string			fullyQualifiedName(buildNameString(nameParts));
	m_namespaces.emplace_back(fullyQualifiedName, nameParts, newPackage);
	tree	packageID(DECL_NAME(ns));
	newPackage->setName(packageID ? IDENTIFIER_POINTER(packageID) : "<unnamed>");

	if (nestingPackage)
	{
		newPackage->setNestingPackage(nestingPackage);
		newPackage->setOwner(nestingPackage);
		nestingPackage->addNestedPackage(newPackage);
	}

	cp_binding_level *	level(NAMESPACE_LEVEL(ns));

	for (tree decl = level->names; decl != nullptr; decl = TREE_CHAIN(decl))
	{
		tree_code	dc(TREE_CODE(decl));

		if (dc == NAMESPACE_DECL)
			collectClassesAndNS(decl, classList, newPackage);
		else
		{
			tree		type(TREE_TYPE(decl));
			tree_code	dc(TREE_CODE(decl));

			if (type)
			{
				tree_code	tc(TREE_CODE(type));

				if (((dc == TYPE_DECL && DECL_ARTIFICIAL(decl)) || dc == TEMPLATE_DECL) && tc == RECORD_TYPE)
				{
					std::shared_ptr<ClassImpl>	newClass(addTypeToClassList(decl, type));

					newClass->setOwner(newPackage);
					newPackage->addOwnedType(newClass);
				}
			}
		}
	}
}

std::shared_ptr<ClassImpl> TreeParser::addTypeToClassList(tree predecl, tree type)
{
	type	= TYPE_MAIN_VARIANT(type);

	tree				decl(TYPE_NAME(type));
	std::vector<std::string>	nameParts(buildNameStringVector(decl));
	std::string			fullyQualifiedName(buildNameString(nameParts));
	ClassList::iterator		thisClassDesc(std::find_if(m_classList.begin(), m_classList.end(),
	 [& fullyQualifiedName] (const auto & c) { return std::get<0>(c) == fullyQualifiedName; }));

	if (thisClassDesc == m_classList.end())
	{
		m_classList.emplace_back(fullyQualifiedName, nameParts, type, predecl, std::make_shared<ClassImpl>());
		thisClassDesc	= std::prev(m_classList.end());
	}

	std::shared_ptr<ClassImpl>	thisClass(std::get<4>(*thisClassDesc));

	thisClass->setName(nameParts.back());

	LOG4CXX_DEBUG(logger, (TREE_CODE(predecl) == TYPE_DECL ? "Class" : "Template") << " to add " << fullyQualifiedName <<
	  " from " << DECL_SOURCE_FILE(decl) << ":" << DECL_SOURCE_LINE(decl) << ".");

	if (COMPLETE_TYPE_P(type))
		getSubtypes(fullyQualifiedName, nameParts, thisClass, type);

	return thisClass;
}

void TreeParser::getSubtypes(const std::string & fullyQualifiedName,
  const std::vector<std::string> & nameParts,
  std::shared_ptr<ClassImpl> parentClass,
  tree type)
{
	bool	addedAsNamespace(false);

	for (tree subdecl = TYPE_FIELDS(type); subdecl != nullptr; subdecl = TREE_CHAIN(subdecl))
	{
		tree_code	subdc(TREE_CODE(subdecl));

		if (((subdc == TYPE_DECL && DECL_ARTIFICIAL(subdecl)) || subdc == TEMPLATE_DECL) && !DECL_SELF_REFERENCE_P(subdecl))
		{
			tree		subtype(TREE_TYPE(subdecl));

			//
			// Other tests that work, at least for some cases, to exclude template instantiation subtypes:
			//   TYPE_ALIAS_P(subtype) works for types of the form "typedef using newType = oldType<args>;"
			//   CLASSTYPE_USE_TEMPLATE(subtype)
			//
			if (subtype && TREE_CODE(subtype) ==RECORD_TYPE && !CLASSTYPE_SPECIALIZATION_OF_PRIMARY_TEMPLATE_P(subtype))
			{
				if (!addedAsNamespace)
				{
					m_namespaces.emplace_back(fullyQualifiedName, nameParts, parentClass);
					addedAsNamespace	= true;
				}

				std::shared_ptr<ClassImpl>	newClass(addTypeToClassList(subdecl, subtype));
				parentClass->addNestedClassifier(newClass);
				newClass->setOwner(parentClass);
			}
		}
	}
}

void TreeParser::listClasses(void) const
{
	for (const auto & c : m_classList)
		LOG4CXX_INFO(logger, "Found class " << std::get<0>(c) << ".");
}

void TreeParser::listNamespaces(void) const
{
	if (!logger->isInfoEnabled() || m_namespaces.empty())
		return;

	for (const NamespaceTuple & p : m_namespaces)
		LOG4CXX_INFO(logger, "Namespace:  " << std::get<2>(p)->getName());

	LOG4CXX_INFO(logger, "");

	listNamespaces(std::get<2>(m_namespaces[0]), 0);
}

void TreeParser::listNamespaces(std::shared_ptr<const UML::CommonStructure::Namespace> package, unsigned indents) const
{
	std::stringstream	indentation;

	for (int i = 0; i < indents; i++)
		indentation << "\t";

	LOG4CXX_INFO(logger, indentation.str() << "Namespace:  " << package->getName());

	for (std::shared_ptr<const UML::CommonStructure::NamedElement> p : package->getOwnedMember())
		if (std::shared_ptr<const UML::CommonStructure::Namespace> ns =
		  std::dynamic_pointer_cast<const UML::CommonStructure::Namespace>(p))
			listNamespaces(ns, indents + 1);
}

std::string TreeParser::buildNameString(const std::vector<std::string> & parts) const
{
	std::stringstream	ss;

	for (auto & part : parts)
		ss << "::" << part;

	return ss.str().empty() ? ss.str() : ss.str().substr(2);	// Drop the leading '::'.
}

std::vector<std::string> TreeParser::buildNameStringVector(tree decl) const
{
	std::vector<std::string>	parts;

	for (tree context = CP_DECL_CONTEXT(decl); context != global_namespace; context = CP_DECL_CONTEXT(context))
	{
		if (TREE_CODE(context) == RECORD_TYPE)
			context	= TYPE_NAME(context);
		else if (TREE_CODE(context) != NAMESPACE_DECL)
			continue;

		tree	id(DECL_NAME(context));

		parts.insert(parts.begin(), id != nullptr ? IDENTIFIER_POINTER(id) : "<unnamed>");
	}

	tree	id(DECL_NAME(decl));
	parts.push_back(id ? IDENTIFIER_POINTER(id) : "<unnamed>");

	return parts;
}

void TreeParser::translateClasses(void)
{
	for (ClassTuple & classDesc : m_classList)
		translateClass(classDesc);
}

void TreeParser::translateClass(ClassTuple & classDesc)
{
	std::shared_ptr<ClassImpl>				thisClass(std::get<4>(classDesc));
	std::shared_ptr<UML::CommonStructure::Namespace>	ns(getNamespace(std::get<1>(classDesc)));
	std::shared_ptr<ClassImpl>				containingClass(std::dynamic_pointer_cast<ClassImpl>(ns));

	thisClass->setNamespaceKW(ns);
	addGeneralizations(classDesc);
	addTemplateParameters(classDesc);
	addAttributes(classDesc);
	addOperation(classDesc);

	// Add code here to parse operations.
	//   Add Dependencies while parsing operations.
}

void TreeParser::addGeneralizations(ClassTuple & classDesc)
{
	tree			type(std::get<2>(classDesc));

	tree			biv(TYPE_BINFO(type));
	size_t			n(biv ? BINFO_N_BASE_BINFOS(biv) : 0);

	for (size_t i = 0; i < n; i++)
	{
		tree				bi(BINFO_BASE_BINFO(biv, i));
		tree				a(access_public_node);	// access_protected_node, access_private_node
		bool				virt(BINFO_VIRTUAL_P(bi));
		tree				b_type(TYPE_MAIN_VARIANT(BINFO_TYPE(bi)));
		tree				b_decl(TYPE_NAME(b_type));
		std::vector<std::string>	nameParts(buildNameStringVector(b_decl));
		std::string			fullyQualifiedName(buildNameString(nameParts));

		if (BINFO_BASE_ACCESSES(biv))
		{
			tree	ac(BINFO_BASE_ACCESS(biv, i));

			if (ac)
				a	= ac;
		}

		const ClassTuple &	classReference(getClassTuple(fullyQualifiedName));

		if (std::get<4>(classReference))
		{
			std::shared_ptr<GeneralizationImpl>	newGeneralization(std::make_shared<GeneralizationImpl>());

			newGeneralization->setGeneral(std::get<4>(classReference));
			newGeneralization->setSpecific(std::get<4>(classDesc));
			newGeneralization->setIsSubstitutable(true);
			std::get<4>(classDesc)->addGeneralization(newGeneralization);

			std::shared_ptr<CommentImpl>	inheritanceComment(std::make_shared<CommentImpl>());;
			std::stringstream		ss;

			ss << "Inheritance Parameters:\n" << getVisibilityString(a) << (virt ? "\nvirtual" : "");

			inheritanceComment->setBody(ss.str());
			newGeneralization->addOwnedComment(inheritanceComment);
			inheritanceComment->addAnnotatedElement(newGeneralization);

			//
			// /usr/include/c++11/bits/stl_tree.h:660 definition of _Rb_tree_impl doesn't catch base
			// class _Node_allocator.
			//
		}
		else
		{
			//
			// The classes found by this don't seem to actually appear on the parsed source code.
			// Somehow inferred by the compiler?
			//
			LOG4CXX_WARN(logger,
			  "Unable to find base class " << fullyQualifiedName << " of " << std::get<0>(classDesc) << ".");
		}
	}
}

void TreeParser::addTemplateParameters(ClassTuple & classDesc)
{
	tree		type(std::get<2>(classDesc));
	tree		decl(std::get<3>(classDesc));
	tree_code	tc(TREE_CODE(type));
	tree_code	dc(TREE_CODE(decl));

	if (dc != TEMPLATE_DECL)
		return;

	LOG4CXX_DEBUG(logger, "Looking for parameters of template " << std::get<0>(classDesc) << ".");

	tree		templateInfo(/* CLASSTYPE_ */ TYPE_TEMPLATE_INFO(type));

	if (!templateInfo)
		return;

	tree		templateArgs(TI_ARGS(templateInfo));

	if (TREE_VEC_LENGTH(templateArgs) == 0)
		return;

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

	std::get<4>(classDesc)->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(std::get<4>(classDesc));

	LOG4CXX_DEBUG(logger, "\t...with " << TREE_VEC_LENGTH(templateArgs) << " parameters.");

	addTemplateParametersToSignature(templateSignature, templateArgs);
}

void TreeParser::addTemplateParameters(tree type, tree decl, std::shared_ptr<OperationImpl> & op)
{
	tree_code	tc(TREE_CODE(type));
	tree_code	dc(TREE_CODE(decl));

	LOG4CXX_DEBUG(logger, "Looking for parameters of template " << get_tree_code_name(tc) << " " << get_tree_code_name(dc));

	tree		templateInfo(/* CLASSTYPE_ */ TYPE_TEMPLATE_INFO(type));

	if (!templateInfo)
		return;

	tree		templateArgs(TI_ARGS(templateInfo));

	if (TREE_VEC_LENGTH(templateArgs) == 0)
		return;

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

	op->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(op);

	LOG4CXX_DEBUG(logger, "\t...with " << TREE_VEC_LENGTH(templateArgs) << " parameters.");

	addTemplateParametersToSignature(templateSignature, templateArgs);
}

void TreeParser::addTemplateParametersToSignature(std::shared_ptr<TemplateSignatureImpl> templateSignature, tree templateArgs)
{
	for (size_t i = 0; i < TREE_VEC_LENGTH(templateArgs); i++)
	{
		tree		templateParameter(TREE_VEC_ELT(templateArgs, i));

		addTemplateParameterToSignature(templateSignature, templateParameter, "", "");
	}
}

void TreeParser::addTemplateParameterToSignature(std::shared_ptr<TemplateSignatureImpl> templateSignature,
  tree templateParameter,
  const std::string & prefix,
  const std::string & suffix)
{
	tree_code	tpCode(TREE_CODE(templateParameter));

	LOG4CXX_DEBUG(logger, "\t\tProcessing " << (unsigned long long )(templateParameter) <<
	  " parameter " << get_tree_code_name(tpCode));

	if (tpCode == TEMPLATE_TYPE_PARM)
	{
		tree					tpType(TEMPLATE_TYPE_DECL(templateParameter));
		tree_code				tpTypeCode(TREE_CODE(tpType));
		tree					tpDeclID(DECL_NAME(tpType));
		const char *				tpDeclName(tpDeclID ? IDENTIFIER_POINTER(tpDeclID) : "<unnamed>");
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(prefix + tpDeclName + suffix);
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\tparameter " << get_tree_code_name(tpTypeCode) <<
		  " '" << parameteredElement->getName() << "'");
	}
	else if (tpCode == TREE_VEC)
		addTemplateParametersToSignature(templateSignature, templateParameter);
	else if (tpCode == BOOLEAN_TYPE ||
	  tpCode == INTEGER_TYPE ||
	  tpCode == REAL_TYPE)
	{
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName
		  (prefix + (tpCode == BOOLEAN_TYPE ? "bool" : (tpCode == INTEGER_TYPE ? "int" : "float")) + suffix);
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\tparameter " << get_tree_code_name(tpCode) << 
		  " '" << parameteredElement->getName() << "'");
	}
	else if (tpCode == TYPE_ARGUMENT_PACK || tpCode == NONTYPE_ARGUMENT_PACK)
	{
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName("...");
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\tparameter " << get_tree_code_name(tpCode));
	}
	else if (tpCode == POINTER_TYPE || tpCode == ARRAY_TYPE)
	{
		tree		tpType(TREE_TYPE(templateParameter));
		tree_code	tpTypeCode(TREE_CODE(tpType));

		LOG4CXX_DEBUG(logger, "\t\tpointer/array of " << get_tree_code_name(tpTypeCode));

		addTemplateParameterToSignature(templateSignature,
		  tpType,
		  prefix + (tpCode == POINTER_TYPE ? "*" : ""),
		  suffix + (tpCode == ARRAY_TYPE ? ("[" + std::get<0>(getArraySize(templateParameter)) + "]") : ""));
	}
	else if (tpCode == RECORD_TYPE)
	{
		tree					type(TYPE_MAIN_VARIANT(templateParameter));
		tree					decl(TYPE_NAME(type));
		std::vector<std::string>		nameParts(buildNameStringVector(decl));
		std::string				fullyQualifiedName(buildNameString(nameParts));
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(prefix + fullyQualifiedName + suffix);
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\trecord parameter " << " '" << parameteredElement->getName() << "'");

		//
		// TODO:  In RECORD_TYPE and the classArg RECORD in SCOPE_REF, parse out the template parameters of the
		// record and add them to the parameteredElement's name, e.g., MyRecord<typename param>.
		//
	}
	else if (tpCode == SCOPE_REF)
	{
		tree					classArg(TREE_OPERAND(templateParameter, 0));
		tree					fieldArg(TREE_OPERAND(templateParameter, 1));
		tree_code				classTC(TREE_CODE(classArg));
		tree_code				fieldTC(TREE_CODE(fieldArg));
		tree					type(TYPE_MAIN_VARIANT(classArg));
		tree					decl(TYPE_NAME(type));
		std::vector<std::string>		nameParts(buildNameStringVector(decl));
		std::string				fullyQualifiedName(buildNameString(nameParts));
		const char *				fieldName(fieldArg ? IDENTIFIER_POINTER(fieldArg) : "<unnamed>");
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(prefix + fullyQualifiedName + "::" + fieldName + suffix);
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\tscope parameter " << get_tree_code_name(classTC) << ":" << get_tree_code_name(fieldTC) <<
		  " " << parameteredElement->getName());
	}
	else if (tpCode == TEMPLATE_ID_EXPR)
	{
		tree					templateArg(TREE_OPERAND(templateParameter, 0));
		tree					operandsArg(TREE_OPERAND(templateParameter, 1));
		tree_code				templateTC(TREE_CODE(templateArg));
		tree					tpDeclID(DECL_NAME(templateArg));
		const char *				tpDeclName(tpDeclID ? IDENTIFIER_POINTER(tpDeclID) : "<unnamed>");
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		//
		// TODO:  Test for templateTC to indicate TEMPLATE_DECL, FUNCTION_DECL or OVERLOAD.
		//

		if (operandsArg)
		{
			//
			// TODO:  Parse operands as a TREE_VEC and use elements to fill in "<>" string in template name.
			//
		}

		parameteredElement->setName(prefix + tpDeclName + "<>" + suffix);
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\ttemplate id parameter " << get_tree_code_name(templateTC) <<
		  " " << parameteredElement->getName());
	}
	else if (tpCode == TYPENAME_TYPE)
	{
		tree					typenameType(TYPE_CONTEXT(templateParameter));
		tree_code				typenameTC(TREE_CODE(typenameType));
		tree					typenameID(TYPENAME_TYPE_FULLNAME(templateParameter));
		const char *				typenameName(typenameID ? IDENTIFIER_POINTER(typenameID) : "<unnamed>");
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		while (typenameTC == TYPENAME_TYPE)
		{
			typenameType	= TYPE_CONTEXT(typenameType);
			typenameTC	= TREE_CODE(typenameType);
		}

		if (typenameTC == RECORD_TYPE)
		{
			tree					type(TYPE_MAIN_VARIANT(typenameType));
			tree					decl(TYPE_NAME(type));
			std::vector<std::string>		nameParts(buildNameStringVector(decl));
			std::string				fullyQualifiedName(buildNameString(nameParts));

			parameteredElement->setName(prefix + fullyQualifiedName + "::" + typenameName + suffix);
		}
		else
		{
			LOG4CXX_ERROR(logger, "\t\ttypename parameter of unexpected type " << get_tree_code_name(typenameTC));
			parameteredElement->setName(prefix + "UNKNOWN" + "::" + suffix);
		}

		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\ttypename parameter " << get_tree_code_name(typenameTC) << " " <<
		  parameteredElement->getName());
	}
	else if (tpCode == VOID_TYPE)
	{
		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(prefix + "void" + suffix);
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);

		LOG4CXX_DEBUG(logger, "\t\tvoid parameter ");
	}
	else
	{
		//
		// TODO:  Not yet parsed types:
		//   template_parm_index -- cp/cp-tree.def:159, Use TEMPLATE_PARM_* macros ca. cp/cp-tree.h:5820
		//   template_template_parm -- cp/cp-tree.def:163
		LOG4CXX_ERROR(logger, "\t\tunknown parameter type " << get_tree_code_name(tpCode));
	}
}

void TreeParser::addAttributes(ClassTuple & classDesc)
{
	tree		type(std::get<2>(classDesc));
	tree		decl(std::get<3>(classDesc));
	tree_code	tc(TREE_CODE(type));
	tree_code	dc(TREE_CODE(decl));

	LOG4CXX_DEBUG(logger, "Looking for members of class " << std::get<0>(classDesc));

	for (tree subdecl = TYPE_FIELDS(type); subdecl != nullptr; subdecl = TREE_CHAIN(subdecl))
	{
		tree_code	subdc(TREE_CODE(subdecl));

		if (// !DECL_ARTIFICIAL(subdecl) &&
		  (subdc == FIELD_DECL || subdc == CONST_DECL || subdc == VAR_DECL))
		{
			tree				id(DECL_NAME(subdecl));
			const char *			name(id ? IDENTIFIER_POINTER(id) : "<unnamed>");
			tree				fieldType(TYPE_MAIN_VARIANT(TREE_TYPE(subdecl)));
			std::shared_ptr<AttributeImpl>	attribute(std::make_shared<AttributeImpl>());

			auto [umlType, fullTypeName, cardinality] = buildType(fieldType, std::get<4>(classDesc));

			attribute->setName(name);
			attribute->setType(umlType);
			attribute->setVisibility(getVisibility(subdecl));
			attribute->setClassKW(std::get<4>(classDesc));
			std::get<4>(classDesc)->addOwnedAttributeRedefined(attribute);
			attribute->setLower(cardinality == "*" ? 0 : 1);
			attribute->setUpper
			  (cardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(cardinality.c_str()));

// TODO:  Check for DECL_INITIAL for default value.
			if (subdc == FIELD_DECL)
			{
				LOG4CXX_DEBUG(logger, "\tmember " << name << " is " << fullTypeName << " {" << cardinality << "}");
				// TREE_PRIVATE, TREE_PROTECTED
			}
			else if (subdc == CONST_DECL)
			{
				LOG4CXX_DEBUG(logger,
				  "\tconst member " << name << " is " << fullTypeName << " {" << cardinality << "}");
				attribute->setIsReadOnly(true);
			}
			else if (subdc == VAR_DECL)
			{
				LOG4CXX_DEBUG(logger,
				  "\tstatic member " << name << " is " << fullTypeName << " {" << cardinality << "}");
				attribute->setIsStatic(true);
			}
		}
	}
}

std::set<unsigned long long>	foundStatements;
void TreeParser::addOperation(ClassTuple & classDesc)
{
	tree		type(std::get<2>(classDesc));
	tree		decl(std::get<3>(classDesc));
	tree_code	tc(TREE_CODE(type));
	tree_code	dc(TREE_CODE(decl));

	LOG4CXX_DEBUG(logger, "Looking for members of class " << std::get<0>(classDesc));

	for (tree subdecl = TYPE_FIELDS(type); subdecl != nullptr; subdecl = TREE_CHAIN(subdecl))
	{
		tree_code	subdc(TREE_CODE(subdecl));

		if (subdc == FUNCTION_DECL)
		{
			tree				id(DECL_NAME(subdecl));
			const char *			name(id ? IDENTIFIER_POINTER(id) : "<unnamed>");
			tree				functionType(TYPE_MAIN_VARIANT(TREE_TYPE(subdecl)));
			tree_code			functionTC(TREE_CODE(functionType));
			tree				returnType(TREE_TYPE(functionType));

			auto [resultUMLType, resultTypeName, resultCardinality]	=
			  buildType(returnType, std::get<4>(classDesc));

			std::shared_ptr<OperationImpl>	op(std::make_shared<OperationImpl>());

LOG4CXX_DEBUG(logger, "Function '" << name << "' is " << get_tree_code_name(TREE_CODE(returnType)) << " returns " << resultTypeName);
			op->setName(name);
			op->setVisibility(getVisibility(subdecl));
			op->setType(resultUMLType);
			op->setLower(resultCardinality == "*" ? 0 : 1);
			op->setUpper
			  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));
			addTemplateParameters(TREE_TYPE(subdecl), subdecl, op);
			op->setClassKW(std::get<4>(classDesc));
			std::get<4>(classDesc)->addOwnedOperation(op);

			bool isFirstArg(true);

			for (tree argDecl = DECL_ARGUMENTS(subdecl); argDecl != nullptr; argDecl = TREE_CHAIN(argDecl))
			{
				tree				argID(DECL_NAME(argDecl));
				const char *			argName(argID ? IDENTIFIER_POINTER(argID) : "<unnamed>");

				auto [argUMLType, argTypeName, argCardinality]	=
				  buildType(TYPE_MAIN_VARIANT(TREE_TYPE(argDecl)), std::get<4>(classDesc));

				if (isFirstArg || argTypeName != "void" || argCardinality != "1")
				{
LOG4CXX_DEBUG(logger, "\targ type is " << argTypeName << " " << argName);
					std::shared_ptr<ParameterImpl>	p(std::make_shared<ParameterImpl>());

					// TODO:  Test const-ness of parameters and adjust this value.
					p->setDirection(UML::Classification::IN);
					p->setType(argUMLType);
					// TODO:  Find default value
					// p->setDefaultKW();
					// TODO:  Find varags
					p->setOperation(op);
					op->addOwnedParameterRedefined(p);
				}

				isFirstArg			= false;
			}

foundStatements.clear();
			addExpressions(subdecl, std::string());
		}
	}
}

void TreeParser::addExpressions(tree decl, const std::string & indent)
{
	// TREE_TYPE(decl) is always empty of statements.
	LOG4CXX_ERROR(logger, "\t\t\t" << indent << "Descended Expression");
	for (tree_stmt_iterator ti = tsi_start(decl); !tsi_end_p(ti); tsi_next(&ti))
	{
		//
		// ti.ptr is always valid at this point.
		// There may be any number of empty ti.ptr->stmt fields scattered through list.
		// Statements at top level may contain:
		//   CONST_DECL
		//   FIELD_DECL
		//   FUNCTION_DECL
		//   TEMPLATE_DECL
		//   TYPE_DECL
		//   VAR_DECL
		//
		// All (?) constructors have op->getName() beginning with "__ct".
		// All (?) destructors have op->getName() beginning with "__dt".
		//
		tree		id(DECL_NAME(decl));
		const char *	name(id ? IDENTIFIER_POINTER(id) : "<unnamed>");
		LOG4CXX_ERROR(logger, "\t\t\t" << indent << "Statement:  " << (ti.ptr->stmt ? get_tree_code_name(TREE_CODE(ti.ptr->stmt)) : "NULL") << " is " << name);
#if (0)
		if (ti.ptr->stmt)
			// Every stmt is just IS_TYPE_OR_DECL_P.
			LOG4CXX_ERROR(logger, "\t\t\t" << indent << "EXPR TYPE " <<
			  (INDIRECT_REF_P(ti.ptr->stmt) ? "IR " : "   ") <<
			  (REFERENCE_CLASS_P(ti.ptr->stmt) ? "RC " : "   ") <<
			  (COMPARISON_CLASS_P(ti.ptr->stmt) ? "CC " : "   ") <<
			  (UNARY_CLASS_P(ti.ptr->stmt) ? "UC " : "   ") <<
			  (BINARY_CLASS_P(ti.ptr->stmt) ? "BC " : "   ") <<
			  (STATEMENT_CLASS_P(ti.ptr->stmt) ? "SS " : "   ") <<
			  (VL_EXP_CLASS_P(ti.ptr->stmt) ? "VL " : "   ") <<
			  (EXPRESSION_CLASS_P(ti.ptr->stmt) ? "EC " : "   ") <<
			  (IS_TYPE_OR_DECL_P(ti.ptr->stmt) ? "TD " : "   ") <<
			  (EXPR_P(ti.ptr->stmt) ? "EX " : "   "));
#endif

		if (ti.ptr->stmt)
		{
			LOG4CXX_ERROR(logger, "STMT " << (unsigned long long )(ti.ptr->stmt) << "  (" << foundStatements.size() << ")");
if (foundStatements.insert((unsigned long long)(ti.ptr->stmt)).second)
			addExpressions(ti.ptr->stmt, indent + "\t");
		}
	}
}

UML::CommonStructure::VisibilityKind TreeParser::getVisibility(tree visibleDecl) const
{
	if (TREE_PROTECTED(visibleDecl))
		return UML::CommonStructure::PROTECTED;
	else if (TREE_PRIVATE(visibleDecl))
		return UML::CommonStructure::PRIVATE;
	else
		return UML::CommonStructure::PUBLIC;
}

std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string /* description */, std::string /* upper cardinality */>
  TreeParser::buildType(tree type, std::shared_ptr<UML::CommonStructure::Type> containerType)
{
	std::string			prefix;
	std::string			suffix;
	bool				isMaxCardinality(false);
	unsigned			upperCardinality(1);

	for (tree_code fieldTC = TREE_CODE(type);
	  fieldTC == POINTER_TYPE || fieldTC == ARRAY_TYPE;
	  type = TREE_TYPE(type), fieldTC = TREE_CODE(type))
		if (fieldTC == POINTER_TYPE)
		{
			prefix			+= "*";
			isMaxCardinality	= true;
		}
		else
		{
			auto [arraySize, isNumeric]	= getArraySize(type);

			suffix			+= "[" + arraySize + "]";
			isMaxCardinality	|= !isNumeric;
			upperCardinality	*= isNumeric ? std::atoi(arraySize.c_str()) : 1;
		}

	tree				fieldDecl(TYPE_NAME(type));
	std::vector<std::string>	nameParts(fieldDecl ? buildNameStringVector(fieldDecl) : std::vector<std::string>{"void"});
	std::string			fullyQualifiedName(buildNameString(nameParts));

	std::shared_ptr<UML::CommonStructure::Type>	umlType;

	if (TREE_CODE(type) == FUNCTION_TYPE || TREE_CODE(type) == METHOD_TYPE)
	{
		tree	returnType(TREE_TYPE(type));

		if (returnType)
		{
			auto [returnUMLType, returnTypeName, returnCardinality]	= buildType(returnType, containerType);
			fullyQualifiedName	= returnTypeName;
		}

		prefix	= std::string("(") + prefix;

		if (TREE_CODE(type) == METHOD_TYPE)
		{
			tree		baseType(TYPE_METHOD_BASETYPE(type));
			tree_code	baseTC(TREE_CODE(baseType));

			// TODO:  Test this
			auto [baseUMLType, baseTypeName, baseCardinality]	= buildType(baseType, containerType);
			prefix							= prefix + baseTypeName + "::";
		}
		suffix	+= ")(";

		bool	isFirstArg(true);

		for (tree decl = TYPE_ARG_TYPES(type); decl != nullptr; decl = TREE_CHAIN(decl))
		{
			tree	argType(TREE_VALUE(decl));

			auto [argUMLType, argTypeName, argCardinality]	= buildType(argType, containerType);

			if (isFirstArg || argTypeName != "void" || argCardinality != "1")
				suffix					+= (isFirstArg ? "" : ", ") + argTypeName;

			isFirstArg					= false;
		}

		suffix	+= ")";

		std::shared_ptr<TypeImpl>	newType(std::make_shared<TypeImpl>());

		newType->setName(fullyQualifiedName + prefix + suffix);
		umlType	= newType;

		return {umlType, fullyQualifiedName + prefix + suffix, isMaxCardinality ? "*" : std::to_string(upperCardinality)};
	}
	else if (TREE_CODE(type) == RECORD_TYPE)
	{
		const ClassTuple &	existingType(getClassTuple(fullyQualifiedName));

		if (std::get<4>(existingType))
			umlType	= std::get<4>(existingType);
		else
		{
// TODO:  The code in this function above this point doesn't understand typedefs and template instantiaions of existing
// types.
			std::shared_ptr<TypeImpl>	newType(std::make_shared<TypeImpl>());

			newType->setName(fullyQualifiedName);
			umlType	= newType;
		}

		addDependencyToClass(containerType, umlType);
	}

	if (!umlType)
	{
		std::shared_ptr<TypeImpl>	newType(std::make_shared<TypeImpl>());

		newType->setName(fullyQualifiedName);
		umlType	= newType;
	}

	return {umlType, prefix + fullyQualifiedName + suffix, isMaxCardinality ? "*" : std::to_string(upperCardinality)};
}

std::tuple<std::string /* size */, bool /* isNumeric */> TreeParser::getArraySize(tree type) const
{
	tree	domain(TYPE_DOMAIN(type));

	if (domain)
	{
		tree	maxValue(TYPE_MAX_VALUE(domain));

		if (TREE_CODE(maxValue) == INTEGER_CST || TREE_CODE(maxValue) == REAL_CST)
		{
			if (TREE_INT_CST_EXT_NUNITS(maxValue) > 0)
			{
				std::stringstream	ss;

				ss << (TREE_INT_CST_ELT(maxValue, 0) + 1);
				// It's not clear why the +1 is needed, but all the values
				// contained in the tree are 1 less than the parsed source.

				return  std::make_tuple(ss.str(), true);
			}
			else
				return std::make_tuple("", false);
		}
		else
			return
			 std::make_tuple(std::string("<TBD const expr of ") + get_tree_code_name(TREE_CODE(maxValue)) + ">", false);
// TODO:  Parse array bound expression.
	}
	else
		return std::make_tuple("", false);
}

const TreeParser::ClassTuple & TreeParser::getClassTuple(const std::string & fullyQualifiedName) const
{
	for (const ClassTuple & foundClass : m_classList)
		if (std::get<0>(foundClass) == fullyQualifiedName)
			return foundClass;

	static const ClassTuple	nullClass;

	return nullClass;
}

const std::string TreeParser::getVisibilityString(tree accessCode) const
{
	if (accessCode == access_protected_node)
	{
		static const std::string	protectedString("protected");
		return protectedString;
	}
	else if (accessCode == access_private_node)
	{
		static const std::string	privateString("private");
		return privateString;
	}
	else // access_public_node
	{
		static const std::string	publicString("public");
		return publicString;
	}
}

void TreeParser::addDependencyToClass(std::shared_ptr<UML::CommonStructure::Type> containerType,
  std::shared_ptr<UML::CommonStructure::Type> dependentType)
{
	//
	// Exclude trivial self-dependency.
	//
	if (containerType == dependentType)
		return;

	std::shared_ptr<DependencyImpl>	dependency(std::make_shared<DependencyImpl>());

	//
	// Exclude duplicate types.
	//
	for (const std::shared_ptr<UML::CommonStructure::Dependency> & oldDep : containerType->getClientDependency())
		for (const std::shared_ptr<UML::CommonStructure::NamedElement> & oldSupplier : oldDep->getSupplier())
			if (oldSupplier->getName() == dependentType->getName())
				return;

	dependency->addClient(containerType);
	dependency->addSupplier(dependentType);

	if (std::shared_ptr<ClassImpl> c = std::dynamic_pointer_cast<ClassImpl>(containerType))
		c->addClientDependency(dependency);
	else if (std::shared_ptr<TypeImpl> c = std::dynamic_pointer_cast<TypeImpl>(containerType))
		c->addClientDependency(dependency);
}

std::shared_ptr<UML::Packages::Package>	TreeParser::getGlobalNamespace(void) const
{
	return std::dynamic_pointer_cast<UML::Packages::Package>(std::get<2>(m_namespaces[0]));
}

std::shared_ptr<UML::CommonStructure::Namespace> TreeParser::getNamespace(const std::vector<std::string> & qualifiedName) const
{
	return getNamespace(qualifiedName.begin(), qualifiedName.end(), getGlobalNamespace());
}

std::shared_ptr<UML::CommonStructure::Namespace> TreeParser::getNamespace(std::vector<std::string>::const_iterator qualifiedName,
  std::vector<std::string>::const_iterator end,
  std::shared_ptr<UML::CommonStructure::Namespace> parentNamespace) const
{
	//
	// This means that there is only one name in the qualified name, the object itself, which is therefore in the global
	// namespace.
	//
	if (std::next(qualifiedName) == end)
		return parentNamespace;

	//
	// Otherwise the name that we have must be one of the owned namespaces of parent namespace.
	//
	for (const std::shared_ptr<UML::CommonStructure::NamedElement> & ne : parentNamespace->getOwnedMember())
	{
		std::shared_ptr<UML::CommonStructure::Namespace>	ns
		  (std::dynamic_pointer_cast<UML::CommonStructure::Namespace>(ne));

		if (ns && ns->getName() == *qualifiedName)
		{
			//
			// We matched the package, and this is the last namespace in the chain, i.e,  the next
			// name in the qualifiedName is the object itself, this is the most specific namespace.
			//
			if (std::next(qualifiedName, 2) == end)
				return ns;
			else
				return getNamespace(std::next(qualifiedName), end, ns);
		}
	}

	std::stringstream	ss;

	for (std::vector<std::string>::const_iterator n = qualifiedName; n != end; n++)
		ss << "::" << *n;

	LOG4CXX_WARN(logger, "Unexpectedly couldn't find partially qualified name " << ss.str() << " in its parent namespace.");

	return std::shared_ptr<UML::Packages::Package>();
}
