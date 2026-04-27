///
/// @header UML::Actions::Action
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
///
/// @class Action
///
/// @description
///
/// An Action is the fundamental unit of executable functionality. The execution of an Action represents some transformation or processing in the modeled system. Actions provide the ExecutableNodes within Activities and may also be used within Interactions.
///

#ifndef UML_ACTIONS_ACTION
#define UML_ACTIONS_ACTION

#include <ExecutableNode.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Classifier;
	}
	namespace Actions
	{
		class InputPin;
		class OutputPin;
		class Action;
	}
	namespace CommonStructure
	{
		class Constraint;
	}
	namespace Activities
	{
		class ActivityNode;
	}
	namespace CommonBehavior
	{
		class Behavior;
	}
}

namespace UML
{
namespace Actions
{

class Action :
  public virtual UML::Activities::ExecutableNode
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_context;
	///
	/// @var context
	/// @description
	/// Attribute context has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The context Classifier of the Behavior that contains this Action, or the Behavior itself if it has no context.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_input;
	///
	/// @var input
	/// @description
	/// Attribute input has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///   Ordered
	///
	/// The ordered set of InputPins representing the inputs to the Action.
	///

	bool	_isLocallyReentrant;
	///
	/// @var isLocallyReentrant
	/// @description
	/// Attribute isLocallyReentrant has no special properties.
	///
	/// If true, the Action can begin a new, concurrent execution, even if there is already another execution of the Action ongoing. If false, the Action cannot begin a new execution until any previous execution has completed.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_localPostcondition;
	///
	/// @var localPostcondition
	/// @description
	/// Attribute localPostcondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Constraint that must be satisfied when execution of the Action is completed.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_localPrecondition;
	///
	/// @var localPrecondition
	/// @description
	/// Attribute localPrecondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Constraint that must be satisfied when execution of the Action is started.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_output;
	///
	/// @var output
	/// @description
	/// Attribute output has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///   Ordered
	///
	/// The ordered set of OutputPins representing outputs from the Action.
	///

public:
	Action(void);
	///
	/// @var context
	/// @description
	/// Attribute context has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The context Classifier of the Behavior that contains this Action, or the Behavior itself if it has no context.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getContext(void) const;

protected:
	virtual void	setContext(std::shared_ptr<UML::Classification::Classifier> newContext);
	virtual void	clearContext(void);
public:
	///
	/// @var input
	/// @description
	/// Attribute input has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///   Ordered
	///
	/// The ordered set of InputPins representing the inputs to the Action.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getInput(void) const;

protected:
	virtual void	addInput(std::shared_ptr<UML::Actions::InputPin> newInput);
	virtual void	removeInput(std::shared_ptr<UML::Actions::InputPin> oldInput);
	virtual void	clearInput(void);
public:
	///
	/// @var isLocallyReentrant
	/// @description
	/// Attribute isLocallyReentrant has no special properties.
	///
	/// If true, the Action can begin a new, concurrent execution, even if there is already another execution of the Action ongoing. If false, the Action cannot begin a new execution until any previous execution has completed.
	///
	virtual bool 	getIsLocallyReentrant(void) const;

	virtual void	setIsLocallyReentrant(bool newIsLocallyReentrant);
	virtual void	clearIsLocallyReentrant(void);

	///
	/// @var localPostcondition
	/// @description
	/// Attribute localPostcondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Constraint that must be satisfied when execution of the Action is completed.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getLocalPostcondition(void) const;

	virtual void	addLocalPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> newLocalPostcondition);
	virtual void	removeLocalPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> oldLocalPostcondition);
	virtual void	clearLocalPostcondition(void);

	///
	/// @var localPrecondition
	/// @description
	/// Attribute localPrecondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Constraint that must be satisfied when execution of the Action is started.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getLocalPrecondition(void) const;

	virtual void	addLocalPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> newLocalPrecondition);
	virtual void	removeLocalPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> oldLocalPrecondition);
	virtual void	clearLocalPrecondition(void);

	///
	/// @var output
	/// @description
	/// Attribute output has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///   Ordered
	///
	/// The ordered set of OutputPins representing outputs from the Action.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getOutput(void) const;

protected:
	virtual void	addOutput(std::shared_ptr<UML::Actions::OutputPin> newOutput);
	virtual void	removeOutput(std::shared_ptr<UML::Actions::OutputPin> oldOutput);
	virtual void	clearOutput(void);
public:

	///
	/// @method context
	/// @return std::shared_ptr<UML::Classification::Classifier>
	/// @description
	///
	/// The derivation for the context property.
	///
	virtual std::shared_ptr<UML::Classification::Classifier>	context(void);

	///
	/// @method allActions
	/// @return std::vector<std::shared_ptr<UML::Actions::Action>>
	/// @description
	///
	/// Return this Action and all Actions contained directly or indirectly in it. By default only the Action itself is returned, but the operation is overridden for StructuredActivityNodes.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::Action>>	allActions(void);

	///
	/// @method allOwnedNodes
	/// @return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>
	/// @description
	///
	/// Returns all the ActivityNodes directly or indirectly owned by this Action. This includes at least all the Pins of the Action.
	///
	virtual std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	allOwnedNodes(void);

	///
	/// @method containingBehavior
	/// @return std::shared_ptr<UML::CommonBehavior::Behavior>
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior>	containingBehavior(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_ACTION
