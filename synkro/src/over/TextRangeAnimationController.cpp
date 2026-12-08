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
#include "config.h"
#include "TextRangeAnimationController.h"
#include "TextRangeProperty.h"
#include <over/ITextRange.h>


//------------------------------------------------------------------------------

using namespace synkro::anim;
using namespace synkro::img;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace over
{


TextRangeAnimationController::TextRangeAnimationController( ITextRange* range, IAnimationSystem* animationSystem, IAnimationSet* animations, AnimationListener* listener ) :
	PlaybackControllerImpl<ITextRangeAnimationController>( animationSystem, animations, listener ),
	_range( range ),
	_trackColorGradient( nullptr ),
	_trackColor( nullptr ),
	_trackOpacity( nullptr )
{
}

void TextRangeAnimationController::Update( Double delta )
{
	// Call base implementation.
	PlaybackControllerImpl<ITextRangeAnimationController>::Update( delta );

	// Update text range.
	if ( _trackColorGradient != nullptr )
	{
		ColorGradient gradient;
		_trackColorGradient->GetValue( CurrentTime(), gradient );
		_range->SetGradient( gradient );
	}
	else
	{
		if ( _trackColor != nullptr )
		{
			Color color;
			_trackColor->GetValue( CurrentTime(), color );
			_range->SetColor( color );
		}
	}

	if ( _trackOpacity != nullptr )
	{
		Float opacity;
		_trackOpacity->GetValue( CurrentTime(), opacity );
		_range->SetOpacity( opacity );
	}
}

IKeyframedColorGradientTrack* TextRangeAnimationController::CreateColorGradientTrack()
{
	return (_trackColorGradient = _animations->GetActiveAnimation()->CreateColorGradientTrack( TextRangeProperty::ColorGradient.ToString()) )->AsKeyframed();
}

IProceduralColorGradientTrack* TextRangeAnimationController::CreateColorGradientTrack( const AnimationTrack& type )
{
	return (_trackColorGradient = _animations->GetActiveAnimation()->CreateColorGradientTrack( TextRangeProperty::ColorGradient.ToString(), type) )->AsProcedural();
}

IKeyframedColorTrack* TextRangeAnimationController::CreateColorTrack()
{
	return (_trackColor = _animations->GetActiveAnimation()->CreateColorTrack( TextRangeProperty::Color.ToString()) )->AsKeyframed();
}

IProceduralColorTrack* TextRangeAnimationController::CreateColorTrack( const AnimationTrack& type )
{
	return (_trackColor = _animations->GetActiveAnimation()->CreateColorTrack( TextRangeProperty::Color.ToString(), type) )->AsProcedural();
}

IKeyframedFloatTrack* TextRangeAnimationController::CreateOpacityTrack()
{
	return (_trackOpacity = _animations->GetActiveAnimation()->CreateFloatTrack( TextRangeProperty::Opacity.ToString()) )->AsKeyframed();
}

IProceduralFloatTrack* TextRangeAnimationController::CreateOpacityTrack( const AnimationTrack& type )
{
	return (_trackOpacity = _animations->GetActiveAnimation()->CreateFloatTrack( TextRangeProperty::Opacity.ToString(), type) )->AsProcedural();
}

void TextRangeAnimationController::UpdateTracks()
{
	_trackColorGradient	= GetTrack( _trackColorGradient, TextRangeProperty::ColorGradient );
	_trackColor			= GetTrack( _trackColor, TextRangeProperty::Color );
	_trackOpacity		= GetTrack( _trackOpacity, TextRangeProperty::Opacity );
}


} // over


} // synkro
