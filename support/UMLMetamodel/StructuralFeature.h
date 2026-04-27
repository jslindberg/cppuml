///
/// @header UML::Classification::StructuralFeature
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
/// @class StructuralFeature
///
/// @description
///
/// A StructuralFeature is a typed feature of a Classifier that specifies the structure of instances of the Classifier.
///

#ifndef UML_CLASSIFICATION_STRUCTURALFEATURE
#define UML_CLASSIFICATION_STRUCTURALFEATURE

#include <MultiplicityElement.h>
#include <TypedElement.h>
#include <Feature.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Classification
{

class StructuralFeature :
  public virtual UML::CommonStructure::MultiplicityElement,
  public virtual UML::CommonStructure::TypedElement,
  public virtual Feature
{
protected:
	bool	_isReadOnly;
	///
	/// @var isReadOnly
	/// @description
	/// Attribute isReadOnly has no special properties.
	///
	/// If isReadOnly is true, the StructuralFeature may not be written to after initialization.
	///

public:
	StructuralFeature(void);
	///
	/// @var isReadOnly
	/// @description
	/// Attribute isReadOnly has no special properties.
	///
	/// If isReadOnly is true, the StructuralFeature may not be written to after initialization.
	///
	virtual bool 	getIsReadOnly(void) const;

	virtual void	setIsReadOnly(bool newIsReadOnly);
	virtual void	clearIsReadOnly(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_STRUCTURALFEATURE
