///
/// @header UML::Activities::ExecutableNode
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
/// @class ExecutableNode
///
/// @description
///
/// An ExecutableNode is an abstract class for ActivityNodes whose execution may be controlled using ControlFlows and to which ExceptionHandlers may be attached.
///

#ifndef UML_ACTIVITIES_EXECUTABLENODE
#define UML_ACTIVITIES_EXECUTABLENODE

#include <ActivityNode.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ExceptionHandler;
	}
}

namespace UML
{
namespace Activities
{

class ExecutableNode :
  public virtual ActivityNode
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ExceptionHandler>>	_handler;
	///
	/// @var handler
	/// @description
	/// Attribute handler has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A set of ExceptionHandlers that are examined if an exception propagates out of the ExceptionNode.
	///

public:
	ExecutableNode(void);
	///
	/// @var handler
	/// @description
	/// Attribute handler has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A set of ExceptionHandlers that are examined if an exception propagates out of the ExceptionNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExceptionHandler>> & 	getHandler(void) const;

	virtual void	addHandler(std::shared_ptr<UML::Activities::ExceptionHandler> newHandler);
	virtual void	removeHandler(std::shared_ptr<UML::Activities::ExceptionHandler> oldHandler);
	virtual void	clearHandler(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_EXECUTABLENODE
