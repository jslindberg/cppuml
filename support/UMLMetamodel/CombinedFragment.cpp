///
/// @header UML::Interactions::CombinedFragment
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
/// @class CombinedFragment
///
/// @description
///
/// A CombinedFragment defines an expression of InteractionFragments. A CombinedFragment is defined by an interaction operator and corresponding InteractionOperands. Through the use of CombinedFragments the user will be able to describe a number of traces in a compact and concise manner.
///
/// Rule:  break
/// Description:
///	If the interactionOperator is break, the corresponding InteractionOperand must cover all Lifelines covered by the enclosing InteractionFragment.
/// Body:
///	interactionOperator=InteractionOperatorKind::break  implies   
///	enclosingInteraction.oclAsType(InteractionFragment)->asSet()->union(
///	   enclosingOperand.oclAsType(InteractionFragment)->asSet()).covered->asSet() = self.covered->asSet()
///
/// Rule:  consider_and_ignore
/// Description:
///	The interaction operators 'consider' and 'ignore' can only be used for the ConsiderIgnoreFragment subtype of CombinedFragment
/// Body:
///	((interactionOperator = InteractionOperatorKind::consider) or (interactionOperator =  InteractionOperatorKind::ignore)) implies oclIsKindOf(ConsiderIgnoreFragment)
///
/// Rule:  opt_loop_break_neg
/// Description:
///	If the interactionOperator is opt, loop, break, assert or neg, there must be exactly one operand.
/// Body:
///	(interactionOperator =  InteractionOperatorKind::opt or interactionOperator = InteractionOperatorKind::loop or
///	interactionOperator = InteractionOperatorKind::break or interactionOperator = InteractionOperatorKind::assert or
///	interactionOperator = InteractionOperatorKind::neg)
///	implies operand->size()=1
///

#include <CombinedFragment.h>

#include <Gate.h>
#include <InteractionOperand.h>

UML::Interactions::CombinedFragment::CombinedFragment(void) :
  _interactionOperator(SEQ)
{
}

const std::vector<std::shared_ptr<UML::Interactions::Gate>> & UML::Interactions::CombinedFragment::getCfragmentGate(void) const
{
	return _cfragmentGate;
}

void UML::Interactions::CombinedFragment::addCfragmentGate(std::shared_ptr<UML::Interactions::Gate> newCfragmentGate)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _cfragmentGate.begin();
	  i != _cfragmentGate.end();
	  i++)
		if (*i == newCfragmentGate)
			return;

	_cfragmentGate.push_back(newCfragmentGate);

	addOwnedElement(newCfragmentGate);
}

void UML::Interactions::CombinedFragment::removeCfragmentGate(std::shared_ptr<UML::Interactions::Gate> oldCfragmentGate)
{
	removeOwnedElement(oldCfragmentGate);

	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _cfragmentGate.begin();
	  i != _cfragmentGate.end();
	  i++)
		if (*i == oldCfragmentGate)
		{
			_cfragmentGate.erase(i);
			return;
		}
}

void UML::Interactions::CombinedFragment::clearCfragmentGate(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _cfragmentGate.begin();
	  i != _cfragmentGate.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_cfragmentGate.clear();
}

UML::Interactions::InteractionOperatorKind UML::Interactions::CombinedFragment::getInteractionOperator(void) const
{
	return _interactionOperator;
}

void UML::Interactions::CombinedFragment::setInteractionOperator(InteractionOperatorKind newInteractionOperator)
{
	_interactionOperator	= newInteractionOperator;
}

const std::vector<std::shared_ptr<UML::Interactions::InteractionOperand>> & UML::Interactions::CombinedFragment::getOperand(void) const
{
	return _operand;
}

void UML::Interactions::CombinedFragment::addOperand(std::shared_ptr<UML::Interactions::InteractionOperand> newOperand)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionOperand>>::iterator i = _operand.begin();
	  i != _operand.end();
	  i++)
		if (*i == newOperand)
			return;

	_operand.push_back(newOperand);

	addOwnedElement(newOperand);
}

void UML::Interactions::CombinedFragment::removeOperand(std::shared_ptr<UML::Interactions::InteractionOperand> oldOperand)
{
	removeOwnedElement(oldOperand);

	for (std::vector<std::shared_ptr<UML::Interactions::InteractionOperand>>::iterator i = _operand.begin();
	  i != _operand.end();
	  i++)
		if (*i == oldOperand)
		{
			_operand.erase(i);
			return;
		}
}

void UML::Interactions::CombinedFragment::clearOperand(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionOperand>>::iterator i = _operand.begin();
	  i != _operand.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_operand.clear();
}
