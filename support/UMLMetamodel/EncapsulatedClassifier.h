///
/// @header UML::StructuredClassifiers::EncapsulatedClassifier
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
/// @class EncapsulatedClassifier
///
/// @description
///
/// An EncapsulatedClassifier may own Ports to specify typed interaction points.
///

#ifndef UML_STRUCTUREDCLASSIFIERS_ENCAPSULATEDCLASSIFIER
#define UML_STRUCTUREDCLASSIFIERS_ENCAPSULATEDCLASSIFIER

#include <StructuredClassifier.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class Port;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class EncapsulatedClassifier :
  public virtual StructuredClassifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>	_ownedPort;
	///
	/// @var ownedPort
	/// @description
	/// Attribute ownedPort has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::ownedAttribute
	///   Derived
	///   Read Only
	///
	/// The Ports owned by the EncapsulatedClassifier.
	///

public:
	EncapsulatedClassifier(void);
	///
	/// @var ownedPort
	/// @description
	/// Attribute ownedPort has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::ownedAttribute
	///   Derived
	///   Read Only
	///
	/// The Ports owned by the EncapsulatedClassifier.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & 	getOwnedPort(void) const;

protected:
	virtual void	addOwnedPort(std::shared_ptr<UML::StructuredClassifiers::Port> newOwnedPort);
	virtual void	removeOwnedPort(std::shared_ptr<UML::StructuredClassifiers::Port> oldOwnedPort);
	virtual void	clearOwnedPort(void);
public:

	///
	/// @method ownedPort
	/// @return std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>
	/// @description
	///
	/// Derivation for EncapsulatedClassifier::/ownedPort : Port
	///
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>	ownedPort(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_ENCAPSULATEDCLASSIFIER
