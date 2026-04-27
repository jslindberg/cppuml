///
/// @header UML::Classification::Substitution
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
/// @class Substitution
///
/// @description
///
/// A substitution is a relationship between two classifiers signifying that the substituting classifier complies with the contract specified by the contract classifier. This implies that instances of the substituting classifier are runtime substitutable where instances of the contract classifier are expected.
///

#include <Substitution.h>

#include <Classifier.h>

UML::Classification::Substitution::Substitution(void)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::Substitution::getContract(void) const
{
	return _contract;
}

void UML::Classification::Substitution::setContract(std::shared_ptr<UML::Classification::Classifier> newContract)
{
	_contract	= newContract;

	addSupplier(newContract);
}

void UML::Classification::Substitution::clearContract(void)
{
	removeSupplier(_contract);

	_contract.reset();
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::Substitution::getSubstitutingClassifier(void) const
{
	return _substitutingClassifier;
}

void UML::Classification::Substitution::setSubstitutingClassifier(std::shared_ptr<UML::Classification::Classifier> newSubstitutingClassifier)
{
	_substitutingClassifier	= newSubstitutingClassifier;

	addClient(newSubstitutingClassifier);
	setOwner(newSubstitutingClassifier);
}

void UML::Classification::Substitution::clearSubstitutingClassifier(void)
{
	removeClient(_substitutingClassifier);

	_substitutingClassifier.reset();
}
