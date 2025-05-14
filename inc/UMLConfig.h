// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Configuration Monostate object
// Date:     15 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef UMLCONFIG_H
#define UMLCONFIG_H

#include <set>
#include <map>
#include <tuple>
#include <string>
#include <algorithm>
#include <utility>
#include <memory>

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
	GENVIS_ALL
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
private:
	static std::set<std::string>									m_targetClasses;
	static std::set<std::string>									m_targetFunctions;
	static std::set<std::string>									m_excludeClasses;
	static std::set<std::string>									m_excludeFunctions;
	static std::set<DiagramTypes>									m_generatedTypes;
	static std::string										m_commentFlag;
	static const std::array<std::string, static_cast<unsigned long int>(DiagramTypes::NUM_TYPES)>	m_dtNames;
	static const std::array<std::string, static_cast<unsigned long int>(GenVisFlags::NUM_TYPES)>	m_gvNames;
	static bool											m_elisionFlag;
	static std::map<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>,
	  std::set<ConfigFlags>>									m_localFlags;
	static std::map<std::shared_ptr<const UML::CommonStructure::Element>,
	  std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>>				m_classLocations;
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

	void	addDiagram(DiagramTypes newType)	{ m_generatedTypes.insert(newType); }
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

	void				addExcludeFunction(const std::string & newExclude) { m_excludeFunctions.insert(newExclude);}
	std::set<std::string>::const_iterator	beginExcludeFunctions(void) const		{return m_excludeFunctions.begin();}
	std::set<std::string>::const_iterator	endExcludeFunctions(void) const			{ return m_excludeFunctions.end(); }

	void				setOutputFilename(const std::string & filename)		{ m_filename = filename; }
	const std::string &		getOutputFilename(void) const				{ return m_filename; }

	void				setCommentFlag(const std::string & newFlag)		{ m_commentFlag = newFlag; }
	const std::string &		getCommentFlag(void) const				{ return m_commentFlag; }

	void				setElisionFlag(void)					{ m_elisionFlag = true; }
	bool				getElisionFlag(void) const				{ return m_elisionFlag; }

	void				setWriteComplexTypes(void)				{ m_writeComplexTypes = true; }
	void				clearWriteComplexTypes(void)				{ m_writeComplexTypes = false; }

	void				setDrawPackages(void)					{ m_drawPackages = true; }
	void				clearDrawPackages(void)					{ m_drawPackages = false; }

	void				setDrawComments(void)					{ m_drawComments = true; }
	void				clearDrawComments(void)					{ m_drawComments = false; }

	void				setDrawLocationComments(void)				{ m_drawLocationComments = true; }
	void				clearDrawLocationComments(void)				{ m_drawLocationComments = false; }

	void				setDrawCallLocationComments(void)		{ m_drawCallLocationComments = true; }
	void				clearDrawCallLocationComments(void)		{ m_drawCallLocationComments = false; }

	void				setDrawBlockLocationComments(void)		{ m_drawBlockLocationComments = true; }
	void				clearDrawBlockLocationComments(void)		{ m_drawBlockLocationComments = false; }

	void				setDrawTypedefComments(void)				{ m_drawTypedefComments = true; }
	void				clearDrawTypedefComments(void)				{ m_drawTypedefComments = false; }

	void				setCommentFlagSuppression(void)				{ m_suppressCommentFlags = true; }
	void				clearCommentFlagSuppression(void)			{ m_suppressCommentFlags = false; }

	void				setCanonicalLocations(void)				{ m_canonicalizeLocations = true; }
	void				clearCanonicalLocations(void)				{ m_canonicalizeLocations = false; }

	void				setFileOnlyLocations(void)				{ m_fileOnlyLocations = true; }
	void				clearFileOnlyLocations(void)				{ m_fileOnlyLocations = false; }

	void				setGeneralizationVisibility(const std::string & vis);

	void				setFullDefinitionLocation(void)				{ m_fullDefinitionLocation = true; }
	void				clearFullDefinitionLocation(void)			{ m_fullDefinitionLocation = true; }

	void				setOmitLocationLine(void)				{ m_omitLocationLine = true; }
	void				clearOmitLocationLine(void)				{ m_omitLocationLine = true; }

	void				recordLocation
					  (std::shared_ptr<UML::CommonStructure::Element> element,
					  const clang::FullSourceLoc & beginLocation,
					  const clang::FullSourceLoc & endLocation);
	std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>
					getLocation(const std::shared_ptr<const UML::CommonStructure::Element> element) const;

	void				setDrawSTD(void)					{ m_drawSTD = true; }
	bool				getDrawSTD(void) const					{ return m_drawSTD; }

	void				setDrawGNUCXX(void)					{ m_drawGNUCXX = true; }
	bool				getDrawGNUCXX(void) const				{ return m_drawGNUCXX; }

	//
	// The functions below take a localFlags argument so that the calling function can control when the
	// flags are looked up instead of looking them up expensively on every call.
	//

	//
	// If true the given NamedElement, often a class or object,  should be drawn as a focal point of the diagram.
	//
	bool		isDrawNamedElement(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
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
			  const std::set<ConfigFlags> & localFlags) const;
	bool		isCanonicalLocations(void)	{ return m_canonicalizeLocations; }
	bool		isFileOnlyLocations(void)	{ return m_fileOnlyLocations; }
	GenVisFlags	isGeneralizationVisibility(const std::set<ConfigFlags> & localFlags) const;
	bool		isFullDefinitionLocation(void)	{ return m_fullDefinitionLocation; }
	bool		isOmitLocationLine(void)	{ return m_omitLocationLine; }
};

#endif // UMLCONFIG_H
