///
/// @header UML::Packages::ProfileApplication
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ProfileApplication
///
/// @description
///
/// A profile application is used to show which profiles have been applied to a package.
///

#include <ProfileApplication.h>

#include <Profile.h>
#include <Package.h>

UML::Packages::ProfileApplication::ProfileApplication(void) :
  _isStrict(false)
{
}

std::shared_ptr<UML::Packages::Profile> UML::Packages::ProfileApplication::getAppliedProfile(void) const
{
	return _appliedProfile;
}

void UML::Packages::ProfileApplication::setAppliedProfile(std::shared_ptr<UML::Packages::Profile> newAppliedProfile)
{
	_appliedProfile	= newAppliedProfile;

	addTarget(newAppliedProfile);
}

void UML::Packages::ProfileApplication::clearAppliedProfile(void)
{
	removeTarget(_appliedProfile);

	_appliedProfile.reset();
}

std::shared_ptr<UML::Packages::Package> UML::Packages::ProfileApplication::getApplyingPackage(void) const
{
	return _applyingPackage;
}

void UML::Packages::ProfileApplication::setApplyingPackage(std::shared_ptr<UML::Packages::Package> newApplyingPackage)
{
	_applyingPackage	= newApplyingPackage;

	addSource(newApplyingPackage);
	setOwner(newApplyingPackage);
}

void UML::Packages::ProfileApplication::clearApplyingPackage(void)
{
	removeSource(_applyingPackage);

	_applyingPackage.reset();
}

bool UML::Packages::ProfileApplication::getIsStrict(void) const
{
	return _isStrict;
}

void UML::Packages::ProfileApplication::setIsStrict(bool newIsStrict)
{
	_isStrict	= newIsStrict;
}

void UML::Packages::ProfileApplication::clearIsStrict(void)
{
	_isStrict	= false;
}
