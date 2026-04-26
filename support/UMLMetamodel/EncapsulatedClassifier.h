///
/// @header UML::StructuredClassifiers::EncapsulatedClassifier
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class EncapsulatedClassifier
///
/// @description
///
/// An EncapsulatedClassifier may own Ports to specify typed interaction points.
///

#ifndef UML_STRUCTUREDCLASSIFIERS_ENCAPSULATEDCLASSIFIER
#define UML_STRUCTUREDCLASSIFIERS_ENCAPSULATEDCLASSIFIER

#include <StructuredClassifier.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class Port;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class EncapsulatedClassifier :
  public virtual StructuredClassifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>	_ownedPort;
	///
	/// @var ownedPort
	/// @description
	/// Attribute ownedPort has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::ownedAttribute
	///   Derived
	///   Read Only
	///
	/// The Ports owned by the EncapsulatedClassifier.
	///

public:
	EncapsulatedClassifier(void);
	///
	/// @var ownedPort
	/// @description
	/// Attribute ownedPort has the following properties:
	///   Subsets attribute UML::StructuredClassifiers::StructuredClassifier::ownedAttribute
	///   Derived
	///   Read Only
	///
	/// The Ports owned by the EncapsulatedClassifier.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & 	getOwnedPort(void) const;

protected:
	virtual void	addOwnedPort(std::shared_ptr<UML::StructuredClassifiers::Port> newOwnedPort);
	virtual void	removeOwnedPort(std::shared_ptr<UML::StructuredClassifiers::Port> oldOwnedPort);
	virtual void	clearOwnedPort(void);
public:

	///
	/// @method ownedPort
	/// @return std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>
	/// @description
	///
	/// Derivation for EncapsulatedClassifier::/ownedPort : Port
	///
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>	ownedPort(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_ENCAPSULATEDCLASSIFIER