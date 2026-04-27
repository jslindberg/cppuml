///
/// @header UML::CommonStructure::Constraint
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
/// @class Constraint
///
/// @description
///
/// A Constraint is a condition or restriction expressed in natural language text or in a machine readable language for the purpose of declaring some of the semantics of an Element or set of Elements.
///
/// Rule:  boolean_value
/// Description:
///	The ValueSpecification for a Constraint must evaluate to a Boolean value.
/// Body:
///	<empty>
///
/// Rule:  no_side_effects
/// Description:
///	Evaluating the ValueSpecification for a Constraint must not have side effects.
/// Body:
///	<empty>
///
/// Rule:  not_apply_to_self
/// Description:
///	A Constraint cannot be applied to itself.
/// Body:
///	not constrainedElement->includes(self)
///

#include <Constraint.h>

#include <Element.h>
#include <Namespace.h>
#include <ValueSpecification.h>

UML::CommonStructure::Constraint::Constraint(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & UML::CommonStructure::Constraint::getConstrainedElement(void) const
{
	return _constrainedElement;
}

void UML::CommonStructure::Constraint::addConstrainedElement(std::shared_ptr<UML::CommonStructure::Element> newConstrainedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _constrainedElement.begin();
	  i != _constrainedElement.end();
	  i++)
		if (*i == newConstrainedElement)
			return;

	_constrainedElement.push_back(newConstrainedElement);
}

void UML::CommonStructure::Constraint::removeConstrainedElement(std::shared_ptr<UML::CommonStructure::Element> oldConstrainedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _constrainedElement.begin();
	  i != _constrainedElement.end();
	  i++)
		if (*i == oldConstrainedElement)
		{
			_constrainedElement.erase(i);
			return;
		}
}

void UML::CommonStructure::Constraint::clearConstrainedElement(void)
{
	_constrainedElement.clear();
}

std::shared_ptr<UML::CommonStructure::Namespace> UML::CommonStructure::Constraint::getContext(void) const
{
	return _context;
}

void UML::CommonStructure::Constraint::setContext(std::shared_ptr<UML::CommonStructure::Namespace> newContext)
{
	_context	= newContext;

	setNamespaceKW(newContext);
}

void UML::CommonStructure::Constraint::clearContext(void)
{
	clearNamespaceKW();

	_context.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::CommonStructure::Constraint::getSpecification(void) const
{
	return _specification;
}

void UML::CommonStructure::Constraint::setSpecification(std::shared_ptr<UML::Values::ValueSpecification> newSpecification)
{
	_specification	= newSpecification;

	addOwnedElement(newSpecification);
}

void UML::CommonStructure::Constraint::clearSpecification(void)
{
	removeOwnedElement(_specification);

	_specification.reset();
}
