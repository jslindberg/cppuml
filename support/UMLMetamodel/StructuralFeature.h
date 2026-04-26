///
/// @header UML::Classification::StructuralFeature
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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