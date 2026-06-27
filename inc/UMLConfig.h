// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Configuration Monostate object
//           See the man page for the description of each of the configuration
//           parameters.
// Date:     15 July 2023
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
#ifndef UMLCONFIG_H
#define UMLCONFIG_H

#include <set>
#include <vector>
#include <array>
#include <map>
#include <string>
#include <memory>
#include <type_traits>
#include <utility>

#include <TreeParserTypes.h>

namespace clang
{
	class FullSourceLoc;
}

namespace UML
{
	namespace CommonStructure
	{
		class Element;
		class NamedElement;
	}
}

enum class DiagramTypes
{
	CLASS,
	SEQUENCE,
	ANCESTOR,
	DESCENDANT,
	PARENTCHILD,
	NUM_TYPES
};

enum class ConfigFlags
{
	DRAW_CLASS,
	PUBLIC_ONLY,
	PUBLIC_ONLY_ABSTRACTNESS,
	SIMPLE_TYPES,
	COMPLEX_TYPES,
	DRAW_PACKAGES,
	DRAW_FULLY_QUALIFIED_NAMES,
	DRAW_COMMENTS,
	DRAW_LOCATION_COMMENTS,
	DRAW_CALL_LOCATION_COMMENTS,
	DRAW_BLOCK_LOCATION_COMMENTS,
	DRAW_TYPEDEF_COMMENTS,
	DRAW_FUNCTION,
	GENVIS_NONE,
	GENVIS_NONPUBLIC,
	GENVIS_ALL,
	OPERATION_TEMPLATES,
	OPERATION_PARAMETERS,
	OPERATION_NAMES,
	OPERATION_QUALIFY_PARAMETERS,
	NO_DRAW_FUNCTION,
	NO_DESCEND_FUNCTION,
	NO_OPERATION_BLOCK,
	NO_ATTRIBUTE_BLOCK
};

enum class GenVisFlags
{
	NONE,
	NONPUBLIC,
	ALL,
	NUM_TYPES
};

class UMLConfig
{
public:
	typedef std::pair<std::string /* filename */, std::set<std::string> /*content*/>		DiagramDescription;
private:
	static std::set<std::string>									m_targetClasses;
	static std::set<std::string>									m_targetFunctions;
	static std::set<std::string>									m_excludeClasses;
	static std::set<std::string>									m_noOperationBlock;
	static std::set<std::string>									m_noAttributeBlock;
	static std::set<DiagramTypes>									m_generatedTypes;
	static std::vector<DiagramDescription>								m_classDiagrams;
	static std::vector<DiagramDescription>								m_sequenceDiagrams;
	static std::vector<DiagramDescription>								m_ancestorDiagrams;
	static std::vector<DiagramDescription>								m_descendantDiagrams;
	static std::vector<DiagramDescription>								m_parentChildDiagrams;
	static std::string										m_commentFlag;
	static const std::array<std::string, static_cast<unsigned long int>(DiagramTypes::NUM_TYPES)>	m_dtNames;
	static const std::array<std::string, static_cast<unsigned long int>(GenVisFlags::NUM_TYPES)>	m_gvNames;
	static bool											m_elisionFlag;
	static std::map<SourceSpanKey, std::set<ConfigFlags>>						m_localFlags;
	static std::map<std::shared_ptr<const UML::CommonStructure::Element>, SourceSpanKey>		m_classLocations;
	static bool											m_writeComplexTypes;
	static bool											m_drawPackages;
	static bool											m_drawComments;
	static bool											m_drawLocationComments;
	static bool											m_drawCallLocationComments;
	static bool											m_drawBlockLocationComments;
	static bool											m_drawTypedefComments;
	static std::string										m_filename;
	static bool											m_drawSTD;
	static bool											m_drawGNUCXX;
	static bool											m_suppressCommentFlags;
	static bool											m_canonicalizeLocations;
	static bool											m_fileOnlyLocations;
	static GenVisFlags										m_generalizationVisibility;
	static bool											m_fullDefinitionLocation;
	static bool											m_omitLocationLine;
	static bool											m_qualifyExprCallees;
	static bool											m_simpleSequenceObjects;
	static bool											m_sequenceObjectTemplates;
	static std::string										m_utilityPseudoclass;
	static std::string										m_operatorPseudoclass;
	static float											m_scale;
	static bool											m_enableAutonumber;
	static bool											m_hideDependencies;
	static bool											m_operationTemplates;
	static bool											m_operationParameters;
	static bool											m_operationNames;
	static bool											m_operationQualifyParams;
	static bool											m_skipSTDObjects;
	static bool											m_noDrawCreate;
	static std::set<std::string>									m_noDrawFunctions;
	static std::set<std::string>									m_noDescendFunctions;
	static unsigned											m_maxDescent;
	static std::set<std::string>									m_ignoredMacros;
	static bool											m_publicOnly;
	static bool											m_publicOnlyAbstractness;

