///
/// @header UML::Actions::OpaqueAction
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
/// @class OpaqueAction
///
/// @description
///
/// An OpaqueAction is an Action whose functionality is not specified within UML.
///
/// Rule:  language_body_size
/// Description:
///	If the language attribute is not empty, then the size of the body and language lists must be the same.
/// Body:
///	language->notEmpty() implies (_'body'->size() = language->size())
///

#ifndef UML_ACTIONS_OPAQUEACTION
#define UML_ACTIONS_OPAQUEACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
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

class OpaqueAction :
  public virtual Action
{
protected:
	std::vector<std::string>	_body;
	///
	/// @var body
	/// @description
	/// Attribute body has the following properties:
	///   Ordered
	///
	/// Provides a textual specification of the functionality of the Action, in one or more languages other than UML.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_inputValue;
	///
	/// @var inputValue
	/// @description
	/// Attribute inputValue has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPins providing inputs to the OpaqueAction.
	///

	std::vector<std::string>	_language;
	///
	/// @var language
	/// @description
	/// Attribute language has the following properties:
	///   Ordered
	///
	/// If provided, a specification of the language used for each of the body Strings.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_outputValue;
	///
	/// @var outputValue
	/// @description
	/// Attribute outputValue has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPins on which the OpaqueAction provides outputs.
	///

public:
	OpaqueAction(void);
	///
	/// @var body
	/// @description
	/// Attribute body has the following properties:
	///   Ordered
	///
	/// Provides a textual specification of the functionality of the Action, in one or more languages other than UML.
	///
	virtual const std::vector<std::string> & 	getBody(void) const;

	virtual void	addBody(const std::string & newBody);
	virtual void	removeBody(const std::string & oldBody);
	virtual void	clearBody(void);

	///
	/// @var inputValue
	/// @description
	/// Attribute inputValue has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPins providing inputs to the OpaqueAction.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getInputValue(void) const;

	virtual void	addInputValue(std::shared_ptr<UML::Actions::InputPin> newInputValue);
	virtual void	removeInputValue(std::shared_ptr<UML::Actions::InputPin> oldInputValue);
	virtual void	clearInputValue(void);

	///
	/// @var language
	/// @description
	/// Attribute language has the following properties:
	///   Ordered
	///
	/// If provided, a specification of the language used for each of the body Strings.
	///
	virtual const std::vector<std::string> & 	getLanguage(void) const;

	virtual void	addLanguage(const std::string & newLanguage);
	virtual void	removeLanguage(const std::string & oldLanguage);
	virtual void	clearLanguage(void);

	///
	/// @var outputValue
	/// @description
	/// Attribute outputValue has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPins on which the OpaqueAction provides outputs.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getOutputValue(void) const;

	virtual void	addOutputValue(std::shared_ptr<UML::Actions::OutputPin> newOutputValue);
	virtual void	removeOutputValue(std::shared_ptr<UML::Actions::OutputPin> oldOutputValue);
	virtual void	clearOutputValue(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_OPAQUEACTION
