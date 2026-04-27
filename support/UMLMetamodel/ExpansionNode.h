///
/// @header UML::Actions::ExpansionNode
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
/// @class ExpansionNode
///
/// @description
///
/// An ExpansionNode is an ObjectNode used to indicate a collection input or output for an ExpansionRegion. A collection input of an ExpansionRegion contains a collection that is broken into its individual elements inside the region, whose content is executed once per element. A collection output of an ExpansionRegion combines individual elements produced by the execution of the region into a collection for use outside the region.
///
/// Rule:  region_as_input_or_output
/// Description:
///	One of regionAsInput or regionAsOutput must be non-empty, but not both.
/// Body:
///	regionAsInput->notEmpty() xor regionAsOutput->notEmpty()
///

#ifndef UML_ACTIONS_EXPANSIONNODE
#define UML_ACTIONS_EXPANSIONNODE

#include <ObjectNode.h>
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
		class ExpansionRegion;
	}
}

namespace UML
{
namespace Actions
{

class ExpansionNode :
  public virtual UML::Activities::ObjectNode
{
protected:
	mutable std::shared_ptr<UML::Actions::ExpansionRegion>	_regionAsInput;
	///
	/// @var regionAsInput
	/// @description
	/// Attribute regionAsInput has no special properties.
	///
	/// The ExpansionRegion for which the ExpansionNode is an input.
	///

	mutable std::shared_ptr<UML::Actions::ExpansionRegion>	_regionAsOutput;
	///
	/// @var regionAsOutput
	/// @description
	/// Attribute regionAsOutput has no special properties.
	///
	/// The ExpansionRegion for which the ExpansionNode is an output.
	///

public:
	ExpansionNode(void);
	///
	/// @var regionAsInput
	/// @description
	/// Attribute regionAsInput has no special properties.
	///
	/// The ExpansionRegion for which the ExpansionNode is an input.
	///
	virtual std::shared_ptr<UML::Actions::ExpansionRegion> 	getRegionAsInput(void) const;

	virtual void	setRegionAsInput(std::shared_ptr<UML::Actions::ExpansionRegion> newRegionAsInput);
	virtual void	clearRegionAsInput(void);

	///
	/// @var regionAsOutput
	/// @description
	/// Attribute regionAsOutput has no special properties.
	///
	/// The ExpansionRegion for which the ExpansionNode is an output.
	///
	virtual std::shared_ptr<UML::Actions::ExpansionRegion> 	getRegionAsOutput(void) const;

	virtual void	setRegionAsOutput(std::shared_ptr<UML::Actions::ExpansionRegion> newRegionAsOutput);
	virtual void	clearRegionAsOutput(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_EXPANSIONNODE
