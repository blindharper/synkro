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
#ifndef _SYNKRO_OVER_TEXTRANGEPROPERTY_
#define _SYNKRO_OVER_TEXTRANGEPROPERTY_


#include "config.h"
#include <lang/Enum.h>


namespace synkro
{


namespace over
{


// Text range property names.
SYNKRO_ENUM_BEGIN( TextRangeProperty )
	// Text color gradient.
	SYNKRO_ENUM_CONST( TextRangeProperty, ColorGradient )

	// Text color.
	SYNKRO_ENUM_CONST( TextRangeProperty, Color )

	// Text opacity.
	SYNKRO_ENUM_CONST( TextRangeProperty, Opacity )

	// Converts text property to string.
	lang::String											ToString() const;
SYNKRO_ENUM_END()


} // over


} // synkro


#endif // _SYNKRO_OVER_TEXTRANGEPROPERTY_
