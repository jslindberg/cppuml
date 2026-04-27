///
/// @header UML::Classification::InstanceValue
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
/// @class InstanceValue
///
/// @description
///
/// An InstanceValue is a ValueSpecification that identifies an instance.
///

#ifndef UML_CLASSIFICATION_INSTANCEVALUE
#define UML_CLASSIFICATION_INSTANCEVALUE

#include <ValueSpecification.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class InstanceSpecification;
	}
}

namespace UML
{
namespace Classification
{

class InstanceValue :
  public virtual UML::Values::ValueSpecification
{
protected:
	mutable std::shared_ptr<UML::Classification::InstanceSpecification>	_instance;
	///
	/// @var instance
	/// @description
	/// Attribute instance has no special properties.
	///
	/// The InstanceSpecification that represents the specified value.
	///

public:
	InstanceValue(void);
	///
	/// @var instance
	/// @description
	/// Attribute instance has no special properties.
	///
	/// The InstanceSpecification that represents the specified value.
	///
	virtual std::shared_ptr<UML::Classification::InstanceSpecification> 	getInstance(void) const;

	virtual void	setInstance(std::shared_ptr<UML::Classification::InstanceSpecification> newInstance);
	virtual void	clearInstance(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_INSTANCEVALUE
