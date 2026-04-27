///
/// @header UML::CommonStructure::MultiplicityElement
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
/// @class MultiplicityElement
///
/// @description
///
/// A multiplicity is a definition of an inclusive interval of non-negative integers beginning with a lower bound and ending with a (possibly infinite) upper bound. A MultiplicityElement embeds this information to specify the allowable cardinalities for an instantiation of the Element.
///
/// Rule:  upper_ge_lower
/// Description:
///	The upper bound must be greater than or equal to the lower bound.
/// Body:
///	upperBound() >= lowerBound()
///
/// Rule:  lower_ge_0
/// Description:
///	The lower bound must be a non-negative integer literal.
/// Body:
///	lowerBound() >= 0
///
/// Rule:  value_specification_no_side_effects
/// Description:
///	If a non-literal ValueSpecification is used for lowerValue or upperValue, then evaluating that specification must not have side effects.
/// Body:
///	<empty>
///
/// Rule:  value_specification_constant
/// Description:
///	If a non-literal ValueSpecification is used for lowerValue or upperValue, then that specification must be a constant expression.
/// Body:
///	<empty>
///
/// Rule:  lower_is_integer
/// Description:
///	If it is not empty, then lowerValue must have an Integer value.
/// Body:
///	lowerValue <> null implies lowerValue.integerValue() <> null
///
/// Rule:  upper_is_unlimitedNatural
/// Description:
///	If it is not empty, then upperValue must have an UnlimitedNatural value.
/// Body:
///	upperValue <> null implies upperValue.unlimitedValue() <> null
///

#ifndef UML_COMMONSTRUCTURE_MULTIPLICITYELEMENT
#define UML_COMMONSTRUCTURE_MULTIPLICITYELEMENT

#include <Element.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class ValueSpecification;
	}
	namespace CommonStructure
	{
		class MultiplicityElement;
	}
}

namespace UML
{
namespace CommonStructure
{

class MultiplicityElement :
  public virtual Element
{
protected:
	bool	_isOrdered;
	///
	/// @var isOrdered
	/// @description
	/// Attribute isOrdered has no special properties.
	///
	/// For a multivalued multiplicity, this attribute specifies whether the values in an instantiation of this MultiplicityElement are sequentially ordered.
	///

	bool	_isUnique;
	///
	/// @var isUnique
	/// @description
	/// Attribute isUnique has no special properties.
	///
	/// For a multivalued multiplicity, this attributes specifies whether the values in an instantiation of this MultiplicityElement are unique.
	///

	long	_lower;
	///
	/// @var lower
	/// @description
	/// Attribute lower has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The lower bound of the multiplicity interval.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_lowerValue;
	///
	/// @var lowerValue
	/// @description
	/// Attribute lowerValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The specification of the lower bound for this multiplicity.
	///

	unsigned long	_upper;
	///
	/// @var upper
	/// @description
	/// Attribute upper has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The upper bound of the multiplicity interval.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_upperValue;
	///
	/// @var upperValue
	/// @description
	/// Attribute upperValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The specification of the upper bound for this multiplicity.
	///

public:
	MultiplicityElement(void);
	///
	/// @var isOrdered
	/// @description
	/// Attribute isOrdered has no special properties.
	///
	/// For a multivalued multiplicity, this attribute specifies whether the values in an instantiation of this MultiplicityElement are sequentially ordered.
	///
	virtual bool 	getIsOrdered(void) const;

	virtual void	setIsOrdered(bool newIsOrdered);
	virtual void	clearIsOrdered(void);

	///
	/// @var isUnique
	/// @description
	/// Attribute isUnique has no special properties.
	///
	/// For a multivalued multiplicity, this attributes specifies whether the values in an instantiation of this MultiplicityElement are unique.
	///
	virtual bool 	getIsUnique(void) const;

	virtual void	setIsUnique(bool newIsUnique);
	virtual void	clearIsUnique(void);

	///
	/// @var lower
	/// @description
	/// Attribute lower has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The lower bound of the multiplicity interval.
	///
	virtual long 	getLower(void) const;

protected:
	virtual void	setLower(long newLower);
	virtual void	clearLower(void);
public:
	///
	/// @var lowerValue
	/// @description
	/// Attribute lowerValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The specification of the lower bound for this multiplicity.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getLowerValue(void) const;

	virtual void	setLowerValue(std::shared_ptr<UML::Values::ValueSpecification> newLowerValue);
	virtual void	clearLowerValue(void);

	///
	/// @var upper
	/// @description
	/// Attribute upper has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The upper bound of the multiplicity interval.
	///
	virtual unsigned long 	getUpper(void) const;

protected:
	virtual void	setUpper(unsigned long newUpper);
	virtual void	clearUpper(void);
public:
	///
	/// @var upperValue
	/// @description
	/// Attribute upperValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The specification of the upper bound for this multiplicity.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getUpperValue(void) const;

	virtual void	setUpperValue(std::shared_ptr<UML::Values::ValueSpecification> newUpperValue);
	virtual void	clearUpperValue(void);


	///
	/// @method compatibleWith
	/// @return bool
	/// @param other : const std::shared_ptr<UML::CommonStructure::MultiplicityElement> &
	/// @description
	///
	/// The operation compatibleWith takes another multiplicity as input. It returns true if the other multiplicity is wider than, or the same as, self.
	///
	virtual bool	compatibleWith(const std::shared_ptr<UML::CommonStructure::MultiplicityElement> & other);

	///
	/// @method includesMultiplicity
	/// @return bool
	/// @param M : const std::shared_ptr<UML::CommonStructure::MultiplicityElement> &
	/// @description
	///
	/// The query includesMultiplicity() checks whether this multiplicity includes all the cardinalities allowed by the specified multiplicity.
	///
	virtual bool	includesMultiplicity(const std::shared_ptr<UML::CommonStructure::MultiplicityElement> & M);

	///
	/// @method is
	/// @return bool
	/// @param lowerbound : const long &
	/// @param upperbound : const unsigned long &
	/// @description
	///
	/// The operation is determines if the upper and lower bound of the ranges are the ones given.
	///
	virtual bool	is(const long & lowerbound,
	  const unsigned long & upperbound);

	///
	/// @method isMultivalued
	/// @return bool
	/// @description
	///
	/// The query isMultivalued() checks whether this multiplicity has an upper bound greater than one.
	///
	virtual bool	isMultivalued(void);

	///
	/// @method lower
	/// @return long
	/// @description
	///
	/// The derived lower attribute must equal the lowerBound.
	///
	virtual long	lower(void);

	///
	/// @method lowerBound
	/// @return long
	/// @description
	///
	/// The query lowerBound() returns the lower bound of the multiplicity as an integer, which is the integerValue of lowerValue, if this is given, and 1 otherwise.
	///
	virtual long	lowerBound(void);

	///
	/// @method upper
	/// @return unsigned long
	/// @description
	///
	/// The derived upper attribute must equal the upperBound.
	///
	virtual unsigned long	upper(void);

	///
	/// @method upperBound
	/// @return unsigned long
	/// @description
	///
	/// The query upperBound() returns the upper bound of the multiplicity for a bounded multiplicity as an unlimited natural, which is the unlimitedNaturalValue of upperValue, if given, and 1, otherwise.
	///
	virtual unsigned long	upperBound(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_MULTIPLICITYELEMENT
