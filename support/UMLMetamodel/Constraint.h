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

#ifndef UML_COMMONSTRUCTURE_CONSTRAINT
#define UML_COMMONSTRUCTURE_CONSTRAINT

#include <PackageableElement.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Element;
		class Namespace;
	}
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace CommonStructure
{

class Constraint :
  public virtual PackageableElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Element>>	_constrainedElement;
	///
	/// @var constrainedElement
	/// @description
	/// Attribute constrainedElement has the following properties:
	///   Ordered
	///
	/// The ordered set of Elements referenced by this Constraint.
	///

	mutable std::shared_ptr<UML::CommonStructure::Namespace>	_context;
	///
	/// @var context
	/// @description
	/// Attribute context has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// Specifies the Namespace that owns the Constraint.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_specification;
	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A condition that must be true when evaluated in order for the Constraint to be satisfied.
	///

public:
	Constraint(void);
	///
	/// @var constrainedElement
	/// @description
	/// Attribute constrainedElement has the following properties:
	///   Ordered
	///
	/// The ordered set of Elements referenced by this Constraint.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & 	getConstrainedElement(void) const;

	virtual void	addConstrainedElement(std::shared_ptr<UML::CommonStructure::Element> newConstrainedElement);
	virtual void	removeConstrainedElement(std::shared_ptr<UML::CommonStructure::Element> oldConstrainedElement);
	virtual void	clearConstrainedElement(void);

	///
	/// @var context
	/// @description
	/// Attribute context has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// Specifies the Namespace that owns the Constraint.
	///
	virtual std::shared_ptr<UML::CommonStructure::Namespace> 	getContext(void) const;

	virtual void	setContext(std::shared_ptr<UML::CommonStructure::Namespace> newContext);
	virtual void	clearContext(void);

	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A condition that must be true when evaluated in order for the Constraint to be satisfied.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getSpecification(void) const;

	virtual void	setSpecification(std::shared_ptr<UML::Values::ValueSpecification> newSpecification);
	virtual void	clearSpecification(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_CONSTRAINT
