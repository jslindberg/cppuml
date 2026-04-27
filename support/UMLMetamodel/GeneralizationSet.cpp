///
/// @header UML::Classification::GeneralizationSet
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
/// @class GeneralizationSet
///
/// @description
///
/// A GeneralizationSet is a PackageableElement whose instances represent sets of Generalization relationships.
///
/// Rule:  generalization_same_classifier
/// Description:
///	Every Generalization associated with a particular GeneralizationSet must have the same general Classifier.
/// Body:
///	generalization->collect(general)->asSet()->size() <= 1
///
/// Rule:  maps_to_generalization_set
/// Description:
///	The Classifier that maps to a GeneralizationSet may neither be a specific nor a general Classifier in any of the Generalization relationships defined for that GeneralizationSet. In other words, a power type may not be an instance of itself nor may its instances be its subclasses.
/// Body:
///	powertype <> null implies generalization->forAll( gen | 
///	    not (gen.general = powertype) and not gen.general.allParents()->includes(powertype) and not (gen.specific = powertype) and not powertype.allParents()->includes(gen.specific)
///	  )
///

#include <GeneralizationSet.h>

#include <Generalization.h>
#include <Classifier.h>

UML::Classification::GeneralizationSet::GeneralizationSet(void) :
  _isCovering(false),
  _isDisjoint(false)
{
}

const std::vector<std::shared_ptr<UML::Classification::Generalization>> & UML::Classification::GeneralizationSet::getGeneralization(void) const
{
	return _generalization;
}

void UML::Classification::GeneralizationSet::addGeneralization(std::shared_ptr<UML::Classification::Generalization> newGeneralization)
{
	for (std::vector<std::shared_ptr<UML::Classification::Generalization>>::iterator i = _generalization.begin();
	  i != _generalization.end();
	  i++)
		if (*i == newGeneralization)
			return;

	_generalization.push_back(newGeneralization);
}

void UML::Classification::GeneralizationSet::removeGeneralization(std::shared_ptr<UML::Classification::Generalization> oldGeneralization)
{
	for (std::vector<std::shared_ptr<UML::Classification::Generalization>>::iterator i = _generalization.begin();
	  i != _generalization.end();
	  i++)
		if (*i == oldGeneralization)
		{
			_generalization.erase(i);
			return;
		}
}

void UML::Classification::GeneralizationSet::clearGeneralization(void)
{
	_generalization.clear();
}

bool UML::Classification::GeneralizationSet::getIsCovering(void) const
{
	return _isCovering;
}

void UML::Classification::GeneralizationSet::setIsCovering(bool newIsCovering)
{
	_isCovering	= newIsCovering;
}

void UML::Classification::GeneralizationSet::clearIsCovering(void)
{
	_isCovering	= false;
}

bool UML::Classification::GeneralizationSet::getIsDisjoint(void) const
{
	return _isDisjoint;
}

void UML::Classification::GeneralizationSet::setIsDisjoint(bool newIsDisjoint)
{
	_isDisjoint	= newIsDisjoint;
}

void UML::Classification::GeneralizationSet::clearIsDisjoint(void)
{
	_isDisjoint	= false;
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::GeneralizationSet::getPowertype(void) const
{
	return _powertype;
}

void UML::Classification::GeneralizationSet::setPowertype(std::shared_ptr<UML::Classification::Classifier> newPowertype)
{
	_powertype	= newPowertype;
}

void UML::Classification::GeneralizationSet::clearPowertype(void)
{
	_powertype.reset();
}
