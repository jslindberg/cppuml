//
// CommonStructureEnumerations.h
//
// Created by Jon Lindberg on 2023-7-9.
// Copyright 2023 Jon Lindberg.  All rights reserved.
//

#ifndef UML_COMMONSTRUCTURE
#define UML_COMMONSTRUCTURE

namespace UML
{
namespace CommonStructure
{

///
/// @enum VisibilityKind
///
/// @description
/// VisibilityKind is an enumeration type that defines literals to determine the visibility of Elements in a model.
///
enum VisibilityKind
{
	PUBLIC,
		///
		/// @enum VisibilityKind
		/// @const public
		///
		/// @description
		/// A Named Element with public visibility is visible to all elements that can access the contents of the Namespace that owns it.
		///
	PRIVATE,
		///
		/// @enum VisibilityKind
		/// @const private
		///
		/// @description
		/// A NamedElement with private visibility is only visible inside the Namespace that owns it.
		///
	PROTECTED,
		///
		/// @enum VisibilityKind
		/// @const protected
		///
		/// @description
		/// A NamedElement with protected visibility is visible to Elements that have a generalization relationship to the Namespace that owns it.
		///
	PACKAGE
		///
		/// @enum VisibilityKind
		/// @const package
		///
		/// @description
		/// A NamedElement with package visibility is visible to all Elements within the nearest enclosing Package (given that other owning Elements have proper visibility). Outside the nearest enclosing Package, a NamedElement marked as having package visibility is not visible.  Only NamedElements that are not owned by Packages can be marked as having package visibility. 
		///
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE
