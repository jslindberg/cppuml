///
/// @header UML::Actions::ExpansionRegion
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ExpansionRegion
///
/// @description
///
/// An ExpansionRegion is a StructuredActivityNode that executes its content multiple times corresponding to elements of input collection(s).
///

#ifndef UML_ACTIONS_EXPANSIONREGION
#define UML_ACTIONS_EXPANSIONREGION

#include <StructuredActivityNode.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class ExpansionNode;
	}
}

namespace UML
{
namespace Actions
{

class ExpansionRegion :
  public virtual StructuredActivityNode
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::ExpansionNode>>	_inputElement;
	///
	/// @var inputElement
	/// @description
	/// Attribute inputElement has no special properties.
	///
	/// The ExpansionNodes that hold the input collections for the ExpansionRegion.
	///

	ExpansionKind	_mode;
	///
	/// @var mode
	/// @description
	/// Attribute mode has no special properties.
	///
	/// The mode in which the ExpansionRegion executes its contents. If parallel, executions are concurrent. If iterative, executions are sequential. If stream, a stream of values flows into a single execution.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::ExpansionNode>>	_outputElement;
	///
	/// @var outputElement
	/// @description
	/// Attribute outputElement has no special properties.
	///
	/// The ExpansionNodes that form the output collections of the ExpansionRegion.
	///

public:
	ExpansionRegion(void);
	///
	/// @var inputElement
	/// @description
	/// Attribute inputElement has no special properties.
	///
	/// The ExpansionNodes that hold the input collections for the ExpansionRegion.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::ExpansionNode>> & 	getInputElement(void) const;

	virtual void	addInputElement(std::shared_ptr<UML::Actions::ExpansionNode> newInputElement);
	virtual void	removeInputElement(std::shared_ptr<UML::Actions::ExpansionNode> oldInputElement);
	virtual void	clearInputElement(void);

	///
	/// @var mode
	/// @description
	/// Attribute mode has no special properties.
	///
	/// The mode in which the ExpansionRegion executes its contents. If parallel, executions are concurrent. If iterative, executions are sequential. If stream, a stream of values flows into a single execution.
	///
	virtual ExpansionKind 	getMode(void) const;

	virtual void	setMode(ExpansionKind newMode);

	///
	/// @var outputElement
	/// @description
	/// Attribute outputElement has no special properties.
	///
	/// The ExpansionNodes that form the output collections of the ExpansionRegion.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::ExpansionNode>> & 	getOutputElement(void) const;

	virtual void	addOutputElement(std::shared_ptr<UML::Actions::ExpansionNode> newOutputElement);
	virtual void	removeOutputElement(std::shared_ptr<UML::Actions::ExpansionNode> oldOutputElement);
	virtual void	clearOutputElement(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_EXPANSIONREGION