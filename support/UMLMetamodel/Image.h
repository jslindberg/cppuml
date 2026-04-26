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

#ifndef UML_PACKAGES_IMAGE
#define UML_PACKAGES_IMAGE

#include <Element.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Packages
{

class Image :
  public virtual UML::CommonStructure::Element
{
protected:
	std::string	_content;
	///
	/// @var content
	/// @description
	/// Attribute content has no special properties.
	///
	/// This contains the serialization of the image according to the format. The value could represent a bitmap, image such as a GIF file, or drawing 'instructions' using a standard such as Scalable Vector Graphic (SVG) (which is XML based).
	///

	std::string	_format;
	///
	/// @var format
	/// @description
	/// Attribute format has no special properties.
	///
	/// This indicates the format of the content, which is how the string content should be interpreted. The following values are reserved: SVG, GIF, PNG, JPG, WMF, EMF, BMP. In addition the prefix 'MIME: ' is also reserved. This option can be used as an alternative to express the reserved values above, for example "SVG" could instead be expressed as "MIME: image/svg+xml".
	///

	std::string	_location;
	///
	/// @var location
	/// @description
	/// Attribute location has no special properties.
	///
	/// This contains a location that can be used by a tool to locate the image as an alternative to embedding it in the stereotype.
	///

public:
	Image(void);
	///
	/// @var content
	/// @description
	/// Attribute content has no special properties.
	///
	/// This contains the serialization of the image according to the format. The value could represent a bitmap, image such as a GIF file, or drawing 'instructions' using a standard such as Scalable Vector Graphic (SVG) (which is XML based).
	///
	virtual const std::string & 	getContent(void) const;

	virtual void	setContent(const std::string & newContent);
	virtual void	clearContent(void);

	///
	/// @var format
	/// @description
	/// Attribute format has no special properties.
	///
	/// This indicates the format of the content, which is how the string content should be interpreted. The following values are reserved: SVG, GIF, PNG, JPG, WMF, EMF, BMP. In addition the prefix 'MIME: ' is also reserved. This option can be used as an alternative to express the reserved values above, for example "SVG" could instead be expressed as "MIME: image/svg+xml".
	///
	virtual const std::string & 	getFormat(void) const;

	virtual void	setFormat(const std::string & newFormat);
	virtual void	clearFormat(void);

	///
	/// @var location
	/// @description
	/// Attribute location has no special properties.
	///
	/// This contains a location that can be used by a tool to locate the image as an alternative to embedding it in the stereotype.
	///
	virtual const std::string & 	getLocation(void) const;

	virtual void	setLocation(const std::string & newLocation);
	virtual void	clearLocation(void);

};

} // Packages
} // UML

#endif // UML_PACKAGES_IMAGE