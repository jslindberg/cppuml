///
/// @header UML::Actions::ReadIsClassifiedObjectAction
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
/// @class ReadIsClassifiedObjectAction
///
/// @description
///
/// A ReadIsClassifiedObjectAction is an Action that determines whether an object is classified by a given Classifier.
///
/// Rule:  no_type
/// Description:
///	The object InputPin has no type.
/// Body:
///	object.type = null
///
/// Rule:  multiplicity_of_output
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  boolean_result
/// Description:
///	The type of the result OutputPin is Boolean.
/// Body:
///	result.type = Boolean
///
/// Rule:  multiplicity_of_input
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///

#ifndef UML_ACTIONS_READISCLASSIFIEDOBJECTACTION
#define UML_ACTIONS_READISCLASSIFIEDOBJECTACTION

#include <Action.h>
#include <ActionsEnumerations.h>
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
	namespace Actions
	{
		class InputPin;
		class OutputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReadIsClassifiedObjectAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_classifier;
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier against which the classification of the input object is tested.
	///

	bool	_isDirect;
	///
	/// @var isDirect
	/// @description
	/// Attribute isDirect has no special properties.
	///
	/// Indicates whether the input object must be directly classified by the given Classifier or whether it may also be an instance of a specialization of the given Classifier.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that holds the object whose classification is to be tested.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin that holds the Boolean result of the test.
	///

public:
	ReadIsClassifiedObjectAction(void);
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier against which the classification of the input object is tested.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getClassifier(void) const;

	virtual void	setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier);
	virtual void	clearClassifier(void);

	///
	/// @var isDirect
	/// @description
	/// Attribute isDirect has no special properties.
	///
	/// Indicates whether the input object must be directly classified by the given Classifier or whether it may also be an instance of a specialization of the given Classifier.
	///
	virtual bool 	getIsDirect(void) const;

	virtual void	setIsDirect(bool newIsDirect);
	virtual void	clearIsDirect(void);

	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that holds the object whose classification is to be tested.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin that holds the Boolean result of the test.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_READISCLASSIFIEDOBJECTACTION
