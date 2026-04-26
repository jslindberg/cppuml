///
/// @header UML::CommonStructure::Realization
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Realization
///
/// @description
///
/// Realization is a specialized Abstraction relationship between two sets of model Elements, one representing a specification (the supplier) and the other represents an implementation of the latter (the client). Realization can be used to model stepwise refinement, optimizations, transformations, templates, model synthesis, framework composition, etc.
///

#ifndef UML_COMMONSTRUCTURE_REALIZATION
#define UML_COMMONSTRUCTURE_REALIZATION

#include <Abstraction.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonStructure
{

class Realization :
  public virtual Abstraction
{
protected:
public:
	Realization(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_REALIZATION