///
/// @header UML::SimpleClassifiers::Reception
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Reception
///
/// @description
///
/// A Reception is a declaration stating that a Classifier is prepared to react to the receipt of a Signal.
///
/// Rule:  same_name_as_signal
/// Description:
///	A Reception has the same name as its signal
/// Body:
///	name = signal.name
///
/// Rule:  same_structure_as_signal
/// Description:
///	A Reception's parameters match the ownedAttributes of its signal by name, type, and multiplicity
/// Body:
///	signal.ownedAttribute->size() = ownedParameter->size() and
///	Sequence{1..signal.ownedAttribute->size()}->forAll( i | 
///	    ownedParameter->at(i).direction = ParameterDirectionKind::_'in' and 
///	    ownedParameter->at(i).name = signal.ownedAttribute->at(i).name and
///	    ownedParameter->at(i).type = signal.ownedAttribute->at(i).type and
///	    ownedParameter->at(i).lowerBound() = signal.ownedAttribute->at(i).lowerBound() and
///	    ownedParameter->at(i).upperBound() = signal.ownedAttribute->at(i).upperBound()
///	)
///

#ifndef UML_SIMPLECLASSIFIERS_RECEPTION
#define UML_SIMPLECLASSIFIERS_RECEPTION

#include <BehavioralFeature.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace SimpleClassifiers
	{
		class Signal;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class Reception :
  public virtual UML::Classification::BehavioralFeature
{
protected:
	mutable std::shared_ptr<UML::SimpleClassifiers::Signal>	_signal;
	///
	/// @var signal
	/// @description
	/// Attribute signal has no special properties.
	///
	/// The Signal that this Reception handles.
	///

public:
	Reception(void);
	///
	/// @var signal
	/// @description
	/// Attribute signal has no special properties.
	///
	/// The Signal that this Reception handles.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Signal> 	getSignal(void) const;

	virtual void	setSignal(std::shared_ptr<UML::SimpleClassifiers::Signal> newSignal);
	virtual void	clearSignal(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_RECEPTION