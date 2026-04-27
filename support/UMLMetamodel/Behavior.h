///
/// @header UML::CommonBehavior::Behavior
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
/// @class Behavior
///
/// @description
///
/// Behavior is a specification of how its context BehavioredClassifier changes state over time. This specification may be either a definition of possible behavior execution or emergent behavior, or a selective illustration of an interesting subset of possible executions. The latter form is typically used for capturing examples, such as a trace of a particular execution.
///
/// Rule:  most_one_behavior
/// Description:
///	There may be at most one Behavior for a given pairing of BehavioredClassifier (as owner of the Behavior) and BehavioralFeature (as specification of the Behavior).
/// Body:
///	specification <> null implies _'context'.ownedBehavior->select(specification=self.specification)->size() = 1
///
/// Rule:  parameters_match
/// Description:
///	If a Behavior has a specification BehavioralFeature, then it must have the same number of ownedParameters as its specification. The Behavior Parameters must also "match" the BehavioralParameter Parameters, but the exact requirements for this matching are not formalized.
/// Body:
///	specification <> null implies ownedParameter->size() = specification.ownedParameter->size()
///
/// Rule:  feature_of_context_classifier
/// Description:
///	The specification BehavioralFeature must be a feature (possibly inherited) of the context BehavioredClassifier of the Behavior.
/// Body:
///	_'context'.feature->includes(specification)
///

#ifndef UML_COMMONBEHAVIOR_BEHAVIOR
#define UML_COMMONBEHAVIOR_BEHAVIOR

#include <Class.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace SimpleClassifiers
	{
		class BehavioredClassifier;
	}
	namespace Classification
	{
		class Parameter;
		class ParameterSet;
		class BehavioralFeature;
	}
	namespace CommonStructure
	{
		class Constraint;
		class Element;
	}
	namespace CommonBehavior
	{
		class Behavior;
	}
}

namespace UML
{
namespace CommonBehavior
{

class Behavior :
  public virtual UML::StructuredClassifiers::Class
{
protected:
	mutable std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>	_context;
	///
	/// @var context
	/// @description
	/// Attribute context has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///   Derived
	///   Read Only
	///
	/// The BehavioredClassifier that is the context for the execution of the Behavior. A Behavior that is directly owned as a nestedClassifier does not have a context. Otherwise, to determine the context of a Behavior, find the first BehavioredClassifier reached by following the chain of owner relationships from the Behavior, if any. If there is such a BehavioredClassifier, then it is the context, unless it is itself a Behavior with a non-empty context, in which case that is also the context for the original Behavior. For example, following this algorithm, the context of an entry Behavior in a StateMachine is the BehavioredClassifier that owns the StateMachine. The features of the context BehavioredClassifier as well as the Elements visible to the context Classifier are visible to the Behavior.
	///

	bool	_isReentrant;
	///
	/// @var isReentrant
	/// @description
	/// Attribute isReentrant has no special properties.
	///
	/// Tells whether the Behavior can be invoked while it is still executing from a previous invocation.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Parameter>>	_ownedParameter;
	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// References a list of Parameters to the Behavior which describes the order and type of arguments that can be given when the Behavior is invoked and of the values which will be returned when the Behavior completes its execution.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::ParameterSet>>	_ownedParameterSet;
	///
	/// @var ownedParameterSet
	/// @description
	/// Attribute ownedParameterSet has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The ParameterSets owned by this Behavior.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_postcondition;
	///
	/// @var postcondition
	/// @description
	/// Attribute postcondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints specifying what is fulfilled after the execution of the Behavior is completed, if its precondition was fulfilled before its invocation.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_precondition;
	///
	/// @var precondition
	/// @description
	/// Attribute precondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints specifying what must be fulfilled before the Behavior is invoked.
	///

	mutable std::shared_ptr<UML::Classification::BehavioralFeature>	_specification;
	///
	/// @var specification
	/// @description
	/// Attribute specification has no special properties.
	///
	/// Designates a BehavioralFeature that the Behavior implements. The BehavioralFeature must be owned by the BehavioredClassifier that owns the Behavior or be inherited by it. The Parameters of the BehavioralFeature and the implementing Behavior must match. A Behavior does not need to have a specification, in which case it either is the classifierBehavior of a BehavioredClassifier or it can only be invoked by another Behavior of the Classifier.
	///

	mutable std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>	_redefinedBehavior;
	///
	/// @var redefinedBehavior
	/// @description
	/// Attribute redefinedBehavior has the following properties:
	///   Subsets attribute UML::Classification::Classifier::redefinedClassifier
	///
	/// References the Behavior that this Behavior redefines. A subtype of Behavior may redefine any other subtype of Behavior. If the Behavior implements a BehavioralFeature, it replaces the redefined Behavior. If the Behavior is a classifierBehavior, it extends the redefined Behavior.
	///

public:
	Behavior(void);
	///
	/// @var context
	/// @description
	/// Attribute context has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///   Derived
	///   Read Only
	///
	/// The BehavioredClassifier that is the context for the execution of the Behavior. A Behavior that is directly owned as a nestedClassifier does not have a context. Otherwise, to determine the context of a Behavior, find the first BehavioredClassifier reached by following the chain of owner relationships from the Behavior, if any. If there is such a BehavioredClassifier, then it is the context, unless it is itself a Behavior with a non-empty context, in which case that is also the context for the original Behavior. For example, following this algorithm, the context of an entry Behavior in a StateMachine is the BehavioredClassifier that owns the StateMachine. The features of the context BehavioredClassifier as well as the Elements visible to the context Classifier are visible to the Behavior.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> 	getContext(void) const;

protected:
	virtual void	setContext(std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> newContext);
	virtual void	clearContext(void);
public:
	///
	/// @var isReentrant
	/// @description
	/// Attribute isReentrant has no special properties.
	///
	/// Tells whether the Behavior can be invoked while it is still executing from a previous invocation.
	///
	virtual bool 	getIsReentrant(void) const;

	virtual void	setIsReentrant(bool newIsReentrant);
	virtual void	clearIsReentrant(void);

	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// References a list of Parameters to the Behavior which describes the order and type of arguments that can be given when the Behavior is invoked and of the values which will be returned when the Behavior completes its execution.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Parameter>> & 	getOwnedParameter(void) const;

	virtual void	addOwnedParameter(std::shared_ptr<UML::Classification::Parameter> newOwnedParameter);
	virtual void	removeOwnedParameter(std::shared_ptr<UML::Classification::Parameter> oldOwnedParameter);
	virtual void	clearOwnedParameter(void);

	///
	/// @var ownedParameterSet
	/// @description
	/// Attribute ownedParameterSet has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The ParameterSets owned by this Behavior.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::ParameterSet>> & 	getOwnedParameterSet(void) const;

	virtual void	addOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> newOwnedParameterSet);
	virtual void	removeOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> oldOwnedParameterSet);
	virtual void	clearOwnedParameterSet(void);

