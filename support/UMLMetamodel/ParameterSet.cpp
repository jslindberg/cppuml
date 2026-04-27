///
/// @header UML::Classification::ParameterSet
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
/// @class ParameterSet
///
/// @description
///
/// A ParameterSet designates alternative sets of inputs or outputs that a Behavior may use.
///
/// Rule:  same_parameterized_entity
/// Description:
///	The Parameters in a ParameterSet must all be inputs or all be outputs of the same parameterized entity, and the ParameterSet is owned by that entity.
/// Body:
///	parameter->forAll(p1, p2 | self.owner = p1.owner and self.owner = p2.owner and p1.direction = p2.direction)
///
/// Rule:  input
/// Description:
///	If a parameterized entity has input Parameters that are in a ParameterSet, then any inputs that are not in a ParameterSet must be streaming. Same for output Parameters.
/// Body:
///	((parameter->exists(direction = ParameterDirectionKind::_'in')) implies 
///	    behavioralFeature.ownedParameter->select(p | p.direction = ParameterDirectionKind::_'in' and p.parameterSet->isEmpty())->forAll(isStream))
///	    and
///	((parameter->exists(direction = ParameterDirectionKind::out)) implies 
///	    behavioralFeature.ownedParameter->select(p | p.direction = ParameterDirectionKind::out and p.parameterSet->isEmpty())->forAll(isStream))  
///
/// Rule:  two_parameter_sets
/// Description:
///	Two ParameterSets cannot have exactly the same set of Parameters.
/// Body:
///	parameter->forAll(parameterSet->forAll(s1, s2 | s1->size() = s2->size() implies s1.parameter->exists(p | not s2.parameter->includes(p))))
///

#include <ParameterSet.h>

#include <Constraint.h>
#include <Parameter.h>

UML::Classification::ParameterSet::ParameterSet(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::Classification::ParameterSet::getCondition(void) const
{
	return _condition;
}

void UML::Classification::ParameterSet::addCondition(std::shared_ptr<UML::CommonStructure::Constraint> newCondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _condition.begin();
	  i != _condition.end();
	  i++)
		if (*i == newCondition)
			return;

	_condition.push_back(newCondition);

	addOwnedElement(newCondition);
}

void UML::Classification::ParameterSet::removeCondition(std::shared_ptr<UML::CommonStructure::Constraint> oldCondition)
{
	removeOwnedElement(oldCondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _condition.begin();
	  i != _condition.end();
	  i++)
		if (*i == oldCondition)
		{
			_condition.erase(i);
			return;
		}
}

void UML::Classification::ParameterSet::clearCondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _condition.begin();
	  i != _condition.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_condition.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Parameter>> & UML::Classification::ParameterSet::getParameter(void) const
{
	return _parameter;
}

void UML::Classification::ParameterSet::addParameter(std::shared_ptr<UML::Classification::Parameter> newParameter)
{
	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _parameter.begin();
	  i != _parameter.end();
	  i++)
		if (*i == newParameter)
			return;

	_parameter.push_back(newParameter);
}

void UML::Classification::ParameterSet::removeParameter(std::shared_ptr<UML::Classification::Parameter> oldParameter)
{
	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _parameter.begin();
	  i != _parameter.end();
	  i++)
		if (*i == oldParameter)
		{
			_parameter.erase(i);
			return;
		}
}

void UML::Classification::ParameterSet::clearParameter(void)
{
	_parameter.clear();
}
