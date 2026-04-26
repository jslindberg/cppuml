///
/// @header UML::Packages::Model
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Model
///
/// @description
///
/// A model captures a view of a physical system. It is an abstraction of the physical system, with a certain purpose. This purpose determines what is to be included in the model and what is irrelevant. Thus the model completely describes those aspects of the physical system that are relevant to the purpose of the model, at the appropriate level of detail.
///

#ifndef UML_PACKAGES_MODEL
#define UML_PACKAGES_MODEL

#include <Package.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Packages
{

class Model :
  public virtual Package
{
protected:
	std::string	_viewpoint;
	///
	/// @var viewpoint
	/// @description
	/// Attribute viewpoint has no special properties.
	///
	/// The name of the viewpoint that is expressed by a model (this name may refer to a profile definition).
	///

public:
	Model(void);
	///
	/// @var viewpoint
	/// @description
	/// Attribute viewpoint has no special properties.
	///
	/// The name of the viewpoint that is expressed by a model (this name may refer to a profile definition).
	///
	virtual const std::string & 	getViewpoint(void) const;

	virtual void	setViewpoint(const std::string & newViewpoint);
	virtual void	clearViewpoint(void);

};

} // Packages
} // UML

#endif // UML_PACKAGES_MODEL