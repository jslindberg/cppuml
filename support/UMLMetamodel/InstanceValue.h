///
/// @header UML::Classification::InstanceValue
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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