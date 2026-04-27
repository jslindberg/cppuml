///
/// @header UML::Interactions::Continuation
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
/// @class Continuation
///
/// @description
///
/// A Continuation is a syntactic way to define continuations of different branches of an alternative CombinedFragment. Continuations are intuitively similar to labels representing intermediate points in a flow of control.
///
/// Rule:  first_or_last_interaction_fragment
/// Description:
///	Continuations always occur as the very first InteractionFragment or the very last InteractionFragment of the enclosing InteractionOperand.
/// Body:
///	 enclosingOperand->notEmpty() and 
///	 let peerFragments : OrderedSet(InteractionFragment) =  enclosingOperand.fragment in 
///	   ( peerFragments->notEmpty() and 
///	   ((peerFragments->first() = self) or  (peerFragments->last() = self)))
///
/// Rule:  same_name
/// Description:
///	Across all Interaction instances having the same context value, every Lifeline instance covered by a Continuation (self) must be common with one covered Lifeline instance of all other Continuation instances with the same name as self, and every Lifeline instance covered by a Continuation instance with the same name as self must be common with one covered Lifeline instance of self. Lifeline instances are common if they have the same selector and represents associationEnd values.
/// Body:
///	enclosingOperand.combinedFragment->notEmpty() and
///	let parentInteraction : Set(Interaction) = 
///	enclosingOperand.combinedFragment->closure(enclosingOperand.combinedFragment)->
///	collect(enclosingInteraction).oclAsType(Interaction)->asSet()
///	in 
///	(parentInteraction->size() = 1) 
///	and let peerInteractions : Set(Interaction) =
///	 (parentInteraction->union(parentInteraction->collect(_'context')->collect(behavior)->
///	 select(oclIsKindOf(Interaction)).oclAsType(Interaction)->asSet())->asSet()) in
///	 (peerInteractions->notEmpty()) and 
///	  let combinedFragments1 : Set(CombinedFragment) = peerInteractions.fragment->
///	 select(oclIsKindOf(CombinedFragment)).oclAsType(CombinedFragment)->asSet() in
///	   combinedFragments1->notEmpty() and  combinedFragments1->closure(operand.fragment->
///	   select(oclIsKindOf(CombinedFragment)).oclAsType(CombinedFragment))->asSet().operand.fragment->
///	   select(oclIsKindOf(Continuation)).oclAsType(Continuation)->asSet()->
///	   forAll(c : Continuation |  (c.name = self.name) implies 
///	  (c.covered->asSet()->forAll(cl : Lifeline | --  cl must be common to one lifeline covered by self
///	  self.covered->asSet()->
///	  select(represents = cl.represents and selector = cl.selector)->asSet()->size()=1))
///	   and
///	 (self.covered->asSet()->forAll(cl : Lifeline | --  cl must be common to one lifeline covered by c
///	 c.covered->asSet()->
///	  select(represents = cl.represents and selector = cl.selector)->asSet()->size()=1))
///	  )
///
/// Rule:  global
/// Description:
///	Continuations are always global in the enclosing InteractionFragment e.g., it always covers all Lifelines covered by the enclosing InteractionOperator.
/// Body:
///	enclosingOperand->notEmpty() and
///	  let operandLifelines : Set(Lifeline) =  enclosingOperand.covered in 
///	    (operandLifelines->notEmpty() and 
///	    operandLifelines->forAll(ol :Lifeline |self.covered->includes(ol)))
///

#ifndef UML_INTERACTIONS_CONTINUATION
#define UML_INTERACTIONS_CONTINUATION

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

class Continuation :
  public virtual InteractionFragment
{
protected:
	bool	_setting;
	///
	/// @var setting
	/// @description
	/// Attribute setting has no special properties.
	///
	/// True: when the Continuation is at the end of the enclosing InteractionFragment and False when it is in the beginning.
	///

public:
	Continuation(void);
	///
	/// @var setting
	/// @description
	/// Attribute setting has no special properties.
	///
	/// True: when the Continuation is at the end of the enclosing InteractionFragment and False when it is in the beginning.
	///
	virtual bool 	getSetting(void) const;

	virtual void	setSetting(bool newSetting);
	virtual void	clearSetting(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_CONTINUATION