	template <typename ENUM_TYPE, typename It>
	ENUM_TYPE	convertEnum(const std::string & typeName, It begin, It end) const
	{
		std::underlying_type_t<ENUM_TYPE>	count(0);
		for (It i = begin; i != end && *i != typeName; i++, count++)
			;

		return static_cast<ENUM_TYPE>(count);
	}

	void		extractFlagLines(const std::string comment, std::vector<std::string> & flagStrings);
	std::string	extractFlagString(const std::string & comment);
	void		parseFlag(const std::string flagString,
			  const std::string & filename,
			  unsigned startLineNumber,
			  unsigned startColumnNumber,
			  unsigned endLineNumber,
			  unsigned endColumnNumber);
public:
	UMLConfig(void)			{}
	UMLConfig(const UMLConfig &)	= delete;

	void	addDiagram(DiagramTypes newType)	{ if (newType != DiagramTypes::NUM_TYPES) m_generatedTypes.insert(newType);}
	bool	addDiagram(const std::string & newType)
	{
		DiagramTypes	nt(convertEnum<DiagramTypes>(newType, m_dtNames.begin(), m_dtNames.end()));

		if (nt == DiagramTypes::NUM_TYPES)
			return false;
		else
		{
			addDiagram(nt);
			return true;
		}
	}

	void	extractLocalFlags(const std::string & filename,
		  unsigned startLineNumber,
		  unsigned startColumnNumber,
		  unsigned endLineNumber,
		  unsigned endColumnNumber,
		  const std::string & comment);

	std::set<ConfigFlags> &	getLocalFlags(const std::shared_ptr<const UML::CommonStructure::Element> element) const
	{
		return m_localFlags[getLocation(element)];
	}

	//
	// Change this to use contains(hasType) when C++-23 available.
	//
	bool	hasDiagram(DiagramTypes hasType) const	{ return m_generatedTypes.find(hasType) != m_generatedTypes.end(); }

	void					addTargetClass(const std::string & newTarget)	{m_targetClasses.insert(newTarget);}
	std::set<std::string>::const_iterator	beginTargetClasses(void) const			{ return m_targetClasses.begin(); }
	std::set<std::string>::const_iterator	endTargetClasses(void) const			{ return m_targetClasses.end(); }

	void				addTargetFunction(const std::string & newTarget) { m_targetFunctions.insert(newTarget); }
	std::set<std::string>::const_iterator	beginTargetFunctions(void) const		{ return m_targetFunctions.begin();}
	std::set<std::string>::const_iterator	endTargetFunctions(void) const			{ return m_targetFunctions.end(); }

	void				addExcludeClass(const std::string & newExclude)	{ m_excludeClasses.insert(newExclude); }
	std::set<std::string>::const_iterator	beginExcludeClasses(void) const			{ return m_excludeClasses.begin(); }
	std::set<std::string>::const_iterator	endExcludeClasses(void) const			{ return m_excludeClasses.end(); }

