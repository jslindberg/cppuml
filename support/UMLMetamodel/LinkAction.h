///
/// @header UML::Actions::LinkAction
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
/// @class LinkAction
///
/// @description
///
/// LinkAction is an abstract class for all Actions that identify the links to be acted on using LinkEndData.
///
/// Rule:  same_pins
/// Description:
///	The inputValue InputPins is the same as the union of all the InputPins referenced by the endData.
/// Body:
///	inputValue->asBag()=endData.allPins()
///
/// Rule:  same_association
/// Description:
///	The ends of the endData must all be from the same Association and include all and only the memberEnds of that association.
/// Body:
///	endData.end = self.association().memberEnd->asBag()
///
/// Rule:  not_static
/// Description:
///	The ends of the endData must not be static.
/// Body:
///	endData->forAll(not end.isStatic)
///

#ifndef UML_ACTIONS_LINKACTION
#define UML_ACTIONS_LINKACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class LinkEndData;
		class InputPin;
	}
	namespace StructuredClassifiers
	{
		class Association;
	}
}

namespace UML
{
namespace Actions
{

class LinkAction :
  public virtual Action
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::LinkEndData>>	_endData;
	///
	/// @var endData
	/// @description
	/// Attribute endData has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The LinkEndData identifying the values on the ends of the links acting on by this LinkAction.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_inputValue;
	///
	/// @var inputValue
	/// @description
	/// Attribute inputValue has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// InputPins used by the LinkEndData of the LinkAction.
	///

public:
	LinkAction(void);
	///
	/// @var endData
	/// @description
	/// Attribute endData has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The LinkEndData identifying the values on the ends of the links acting on by this LinkAction.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::LinkEndData>> & 	getEndData(void) const;

	virtual void	addEndData(std::shared_ptr<UML::Actions::LinkEndData> newEndData);
	virtual void	removeEndData(std::shared_ptr<UML::Actions::LinkEndData> oldEndData);
	virtual void	clearEndData(void);

	///
	/// @var inputValue
	/// @description
	/// Attribute inputValue has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// InputPins used by the LinkEndData of the LinkAction.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getInputValue(void) const;

	virtual void	addInputValue(std::shared_ptr<UML::Actions::InputPin> newInputValue);
	virtual void	removeInputValue(std::shared_ptr<UML::Actions::InputPin> oldInputValue);
	virtual void	clearInputValue(void);


	///
	/// @method association
	/// @return std::shared_ptr<UML::StructuredClassifiers::Association>
	/// @description
	///
	/// Returns the Association acted on by this LinkAction.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Association>	association(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_LINKACTION
