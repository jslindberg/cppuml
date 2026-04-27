///
/// @header UML::StructuredClassifiers::ComponentRealization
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
/// @class ComponentRealization
///
/// @description
///
/// Realization is specialized to (optionally) define the Classifiers that realize the contract offered by a Component in terms of its provided and required Interfaces. The Component forms an abstraction from these various Classifiers.
///

#include <ComponentRealization.h>

#include <Component.h>
#include <Classifier.h>

UML::StructuredClassifiers::ComponentRealization::ComponentRealization(void)
{
}

std::shared_ptr<UML::StructuredClassifiers::Component> UML::StructuredClassifiers::ComponentRealization::getAbstraction(void) const
{
	return _abstraction;
}

void UML::StructuredClassifiers::ComponentRealization::setAbstraction(std::shared_ptr<UML::StructuredClassifiers::Component> newAbstraction)
{
	_abstraction	= newAbstraction;

	addSupplier(newAbstraction);
	setOwner(newAbstraction);
}

void UML::StructuredClassifiers::ComponentRealization::clearAbstraction(void)
{
	removeSupplier(_abstraction);

	_abstraction.reset();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::StructuredClassifiers::ComponentRealization::getRealizingClassifier(void) const
{
	return _realizingClassifier;
}

void UML::StructuredClassifiers::ComponentRealization::addRealizingClassifier(std::shared_ptr<UML::Classification::Classifier> newRealizingClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _realizingClassifier.begin();
	  i != _realizingClassifier.end();
	  i++)
		if (*i == newRealizingClassifier)
			return;

	_realizingClassifier.push_back(newRealizingClassifier);

	addClient(newRealizingClassifier);
}

void UML::StructuredClassifiers::ComponentRealization::removeRealizingClassifier(std::shared_ptr<UML::Classification::Classifier> oldRealizingClassifier)
{
	removeClient(oldRealizingClassifier);

	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _realizingClassifier.begin();
	  i != _realizingClassifier.end();
	  i++)
		if (*i == oldRealizingClassifier)
		{
			_realizingClassifier.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::ComponentRealization::clearRealizingClassifier(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _realizingClassifier.begin();
	  i != _realizingClassifier.end();
	  i++)
	{
		removeClient(*i);
	}

	_realizingClassifier.clear();
}
