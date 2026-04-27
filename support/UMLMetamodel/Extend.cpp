///
/// @header UML::UseCases::Extend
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
/// @class Extend
///
/// @description
///
/// A relationship from an extending UseCase to an extended UseCase that specifies how and when the behavior defined in the extending UseCase can be inserted into the behavior defined in the extended UseCase.
///
/// Rule:  extension_points
/// Description:
///	The ExtensionPoints referenced by the Extend relationship must belong to the UseCase that is being extended.
/// Body:
///	extensionLocation->forAll (xp | extendedCase.extensionPoint->includes(xp))
///

#include <Extend.h>

#include <Constraint.h>
#include <UseCase.h>
#include <ExtensionPoint.h>

UML::UseCases::Extend::Extend(void)
{
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::UseCases::Extend::getCondition(void) const
{
	return _condition;
}

void UML::UseCases::Extend::setCondition(std::shared_ptr<UML::CommonStructure::Constraint> newCondition)
{
	_condition	= newCondition;

	addOwnedElement(newCondition);
}

void UML::UseCases::Extend::clearCondition(void)
{
	removeOwnedElement(_condition);

	_condition.reset();
}

std::shared_ptr<UML::UseCases::UseCase> UML::UseCases::Extend::getExtendedCase(void) const
{
	return _extendedCase;
}

void UML::UseCases::Extend::setExtendedCase(std::shared_ptr<UML::UseCases::UseCase> newExtendedCase)
{
	_extendedCase	= newExtendedCase;

	addTarget(newExtendedCase);
}

void UML::UseCases::Extend::clearExtendedCase(void)
{
	removeTarget(_extendedCase);

	_extendedCase.reset();
}

std::shared_ptr<UML::UseCases::UseCase> UML::UseCases::Extend::getExtension(void) const
{
	return _extension;
}

void UML::UseCases::Extend::setExtension(std::shared_ptr<UML::UseCases::UseCase> newExtension)
{
	_extension	= newExtension;

	addSource(newExtension);
	setNamespaceKW(newExtension);
}

void UML::UseCases::Extend::clearExtension(void)
{
	removeSource(_extension);
	clearNamespaceKW();

	_extension.reset();
}

const std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>> & UML::UseCases::Extend::getExtensionLocation(void) const
{
	return _extensionLocation;
}

void UML::UseCases::Extend::addExtensionLocation(std::shared_ptr<UML::UseCases::ExtensionPoint> newExtensionLocation)
{
	for (std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>::iterator i = _extensionLocation.begin();
	  i != _extensionLocation.end();
	  i++)
		if (*i == newExtensionLocation)
			return;

	_extensionLocation.push_back(newExtensionLocation);
}

void UML::UseCases::Extend::removeExtensionLocation(std::shared_ptr<UML::UseCases::ExtensionPoint> oldExtensionLocation)
{
	for (std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>::iterator i = _extensionLocation.begin();
	  i != _extensionLocation.end();
	  i++)
		if (*i == oldExtensionLocation)
		{
			_extensionLocation.erase(i);
			return;
		}
}

void UML::UseCases::Extend::clearExtensionLocation(void)
{
	_extensionLocation.clear();
}
