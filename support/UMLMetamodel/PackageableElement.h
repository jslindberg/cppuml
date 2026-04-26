///
/// @header UML::CommonStructure::PackageableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class PackageableElement
///
/// @description
///
/// A PackageableElement is a NamedElement that may be owned directly by a Package. A PackageableElement is also able to serve as the parameteredElement of a TemplateParameter.
///
/// Rule:  namespace_needs_visibility
/// Description:
///	A PackageableElement owned by a Namespace must have a visibility.
/// Body:
///	visibility = null implies namespace = null
///

#ifndef UML_COMMONSTRUCTURE_PACKAGEABLEELEMENT
#define UML_COMMONSTRUCTURE_PACKAGEABLEELEMENT

#include <ParameterableElement.h>
#include <NamedElement.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonStructure
{

class PackageableElement :
  public virtual ParameterableElement,
  public virtual NamedElement
{
protected:
	mutable VisibilityKind	_visibility;
	///
	/// @var visibility
	/// @description
	/// Attribute visibility has the following properties:
	///   Redefines attribute UML::CommonStructure::NamedElement::_visibility
	///
	/// A PackageableElement must have a visibility specified if it is owned by a Namespace. The default visibility is public.
	///

public:
	PackageableElement(void);
	///
	/// @var visibility
	/// @description
	/// Attribute visibility has the following properties:
	///   Redefines attribute UML::CommonStructure::NamedElement::_visibility
	///
	/// A PackageableElement must have a visibility specified if it is owned by a Namespace. The default visibility is public.
	///
	virtual VisibilityKind 	getVisibilityRedefined(void) const;

	virtual void	setVisibilityRedefined(VisibilityKind newVisibility);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_PACKAGEABLEELEMENT