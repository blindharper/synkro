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
#include "config.h"
#include "TextRange.h"
#include "TextRangeAnimationController.h"


//------------------------------------------------------------------------------

using namespace synkro::anim;
using namespace synkro::core;
using namespace synkro::img;

//------------------------------------------------------------------------------


namespace synkro
{


namespace over
{


TextRange::TextRange( ISynkroContext* context, TextDesc* desc, UInt start, UInt length ) :
	_context( context ),
	_desc( desc ),
	_start( start ),
	_length( length )
{
	_index = _desc->AddRange( start, length );
}

ITextRangeAnimationController* TextRange::CreateAnimationController( IAnimationSet* animations, AnimationListener* listener )
{
	return (_ctrlAnimation == nullptr) ? _ctrlAnimation = new TextRangeAnimationController( this, _context->GetAnimationSystem(), animations, listener) : _ctrlAnimation;
}


} // over


} // synkro