	void				addClassDiagram(const std::string & filename, const std::set<std::string> & classes)
					  { m_classDiagrams.push_back(std::make_pair(filename, classes)); }
	const std::vector<DiagramDescription> &	getClassDiagrams(void) const			{ return m_classDiagrams; }

	void				addSequenceDiagram(const std::string & filename, const std::set<std::string> & functions)
					  { m_sequenceDiagrams.push_back(std::make_pair(filename, functions)); }
	const std::vector<DiagramDescription> &	getSequenceDiagrams(void) const			{ return m_sequenceDiagrams; }

	void				addAncestorDiagram(const std::string & filename, const std::set<std::string> & classes)
					  { m_ancestorDiagrams.push_back(std::make_pair(filename, classes)); }
	const std::vector<DiagramDescription> &	getAncestorDiagrams(void) const			{ return m_ancestorDiagrams; }

	void				addDescendantDiagram(const std::string & filename, const std::set<std::string> & classes)
					  { m_descendantDiagrams.push_back(std::make_pair(filename, classes)); }
	const std::vector<DiagramDescription> &	getDescendantDiagrams(void) const		{ return m_descendantDiagrams; }

	void				addParentChildDiagram(const std::string & filename, const std::set<std::string>& classes)
					  { m_parentChildDiagrams.push_back(std::make_pair(filename, classes)); }
	const std::vector<DiagramDescription> &	getParentChildDiagrams(void) const		{ return m_parentChildDiagrams; }

	void				addNoOperationBlock(const std::string & c)		{ m_noOperationBlock.insert(c); }
	void				addNoAttributeBlock(const std::string & c)		{ m_noAttributeBlock.insert(c); }

	void				setOutputFilename(const std::string & filename)		{ m_filename = filename; }
	const std::string &		getOutputFilename(void) const				{ return m_filename; }

	void				setCommentFlag(const std::string & newFlag)		{ m_commentFlag = newFlag; }
	const std::string &		getCommentFlag(void) const				{ return m_commentFlag; }

	void				setElisionFlag(bool newFlag)				{ m_elisionFlag = newFlag; }
	bool				getElisionFlag(void) const				{ return m_elisionFlag; }

	void				setWriteComplexTypes(bool newFlag)			{ m_writeComplexTypes = newFlag; }
	void				clearWriteComplexTypes(void)				{ m_writeComplexTypes = false; }

	void				setDrawPackages(bool newFlag)				{ m_drawPackages = newFlag; }
	void				clearDrawPackages(void)					{ m_drawPackages = false; }

	void				setDrawComments(bool newFlag)				{ m_drawComments = newFlag; }
	void				clearDrawComments(void)					{ m_drawComments = false; }

	void				setDrawLocationComments(bool newFlag)			{ m_drawLocationComments = newFlag; }
	void				clearDrawLocationComments(void)				{ m_drawLocationComments = false; }

	void				setDrawCallLocationComments(bool newFlag)	{ m_drawCallLocationComments = newFlag; }
	void				clearDrawCallLocationComments(void)		{ m_drawCallLocationComments = false; }

	void				setDrawBlockLocationComments(bool newFlag)	{ m_drawBlockLocationComments = newFlag; }
	void				clearDrawBlockLocationComments(void)		{ m_drawBlockLocationComments = false; }

	void				setDrawTypedefComments(bool newFlag)			{ m_drawTypedefComments = newFlag; }
	void				clearDrawTypedefComments(void)				{ m_drawTypedefComments = false; }

	void				setCommentFlagSuppression(void)				{ m_suppressCommentFlags = true; }
	void				clearCommentFlagSuppression(void)			{ m_suppressCommentFlags = false; }

	void				setCanonicalLocations(bool newFlag)			{ m_canonicalizeLocations = newFlag; }
	void				clearCanonicalLocations(void)				{ m_canonicalizeLocations = false; }

	void				setFileOnlyLocations(bool newFlag)			{ m_fileOnlyLocations = newFlag; }
	void				clearFileOnlyLocations(void)				{ m_fileOnlyLocations = false; }

