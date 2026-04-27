///
/// @header UML::InformationFlows::InformationItem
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
/// @class InformationItem
///
/// @description
///
/// InformationItems represent many kinds of information that can flow from sources to targets in very abstract ways.  They represent the kinds of information that may move within a system, but do not elaborate details of the transferred information.  Details of transferred information are the province of other Classifiers that may ultimately define InformationItems.  Consequently, InformationItems cannot be instantiated and do not themselves have features, generalizations, or associations. An important use of InformationItems is to represent information during early design stages, possibly before the detailed modeling decisions that will ultimately define them have been made. Another purpose of InformationItems is to abstract portions of complex models in less precise, but perhaps more general and communicable, ways. 
///
/// Rule:  sources_and_targets
/// Description:
///	The sources and targets of an information item (its related information flows) must designate subsets of the sources and targets of the representation information item, if any. The Classifiers that can realize an information item can only be of the following kind: Class, Interface, InformationItem, Signal, Component.
/// Body:
///	(self.represented->select(oclIsKindOf(InformationItem))->forAll(p |
///	  p.conveyingFlow.source->forAll(q | self.conveyingFlow.source->includes(q)) and
///	    p.conveyingFlow.target->forAll(q | self.conveyingFlow.target->includes(q)))) and
///	      (self.represented->forAll(oclIsKindOf(Class) or oclIsKindOf(Interface) or
///	        oclIsKindOf(InformationItem) or oclIsKindOf(Signal) or oclIsKindOf(Component)))
///
/// Rule:  has_no
/// Description:
///	An informationItem has no feature, no generalization, and no associations.
/// Body:
///	self.generalization->isEmpty() and self.feature->isEmpty()
///
/// Rule:  not_instantiable
/// Description:
///	It is not instantiable.
/// Body:
///	isAbstract
///

#ifndef UML_INFORMATIONFLOWS_INFORMATIONITEM
#define UML_INFORMATIONFLOWS_INFORMATIONITEM

#include <Classifier.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Classifier;
	}
}

namespace UML
{
namespace InformationFlows
{

class InformationItem :
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_represented;
	///
	/// @var represented
	/// @description
	/// Attribute represented has no special properties.
	///
	/// Determines the classifiers that will specify the structure and nature of the information. An information item represents all its represented classifiers.
	///

public:
	InformationItem(void);
	///
	/// @var represented
	/// @description
	/// Attribute represented has no special properties.
	///
	/// Determines the classifiers that will specify the structure and nature of the information. An information item represents all its represented classifiers.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getRepresented(void) const;

	virtual void	addRepresented(std::shared_ptr<UML::Classification::Classifier> newRepresented);
	virtual void	removeRepresented(std::shared_ptr<UML::Classification::Classifier> oldRepresented);
	virtual void	clearRepresented(void);

};

} // InformationFlows
} // UML

#endif // UML_INFORMATIONFLOWS_INFORMATIONITEM
