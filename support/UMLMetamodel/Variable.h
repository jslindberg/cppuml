///
/// @header UML::Activities::Variable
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
/// @class Variable
///
/// @description
///
/// A Variable is a ConnectableElement that may store values during the execution of an Activity. Reading and writing the values of a Variable provides an alternative means for passing data than the use of ObjectFlows. A Variable may be owned directly by an Activity, in which case it is accessible from anywhere within that activity, or it may be owned by a StructuredActivityNode, in which case it is only accessible within that node.
///

#ifndef UML_ACTIVITIES_VARIABLE
#define UML_ACTIVITIES_VARIABLE

#include <ConnectableElement.h>
#include <MultiplicityElement.h>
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
		class Activity;
	}
	namespace Actions
	{
		class StructuredActivityNode;
		class Action;
	}
}

namespace UML
{
namespace Activities
{

class Variable :
  public virtual UML::StructuredClassifiers::ConnectableElement,
  public virtual UML::CommonStructure::MultiplicityElement
{
protected:
	mutable std::shared_ptr<UML::Activities::Activity>	_activityScope;
	///
	/// @var activityScope
	/// @description
	/// Attribute activityScope has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// An Activity that owns the Variable.
	///

	mutable std::shared_ptr<UML::Actions::StructuredActivityNode>	_scope;
	///
	/// @var scope
	/// @description
	/// Attribute scope has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// A StructuredActivityNode that owns the Variable.
	///

public:
	Variable(void);
	///
	/// @var activityScope
	/// @description
	/// Attribute activityScope has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// An Activity that owns the Variable.
	///
	virtual std::shared_ptr<UML::Activities::Activity> 	getActivityScope(void) const;

	virtual void	setActivityScope(std::shared_ptr<UML::Activities::Activity> newActivityScope);
	virtual void	clearActivityScope(void);

	///
	/// @var scope
	/// @description
	/// Attribute scope has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// A StructuredActivityNode that owns the Variable.
	///
	virtual std::shared_ptr<UML::Actions::StructuredActivityNode> 	getScope(void) const;

	virtual void	setScope(std::shared_ptr<UML::Actions::StructuredActivityNode> newScope);
	virtual void	clearScope(void);


	///
	/// @method isAccessibleBy
	/// @return bool
	/// @param a : const std::shared_ptr<UML::Actions::Action> &
	/// @description
	///
	/// A Variable is accessible by Actions within its scope (the Activity or StructuredActivityNode that owns it).
	///
	virtual bool	isAccessibleBy(const std::shared_ptr<UML::Actions::Action> & a);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_VARIABLE
