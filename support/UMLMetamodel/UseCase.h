///
/// @header UML::UseCases::UseCase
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
/// @class UseCase
///
/// @description
///
/// A UseCase specifies a set of actions performed by its subjects, which yields an observable result that is of value for one or more Actors or other stakeholders of each subject.
///
/// Rule:  binary_associations
/// Description:
///	UseCases can only be involved in binary Associations.
/// Body:
///	Association.allInstances()->forAll(a | a.memberEnd.type->includes(self) implies a.memberEnd->size() = 2)
///
/// Rule:  no_association_to_use_case
/// Description:
///	UseCases cannot have Associations to UseCases specifying the same subject.
/// Body:
///	Association.allInstances()->forAll(a | a.memberEnd.type->includes(self) implies 
///	   (
///	   let usecases: Set(UseCase) = a.memberEnd.type->select(oclIsKindOf(UseCase))->collect(oclAsType(UseCase))->asSet() in
///	   usecases->size() > 1 implies usecases->collect(subject)->size() > 1
///	   )
///	)
///
/// Rule:  cannot_include_self
/// Description:
///	A UseCase cannot include UseCases that directly or indirectly include it.
/// Body:
///	not allIncludedUseCases()->includes(self)
///
/// Rule:  must_have_name
/// Description:
///	A UseCase must have a name.
/// Body:
///	name -> notEmpty ()
///

#ifndef UML_USECASES_USECASE
#define UML_USECASES_USECASE

#include <BehavioredClassifier.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace UseCases
	{
		class Extend;
		class ExtensionPoint;
		class Include;
		class UseCase;
	}
	namespace Classification
	{
		class Classifier;
	}
}

namespace UML
{
namespace UseCases
{

class UseCase :
  public virtual UML::SimpleClassifiers::BehavioredClassifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::UseCases::Extend>>	_extend;
	///
	/// @var extend
	/// @description
	/// Attribute extend has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_source_directedRelationship
	///
	/// The Extend relationships owned by this UseCase.
	///

	mutable std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>	_extensionPoint;
	///
	/// @var extensionPoint
	/// @description
	/// Attribute extensionPoint has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The ExtensionPoints owned by this UseCase.
	///

	mutable std::vector<std::shared_ptr<UML::UseCases::Include>>	_include;
	///
	/// @var include
	/// @description
	/// Attribute include has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_source_directedRelationship
	///
	/// The Include relationships owned by this UseCase.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_subject;
	///
	/// @var subject
	/// @description
	/// Attribute subject has no special properties.
	///
	/// The subjects to which this UseCase applies. Each subject or its parts realize all the UseCases that apply to it.
	///

public:
	UseCase(void);
	///
	/// @var extend
	/// @description
	/// Attribute extend has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_source_directedRelationship
	///
	/// The Extend relationships owned by this UseCase.
	///
	virtual const std::vector<std::shared_ptr<UML::UseCases::Extend>> & 	getExtend(void) const;

	virtual void	addExtend(std::shared_ptr<UML::UseCases::Extend> newExtend);
	virtual void	removeExtend(std::shared_ptr<UML::UseCases::Extend> oldExtend);
	virtual void	clearExtend(void);

	///
	/// @var extensionPoint
	/// @description
	/// Attribute extensionPoint has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The ExtensionPoints owned by this UseCase.
	///
	virtual const std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>> & 	getExtensionPoint(void) const;

	virtual void	addExtensionPoint(std::shared_ptr<UML::UseCases::ExtensionPoint> newExtensionPoint);
	virtual void	removeExtensionPoint(std::shared_ptr<UML::UseCases::ExtensionPoint> oldExtensionPoint);
	virtual void	clearExtensionPoint(void);

	///
	/// @var include
	/// @description
	/// Attribute include has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_source_directedRelationship
	///
	/// The Include relationships owned by this UseCase.
	///
	virtual const std::vector<std::shared_ptr<UML::UseCases::Include>> & 	getInclude(void) const;

	virtual void	addInclude(std::shared_ptr<UML::UseCases::Include> newInclude);
	virtual void	removeInclude(std::shared_ptr<UML::UseCases::Include> oldInclude);
	virtual void	clearInclude(void);

	///
	/// @var subject
	/// @description
	/// Attribute subject has no special properties.
	///
	/// The subjects to which this UseCase applies. Each subject or its parts realize all the UseCases that apply to it.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getSubject(void) const;

	virtual void	addSubject(std::shared_ptr<UML::Classification::Classifier> newSubject);
	virtual void	removeSubject(std::shared_ptr<UML::Classification::Classifier> oldSubject);
	virtual void	clearSubject(void);


	///
	/// @method allIncludedUseCases
	/// @return std::vector<std::shared_ptr<UML::UseCases::UseCase>>
	/// @description
	///
	/// The query allIncludedUseCases() returns the transitive closure of all UseCases (directly or indirectly) included by this UseCase.
	///
	virtual std::vector<std::shared_ptr<UML::UseCases::UseCase>>	allIncludedUseCases(void);
};

} // UseCases
} // UML

#endif // UML_USECASES_USECASE
