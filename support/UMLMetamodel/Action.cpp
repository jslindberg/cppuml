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

#include <Action.h>

#include <Classifier.h>
#include <InputPin.h>
#include <OutputPin.h>
#include <Action.h>
#include <Constraint.h>
#include <ActivityNode.h>
#include <Behavior.h>

UML::Actions::Action::Action(void) :
  _isLocallyReentrant(false)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Actions::Action::getContext(void) const
{
	return _context;
}

void UML::Actions::Action::setContext(std::shared_ptr<UML::Classification::Classifier> newContext)
{
	_context	= newContext;
}

void UML::Actions::Action::clearContext(void)
{
	_context.reset();
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::Action::getInput(void) const
{
	return _input;
}

void UML::Actions::Action::addInput(std::shared_ptr<UML::Actions::InputPin> newInput)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _input.begin();
	  i != _input.end();
	  i++)
		if (*i == newInput)
			return;

	_input.push_back(newInput);

	addOwnedElement(newInput);
}

void UML::Actions::Action::removeInput(std::shared_ptr<UML::Actions::InputPin> oldInput)
{
	removeOwnedElement(oldInput);

	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _input.begin();
	  i != _input.end();
	  i++)
		if (*i == oldInput)
		{
			_input.erase(i);
			return;
		}
}

void UML::Actions::Action::clearInput(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _input.begin();
	  i != _input.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_input.clear();
}

bool UML::Actions::Action::getIsLocallyReentrant(void) const
{
	return _isLocallyReentrant;
}

void UML::Actions::Action::setIsLocallyReentrant(bool newIsLocallyReentrant)
{
	_isLocallyReentrant	= newIsLocallyReentrant;
}

void UML::Actions::Action::clearIsLocallyReentrant(void)
{
	_isLocallyReentrant	= false;
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::Actions::Action::getLocalPostcondition(void) const
{
	return _localPostcondition;
}

void UML::Actions::Action::addLocalPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> newLocalPostcondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _localPostcondition.begin();
	  i != _localPostcondition.end();
	  i++)
		if (*i == newLocalPostcondition)
			return;

	_localPostcondition.push_back(newLocalPostcondition);

	addOwnedElement(newLocalPostcondition);
}

void UML::Actions::Action::removeLocalPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> oldLocalPostcondition)
{
	removeOwnedElement(oldLocalPostcondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _localPostcondition.begin();
	  i != _localPostcondition.end();
	  i++)
		if (*i == oldLocalPostcondition)
		{
			_localPostcondition.erase(i);
			return;
		}
}

void UML::Actions::Action::clearLocalPostcondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _localPostcondition.begin();
	  i != _localPostcondition.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_localPostcondition.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::Actions::Action::getLocalPrecondition(void) const
{
	return _localPrecondition;
}

void UML::Actions::Action::addLocalPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> newLocalPrecondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _localPrecondition.begin();
	  i != _localPrecondition.end();
	  i++)
		if (*i == newLocalPrecondition)
			return;

	_localPrecondition.push_back(newLocalPrecondition);

	addOwnedElement(newLocalPrecondition);
}

void UML::Actions::Action::removeLocalPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> oldLocalPrecondition)
{
	removeOwnedElement(oldLocalPrecondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _localPrecondition.begin();
	  i != _localPrecondition.end();
	  i++)
		if (*i == oldLocalPrecondition)
		{
			_localPrecondition.erase(i);
			return;
		}
}

void UML::Actions::Action::clearLocalPrecondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _localPrecondition.begin();
	  i != _localPrecondition.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_localPrecondition.clear();
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::Action::getOutput(void) const
{
	return _output;
}

void UML::Actions::Action::addOutput(std::shared_ptr<UML::Actions::OutputPin> newOutput)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _output.begin();
	  i != _output.end();
	  i++)
		if (*i == newOutput)
			return;

	_output.push_back(newOutput);

	addOwnedElement(newOutput);
}

void UML::Actions::Action::removeOutput(std::shared_ptr<UML::Actions::OutputPin> oldOutput)
{
	removeOwnedElement(oldOutput);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _output.begin();
	  i != _output.end();
	  i++)
		if (*i == oldOutput)
		{
			_output.erase(i);
			return;
		}
}

void UML::Actions::Action::clearOutput(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _output.begin();
	  i != _output.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_output.clear();
}

std::shared_ptr<UML::Classification::Classifier> UML::Actions::Action::context(void)
{
	//
	// Behavior:
	//	result = (let behavior: Behavior = self.containingBehavior() in
	//	  if behavior=null then null
	//	  else if behavior._'context' = null then behavior
	//	  else behavior._'context'
	//	  endif
	//	  endif)
	//
	return std::shared_ptr<UML::Classification::Classifier>();
}

std::vector<std::shared_ptr<UML::Actions::Action>> UML::Actions::Action::allActions(void)
{
	//
	// Behavior:
	//	result = (self->asSet())
	//
	return std::vector<std::shared_ptr<UML::Actions::Action>>();
}

std::vector<std::shared_ptr<UML::Activities::ActivityNode>> UML::Actions::Action::allOwnedNodes(void)
{
	//
	// Behavior:
	//	result = (input.oclAsType(Pin)->asSet()->union(output->asSet()))
	//
	return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Actions::Action::containingBehavior(void)
{
	//
	// Behavior:
	//	result = (if inStructuredNode<>null then inStructuredNode.containingBehavior() 
	//	  else if activity<>null then activity
	//	  else interaction 
	//	  endif
	//	  endif
	//	  )
	//
	return std::shared_ptr<UML::CommonBehavior::Behavior>();
}
