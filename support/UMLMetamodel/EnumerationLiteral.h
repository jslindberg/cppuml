///
/// @header UML::SimpleClassifiers::EnumerationLiteral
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
/// @class EnumerationLiteral
///
/// @description
///
/// An EnumerationLiteral is a user-defined data value for an Enumeration.
///

#ifndef UML_SIMPLECLASSIFIERS_ENUMERATIONLITERAL
#define UML_SIMPLECLASSIFIERS_ENUMERATIONLITERAL

#include <InstanceSpecification.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace SimpleClassifiers
	{
		class Enumeration;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class EnumerationLiteral :
  public virtual UML::Classification::InstanceSpecification
{
protected:
	mutable std::shared_ptr<UML::SimpleClassifiers::Enumeration>	_classifier;
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has the following properties:
	///   Redefines attribute UML::Classification::InstanceSpecification::_classifier
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The classifier of this EnumerationLiteral derived to be equal to its Enumeration.
	///

	mutable std::shared_ptr<UML::SimpleClassifiers::Enumeration>	_enumeration;
	///
	/// @var enumeration
	/// @description
	/// Attribute enumeration has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The Enumeration that this EnumerationLiteral is a member of.
	///

public:
	EnumerationLiteral(void);
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has the following properties:
	///   Redefines attribute UML::Classification::InstanceSpecification::_classifier
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The classifier of this EnumerationLiteral derived to be equal to its Enumeration.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Enumeration> 	getClassifierRedefined(void) const;

protected:
	virtual void	setClassifierRedefined(std::shared_ptr<UML::SimpleClassifiers::Enumeration> newClassifier);
	virtual void	clearClassifierRedefined(void);
public:
	///
	/// @var enumeration
	/// @description
	/// Attribute enumeration has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The Enumeration that this EnumerationLiteral is a member of.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Enumeration> 	getEnumeration(void) const;

	virtual void	setEnumeration(std::shared_ptr<UML::SimpleClassifiers::Enumeration> newEnumeration);
	virtual void	clearEnumeration(void);


	///
	/// @method classifier
	/// @return std::shared_ptr<UML::SimpleClassifiers::Enumeration>
	/// @description
	///
	/// Derivation of Enumeration::/classifier
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Enumeration>	classifier(void);
};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_ENUMERATIONLITERAL
