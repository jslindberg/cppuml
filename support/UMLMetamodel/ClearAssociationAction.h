///
/// @header UML::Actions::ClearAssociationAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ClearAssociationAction
///
/// @description
///
/// A ClearAssociationAction is an Action that destroys all links of an Association in which a particular object participates.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  same_type
/// Description:
///	The type of the InputPin must conform to the type of at least one of the memberEnds of the association.
/// Body:
///	association.memberEnd->exists(self.object.type.conformsTo(type))
///

#ifndef UML_ACTIONS_CLEARASSOCIATIONACTION
#define UML_ACTIONS_CLEARASSOCIATIONACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class Association;
	}
	namespace Actions
	{
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class ClearAssociationAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::StructuredClassifiers::Association>	_association;
	///
	/// @var association
	/// @description
	/// Attribute association has no special properties.
	///
	/// The Association to be cleared.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the object whose participation in the Association is to be cleared.
	///

public:
	ClearAssociationAction(void);
	///
	/// @var association
	/// @description
	/// Attribute association has no special properties.
	///
	/// The Association to be cleared.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Association> 	getAssociation(void) const;

	virtual void	setAssociation(std::shared_ptr<UML::StructuredClassifiers::Association> newAssociation);
	virtual void	clearAssociation(void);

	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the object whose participation in the Association is to be cleared.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_CLEARASSOCIATIONACTION