///
/// @header UML::Interactions::OccurrenceSpecification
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
/// @class OccurrenceSpecification
///
/// @description
///
/// An OccurrenceSpecification is the basic semantic unit of Interactions. The sequences of occurrences specified by them are the meanings of Interactions.
///

#ifndef UML_INTERACTIONS_OCCURRENCESPECIFICATION
#define UML_INTERACTIONS_OCCURRENCESPECIFICATION

#include <InteractionFragment.h>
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
		class Lifeline;
		class GeneralOrdering;
	}
}

namespace UML
{
namespace Interactions
{

class OccurrenceSpecification :
  public virtual InteractionFragment
{
protected:
	mutable std::shared_ptr<UML::Interactions::Lifeline>	_covered;
	///
	/// @var covered
	/// @description
	/// Attribute covered has the following properties:
	///   Redefines attribute UML::Interactions::InteractionFragment::_covered
	///
	/// References the Lifeline on which the OccurrenceSpecification appears.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>	_toAfter;
	///
	/// @var toAfter
	/// @description
	/// Attribute toAfter has no special properties.
	///
	/// References the GeneralOrderings that specify EventOcurrences that must occur after this OccurrenceSpecification.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>	_toBefore;
	///
	/// @var toBefore
	/// @description
	/// Attribute toBefore has no special properties.
	///
	/// References the GeneralOrderings that specify EventOcurrences that must occur before this OccurrenceSpecification.
	///

public:
	OccurrenceSpecification(void);
	///
	/// @var covered
	/// @description
	/// Attribute covered has the following properties:
	///   Redefines attribute UML::Interactions::InteractionFragment::_covered
	///
	/// References the Lifeline on which the OccurrenceSpecification appears.
	///
	virtual std::shared_ptr<UML::Interactions::Lifeline> 	getCoveredRedefined(void) const;

	virtual void	setCoveredRedefined(std::shared_ptr<UML::Interactions::Lifeline> newCovered);
	virtual void	clearCoveredRedefined(void);

	///
	/// @var toAfter
	/// @description
	/// Attribute toAfter has no special properties.
	///
	/// References the GeneralOrderings that specify EventOcurrences that must occur after this OccurrenceSpecification.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>> & 	getToAfter(void) const;

	virtual void	addToAfter(std::shared_ptr<UML::Interactions::GeneralOrdering> newToAfter);
	virtual void	removeToAfter(std::shared_ptr<UML::Interactions::GeneralOrdering> oldToAfter);
	virtual void	clearToAfter(void);

	///
	/// @var toBefore
	/// @description
	/// Attribute toBefore has no special properties.
	///
	/// References the GeneralOrderings that specify EventOcurrences that must occur before this OccurrenceSpecification.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>> & 	getToBefore(void) const;

	virtual void	addToBefore(std::shared_ptr<UML::Interactions::GeneralOrdering> newToBefore);
	virtual void	removeToBefore(std::shared_ptr<UML::Interactions::GeneralOrdering> oldToBefore);
	virtual void	clearToBefore(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_OCCURRENCESPECIFICATION
