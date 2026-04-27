///
/// @header UML::Deployments::Artifact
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
/// @class Artifact
///
/// @description
///
/// An artifact is the specification of a physical piece of information that is used or produced by a software development process, or by deployment and operation of a system. Examples of artifacts include model files, source files, scripts, and binary executable files, a table in a database system, a development deliverable, or a word-processing document, a mail message.
/// An artifact is the source of a deployment to a node.
///

#ifndef UML_DEPLOYMENTS_ARTIFACT
#define UML_DEPLOYMENTS_ARTIFACT

#include <Classifier.h>
#include <DeployedArtifact.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Deployments
	{
		class Manifestation;
		class Artifact;
	}
	namespace Classification
	{
		class Property;
		class Operation;
	}
}

namespace UML
{
namespace Deployments
{

class Artifact :
  public virtual UML::Classification::Classifier,
  public virtual DeployedArtifact
{
protected:
	std::string	_fileName;
	///
	/// @var fileName
	/// @description
	/// Attribute fileName has no special properties.
	///
	/// A concrete name that is used to refer to the Artifact in a physical context. Example: file system name, universal resource locator.
	///

	mutable std::vector<std::shared_ptr<UML::Deployments::Manifestation>>	_manifestation;
	///
	/// @var manifestation
	/// @description
	/// Attribute manifestation has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The set of model elements that are manifested in the Artifact. That is, these model elements are utilized in the construction (or generation) of the artifact.
	///

	mutable std::vector<std::shared_ptr<UML::Deployments::Artifact>>	_nestedArtifact;
	///
	/// @var nestedArtifact
	/// @description
	/// Attribute nestedArtifact has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Artifacts that are defined (nested) within the Artifact. The association is a specialization of the ownedMember association from Namespace to NamedElement.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedAttribute;
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes or association ends defined for the Artifact. The association is a specialization of the ownedMember association.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Operation>>	_ownedOperation;
	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations defined for the Artifact. The association is a specialization of the ownedMember association.
	///

public:
	Artifact(void);
	///
	/// @var fileName
	/// @description
	/// Attribute fileName has no special properties.
	///
	/// A concrete name that is used to refer to the Artifact in a physical context. Example: file system name, universal resource locator.
	///
	virtual const std::string & 	getFileName(void) const;

	virtual void	setFileName(const std::string & newFileName);
	virtual void	clearFileName(void);

	///
	/// @var manifestation
	/// @description
	/// Attribute manifestation has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The set of model elements that are manifested in the Artifact. That is, these model elements are utilized in the construction (or generation) of the artifact.
	///
	virtual const std::vector<std::shared_ptr<UML::Deployments::Manifestation>> & 	getManifestation(void) const;

	virtual void	addManifestation(std::shared_ptr<UML::Deployments::Manifestation> newManifestation);
	virtual void	removeManifestation(std::shared_ptr<UML::Deployments::Manifestation> oldManifestation);
	virtual void	clearManifestation(void);

	///
	/// @var nestedArtifact
	/// @description
	/// Attribute nestedArtifact has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Artifacts that are defined (nested) within the Artifact. The association is a specialization of the ownedMember association from Namespace to NamedElement.
	///
	virtual const std::vector<std::shared_ptr<UML::Deployments::Artifact>> & 	getNestedArtifact(void) const;

	virtual void	addNestedArtifact(std::shared_ptr<UML::Deployments::Artifact> newNestedArtifact);
	virtual void	removeNestedArtifact(std::shared_ptr<UML::Deployments::Artifact> oldNestedArtifact);
	virtual void	clearNestedArtifact(void);

	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes or association ends defined for the Artifact. The association is a specialization of the ownedMember association.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedAttribute(void) const;

	virtual void	addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute);
	virtual void	removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute);
	virtual void	clearOwnedAttribute(void);

	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations defined for the Artifact. The association is a specialization of the ownedMember association.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Operation>> & 	getOwnedOperation(void) const;

	virtual void	addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation);
	virtual void	removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation);
	virtual void	clearOwnedOperation(void);

};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_ARTIFACT