	void				setGeneralizationVisibility(const std::string & vis);
	void				setGeneralizationVisibility(GenVisFlags newVis)
					  { if (newVis != GenVisFlags::NUM_TYPES) m_generalizationVisibility = newVis; }

	void				setFullDefinitionLocation(bool newFlag)			{ m_fullDefinitionLocation=newFlag; }
	void				clearFullDefinitionLocation(void)			{ m_fullDefinitionLocation = false; }

	void				setOmitLocationLine(bool newFlag)			{ m_omitLocationLine = newFlag; }
	void				clearOmitLocationLine(void)				{ m_omitLocationLine = false; }

	void				setQualifyExprCallees(bool newFlag)			{ m_qualifyExprCallees = newFlag; }
	void				clearQualifyExprCallees(void)				{ m_qualifyExprCallees = false; }

	void				setSimpleSequenceObjects(bool newFlag)			{ m_simpleSequenceObjects = newFlag; }
	void				clearSimpleSequenceObjects(void)			{ m_simpleSequenceObjects = false; }

	void				setSequenceObjectTemplates(bool newFlag)		{ m_sequenceObjectTemplates=newFlag;}
	void				clearSequenceObjectTemplates(void)			{ m_sequenceObjectTemplates =false;}

	void				setUtilityPseudoclass(const std::string & c)		{ m_utilityPseudoclass = c; }
	const std::string &		getUtilityPseudoclass(void) const			{ return m_utilityPseudoclass; }

	void				setOperatorPseudoclass(const std::string & c)		{ m_operatorPseudoclass = c; }
	const std::string &		getOperatorPseudoclass(void) const			{ return m_operatorPseudoclass; }

	void				setScale(const std::string & s);
	float				getScale(void) const					{ return m_scale; }

	void				setEnableAutonumber(bool newFlag)			{ m_enableAutonumber = newFlag; }
	void				clearEnableAutonumber(void)				{ m_enableAutonumber = false; }

	void				setHideDependencies(bool newFlag)			{ m_hideDependencies = newFlag; }
	void				clearHideDependencies(void)				{ m_hideDependencies = false; }

	void				setOperationTemplates(bool newFlag)			{ m_operationTemplates = newFlag; }
	void				clearOperationTemplates(void)				{ m_operationTemplates = false; }

	void				setOperationParameters(bool newFlag)			{ m_operationParameters = newFlag; }
	void				clearOperationParameters(void)				{ m_operationParameters = false; }

	void				setOperationNames(bool newFlag)				{ m_operationNames = newFlag; }
	void				clearOperationNames(void)				{ m_operationNames = false; }

	void				setOperationQualifyParameters(bool newFlag)		{ m_operationQualifyParams=newFlag; }
	void				clearOperationQualifyParameters(void)			{ m_operationQualifyParams = false;}

	void				setSkipSTDObjects(bool newFlag)				{ m_skipSTDObjects = newFlag; }
	void				clearSkipSTDObjects(void)				{ m_skipSTDObjects = false; }

	void				setNoDrawCreate(bool newFlag)				{ m_noDrawCreate = newFlag; }
	void				clearNoDrawCreate(void)				{ m_noDrawCreate = false; }

	void				recordLocation
					  (std::shared_ptr<UML::CommonStructure::Element> element,
					  const clang::FullSourceLoc & beginLocation,
					  const clang::FullSourceLoc & endLocation);
	SourceSpanKey			getLocation(const std::shared_ptr<const UML::CommonStructure::Element> element) const;

	void				setDrawSTD(bool newFlag)				{ m_drawSTD = newFlag; }
	bool				getDrawSTD(void) const					{ return m_drawSTD; }

	void				setDrawGNUCXX(bool newFlag)				{ m_drawGNUCXX = newFlag; }
	bool				getDrawGNUCXX(void) const				{ return m_drawGNUCXX; }

