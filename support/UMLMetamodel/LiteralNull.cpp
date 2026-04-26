///
/// @header UML::Values::LiteralNull
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralNull
///
/// @description
///
/// A LiteralNull specifies the lack of a value.
///

#include <LiteralNull.h>


UML::Values::LiteralNull::LiteralNull(void)
{
}

bool UML::Values::LiteralNull::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}

bool UML::Values::LiteralNull::isNull(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}
