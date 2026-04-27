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

#ifndef UML_STRUCTUREDCLASSIFIERS_COMPONENTREALIZATION
#define UML_STRUCTUREDCLASSIFIERS_COMPONENTREALIZATION

#include <Realization.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class Component;
	}
	namespace Classification
	{
		class Classifier;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class ComponentRealization :
  public virtual UML::CommonStructure::Realization
{
protected:
	mutable std::shared_ptr<UML::StructuredClassifiers::Component>	_abstraction;
	///
	/// @var abstraction
	/// @description
	/// Attribute abstraction has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Component that owns this ComponentRealization and which is implemented by its realizing Classifiers.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_realizingClassifier;
	///
	/// @var realizingClassifier
	/// @description
	/// Attribute realizingClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///
	/// The Classifiers that are involved in the implementation of the Component that owns this Realization.
	///

public:
	ComponentRealization(void);
	///
	/// @var abstraction
	/// @description
	/// Attribute abstraction has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Component that owns this ComponentRealization and which is implemented by its realizing Classifiers.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Component> 	getAbstraction(void) const;

	virtual void	setAbstraction(std::shared_ptr<UML::StructuredClassifiers::Component> newAbstraction);
	virtual void	clearAbstraction(void);

	///
	/// @var realizingClassifier
	/// @description
	/// Attribute realizingClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///
	/// The Classifiers that are involved in the implementation of the Component that owns this Realization.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getRealizingClassifier(void) const;

	virtual void	addRealizingClassifier(std::shared_ptr<UML::Classification::Classifier> newRealizingClassifier);
	virtual void	removeRealizingClassifier(std::shared_ptr<UML::Classification::Classifier> oldRealizingClassifier);
	virtual void	clearRealizingClassifier(void);

};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_COMPONENTREALIZATION
