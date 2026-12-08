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
// Purpose: Defines a range of overlay text.
//==============================================================================
#ifndef _SYNKRO_OVER_ITEXTRANGE_
#define _SYNKRO_OVER_ITEXTRANGE_


#include "config.h"
#include <core/IObject.h>
#include <img/ColorGradient.h>


namespace synkro
{


namespace over
{


/**
 * Overlay text range.
 */
iface ITextRange :
	public core::IObject
{
public:
	/**
	 * Creates text range controller.
	 * @param animations Optional text range animation sequence.
	 * @param listener Controller listener.
	 * @return Created controller.
	 */
	virtual ITextRangeAnimationController*					CreateAnimationController( anim::IAnimationSet* animations, anim::AnimationListener* listener ) = 0;

	/**
	 * Sets text range gradient.
	 * @param gradient Color gradient to apply to the text range.
	 */
	virtual void											SetGradient( const img::ColorGradient& gradient ) = 0;

	/**
	 * Sets text range color.
	 * @param color Color to apply to the characters in the range.
	 */
	virtual void											SetColor( const img::Color& color ) = 0;

	/** 
	 * Sets degree of text range opacity. Valid range is [0.0-1.0]. Default is 1.0.
	 * @param opacity Text range opacity.
	 */
	virtual void											SetOpacity( Float opacity ) = 0;

	/**
	 * Retrieves text range gradient.
	 * @param [out] gradient Text range gradient.
	 */
	virtual void											GetGradient( img::ColorGradient& gradient ) const = 0;

	/**
	 * Retrieves text range color.
	 * @param [out] color Range color.
	 */
	virtual void											GetColor( img::Color& color ) const = 0;

	/**
	 * Retrieves degree of text range opacity.
	 */
	virtual Float											GetOpacity() const = 0;

	/**
	 * Retrieves range start.
	 */
	virtual UInt											GetStart() const = 0;

	/**
	 * Retrieves range length.
	 */
	virtual UInt											GetLength() const = 0;
};


} // over


} // synkro


#endif // _SYNKRO_OVER_ITEXTRANGE_
