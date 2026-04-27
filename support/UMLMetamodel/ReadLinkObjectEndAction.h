///
/// @header UML::Actions::ReadLinkObjectEndAction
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
/// @class ReadLinkObjectEndAction
///
/// @description
///
/// A ReadLinkObjectEndAction is an Action that retrieves an end object from a link object.
///
/// Rule:  property
/// Description:
///	The end Property must be an Association memberEnd.
/// Body:
///	end.association <> null
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  ends_of_association
/// Description:
///	The ends of the association must not be static.
/// Body:
///	end.association.memberEnd->forAll(e | not e.isStatic)
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin is the same as the type of the end Property.
/// Body:
///	result.type = end.type
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  type_of_object
/// Description:
///	The type of the object InputPin is the AssociationClass that owns the end Property.
/// Body:
///	object.type = end.association
///
/// Rule:  association_of_association
/// Description:
///	The association of the end must be an AssociationClass.
/// Body:
///	end.association.oclIsKindOf(AssociationClass)
///

#ifndef UML_ACTIONS_READLINKOBJECTENDACTION
#define UML_ACTIONS_READLINKOBJECTENDACTION

#include <Action.h>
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
		class OutputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReadLinkObjectEndAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Classification::Property>	_end;
	///
	/// @var end
	/// @description
	/// Attribute end has no special properties.
	///
	/// The Association end to be read.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The input pin from which the link object is obtained.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin where the result value is placed.
	///

public:
	ReadLinkObjectEndAction(void);
	///
	/// @var end
	/// @description
	/// Attribute end has no special properties.
	///
	/// The Association end to be read.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getEnd(void) const;

	virtual void	setEnd(std::shared_ptr<UML::Classification::Property> newEnd);
	virtual void	clearEnd(void);

	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The input pin from which the link object is obtained.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin where the result value is placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_READLINKOBJECTENDACTION
