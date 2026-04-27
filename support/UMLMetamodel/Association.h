///
/// @header UML::StructuredClassifiers::Association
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
/// @class Association
///
/// @description
///
/// A link is a tuple of values that refer to typed objects.  An Association classifies a set of links, each of which is an instance of the Association.  Each value in the link refers to an instance of the type of the corresponding end of the Association.
/// 
///
/// Rule:  specialized_end_number
/// Description:
///	An Association specializing another Association has the same number of ends as the other Association.
/// Body:
///	parents()->select(oclIsKindOf(Association)).oclAsType(Association)->forAll(p | p.memberEnd->size() = self.memberEnd->size())
///
/// Rule:  specialized_end_types
/// Description:
///	When an Association specializes another Association, every end of the specific Association corresponds to an end of the general Association, and the specific end reaches the same type or a subtype of the corresponding general end.
/// Body:
///	Sequence{1..memberEnd->size()}->
///		forAll(i | general->select(oclIsKindOf(Association)).oclAsType(Association)->
///			forAll(ga | self.memberEnd->at(i).type.conformsTo(ga.memberEnd->at(i).type)))
///
/// Rule:  binary_associations
/// Description:
///	Only binary Associations can be aggregations.
/// Body:
///	memberEnd->exists(aggregation <> AggregationKind::none) implies (memberEnd->size() = 2 and memberEnd->exists(aggregation = AggregationKind::none))
///
/// Rule:  association_ends
/// Description:
///	Ends of Associations with more than two ends must be owned by the Association itself.
/// Body:
///	memberEnd->size() > 2 implies ownedEnd->includesAll(memberEnd)
///
/// Rule:  ends_must_be_typed
/// Body:
///	memberEnd->forAll(type->notEmpty())
///

#ifndef UML_STRUCTUREDCLASSIFIERS_ASSOCIATION
#define UML_STRUCTUREDCLASSIFIERS_ASSOCIATION

#include <Relationship.h>
#include <Classifier.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Type;
	}
	namespace Classification
	{
		class Property;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class Association :
  public virtual UML::CommonStructure::Relationship,
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Type>>	_endType;
	///
	/// @var endType
	/// @description
	/// Attribute endType has the following properties:
	///   Subsets attribute UML::CommonStructure::Relationship::relatedElement
	///   Derived
	///   Read Only
	///
	/// The Classifiers that are used as types of the ends of the Association.
	///

	bool	_isDerived;
	///
	/// @var isDerived
	/// @description
	/// Attribute isDerived has no special properties.
	///
	/// Specifies whether the Association is derived from other model elements such as other Associations.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_memberEnd;
	///
	/// @var memberEnd
	/// @description
	/// Attribute memberEnd has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Ordered
	///
	/// Each end represents participation of instances of the Classifier connected to the end in links of the Association.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_navigableOwnedEnd;
	///
	/// @var navigableOwnedEnd
	/// @description
	/// Attribute navigableOwnedEnd has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::Association::ownedEnd
	///
	/// The navigable ends that are owned by the Association itself.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedEnd;
	///
	/// @var ownedEnd
	/// @description
	/// Attribute ownedEnd has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::Association::memberEnd
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The ends that are owned by the Association itself.
	///

public:
	Association(void);
	///
	/// @var endType
	/// @description
	/// Attribute endType has the following properties:
	///   Subsets attribute UML::CommonStructure::Relationship::relatedElement
	///   Derived
	///   Read Only
	///
	/// The Classifiers that are used as types of the ends of the Association.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & 	getEndType(void) const;

protected:
	virtual void	addEndType(std::shared_ptr<UML::CommonStructure::Type> newEndType);
	virtual void	removeEndType(std::shared_ptr<UML::CommonStructure::Type> oldEndType);
	virtual void	clearEndType(void);
public:
	///
	/// @var isDerived
	/// @description
	/// Attribute isDerived has no special properties.
	///
	/// Specifies whether the Association is derived from other model elements such as other Associations.
	///
	virtual bool 	getIsDerived(void) const;

	virtual void	setIsDerived(bool newIsDerived);
	virtual void	clearIsDerived(void);

	///
	/// @var memberEnd
	/// @description
	/// Attribute memberEnd has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Ordered
	///
	/// Each end represents participation of instances of the Classifier connected to the end in links of the Association.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getMemberEnd(void) const;

	virtual void	addMemberEnd(std::shared_ptr<UML::Classification::Property> newMemberEnd);
	virtual void	removeMemberEnd(std::shared_ptr<UML::Classification::Property> oldMemberEnd);
	virtual void	clearMemberEnd(void);

	///
	/// @var navigableOwnedEnd
	/// @description
	/// Attribute navigableOwnedEnd has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::Association::ownedEnd
	///
	/// The navigable ends that are owned by the Association itself.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getNavigableOwnedEnd(void) const;

	virtual void	addNavigableOwnedEnd(std::shared_ptr<UML::Classification::Property> newNavigableOwnedEnd);
	virtual void	removeNavigableOwnedEnd(std::shared_ptr<UML::Classification::Property> oldNavigableOwnedEnd);
	virtual void	clearNavigableOwnedEnd(void);

	///
	/// @var ownedEnd
	/// @description
	/// Attribute ownedEnd has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::Association::memberEnd
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The ends that are owned by the Association itself.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedEnd(void) const;

	virtual void	addOwnedEnd(std::shared_ptr<UML::Classification::Property> newOwnedEnd);
	virtual void	removeOwnedEnd(std::shared_ptr<UML::Classification::Property> oldOwnedEnd);
	virtual void	clearOwnedEnd(void);


	///
	/// @method endType
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::Type>>
	/// @description
	///
	/// endType is derived from the types of the member ends.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Type>>	endType(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_ASSOCIATION