	///
	/// @var postcondition
	/// @description
	/// Attribute postcondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints specifying what is fulfilled after the execution of the Behavior is completed, if its precondition was fulfilled before its invocation.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getPostcondition(void) const;

	virtual void	addPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> newPostcondition);
	virtual void	removePostcondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPostcondition);
	virtual void	clearPostcondition(void);

	///
	/// @var precondition
	/// @description
	/// Attribute precondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints specifying what must be fulfilled before the Behavior is invoked.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getPrecondition(void) const;

	virtual void	addPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> newPrecondition);
	virtual void	removePrecondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPrecondition);
	virtual void	clearPrecondition(void);

	///
	/// @var specification
	/// @description
	/// Attribute specification has no special properties.
	///
	/// Designates a BehavioralFeature that the Behavior implements. The BehavioralFeature must be owned by the BehavioredClassifier that owns the Behavior or be inherited by it. The Parameters of the BehavioralFeature and the implementing Behavior must match. A Behavior does not need to have a specification, in which case it either is the classifierBehavior of a BehavioredClassifier or it can only be invoked by another Behavior of the Classifier.
	///
	virtual std::shared_ptr<UML::Classification::BehavioralFeature> 	getSpecification(void) const;

	virtual void	setSpecification(std::shared_ptr<UML::Classification::BehavioralFeature> newSpecification);
	virtual void	clearSpecification(void);

	///
	/// @var redefinedBehavior
	/// @description
	/// Attribute redefinedBehavior has the following properties:
	///   Subsets attribute UML::Classification::Classifier::redefinedClassifier
	///
	/// References the Behavior that this Behavior redefines. A subtype of Behavior may redefine any other subtype of Behavior. If the Behavior implements a BehavioralFeature, it replaces the redefined Behavior. If the Behavior is a classifierBehavior, it extends the redefined Behavior.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & 	getRedefinedBehavior(void) const;

	virtual void	addRedefinedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newRedefinedBehavior);
	virtual void	removeRedefinedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> oldRedefinedBehavior);
	virtual void	clearRedefinedBehavior(void);


	///
	/// @method context
	/// @return std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>
	/// @description
	///
	/// A Behavior that is directly owned as a nestedClassifier does not have a context. Otherwise, to determine the context of a Behavior, find the first BehavioredClassifier reached by following the chain of owner relationships from the Behavior, if any. If there is such a BehavioredClassifier, then it is the context, unless it is itself a Behavior with a non-empty context, in which case that is also the context for the original Behavior. 
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>	context(void);

	///
	/// @method behavioredClassifier
	/// @return std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>
	/// @param from : const std::shared_ptr<UML::CommonStructure::Element> &
	/// @description
	///
	/// The first BehavioredClassifier reached by following the chain of owner relationships from the Behavior, if any.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>	behavioredClassifier(const std::shared_ptr<UML::CommonStructure::Element> & from);

	///
	/// @method inputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// The in and inout ownedParameters of the Behavior.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	inputParameters(void);

	///
	/// @method outputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// The out, inout and return ownedParameters.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	outputParameters(void);
};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_BEHAVIOR
