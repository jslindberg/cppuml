///
/// @header UML::SimpleClassifiers::Signal
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Signal
///
/// @description
///
/// A Signal is a specification of a kind of communication between objects in which a reaction is asynchronously triggered in the receiver without a reply.
///

#ifndef UML_SIMPLECLASSIFIERS_SIGNAL
#define UML_SIMPLECLASSIFIERS_SIGNAL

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
		class Property;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class Signal :
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedAttribute;
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes owned by the Signal.
	///

public:
	Signal(void);
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes owned by the Signal.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedAttribute(void) const;

	virtual void	addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute);
	virtual void	removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute);
	virtual void	clearOwnedAttribute(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_SIGNAL