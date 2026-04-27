///
/// @header UML::Actions::LinkEndData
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
/// @class LinkEndData
///
/// @description
///
/// LinkEndData is an Element that identifies on end of a link to be read or written by a LinkAction. As a link (that is not a link object) cannot be passed as a runtime value to or from an Action, it is instead identified by its end objects and qualifier values, if any. A LinkEndData instance provides these values for a single Association end.
///
/// Rule:  same_type
/// Description:
///	The type of the value InputPin conforms to the type of the Association end.
/// Body:
///	value<>null implies value.type.conformsTo(end.type)
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the value InputPin must be 1..1.
/// Body:
///	value<>null implies value.is(1,1)
///
/// Rule:  end_object_input_pin
/// Description:
///	The value InputPin is not also the qualifier value InputPin.
/// Body:
///	value->excludesAll(qualifier.value)
///
/// Rule:  property_is_association_end
/// Description:
///	The Property must be an Association memberEnd.
/// Body:
///	end.association <> null
///
/// Rule:  qualifiers
/// Description:
///	The qualifiers must be qualifiers of the Association end.
/// Body:
///	end.qualifier->includesAll(qualifier.qualifier)
///

#ifndef UML_ACTIONS_LINKENDDATA
#define UML_ACTIONS_LINKENDDATA

#include <Element.h>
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
		class Property;
	}
	namespace Actions
	{
		class QualifierValue;
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class LinkEndData :
  public virtual UML::CommonStructure::Element
{
protected:
	mutable std::shared_ptr<UML::Classification::Property>	_end;
	///
	/// @var end
	/// @description
	/// Attribute end has no special properties.
	///
	/// The Association end for which this LinkEndData specifies values.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::QualifierValue>>	_qualifier;
	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A set of QualifierValues used to provide values for the qualifiers of the end.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The InputPin that provides the specified value for the given end. This InputPin is omitted if the LinkEndData specifies the "open" end for a ReadLinkAction.
	///

public:
	LinkEndData(void);
	///
	/// @var end
	/// @description
	/// Attribute end has no special properties.
	///
	/// The Association end for which this LinkEndData specifies values.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getEnd(void) const;

	virtual void	setEnd(std::shared_ptr<UML::Classification::Property> newEnd);
	virtual void	clearEnd(void);

	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A set of QualifierValues used to provide values for the qualifiers of the end.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::QualifierValue>> & 	getQualifier(void) const;

	virtual void	addQualifier(std::shared_ptr<UML::Actions::QualifierValue> newQualifier);
	virtual void	removeQualifier(std::shared_ptr<UML::Actions::QualifierValue> oldQualifier);
	virtual void	clearQualifier(void);

	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The InputPin that provides the specified value for the given end. This InputPin is omitted if the LinkEndData specifies the "open" end for a ReadLinkAction.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getValue(void) const;

	virtual void	setValue(std::shared_ptr<UML::Actions::InputPin> newValue);
	virtual void	clearValue(void);


	///
	/// @method allPins
	/// @return std::vector<std::shared_ptr<UML::Actions::InputPin>>
	/// @description
	///
	/// Returns all the InputPins referenced by this LinkEndData. By default this includes the value and qualifier InputPins, but subclasses may override the operation to add other InputPins.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::InputPin>>	allPins(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_LINKENDDATA
