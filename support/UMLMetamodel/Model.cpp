///
/// @header UML::Packages::Model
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
/// @class Model
///
/// @description
///
/// A model captures a view of a physical system. It is an abstraction of the physical system, with a certain purpose. This purpose determines what is to be included in the model and what is irrelevant. Thus the model completely describes those aspects of the physical system that are relevant to the purpose of the model, at the appropriate level of detail.
///

#include <Model.h>


UML::Packages::Model::Model(void)
{
}

const std::string & UML::Packages::Model::getViewpoint(void) const
{
	return _viewpoint;
}

void UML::Packages::Model::setViewpoint(const std::string & newViewpoint)
{
	_viewpoint	= newViewpoint;
}

void UML::Packages::Model::clearViewpoint(void)
{
	_viewpoint.clear();
}
