///
/// @header UML::UseCases::Include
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
/// @class Include
///
/// @description
///
/// An Include relationship specifies that a UseCase contains the behavior defined in another UseCase.
///

#ifndef UML_USECASES_INCLUDE
#define UML_USECASES_INCLUDE

#include <DirectedRelationship.h>
#include <NamedElement.h>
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

class Include :
  public virtual UML::CommonStructure::DirectedRelationship,
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::shared_ptr<UML::UseCases::UseCase>	_addition;
	///
	/// @var addition
	/// @description
	/// Attribute addition has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The UseCase that is to be included.
	///

	mutable std::shared_ptr<UML::UseCases::UseCase>	_includingCase;
	///
	/// @var includingCase
	/// @description
	/// Attribute includingCase has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The UseCase which includes the addition and owns the Include relationship.
	///

public:
	Include(void);
	///
	/// @var addition
	/// @description
	/// Attribute addition has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The UseCase that is to be included.
	///
	virtual std::shared_ptr<UML::UseCases::UseCase> 	getAddition(void) const;

	virtual void	setAddition(std::shared_ptr<UML::UseCases::UseCase> newAddition);
	virtual void	clearAddition(void);

	///
	/// @var includingCase
	/// @description
	/// Attribute includingCase has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The UseCase which includes the addition and owns the Include relationship.
	///
	virtual std::shared_ptr<UML::UseCases::UseCase> 	getIncludingCase(void) const;

	virtual void	setIncludingCase(std::shared_ptr<UML::UseCases::UseCase> newIncludingCase);
	virtual void	clearIncludingCase(void);

};

} // UseCases
} // UML

#endif // UML_USECASES_INCLUDE
