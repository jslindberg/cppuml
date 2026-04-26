///
/// @header UML::Interactions::InteractionFragment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class InteractionFragment
///
/// @description
///
/// InteractionFragment is an abstract notion of the most general interaction unit. An InteractionFragment is a piece of an Interaction. Each InteractionFragment is conceptually like an Interaction by itself.
///

#ifndef UML_INTERACTIONS_INTERACTIONFRAGMENT
#define UML_INTERACTIONS_INTERACTIONFRAGMENT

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
		class Lifeline;
		class Interaction;
		class InteractionOperand;
		class GeneralOrdering;
	}
}

namespace UML
{
namespace Interactions
{

class InteractionFragment :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Interactions::Lifeline>>	_covered;
	///
	/// @var covered
	/// @description
	/// Attribute covered has no special properties.
	///
	/// References the Lifelines that the InteractionFragment involves.
	///

	mutable std::shared_ptr<UML::Interactions::Interaction>	_enclosingInteraction;
	///
	/// @var enclosingInteraction
	/// @description
	/// Attribute enclosingInteraction has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The Interaction enclosing this InteractionFragment.
	///

	mutable std::shared_ptr<UML::Interactions::InteractionOperand>	_enclosingOperand;
	///
	/// @var enclosingOperand
	/// @description
	/// Attribute enclosingOperand has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The operand enclosing this InteractionFragment (they may nest recursively).
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>	_generalOrdering;
	///
	/// @var generalOrdering
	/// @description
	/// Attribute generalOrdering has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The general ordering relationships contained in this fragment.
	///

public:
	InteractionFragment(void);
	///
	/// @var covered
	/// @description
	/// Attribute covered has no special properties.
	///
	/// References the Lifelines that the InteractionFragment involves.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Lifeline>> & 	getCovered(void) const;

	virtual void	addCovered(std::shared_ptr<UML::Interactions::Lifeline> newCovered);
	virtual void	removeCovered(std::shared_ptr<UML::Interactions::Lifeline> oldCovered);
	virtual void	clearCovered(void);

	///
	/// @var enclosingInteraction
	/// @description
	/// Attribute enclosingInteraction has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The Interaction enclosing this InteractionFragment.
	///
	virtual std::shared_ptr<UML::Interactions::Interaction> 	getEnclosingInteraction(void) const;

	virtual void	setEnclosingInteraction(std::shared_ptr<UML::Interactions::Interaction> newEnclosingInteraction);
	virtual void	clearEnclosingInteraction(void);

	///
	/// @var enclosingOperand
	/// @description
	/// Attribute enclosingOperand has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The operand enclosing this InteractionFragment (they may nest recursively).
	///
	virtual std::shared_ptr<UML::Interactions::InteractionOperand> 	getEnclosingOperand(void) const;

	virtual void	setEnclosingOperand(std::shared_ptr<UML::Interactions::InteractionOperand> newEnclosingOperand);
	virtual void	clearEnclosingOperand(void);

	///
	/// @var generalOrdering
	/// @description
	/// Attribute generalOrdering has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The general ordering relationships contained in this fragment.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>> & 	getGeneralOrdering(void) const;

	virtual void	addGeneralOrdering(std::shared_ptr<UML::Interactions::GeneralOrdering> newGeneralOrdering);
	virtual void	removeGeneralOrdering(std::shared_ptr<UML::Interactions::GeneralOrdering> oldGeneralOrdering);
	virtual void	clearGeneralOrdering(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_INTERACTIONFRAGMENT