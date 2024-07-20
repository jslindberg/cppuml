// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Configuration Monostate object
// Date:     15 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef UMLCONFIG_H
#define UMLCONFIG_H

#include <set>
#include <string>
#include <algorithm>
#include <utility>

enum class DiagramTypes
{
	CLASS,
	SEQUENCE,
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
	static const std::array<std::string, static_cast<unsigned long int>(DiagramTypes::NUM_TYPES)>	m_dtNames;

	template <typename ENUM_TYPE, typename It>
	ENUM_TYPE	convertEnum(const std::string & typeName, It begin, It end) const
	{
		std::underlying_type_t<ENUM_TYPE>	count(0);
		for (It i = begin; i != end && *i != typeName; i++, count++)
			;

		return static_cast<ENUM_TYPE>(count);
	}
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
};

#endif // UMLCONFIG_H
