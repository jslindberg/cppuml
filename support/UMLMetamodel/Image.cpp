///
/// @header UML::Packages::Image
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
