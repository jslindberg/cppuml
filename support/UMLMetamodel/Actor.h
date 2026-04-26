///
/// @header UML::UseCases::Actor
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Actor
///
/// @description
///
/// An Actor specifies a role played by a user or any other system that interacts with the subject.
///
/// Rule:  associations
/// Description:
///	An Actor can only have Associations to UseCases, Components, and Classes. Furthermore these Associations must be binary.
/// Body:
///	Association.allInstances()->forAll( a |
///	  a.memberEnd->collect(type)->includes(self) implies
///	  (
///	    a.memberEnd->size() = 2 and
///	    let actorEnd : Property = a.memberEnd->any(type = self) in
///	      actorEnd.opposite.class.oclIsKindOf(UseCase) or
///	      ( actorEnd.opposite.class.oclIsKindOf(Class) and not
///	         actorEnd.opposite.class.oclIsKindOf(Behavior))
///	      )
///	  )
///
/// Rule:  must_have_name
/// Description:
///	An Actor must have a name.
/// Body:
///	name->notEmpty()
///

#ifndef UML_USECASES_ACTOR
#define UML_USECASES_ACTOR

#include <BehavioredClassifier.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace UseCases
{

class Actor :
  public virtual UML::SimpleClassifiers::BehavioredClassifier
{
protected:
public:
	Actor(void);
};

} // UseCases
} // UML

#endif // UML_USECASES_ACTOR