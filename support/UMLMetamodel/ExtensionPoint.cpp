///
/// @header UML::UseCases::ExtensionPoint
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ExtensionPoint
///
/// @description
///
/// An ExtensionPoint identifies a point in the behavior of a UseCase where that behavior can be extended by the behavior of some other (extending) UseCase, as specified by an Extend relationship.
///
/// Rule:  must_have_name
/// Description:
///	An ExtensionPoint must have a name.
/// Body:
///	name->notEmpty ()
///

#include <ExtensionPoint.h>

#include <UseCase.h>

UML::UseCases::ExtensionPoint::ExtensionPoint(void)
{
}

std::shared_ptr<UML::UseCases::UseCase> UML::UseCases::ExtensionPoint::getUseCase(void) const
{
	return _useCase;
}

void UML::UseCases::ExtensionPoint::setUseCase(std::shared_ptr<UML::UseCases::UseCase> newUseCase)
{
	_useCase	= newUseCase;

	setNamespaceKW(newUseCase);
}

void UML::UseCases::ExtensionPoint::clearUseCase(void)
{
	clearNamespaceKW();

	_useCase.reset();
}
