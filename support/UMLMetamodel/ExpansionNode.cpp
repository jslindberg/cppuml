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

#include <ExpansionNode.h>

#include <ExpansionRegion.h>

UML::Actions::ExpansionNode::ExpansionNode(void)
{
}

std::shared_ptr<UML::Actions::ExpansionRegion> UML::Actions::ExpansionNode::getRegionAsInput(void) const
{
	return _regionAsInput;
}

void UML::Actions::ExpansionNode::setRegionAsInput(std::shared_ptr<UML::Actions::ExpansionRegion> newRegionAsInput)
{
	_regionAsInput	= newRegionAsInput;
}

void UML::Actions::ExpansionNode::clearRegionAsInput(void)
{
	_regionAsInput.reset();
}

std::shared_ptr<UML::Actions::ExpansionRegion> UML::Actions::ExpansionNode::getRegionAsOutput(void) const
{
	return _regionAsOutput;
}

void UML::Actions::ExpansionNode::setRegionAsOutput(std::shared_ptr<UML::Actions::ExpansionRegion> newRegionAsOutput)
{
	_regionAsOutput	= newRegionAsOutput;
}

void UML::Actions::ExpansionNode::clearRegionAsOutput(void)
{
	_regionAsOutput.reset();
}
