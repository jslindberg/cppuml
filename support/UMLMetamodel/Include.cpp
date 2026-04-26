///
/// @header UML::UseCases::Include
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Include
///
/// @description
///
/// An Include relationship specifies that a UseCase contains the behavior defined in another UseCase.
///

#include <Include.h>

#include <UseCase.h>

UML::UseCases::Include::Include(void)
{
}

std::shared_ptr<UML::UseCases::UseCase> UML::UseCases::Include::getAddition(void) const
{
	return _addition;
}

void UML::UseCases::Include::setAddition(std::shared_ptr<UML::UseCases::UseCase> newAddition)
{
	_addition	= newAddition;

	addTarget(newAddition);
}

void UML::UseCases::Include::clearAddition(void)
{
	removeTarget(_addition);

	_addition.reset();
}

std::shared_ptr<UML::UseCases::UseCase> UML::UseCases::Include::getIncludingCase(void) const
{
	return _includingCase;
}

void UML::UseCases::Include::setIncludingCase(std::shared_ptr<UML::UseCases::UseCase> newIncludingCase)
{
	_includingCase	= newIncludingCase;

	addSource(newIncludingCase);
	setNamespaceKW(newIncludingCase);
}

void UML::UseCases::Include::clearIncludingCase(void)
{
	removeSource(_includingCase);
	clearNamespaceKW();

	_includingCase.reset();
}
