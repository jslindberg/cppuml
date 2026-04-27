///
/// @header UML::Deployments::Node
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
/// @class Node
///
/// @description
///
/// A Node is computational resource upon which artifacts may be deployed for execution. Nodes can be interconnected through communication paths to define network structures.
///
/// Rule:  internal_structure
/// Description:
///	The internal structure of a Node (if defined) consists solely of parts of type Node.
/// Body:
///	part->forAll(oclIsKindOf(Node))
///

#ifndef UML_DEPLOYMENTS_NODE
#define UML_DEPLOYMENTS_NODE

#include <Class.h>
#include <DeploymentTarget.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Deployments
	{
		class Node;
	}
}

namespace UML
{
namespace Deployments
{

class Node :
  public virtual UML::StructuredClassifiers::Class,
  public virtual DeploymentTarget
{
protected:
	mutable std::vector<std::shared_ptr<UML::Deployments::Node>>	_nestedNode;
	///
	/// @var nestedNode
	/// @description
	/// Attribute nestedNode has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Nodes that are defined (nested) within the Node.
	///

public:
	Node(void);
	///
	/// @var nestedNode
	/// @description
	/// Attribute nestedNode has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Nodes that are defined (nested) within the Node.
	///
	virtual const std::vector<std::shared_ptr<UML::Deployments::Node>> & 	getNestedNode(void) const;

	virtual void	addNestedNode(std::shared_ptr<UML::Deployments::Node> newNestedNode);
	virtual void	removeNestedNode(std::shared_ptr<UML::Deployments::Node> oldNestedNode);
	virtual void	clearNestedNode(void);

};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_NODE