	void					addNoDrawFunction(const std::string & newTarget)
											{ m_noDrawFunctions.insert(newTarget); }
	std::set<std::string>::const_iterator	beginNoDrawFunctions(void) const		{ return m_noDrawFunctions.begin();}
	std::set<std::string>::const_iterator	endNoDrawFunctions(void) const			{ return m_noDrawFunctions.end(); }

	void					addNoDescendFunction(const std::string & newTarget)
											{ m_noDescendFunctions.insert(newTarget); }
	std::set<std::string>::const_iterator	beginNoDescendFunctions(void) const	{ return m_noDescendFunctions.begin();}
	std::set<std::string>::const_iterator	endNoDescendFunctions(void) const	{ return m_noDescendFunctions.end(); }

	void					addIgnoredMacro(const std::string & newMacro)
											{ m_ignoredMacros.insert(newMacro); }
	std::set<std::string>::const_iterator	beginIgnoredMacros(void) const		{ return m_ignoredMacros.begin(); }
	std::set<std::string>::const_iterator	endIgnoredMacros(void) const		{ return m_ignoredMacros.end(); }

	void				setMaxDescent(const std::string & newMax);
	unsigned			getMaxDescent(void) const			{ return m_maxDescent; }

	void				setPublicOnly(bool newFlag)			{ m_publicOnly = newFlag; }
	void				clearPublicOnly(void)				{ m_publicOnly = false; }
	void				setPublicOnlyAbstractness(bool newFlag)		{ m_publicOnlyAbstractness = newFlag; }
	void				clearPublicOnlyAbstractness(void)		{ m_publicOnlyAbstractness = false; }

	//
	// The functions below take a localFlags argument so that the calling function can control when the
	// flags are looked up instead of looking them up expensively on every call.
	//

	//
	// These functions all take a localFlags argument which contains a list of flags associated just
	// with the given element by specification in the elements header comment.  The localFlags are
	// found by a call to getLocalFlags and provided as an argument here so that they do not have to
	// be looked up each time a flag is tested.
	//
	// If true the given NamedElement, often a class or object,  should be drawn as a focal point of the diagram.
	//
	bool		isDrawNamedElement(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<std::string> & targetClasses,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isWriteComplexTypes(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawPackages(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawLocationComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawCallLocationComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawBlockLocationComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawTypedefComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isDrawFunction(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<std::string> & targetFunctions,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isCanonicalLocations(void) const	{ return m_canonicalizeLocations; }
	bool		isFileOnlyLocations(void) const		{ return m_fileOnlyLocations; }
	GenVisFlags	isGeneralizationVisibility(const std::set<ConfigFlags> & localFlags) const;
	bool		isFullDefinitionLocation(void) const	{ return m_fullDefinitionLocation; }
	bool		isOmitLocationLine(void) const		{ return m_omitLocationLine; }
	bool		isQualifyExprCallees(void) const	{ return m_qualifyExprCallees; }
	bool		isSimpleSequenceObjects(void) const	{ return m_simpleSequenceObjects; }
	bool		isSequenceObjectTemplates(void) const	{ return m_sequenceObjectTemplates; }
	bool		isEnableAutonumber(void) const		{ return m_enableAutonumber; }
	bool		isHideDependencies(void) const		{ return m_hideDependencies; }
	bool		isOperationTemplates(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isOperationParameters(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isOperationNames(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isOperationQualifyParameters(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isSkipSTDObjects(void) const		{ return m_skipSTDObjects; }
	bool		isNoDrawCreate(void) const		{ return m_noDrawCreate; }
	bool		isNoDrawFunction(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isNoDrawFunction(const std::string & fullyQualifiedName) const;
	bool		isNoDescendFunction(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isPublicOnly(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isPublicOnlyAbstractness(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isNoOperationBlock(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isNoAttributeBlock(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
			  const std::set<ConfigFlags> & localFlags) const;
};

#endif // UMLCONFIG_H
