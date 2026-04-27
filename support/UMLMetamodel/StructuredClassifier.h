///
/// @header UML::StructuredClassifiers::StructuredClassifier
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
/// @class StructuredClassifier
///
/// @description
///
/// StructuredClassifiers may contain an internal structure of connected elements each of which plays a role in the overall Behavior modeled by the StructuredClassifier.
///

#ifndef UML_STRUCTUREDCLASSIFIERS_STRUCTUREDCLASSIFIER
#define UML_STRUCTUREDCLASSIFIERS_STRUCTUREDCLASSIFIER

#include <Classifier.h>
#include <StructuredClassifiersEnumerations.h>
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
	namespace StructuredClassifiers
	{
		class Connector;
		class ConnectableElement;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class StructuredClassifier :
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedAttribute;
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::role
	///   Ordered
	///
	/// The Properties owned by the StructuredClassifier.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>	_ownedConnector;
	///
	/// @var ownedConnector
	/// @description
	/// Attribute ownedConnector has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///
	/// The connectors owned by the StructuredClassifier.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_part;
	///
	/// @var part
	/// @description
	/// Attribute part has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Properties specifying instances that the StructuredClassifier owns by composition. This collection is derived, selecting those owned Properties where isComposite is true.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>	_role;
	///
	/// @var role
	/// @description
	/// Attribute role has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// The roles that instances may play in this StructuredClassifier.
	///

public:
	StructuredClassifier(void);
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::role
	///   Ordered
	///
	/// The Properties owned by the StructuredClassifier.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedAttribute(void) const;

	virtual void	addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute);
	virtual void	removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute);
	virtual void	clearOwnedAttribute(void);

	///
	/// @var ownedConnector
	/// @description
	/// Attribute ownedConnector has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///
	/// The connectors owned by the StructuredClassifier.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>> & 	getOwnedConnector(void) const;

	virtual void	addOwnedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newOwnedConnector);
	virtual void	removeOwnedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> oldOwnedConnector);
	virtual void	clearOwnedConnector(void);

	///
	/// @var part
	/// @description
	/// Attribute part has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Properties specifying instances that the StructuredClassifier owns by composition. This collection is derived, selecting those owned Properties where isComposite is true.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getPart(void) const;

protected:
	virtual void	addPart(std::shared_ptr<UML::Classification::Property> newPart);
	virtual void	removePart(std::shared_ptr<UML::Classification::Property> oldPart);
	virtual void	clearPart(void);
public:
	///
	/// @var role
	/// @description
	/// Attribute role has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// The roles that instances may play in this StructuredClassifier.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>> & 	getRole(void) const;

protected:
	virtual void	addRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newRole);
	virtual void	removeRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> oldRole);
	virtual void	clearRole(void);
public:

	///
	/// @method part
	/// @return std::vector<std::shared_ptr<UML::Classification::Property>>
	/// @description
	///
	/// Derivation for StructuredClassifier::/part
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Property>>	part(void);

	///
	/// @method allRoles
	/// @return std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>
	/// @description
	///
	/// All features of type ConnectableElement, equivalent to all direct and inherited roles.
	///
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>	allRoles(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_STRUCTUREDCLASSIFIER
