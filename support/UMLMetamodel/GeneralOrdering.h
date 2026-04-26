///
/// @header UML::Interactions::GeneralOrdering
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class GeneralOrdering
///
/// @description
///
/// A GeneralOrdering represents a binary relation between two OccurrenceSpecifications, to describe that one OccurrenceSpecification must occur before the other in a valid trace. This mechanism provides the ability to define partial orders of OccurrenceSpecifications that may otherwise not have a specified order.
///
/// Rule:  irreflexive_transitive_closure
/// Description:
///	An occurrence specification must not be ordered relative to itself through a series of general orderings. (In other words, the transitive closure of the general orderings is irreflexive.)
/// Body:
///	after->closure(toAfter.after)->excludes(before)
///

#ifndef UML_INTERACTIONS_GENERALORDERING
#define UML_INTERACTIONS_GENERALORDERING

#include <NamedElement.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Interactions
	{
		class OccurrenceSpecification;
	}
}

namespace UML
{
namespace Interactions
{

class GeneralOrdering :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::shared_ptr<UML::Interactions::OccurrenceSpecification>	_after;
	///
	/// @var after
	/// @description
	/// Attribute after has no special properties.
	///
	/// The OccurrenceSpecification referenced comes after the OccurrenceSpecification referenced by before.
	///

	mutable std::shared_ptr<UML::Interactions::OccurrenceSpecification>	_before;
	///
	/// @var before
	/// @description
	/// Attribute before has no special properties.
	///
	/// The OccurrenceSpecification referenced comes before the OccurrenceSpecification referenced by after.
	///

public:
	GeneralOrdering(void);
	///
	/// @var after
	/// @description
	/// Attribute after has no special properties.
	///
	/// The OccurrenceSpecification referenced comes after the OccurrenceSpecification referenced by before.
	///
	virtual std::shared_ptr<UML::Interactions::OccurrenceSpecification> 	getAfter(void) const;

	virtual void	setAfter(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newAfter);
	virtual void	clearAfter(void);

	///
	/// @var before
	/// @description
	/// Attribute before has no special properties.
	///
	/// The OccurrenceSpecification referenced comes before the OccurrenceSpecification referenced by after.
	///
	virtual std::shared_ptr<UML::Interactions::OccurrenceSpecification> 	getBefore(void) const;

	virtual void	setBefore(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newBefore);
	virtual void	clearBefore(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_GENERALORDERING