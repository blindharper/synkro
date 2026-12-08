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
// Purpose: Defines Animation controller for text range.
//==============================================================================
#ifndef _SYNKRO_OVER_ITEXTRANGEANIMATIONCONTROLLER_
#define _SYNKRO_OVER_ITEXTRANGEANIMATIONCONTROLLER_


#include "config.h"
#include <anim/IPlaybackAnimationController.h>


namespace synkro
{


namespace over
{


/**
 * Animation controller for text range.
 */
iface ITextRangeAnimationController :
	public anim::IPlaybackAnimationController
{
public:
	/**
	 * Creates keyframed track controlling text range color gradient.
	 */
	virtual anim::IKeyframedColorGradientTrack*				CreateColorGradientTrack() = 0;

	/**
	 * Creates procedural track controlling text range color gradient.
	 * @param type Track type.
	 */
	virtual anim::IProceduralColorGradientTrack*			CreateColorGradientTrack( const anim::AnimationTrack& type ) = 0;

	/**
	 * Creates keyframed track controlling text range color.
	 */
	virtual anim::IKeyframedColorTrack*						CreateColorTrack() = 0;

	/**
	 * Creates procedural track controlling text range color.
	 * @param type Track type.
	 */
	virtual anim::IProceduralColorTrack*					CreateColorTrack( const anim::AnimationTrack& type ) = 0;

	/**
	 * Creates keyframed track controlling text opacity.
	 */
	virtual anim::IKeyframedFloatTrack*						CreateOpacityTrack() = 0;

	/**
	 * Creates procedural track controlling text opacity.
	 * @param type Track type.
	 */
	virtual anim::IProceduralFloatTrack*					CreateOpacityTrack( const anim::AnimationTrack& type ) = 0;
};


} // over


} // synkro


#endif // _SYNKRO_OVER_ITEXTRANGEANIMATIONCONTROLLER_
