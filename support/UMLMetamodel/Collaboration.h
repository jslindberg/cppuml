///
/// @header UML::StructuredClassifiers::Collaboration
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
/// @class Collaboration
///
/// @description
///
/// A Collaboration describes a structure of collaborating elements (roles), each performing a specialized function, which collectively accomplish some desired functionality. 
///

#ifndef UML_STRUCTUREDCLASSIFIERS_COLLABORATION
#define UML_STRUCTUREDCLASSIFIERS_COLLABORATION

#include <StructuredClassifier.h>
#include <BehavioredClassifier.h>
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
		class ConnectableElement;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class Collaboration :
  public virtual StructuredClassifier,
  public virtual UML::SimpleClassifiers::BehavioredClassifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>	_collaborationRole;
	///
	/// @var collaborationRole
	/// @description
	/// Attribute collaborationRole has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::role
	///
	/// Represents the participants in the Collaboration.
	///

public:
	Collaboration(void);
	///
	/// @var collaborationRole
	/// @description
	/// Attribute collaborationRole has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::role
	///
	/// Represents the participants in the Collaboration.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>> & 	getCollaborationRole(void) const;

	virtual void	addCollaborationRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newCollaborationRole);
	virtual void	removeCollaborationRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> oldCollaborationRole);
	virtual void	clearCollaborationRole(void);

};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_COLLABORATION
