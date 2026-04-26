///
/// @header UML::Activities::Variable
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Variable
///
/// @description
///
/// A Variable is a ConnectableElement that may store values during the execution of an Activity. Reading and writing the values of a Variable provides an alternative means for passing data than the use of ObjectFlows. A Variable may be owned directly by an Activity, in which case it is accessible from anywhere within that activity, or it may be owned by a StructuredActivityNode, in which case it is only accessible within that node.
///

#include <Variable.h>

#include <Activity.h>
#include <StructuredActivityNode.h>
#include <Action.h>

UML::Activities::Variable::Variable(void)
{
}

std::shared_ptr<UML::Activities::Activity> UML::Activities::Variable::getActivityScope(void) const
{
	return _activityScope;
}

void UML::Activities::Variable::setActivityScope(std::shared_ptr<UML::Activities::Activity> newActivityScope)
{
	_activityScope	= newActivityScope;

	setNamespaceKW(newActivityScope);
}

void UML::Activities::Variable::clearActivityScope(void)
{
	clearNamespaceKW();

	_activityScope.reset();
}

std::shared_ptr<UML::Actions::StructuredActivityNode> UML::Activities::Variable::getScope(void) const
{
	return _scope;
}

void UML::Activities::Variable::setScope(std::shared_ptr<UML::Actions::StructuredActivityNode> newScope)
{
	_scope	= newScope;

	setNamespaceKW(newScope);
}

void UML::Activities::Variable::clearScope(void)
{
	clearNamespaceKW();

	_scope.reset();
}

bool UML::Activities::Variable::isAccessibleBy(const std::shared_ptr<UML::Actions::Action> & a)
{
	//
	// Behavior:
	//	result = (if scope<>null then scope.allOwnedNodes()->includes(a)
	//	  else a.containingActivity()=activityScope
	//	  endif)
	//
	return 0;
}
