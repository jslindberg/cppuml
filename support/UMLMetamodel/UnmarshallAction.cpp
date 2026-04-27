///
/// @header UML::Actions::UnmarshallAction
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
/// @class UnmarshallAction
///
/// @description
///
/// An UnmarshallAction is an Action that retrieves the values of the StructuralFeatures of an object and places them on OutputPins. 
///
/// Rule:  structural_feature
/// Description:
///	The unmarshallType must have at least one StructuralFeature.
/// Body:
///	unmarshallType.allAttributes()->size() >= 1
///
/// Rule:  number_of_result
/// Description:
///	The number of result outputPins must be the same as the number of attributes of the unmarshallType.
/// Body:
///	unmarshallType.allAttributes()->size() = result->size()
///
/// Rule:  type_ordering_and_multiplicity
/// Description:
///	The type, ordering and multiplicity of each attribute of the unmarshallType must be compatible with the type, ordering and multiplicity of the corresponding result OutputPin.
/// Body:
///	let attribute:OrderedSet(Property) = unmarshallType.allAttributes() in
///	Sequence{1..result->size()}->forAll(i | 
///		attribute->at(i).type.conformsTo(result->at(i).type) and
///		attribute->at(i).isOrdered=result->at(i).isOrdered and
///		attribute->at(i).compatibleWith(result->at(i)))
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin is 1..1
/// Body:
///	object.is(1,1)
///
/// Rule:  object_type
/// Description:
///	The type of the object InputPin conform to the unmarshallType.
/// Body:
///	object.type.conformsTo(unmarshallType)
///

#include <UnmarshallAction.h>

#include <InputPin.h>
#include <OutputPin.h>
#include <Classifier.h>

UML::Actions::UnmarshallAction::UnmarshallAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::UnmarshallAction::getObject(void) const
{
	return _object;
}

void UML::Actions::UnmarshallAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::UnmarshallAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::UnmarshallAction::getResult(void) const
{
	return _result;
}

void UML::Actions::UnmarshallAction::addResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
		if (*i == newResult)
			return;

	_result.push_back(newResult);

	addOutput(newResult);
}

void UML::Actions::UnmarshallAction::removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult)
{
	removeOutput(oldResult);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
		if (*i == oldResult)
		{
			_result.erase(i);
			return;
		}
}

void UML::Actions::UnmarshallAction::clearResult(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
	{
		removeOutput(*i);
	}

	_result.clear();
}

std::shared_ptr<UML::Classification::Classifier> UML::Actions::UnmarshallAction::getUnmarshallType(void) const
{
	return _unmarshallType;
}

void UML::Actions::UnmarshallAction::setUnmarshallType(std::shared_ptr<UML::Classification::Classifier> newUnmarshallType)
{
	_unmarshallType	= newUnmarshallType;
}

void UML::Actions::UnmarshallAction::clearUnmarshallType(void)
{
	_unmarshallType.reset();
}
