///
/// @header UML::Actions::ReadLinkObjectEndQualifierAction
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
/// @class ReadLinkObjectEndQualifierAction
///
/// @description
///
/// A ReadLinkObjectEndQualifierAction is an Action that retrieves a qualifier end value from a link object.
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  type_of_object
/// Description:
///	The type of the object InputPin is the AssociationClass that owns the Association end that has the given qualifier Property.
/// Body:
///	object.type = qualifier.associationEnd.association
///
/// Rule:  multiplicity_of_qualifier
/// Description:
///	The multiplicity of the qualifier Property is 1..1.
/// Body:
///	qualifier.is(1,1)
///
/// Rule:  ends_of_association
/// Description:
///	The ends of the Association must not be static.
/// Body:
///	qualifier.associationEnd.association.memberEnd->forAll(e | not e.isStatic)
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  same_type
/// Description:
///	The type of the result OutputPin is the same as the type of the qualifier Property.
/// Body:
///	result.type = qualifier.type
///
/// Rule:  association_of_association
/// Description:
///	The association of the Association end of the qualifier Property must be an AssociationClass.
/// Body:
///	qualifier.associationEnd.association.oclIsKindOf(AssociationClass)
///
/// Rule:  qualifier_attribute
/// Description:
///	The qualifier Property must be a qualifier of an Association end.
/// Body:
///	qualifier.associationEnd <> null
///

#ifndef UML_ACTIONS_READLINKOBJECTENDQUALIFIERACTION
#define UML_ACTIONS_READLINKOBJECTENDQUALIFIERACTION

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
		class InputPin;
		class OutputPin;
	}
	namespace Classification
	{
		class Property;
	}
}

namespace UML
{
namespace Actions
{

class ReadLinkObjectEndQualifierAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin from which the link object is obtained.
	///

	mutable std::shared_ptr<UML::Classification::Property>	_qualifier;
	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has no special properties.
	///
	/// The qualifier Property to be read.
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
	ReadLinkObjectEndQualifierAction(void);
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin from which the link object is obtained.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has no special properties.
	///
	/// The qualifier Property to be read.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getQualifier(void) const;

	virtual void	setQualifier(std::shared_ptr<UML::Classification::Property> newQualifier);
	virtual void	clearQualifier(void);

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

#endif // UML_ACTIONS_READLINKOBJECTENDQUALIFIERACTION
