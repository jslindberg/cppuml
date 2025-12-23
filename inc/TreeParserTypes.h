// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parsed data management types
// Date:     20 August 2025
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef TREEPARSERTYPES_H
#define TREEPARSERTYPES_H

#include <memory>
#include <string>
#include <vector>

class ClassImpl;

namespace UML
{
	namespace CommonStructure
	{
		class Namespace;
	}

	namespace Interactions
	{
		class Interaction;
	}
}

typedef std::tuple<std::string,	// fully-qualified name
  std::vector<std::string>,	// Fully-qualified name parts
  std::shared_ptr<UML::CommonStructure::Namespace>>						NamespaceTuple;

typedef std::vector<std::shared_ptr<NamespaceTuple>>						NamespaceList;

typedef std::tuple<std::string,	// fully-qualified name
  std::vector<std::string>,	// fully-qualified name parts
  std::shared_ptr<ClassImpl>>									ClassTuple;

typedef std::vector<std::shared_ptr<ClassTuple>>						ClassList;

typedef std::tuple<std::string, // fully-qualified name
  std::shared_ptr<UML::Interactions::Interaction>>						DummyEndpointTuple;

#endif // TREEPARSERTYPES_H
