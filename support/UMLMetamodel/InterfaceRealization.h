///
/// @header UML::SimpleClassifiers::InterfaceRealization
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
/// @class InterfaceRealization
///
/// @description
///
/// An InterfaceRealization is a specialized realization relationship between a BehavioredClassifier and an Interface. This relationship signifies that the realizing BehavioredClassifier conforms to the contract specified by the Interface.
///

#ifndef UML_SIMPLECLASSIFIERS_INTERFACEREALIZATION
#define UML_SIMPLECLASSIFIERS_INTERFACEREALIZATION

#include <Realization.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace SimpleClassifiers
	{
		class Interface;
		class BehavioredClassifier;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class InterfaceRealization :
  public virtual UML::CommonStructure::Realization
{
protected:
	mutable std::shared_ptr<UML::SimpleClassifiers::Interface>	_contract;
	///
	/// @var contract
	/// @description
	/// Attribute contract has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// References the Interface specifying the conformance contract.
	///

	mutable std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>	_implementingClassifier;
	///
	/// @var implementingClassifier
	/// @description
	/// Attribute implementingClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// References the BehavioredClassifier that owns this InterfaceRealization, i.e., the BehavioredClassifier that realizes the Interface to which it refers.
	///

public:
	InterfaceRealization(void);
	///
	/// @var contract
	/// @description
	/// Attribute contract has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// References the Interface specifying the conformance contract.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Interface> 	getContract(void) const;

	virtual void	setContract(std::shared_ptr<UML::SimpleClassifiers::Interface> newContract);
	virtual void	clearContract(void);

	///
	/// @var implementingClassifier
	/// @description
	/// Attribute implementingClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// References the BehavioredClassifier that owns this InterfaceRealization, i.e., the BehavioredClassifier that realizes the Interface to which it refers.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> 	getImplementingClassifier(void) const;

	virtual void	setImplementingClassifier(std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> newImplementingClassifier);
	virtual void	clearImplementingClassifier(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_INTERFACEREALIZATION
