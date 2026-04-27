///
/// @header UML::Deployments::Manifestation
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
/// @class Manifestation
///
/// @description
///
/// A manifestation is the concrete physical rendering of one or more model elements by an artifact.
///

#ifndef UML_DEPLOYMENTS_MANIFESTATION
#define UML_DEPLOYMENTS_MANIFESTATION

#include <Abstraction.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class PackageableElement;
	}
}

namespace UML
{
namespace Deployments
{

class Manifestation :
  public virtual UML::CommonStructure::Abstraction
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::PackageableElement>	_utilizedElement;
	///
	/// @var utilizedElement
	/// @description
	/// Attribute utilizedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// The model element that is utilized in the manifestation in an Artifact.
	///

public:
	Manifestation(void);
	///
	/// @var utilizedElement
	/// @description
	/// Attribute utilizedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// The model element that is utilized in the manifestation in an Artifact.
	///
	virtual std::shared_ptr<UML::CommonStructure::PackageableElement> 	getUtilizedElement(void) const;

	virtual void	setUtilizedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newUtilizedElement);
	virtual void	clearUtilizedElement(void);

};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_MANIFESTATION
