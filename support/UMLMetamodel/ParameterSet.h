///
/// @header UML::Classification::ParameterSet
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
/// @class ParameterSet
///
/// @description
///
/// A ParameterSet designates alternative sets of inputs or outputs that a Behavior may use.
///
/// Rule:  same_parameterized_entity
/// Description:
///	The Parameters in a ParameterSet must all be inputs or all be outputs of the same parameterized entity, and the ParameterSet is owned by that entity.
/// Body:
///	parameter->forAll(p1, p2 | self.owner = p1.owner and self.owner = p2.owner and p1.direction = p2.direction)
///
/// Rule:  input
/// Description:
///	If a parameterized entity has input Parameters that are in a ParameterSet, then any inputs that are not in a ParameterSet must be streaming. Same for output Parameters.
/// Body:
///	((parameter->exists(direction = ParameterDirectionKind::_'in')) implies 
///	    behavioralFeature.ownedParameter->select(p | p.direction = ParameterDirectionKind::_'in' and p.parameterSet->isEmpty())->forAll(isStream))
///	    and
///	((parameter->exists(direction = ParameterDirectionKind::out)) implies 
///	    behavioralFeature.ownedParameter->select(p | p.direction = ParameterDirectionKind::out and p.parameterSet->isEmpty())->forAll(isStream))  
///
/// Rule:  two_parameter_sets
/// Description:
///	Two ParameterSets cannot have exactly the same set of Parameters.
/// Body:
///	parameter->forAll(parameterSet->forAll(s1, s2 | s1->size() = s2->size() implies s1.parameter->exists(p | not s2.parameter->includes(p))))
///

#ifndef UML_CLASSIFICATION_PARAMETERSET
#define UML_CLASSIFICATION_PARAMETERSET

#include <NamedElement.h>
#include <ClassificationEnumerations.h>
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
	namespace Classification
	{
		class Parameter;
	}
}

namespace UML
{
namespace Classification
{

class ParameterSet :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_condition;
	///
	/// @var condition
	/// @description
	/// Attribute condition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A constraint that should be satisfied for the owner of the Parameters in an input ParameterSet to start execution using the values provided for those Parameters, or the owner of the Parameters in an output ParameterSet to end execution providing the values for those Parameters, if all preconditions and conditions on input ParameterSets were satisfied.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Parameter>>	_parameter;
	///
	/// @var parameter
	/// @description
	/// Attribute parameter has no special properties.
	///
	/// Parameters in the ParameterSet.
	///

public:
	ParameterSet(void);
	///
	/// @var condition
	/// @description
	/// Attribute condition has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A constraint that should be satisfied for the owner of the Parameters in an input ParameterSet to start execution using the values provided for those Parameters, or the owner of the Parameters in an output ParameterSet to end execution providing the values for those Parameters, if all preconditions and conditions on input ParameterSets were satisfied.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getCondition(void) const;

	virtual void	addCondition(std::shared_ptr<UML::CommonStructure::Constraint> newCondition);
	virtual void	removeCondition(std::shared_ptr<UML::CommonStructure::Constraint> oldCondition);
	virtual void	clearCondition(void);

	///
	/// @var parameter
	/// @description
	/// Attribute parameter has no special properties.
	///
	/// Parameters in the ParameterSet.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Parameter>> & 	getParameter(void) const;

	virtual void	addParameter(std::shared_ptr<UML::Classification::Parameter> newParameter);
	virtual void	removeParameter(std::shared_ptr<UML::Classification::Parameter> oldParameter);
	virtual void	clearParameter(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_PARAMETERSET
