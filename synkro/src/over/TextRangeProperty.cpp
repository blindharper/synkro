//==============================================================================
// This file is a part of the Synkro Framework.
// 
// Copyright (c) Nobody. No rights reserved ;-7
//
// The contents herein is the property of the Mankind.
// Use, distribution and modification of this source code
// is allowed without any permission from the Synkro Project.
// Website: https://synkro.pro Email: mailto:blindharper70@gmail.com
//
// Purpose: Defines text range property names.
//==============================================================================
#include "config.h"
#include "TextRangeProperty.h"
#include <internal/Enum.h>


namespace synkro
{


namespace over
{


SYNKRO_DEFINE_CONST( TextRangeProperty, ColorGradient,	0 )
SYNKRO_DEFINE_CONST( TextRangeProperty, Color,			1 )
SYNKRO_DEFINE_CONST( TextRangeProperty, Opacity,		2 )


struct TypeDesc
{
	TextRangeProperty	type;
	const Char*		name;
};

static TypeDesc _desc[] = 
{
	{ TextRangeProperty::ColorGradient,	L"ColorGradient" },
	{ TextRangeProperty::Color,			L"Color" },
	{ TextRangeProperty::Opacity,		L"Opacity" },
};
static UInt _count = SizeOf( _desc );

lang::String TextRangeProperty::ToString() const
{
	ENUM_TO_STRING()
}


} // over


} // synkro
