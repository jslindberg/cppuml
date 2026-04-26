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

#include <StructuralFeature.h>


UML::Classification::StructuralFeature::StructuralFeature(void) :
  _isReadOnly(false)
{
}

bool UML::Classification::StructuralFeature::getIsReadOnly(void) const
{
	return _isReadOnly;
}

void UML::Classification::StructuralFeature::setIsReadOnly(bool newIsReadOnly)
{
	_isReadOnly	= newIsReadOnly;
}

void UML::Classification::StructuralFeature::clearIsReadOnly(void)
{
	_isReadOnly	= false;
}
