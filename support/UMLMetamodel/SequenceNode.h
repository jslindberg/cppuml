///
/// @header UML::Actions::SequenceNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class SequenceNode
///
/// @description
///
/// A SequenceNode is a StructuredActivityNode that executes a sequence of ExecutableNodes in order.
///

#ifndef UML_ACTIONS_SEQUENCENODE
#define UML_ACTIONS_SEQUENCENODE

#include <StructuredActivityNode.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ExecutableNode;
	}
}

namespace UML
{
namespace Actions
{

class SequenceNode :
  public virtual StructuredActivityNode
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>	_executableNode;
	///
	/// @var executableNode
	/// @description
	/// Attribute executableNode has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_node
	///   Ordered
	///
	/// The ordered set of ExecutableNodes to be sequenced.
	///

public:
	SequenceNode(void);
	///
	/// @var executableNode
	/// @description
	/// Attribute executableNode has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_node
	///   Ordered
	///
	/// The ordered set of ExecutableNodes to be sequenced.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & 	getExecutableNode(void) const;

	virtual void	addExecutableNode(std::shared_ptr<UML::Activities::ExecutableNode> newExecutableNode);
	virtual void	removeExecutableNode(std::shared_ptr<UML::Activities::ExecutableNode> oldExecutableNode);
	virtual void	clearExecutableNode(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_SEQUENCENODE