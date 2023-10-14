// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Configuration Monostate object
// Date:     15 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "UMLConfig.h"

std::set<std::string>									UMLConfig::m_targetClasses;
std::set<std::string>									UMLConfig::m_targetFunctions;
std::set<std::string>									UMLConfig::m_excludeClasses;
std::set<std::string>									UMLConfig::m_excludeFunctions;
std::set<DiagramTypes>									UMLConfig::m_generatedTypes;
const std::array<std::string, static_cast<unsigned long int>(DiagramTypes::NUM_TYPES)>	UMLConfig::m_dtNames =
{
	"class",
	"sequence"
};
