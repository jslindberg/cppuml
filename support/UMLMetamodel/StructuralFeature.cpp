///
/// @header UML::Classification::StructuralFeature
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
/// @class StructuralFeature
///
/// @description
///
/// A StructuralFeature is a typed feature of a Classifier that specifies the structure of instances of the Classifier.
///

#include <StructuralFeature.h>


UML::Classification::StructuralFeature::StructuralFeature(void) :
  _isReadOnly(false)
{
}

bool UML::Classification::StructuralFeature::getIsReadOnly(void) const
{
	return _isReadOnly;
}

void UML::Classification::StructuralFeature::setIsReadOnly(bool newIsReadOnly)
{
	_isReadOnly	= newIsReadOnly;
}

void UML::Classification::StructuralFeature::clearIsReadOnly(void)
{
	_isReadOnly	= false;
}
