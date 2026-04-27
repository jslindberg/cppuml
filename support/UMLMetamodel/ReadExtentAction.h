///
/// @header UML::Actions::ReadExtentAction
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
/// @class ReadExtentAction
///
/// @description
///
/// A ReadExtentAction is an Action that retrieves the current instances of a Classifier.
///
/// Rule:  type_is_classifier
/// Description:
///	The type of the result OutputPin is the classifier.
/// Body:
///	result.type = classifier
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin is 0..*.
/// Body:
///	result.is(0,*)
///

#ifndef UML_ACTIONS_READEXTENTACTION
#define UML_ACTIONS_READEXTENTACTION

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
		class OutputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReadExtentAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_classifier;
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier whose instances are to be retrieved.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the Classifier instances are placed.
	///

public:
	ReadExtentAction(void);
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier whose instances are to be retrieved.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getClassifier(void) const;

	virtual void	setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier);
	virtual void	clearClassifier(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the Classifier instances are placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_READEXTENTACTION
