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
// Purpose: Overlay text range implementation.
//==============================================================================
#ifndef _SYNKRO_OVER_TEXTRANGE_
#define _SYNKRO_OVER_TEXTRANGE_


#include "config.h"
#include <core/ObjectImpl.h>
#include <core/ISynkroContext.h>
#include <over/ITextRange.h>
#include <over/ITextRangeAnimationController.h>
#include "TextDesc.h"


namespace synkro
{


namespace over
{


// Overlay text range implementation.
class TextRange :
	public core::ObjectImpl<ITextRange>
{
public:
	// Constructor.
	TextRange( core::ISynkroContext* context, TextDesc* desc, UInt start, UInt length );

	// ITextRange methods.
	ITextRangeAnimationController*							CreateAnimationController( anim::IAnimationSet* animations, anim::AnimationListener* listener );
	void													SetGradient( const img::ColorGradient& gradient );
	void													SetColor( const img::Color& color );
	void													SetOpacity( Float opacity );
	void													GetGradient( img::ColorGradient& gradient ) const;
	void													GetColor( img::Color& color ) const;
	Float													GetOpacity() const;
	UInt													GetStart() const;
	UInt													GetLength() const;

private:
	core::ISynkroContext*									_context;
	P(ITextRangeAnimationController)						_ctrlAnimation;
	TextDesc*												_desc;
	UInt													_index;
	UInt													_start;
	UInt													_length;
};


#include "TextRange.inl"


} // over


} // synkro


#endif // _SYNKRO_OVER_TEXTRANGE_
