///
/// @header UML::Activities::ActivityParameterNode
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
/// @class ActivityParameterNode
///
/// @description
///
/// An ActivityParameterNode is an ObjectNode for accepting values from the input Parameters or providing values to the output Parameters of an Activity.
///
/// Rule:  no_outgoing_edges
/// Description:
///	An ActivityParameterNode with no outgoing ActivityEdges and one or more incoming ActivityEdges must have a parameter with direction out, inout, or return.
/// Body:
///	(incoming->notEmpty() and outgoing->isEmpty()) implies 
///		(parameter.direction = ParameterDirectionKind::out or 
///		 parameter.direction = ParameterDirectionKind::inout or 
///		 parameter.direction = ParameterDirectionKind::return)
///
/// Rule:  has_parameters
/// Description:
///	The parameter of an ActivityParameterNode must be from the containing Activity.
/// Body:
///	activity.ownedParameter->includes(parameter)
///
/// Rule:  same_type
/// Description:
///	The type of an ActivityParameterNode is the same as the type of its parameter.
/// Body:
///	type = parameter.type
///
/// Rule:  no_incoming_edges
/// Description:
///	An ActivityParameterNode with no incoming ActivityEdges and one or more outgoing ActivityEdges must have a parameter with direction in or inout.
/// Body:
///	(outgoing->notEmpty() and incoming->isEmpty()) implies 
///		(parameter.direction = ParameterDirectionKind::_'in' or 
///		 parameter.direction = ParameterDirectionKind::inout)
///
/// Rule:  no_edges
/// Description:
///	An ActivityParameterNode may have all incoming ActivityEdges or all outgoing ActivityEdges, but it must not have both incoming and outgoing ActivityEdges.
/// Body:
///	incoming->isEmpty() or outgoing->isEmpty()
///

#ifndef UML_ACTIVITIES_ACTIVITYPARAMETERNODE
#define UML_ACTIVITIES_ACTIVITYPARAMETERNODE

#include <ObjectNode.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Parameter;
	}
}

namespace UML
{
namespace Activities
{

class ActivityParameterNode :
  public virtual ObjectNode
{
protected:
	mutable std::shared_ptr<UML::Classification::Parameter>	_parameter;
	///
	/// @var parameter
	/// @description
	/// Attribute parameter has no special properties.
	///
	/// The Parameter for which the ActivityParameterNode will be accepting or providing values.
	///

public:
	ActivityParameterNode(void);
	///
	/// @var parameter
	/// @description
	/// Attribute parameter has no special properties.
	///
	/// The Parameter for which the ActivityParameterNode will be accepting or providing values.
	///
	virtual std::shared_ptr<UML::Classification::Parameter> 	getParameter(void) const;

	virtual void	setParameter(std::shared_ptr<UML::Classification::Parameter> newParameter);
	virtual void	clearParameter(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYPARAMETERNODE
