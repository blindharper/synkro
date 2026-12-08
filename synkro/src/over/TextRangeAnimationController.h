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
// Purpose: Animation controller for text range implementation.
//==============================================================================
#ifndef _SYNKRO_OVER_TEXTRANGEANIMATIONCONTROLLER_
#define _SYNKRO_OVER_TEXTRANGEANIMATIONCONTROLLER_


#include "config.h"
#include <anim/PlaybackControllerImpl.h>
#include <over/ITextRangeAnimationController.h>


namespace synkro
{


namespace over
{


// Animation controller for text range.
class TextRangeAnimationController :
	public anim::PlaybackControllerImpl<ITextRangeAnimationController>
{
public:
	// Constructor.
	TextRangeAnimationController( ITextRange* range, anim::IAnimationSystem* animationSystem, anim::IAnimationSet* animations, anim::AnimationListener* listener );

	// IController methods.
	void													Update( Double delta );

	// ITextAnimationController methods.
	anim::IKeyframedColorGradientTrack*						CreateColorGradientTrack();
	anim::IProceduralColorGradientTrack*					CreateColorGradientTrack( const anim::AnimationTrack& type );
	anim::IKeyframedColorTrack*								CreateColorTrack();
	anim::IProceduralColorTrack*							CreateColorTrack( const anim::AnimationTrack& type );
	anim::IKeyframedFloatTrack*								CreateOpacityTrack();
	anim::IProceduralFloatTrack*							CreateOpacityTrack( const anim::AnimationTrack& type );

	// Other methods.
	void													UpdateTracks();

private:
	ITextRange*												_range;
	anim::IAnimationColorGradientTrack*						_trackColorGradient;
	anim::IAnimationColorTrack*								_trackColor;
	anim::IAnimationFloatTrack*								_trackOpacity;
};


} // over


} // synkro


#endif // _SYNKRO_OVER_TEXTRANGEANIMATIONCONTROLLER_
