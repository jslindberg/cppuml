///
/// @header UML::UseCases::ExtensionPoint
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
/// @class ExtensionPoint
///
/// @description
///
/// An ExtensionPoint identifies a point in the behavior of a UseCase where that behavior can be extended by the behavior of some other (extending) UseCase, as specified by an Extend relationship.
///
/// Rule:  must_have_name
/// Description:
///	An ExtensionPoint must have a name.
/// Body:
///	name->notEmpty ()
///

#ifndef UML_USECASES_EXTENSIONPOINT
#define UML_USECASES_EXTENSIONPOINT

#include <RedefinableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace UseCases
	{
		class UseCase;
	}
}

namespace UML
{
namespace UseCases
{

class ExtensionPoint :
  public virtual UML::Classification::RedefinableElement
{
protected:
	mutable std::shared_ptr<UML::UseCases::UseCase>	_useCase;
	///
	/// @var useCase
	/// @description
	/// Attribute useCase has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The UseCase that owns this ExtensionPoint.
	///

public:
	ExtensionPoint(void);
	///
	/// @var useCase
	/// @description
	/// Attribute useCase has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The UseCase that owns this ExtensionPoint.
	///
	virtual std::shared_ptr<UML::UseCases::UseCase> 	getUseCase(void) const;

	virtual void	setUseCase(std::shared_ptr<UML::UseCases::UseCase> newUseCase);
	virtual void	clearUseCase(void);

};

} // UseCases
} // UML

#endif // UML_USECASES_EXTENSIONPOINT
