///
/// @header UML::Classification::BehavioralFeature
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
/// @class BehavioralFeature
///
/// @description
///
/// A BehavioralFeature is a feature of a Classifier that specifies an aspect of the behavior of its instances.  A BehavioralFeature is implemented (realized) by a Behavior. A BehavioralFeature specifies that a Classifier will respond to a designated request by invoking its implementing method.
///
/// Rule:  abstract_no_method
/// Description:
///	When isAbstract is true there are no methods.
/// Body:
///	isAbstract implies method->isEmpty()
///

#ifndef UML_CLASSIFICATION_BEHAVIORALFEATURE
#define UML_CLASSIFICATION_BEHAVIORALFEATURE

#include <Feature.h>
#include <Namespace.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Behavior;
	}
	namespace Classification
	{
		class Parameter;
		class ParameterSet;
	}
	namespace CommonStructure
	{
		class Type;
		class NamedElement;
		class Namespace;
	}
}

namespace UML
{
namespace Classification
{

class BehavioralFeature :
  public virtual Feature,
  public virtual UML::CommonStructure::Namespace
{
protected:
	CallConcurrencyKind	_concurrency;
	///
	/// @var concurrency
	/// @description
	/// Attribute concurrency has no special properties.
	///
	/// Specifies the semantics of concurrent calls to the same passive instance (i.e., an instance originating from a Class with isActive being false). Active instances control access to their own BehavioralFeatures.
	///

	bool	_isAbstract;
	///
	/// @var isAbstract
	/// @description
	/// Attribute isAbstract has no special properties.
	///
	/// If true, then the BehavioralFeature does not have an implementation, and one must be supplied by a more specific Classifier. If false, the BehavioralFeature must have an implementation in the Classifier or one must be inherited.
	///

	mutable std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>	_method;
	///
	/// @var method
	/// @description
	/// Attribute method has no special properties.
	///
	/// A Behavior that implements the BehavioralFeature. There may be at most one Behavior for a particular pairing of a Classifier (as owner of the Behavior) and a BehavioralFeature (as specification of the Behavior).
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Parameter>>	_ownedParameter;
	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The ordered set of formal Parameters of this BehavioralFeature.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::ParameterSet>>	_ownedParameterSet;
	///
	/// @var ownedParameterSet
	/// @description
	/// Attribute ownedParameterSet has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The ParameterSets owned by this BehavioralFeature.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Type>>	_raisedException;
	///
	/// @var raisedException
	/// @description
	/// Attribute raisedException has no special properties.
	///
	/// The Types representing exceptions that may be raised during an invocation of this BehavioralFeature.
	///

public:
	BehavioralFeature(void);
	///
	/// @var concurrency
	/// @description
	/// Attribute concurrency has no special properties.
	///
	/// Specifies the semantics of concurrent calls to the same passive instance (i.e., an instance originating from a Class with isActive being false). Active instances control access to their own BehavioralFeatures.
	///
	virtual CallConcurrencyKind 	getConcurrency(void) const;

	virtual void	setConcurrency(CallConcurrencyKind newConcurrency);

	///
	/// @var isAbstract
	/// @description
	/// Attribute isAbstract has no special properties.
	///
	/// If true, then the BehavioralFeature does not have an implementation, and one must be supplied by a more specific Classifier. If false, the BehavioralFeature must have an implementation in the Classifier or one must be inherited.
	///
	virtual bool 	getIsAbstract(void) const;

	virtual void	setIsAbstract(bool newIsAbstract);
	virtual void	clearIsAbstract(void);

	///
	/// @var method
	/// @description
	/// Attribute method has no special properties.
	///
	/// A Behavior that implements the BehavioralFeature. There may be at most one Behavior for a particular pairing of a Classifier (as owner of the Behavior) and a BehavioralFeature (as specification of the Behavior).
	///
	virtual const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & 	getMethod(void) const;

	virtual void	addMethod(std::shared_ptr<UML::CommonBehavior::Behavior> newMethod);
	virtual void	removeMethod(std::shared_ptr<UML::CommonBehavior::Behavior> oldMethod);
	virtual void	clearMethod(void);

	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The ordered set of formal Parameters of this BehavioralFeature.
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
	/// The ParameterSets owned by this BehavioralFeature.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::ParameterSet>> & 	getOwnedParameterSet(void) const;

	virtual void	addOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> newOwnedParameterSet);
	virtual void	removeOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> oldOwnedParameterSet);
	virtual void	clearOwnedParameterSet(void);

	///
	/// @var raisedException
	/// @description
	/// Attribute raisedException has no special properties.
	///
	/// The Types representing exceptions that may be raised during an invocation of this BehavioralFeature.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & 	getRaisedException(void) const;

	virtual void	addRaisedException(std::shared_ptr<UML::CommonStructure::Type> newRaisedException);
	virtual void	removeRaisedException(std::shared_ptr<UML::CommonStructure::Type> oldRaisedException);
	virtual void	clearRaisedException(void);


	///
	/// @method isDistinguishableFrom
	/// @return bool
	/// @param n : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @param ns : const std::shared_ptr<UML::CommonStructure::Namespace> &
	/// @description
	///
	/// The query isDistinguishableFrom() determines whether two BehavioralFeatures may coexist in the same Namespace. It specifies that they must have different signatures.
	///
	virtual bool	isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns);

	///
	/// @method inputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// The ownedParameters with direction in and inout.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	inputParameters(void);

	///
	/// @method outputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// The ownedParameters with direction out, inout, or return.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	outputParameters(void);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_BEHAVIORALFEATURE
