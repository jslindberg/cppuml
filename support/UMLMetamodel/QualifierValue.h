///
/// @header UML::Actions::QualifierValue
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
/// @class QualifierValue
///
/// @description
///
/// A QualifierValue is an Element that is used as part of LinkEndData to provide the value for a single qualifier of the end given by the LinkEndData.
///
/// Rule:  multiplicity_of_qualifier
/// Description:
///	The multiplicity of the value InputPin is 1..1.
/// Body:
///	value.is(1,1)
///
/// Rule:  type_of_qualifier
/// Description:
///	The type of the value InputPin conforms to the type of the qualifier Property.
/// Body:
///	value.type.conformsTo(qualifier.type)
///
/// Rule:  qualifier_attribute
/// Description:
///	The qualifier must be a qualifier of the Association end of the linkEndData that owns this QualifierValue.
/// Body:
///	linkEndData.end.qualifier->includes(qualifier)
///

#ifndef UML_ACTIONS_QUALIFIERVALUE
#define UML_ACTIONS_QUALIFIERVALUE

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
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class QualifierValue :
  public virtual UML::CommonStructure::Element
{
protected:
	mutable std::shared_ptr<UML::Classification::Property>	_qualifier;
	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has no special properties.
	///
	/// The qualifier Property for which the value is to be specified.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The InputPin from which the specified value for the qualifier is taken.
	///

public:
	QualifierValue(void);
	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has no special properties.
	///
	/// The qualifier Property for which the value is to be specified.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getQualifier(void) const;

	virtual void	setQualifier(std::shared_ptr<UML::Classification::Property> newQualifier);
	virtual void	clearQualifier(void);

	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The InputPin from which the specified value for the qualifier is taken.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getValue(void) const;

	virtual void	setValue(std::shared_ptr<UML::Actions::InputPin> newValue);
	virtual void	clearValue(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_QUALIFIERVALUE
