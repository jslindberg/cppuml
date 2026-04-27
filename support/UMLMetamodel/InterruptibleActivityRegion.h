///
/// @header UML::Activities::InterruptibleActivityRegion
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
/// @class InterruptibleActivityRegion
///
/// @description
///
/// An InterruptibleActivityRegion is an ActivityGroup that supports the termination of tokens flowing in the portions of an activity within it.
///
/// Rule:  interrupting_edges
/// Description:
///	The interruptingEdges of an InterruptibleActivityRegion must have their source in the region and their target outside the region, but within the same Activity containing the region.
/// Body:
///	interruptingEdge->forAll(edge | 
///	  node->includes(edge.source) and node->excludes(edge.target) and edge.target.containingActivity() = inActivity)
///

#ifndef UML_ACTIVITIES_INTERRUPTIBLEACTIVITYREGION
#define UML_ACTIVITIES_INTERRUPTIBLEACTIVITYREGION

#include <ActivityGroup.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ActivityEdge;
		class ActivityNode;
	}
}

namespace UML
{
namespace Activities
{

class InterruptibleActivityRegion :
  public virtual ActivityGroup
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_interruptingEdge;
	///
	/// @var interruptingEdge
	/// @description
	/// Attribute interruptingEdge has no special properties.
	///
	/// The ActivityEdges leaving the InterruptibleActivityRegion on which a traversing token will result in the termination of other tokens flowing in the InterruptibleActivityRegion.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	_node;
	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedNode
	///
	/// ActivityNodes immediately contained in the InterruptibleActivityRegion.
	///

public:
	InterruptibleActivityRegion(void);
	///
	/// @var interruptingEdge
	/// @description
	/// Attribute interruptingEdge has no special properties.
	///
	/// The ActivityEdges leaving the InterruptibleActivityRegion on which a traversing token will result in the termination of other tokens flowing in the InterruptibleActivityRegion.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getInterruptingEdge(void) const;

	virtual void	addInterruptingEdge(std::shared_ptr<UML::Activities::ActivityEdge> newInterruptingEdge);
	virtual void	removeInterruptingEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldInterruptingEdge);
	virtual void	clearInterruptingEdge(void);

	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedNode
	///
	/// ActivityNodes immediately contained in the InterruptibleActivityRegion.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & 	getNode(void) const;

	virtual void	addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode);
	virtual void	removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode);
	virtual void	clearNode(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_INTERRUPTIBLEACTIVITYREGION
