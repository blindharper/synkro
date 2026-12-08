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
// Purpose: Overlay text implementation.
//==============================================================================
#include "config.h"
#include "Text.h"
#include "TextAnimationController.h"
#include "TextRange.h"
#include "FontEx.h"
#include <gfx/IPrimitiveEx.h>


//------------------------------------------------------------------------------

using namespace synkro::anim;
using namespace synkro::core;
using namespace synkro::gfx;
using namespace synkro::img;
using namespace synkro::lang;
using namespace synkro::math;

//------------------------------------------------------------------------------


namespace synkro
{


namespace over
{


Text::Text( BaseTextPool* pool, BaseFont* font, ISynkroContext* context, IOverlayRenderQueue* queue, const Order& groupOrder, const Order& order, const Point& location, const String& text, const ColorGradient& gradient ) :	
	BaseTextImpl<BaseText>( pool ),
	_context( context ),
	_ranges( A(P(ITextRange)) ),
	_font( font ),
	_rectEnabled( false ),
	_desc( text, location, gradient ),
	_groupOrder( groupOrder ),
	_order( order )
{
	UInt capacity = _font->GetTextCapacity( _desc.Text );
	_text = _font->CreateText( queue, (capacity > 0) ? capacity : 1, Order::GetValue(_groupOrder, _order) );
	Update();
}

ITextAnimationController* Text::CreateAnimationController( IAnimationSet* animations, AnimationListener* listener )
{
	return (_ctrlAnimation == nullptr) ? _ctrlAnimation = new TextAnimationController( this, _context->GetAnimationSystem(), animations, listener) : _ctrlAnimation;
}

ITextRange* Text::CreateRange( UInt start, UInt length )
{
	ITextRange* range = new TextRange( _context, &_desc, start, length );
	_ranges.Add( range );
	return range;
}

void Text::SetText( const String& text )
{
	assert( text != String::Null );

	if ( text != _desc.Text )
	{
		LOCK( _mutex );

		_desc.Text = text;
		UInt capacity = _font->GetTextCapacity( _desc.Text );
		UInt cnt = 6*capacity;
		if ( cnt > _text->GetElementCount() )
		{
			_text->GetData()->Resize( cnt, 0, 0 );
		}
		_text->SetElementCount( cnt );
		Update();
	}
}

void Text::Update()
{
	LOCK( _mutex );

	TextBuffer buffer( _text );
	_font->DrawText( buffer, _desc, 0 );
}


} // over


} // synkro
