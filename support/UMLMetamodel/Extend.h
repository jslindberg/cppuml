///
/// @header UML::UseCases::Extend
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
/// @class Extend
///
/// @description
///
/// A relationship from an extending UseCase to an extended UseCase that specifies how and when the behavior defined in the extending UseCase can be inserted into the behavior defined in the extended UseCase.
///
/// Rule:  extension_points
/// Description:
///	The ExtensionPoints referenced by the Extend relationship must belong to the UseCase that is being extended.
/// Body:
///	extensionLocation->forAll (xp | extendedCase.extensionPoint->includes(xp))
///

#ifndef UML_USECASES_EXTEND
#define UML_USECASES_EXTEND

#include <NamedElement.h>
#include <DirectedRelationship.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Constraint;
	}
	namespace UseCases
	{
		class UseCase;
		class ExtensionPoint;
	}
}

namespace UML
{
namespace UseCases
{

class Extend :
  public virtual UML::CommonStructure::NamedElement,
  public virtual UML::CommonStructure::DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_condition;
	///
	/// @var condition
	/// @description
	/// Attribute condition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// References the condition that must hold when the first ExtensionPoint is reached for the extension to take place. If no constraint is associated with the Extend relationship, the extension is unconditional.
	///

	mutable std::shared_ptr<UML::UseCases::UseCase>	_extendedCase;
	///
	/// @var extendedCase
	/// @description
	/// Attribute extendedCase has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The UseCase that is being extended.
	///

	mutable std::shared_ptr<UML::UseCases::UseCase>	_extension;
	///
	/// @var extension
	/// @description
	/// Attribute extension has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The UseCase that represents the extension and owns the Extend relationship.
	///

	mutable std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>	_extensionLocation;
	///
	/// @var extensionLocation
	/// @description
	/// Attribute extensionLocation has the following properties:
	///   Ordered
	///
	/// An ordered list of ExtensionPoints belonging to the extended UseCase, specifying where the respective behavioral fragments of the extending UseCase are to be inserted. The first fragment in the extending UseCase is associated with the first extension point in the list, the second fragment with the second point, and so on. Note that, in most practical cases, the extending UseCase has just a single behavior fragment, so that the list of ExtensionPoints is trivial.
	///

public:
	Extend(void);
	///
	/// @var condition
	/// @description
	/// Attribute condition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// References the condition that must hold when the first ExtensionPoint is reached for the extension to take place. If no constraint is associated with the Extend relationship, the extension is unconditional.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getCondition(void) const;

	virtual void	setCondition(std::shared_ptr<UML::CommonStructure::Constraint> newCondition);
	virtual void	clearCondition(void);

	///
	/// @var extendedCase
	/// @description
	/// Attribute extendedCase has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The UseCase that is being extended.
	///
	virtual std::shared_ptr<UML::UseCases::UseCase> 	getExtendedCase(void) const;

	virtual void	setExtendedCase(std::shared_ptr<UML::UseCases::UseCase> newExtendedCase);
	virtual void	clearExtendedCase(void);

	///
	/// @var extension
	/// @description
	/// Attribute extension has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The UseCase that represents the extension and owns the Extend relationship.
	///
	virtual std::shared_ptr<UML::UseCases::UseCase> 	getExtension(void) const;

	virtual void	setExtension(std::shared_ptr<UML::UseCases::UseCase> newExtension);
	virtual void	clearExtension(void);

	///
	/// @var extensionLocation
	/// @description
	/// Attribute extensionLocation has the following properties:
	///   Ordered
	///
	/// An ordered list of ExtensionPoints belonging to the extended UseCase, specifying where the respective behavioral fragments of the extending UseCase are to be inserted. The first fragment in the extending UseCase is associated with the first extension point in the list, the second fragment with the second point, and so on. Note that, in most practical cases, the extending UseCase has just a single behavior fragment, so that the list of ExtensionPoints is trivial.
	///
	virtual const std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>> & 	getExtensionLocation(void) const;

	virtual void	addExtensionLocation(std::shared_ptr<UML::UseCases::ExtensionPoint> newExtensionLocation);
	virtual void	removeExtensionLocation(std::shared_ptr<UML::UseCases::ExtensionPoint> oldExtensionLocation);
	virtual void	clearExtensionLocation(void);

};

} // UseCases
} // UML

#endif // UML_USECASES_EXTEND
