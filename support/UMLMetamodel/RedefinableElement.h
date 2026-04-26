///
/// @header UML::Classification::RedefinableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class RedefinableElement
///
/// @description
///
/// A RedefinableElement is an element that, when defined in the context of a Classifier, can be redefined more specifically or differently in the context of another Classifier that specializes (directly or indirectly) the context Classifier.
///
/// Rule:  redefinition_consistent
/// Description:
///	A redefining element must be consistent with each redefined element.
/// Body:
///	redefinedElement->forAll(re | re.isConsistentWith(self))
///
/// Rule:  non_leaf_redefinition
/// Description:
///	A RedefinableElement can only redefine non-leaf RedefinableElements.
/// Body:
///	redefinedElement->forAll(re | not re.isLeaf)
///
/// Rule:  redefinition_context_valid
/// Description:
///	At least one of the redefinition contexts of the redefining element must be a specialization of at least one of the redefinition contexts for each redefined element.
/// Body:
///	redefinedElement->forAll(re | self.isRedefinitionContextValid(re))
///

#ifndef UML_CLASSIFICATION_REDEFINABLEELEMENT
#define UML_CLASSIFICATION_REDEFINABLEELEMENT

#include <NamedElement.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class RedefinableElement;
		class Classifier;
	}
}

namespace UML
{
namespace Classification
{

class RedefinableElement :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	bool	_isLeaf;
	///
	/// @var isLeaf
	/// @description
	/// Attribute isLeaf has no special properties.
	///
	/// Indicates whether it is possible to further redefine a RedefinableElement. If the value is true, then it is not possible to further redefine the RedefinableElement.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::RedefinableElement>>	_redefinedElement;
	///
	/// @var redefinedElement
	/// @description
	/// Attribute redefinedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The RedefinableElement that is being redefined by this element.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_redefinitionContext;
	///
	/// @var redefinitionContext
	/// @description
	/// Attribute redefinitionContext has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The contexts that this element may be redefined from.
	///

public:
	RedefinableElement(void);
	///
	/// @var isLeaf
	/// @description
	/// Attribute isLeaf has no special properties.
	///
	/// Indicates whether it is possible to further redefine a RedefinableElement. If the value is true, then it is not possible to further redefine the RedefinableElement.
	///
	virtual bool 	getIsLeaf(void) const;

	virtual void	setIsLeaf(bool newIsLeaf);
	virtual void	clearIsLeaf(void);

	///
	/// @var redefinedElement
	/// @description
	/// Attribute redefinedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The RedefinableElement that is being redefined by this element.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::RedefinableElement>> & 	getRedefinedElement(void) const;

protected:
	virtual void	addRedefinedElement(std::shared_ptr<UML::Classification::RedefinableElement> newRedefinedElement);
	virtual void	removeRedefinedElement(std::shared_ptr<UML::Classification::RedefinableElement> oldRedefinedElement);
	virtual void	clearRedefinedElement(void);
public:
	///
	/// @var redefinitionContext
	/// @description
	/// Attribute redefinitionContext has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The contexts that this element may be redefined from.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getRedefinitionContext(void) const;

protected:
	virtual void	addRedefinitionContext(std::shared_ptr<UML::Classification::Classifier> newRedefinitionContext);
	virtual void	removeRedefinitionContext(std::shared_ptr<UML::Classification::Classifier> oldRedefinitionContext);
	virtual void	clearRedefinitionContext(void);
public:

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith() specifies, for any two RedefinableElements in a context in which redefinition is possible, whether redefinition would be logically consistent. By default, this is false; this operation must be overridden for subclasses of RedefinableElement to define the consistency conditions.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method isRedefinitionContextValid
	/// @return bool
	/// @param redefinedElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isRedefinitionContextValid() specifies whether the redefinition contexts of this RedefinableElement are properly related to the redefinition contexts of the specified RedefinableElement to allow this element to redefine the other. By default at least one of the redefinition contexts of this element must be a specialization of at least one of the redefinition contexts of the specified element.
	///
	virtual bool	isRedefinitionContextValid(const std::shared_ptr<UML::Classification::RedefinableElement> & redefinedElement);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_REDEFINABLEELEMENT