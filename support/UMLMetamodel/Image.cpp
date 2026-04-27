///
/// @header UML::Packages::Image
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
/// @class Image
///
/// @description
///
/// Physical definition of a graphical image.
///

#include <Image.h>


UML::Packages::Image::Image(void)
{
}

const std::string & UML::Packages::Image::getContent(void) const
{
	return _content;
}

void UML::Packages::Image::setContent(const std::string & newContent)
{
	_content	= newContent;
}

void UML::Packages::Image::clearContent(void)
{
	_content.clear();
}

const std::string & UML::Packages::Image::getFormat(void) const
{
	return _format;
}

void UML::Packages::Image::setFormat(const std::string & newFormat)
{
	_format	= newFormat;
}

void UML::Packages::Image::clearFormat(void)
{
	_format.clear();
}

const std::string & UML::Packages::Image::getLocation(void) const
{
	return _location;
}

void UML::Packages::Image::setLocation(const std::string & newLocation)
{
	_location	= newLocation;
}

void UML::Packages::Image::clearLocation(void)
{
	_location.clear();
}
