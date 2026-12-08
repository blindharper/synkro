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
// Purpose: Text description.
//==============================================================================
#include "config.h"
#include "TextDesc.h"
#include <lang/OutOfRangeException.h>


//------------------------------------------------------------------------------

using namespace synkro::img;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace over
{


TextDesc::TextDesc( const String& text, const Point& location, const ColorGradient& gradient ) :
	Text( text ),
	Location( location ),
	Gradient( gradient ),
	Orientation( 0.0f ),
	ScaleX( 1.0f ),
	ScaleY( 1.0f ),
	CenterEnabled( false ),
	Opacity( 1.0f ),
	Wrapped( false ),
	_ranges( A(GlyphRange) )
{
}

TextDesc::TextDesc() :
	Orientation( 0.0f ),
	ScaleX( 1.0f ),
	ScaleY( 1.0f ),
	CenterEnabled( false ),
	Opacity( 1.0f ),
	Wrapped( false ),
	_ranges( A(GlyphRange) )
{
}

UInt TextDesc::AddRange( UInt start, UInt length )
{
	UInt index = _ranges.Size();
	GlyphRange newRange( start, length );
	for ( UInt i = 0; i < _ranges.Size(); ++i )
	{
		if ( _ranges[i].Overlaps( newRange ) )
			throw Exception( L"Failed to create text range since it overlaps with existing range." );
	}
	_ranges.Add( GlyphRange(start, length) );
	return index;
}

void TextDesc::SetRangeGradient( UInt index, const ColorGradient& gradient )
{
	VerifyRange( index );
	_ranges[index].Gradient = gradient;
}

void TextDesc::SetRangeColor( UInt index, const img::Color& color )
{
	VerifyRange( index );
	_ranges[index].Color = color;
}

void TextDesc::SetRangeOpacity( UInt index, Float opacity )
{
	VerifyRange( index );
	_ranges[index].Opacity = opacity;
}

void TextDesc::GetRangeGradient( UInt index, ColorGradient& gradient ) const
{
	VerifyRange( index );
	gradient = _ranges[index].Gradient;
}

void TextDesc::GetRangeColor( UInt index, img::Color& color ) const
{
	VerifyRange( index );
	color = _ranges[index].Color;
}

Float TextDesc::GetRangeOpacity( UInt index ) const
{
	VerifyRange( index );
	return _ranges[index].Opacity;
}

void TextDesc::GetCharGradient( UInt index, ColorGradient& gradient ) const
{
	for ( UInt i = 0; i < _ranges.Size(); ++i )
	{
		const GlyphRange& range = _ranges[i];
		if ( (range.Start <= index) && (index < range.Start+range.Length) )
		{
			gradient = range.Gradient;
			return;
		}
	}
	gradient = Gradient;
}

void TextDesc::GetCharColor( UInt index, img::Color& color ) const
{
	for ( UInt i = 0; i < _ranges.Size(); ++i )
	{
		const GlyphRange& range = _ranges[i];
		if ( (range.Start <= index) && (index < range.Start+range.Length) )
		{
			color = range.Color;
			return;
		}
	}
	color = Gradient.Start;
}

Float TextDesc::GetCharOpacity( UInt index ) const
{
	for ( UInt i = 0; i < _ranges.Size(); ++i )
	{
		const GlyphRange& range = _ranges[i];
		if ( (range.Start <= index) && (index < range.Start+range.Length) )
		{
			return range.Opacity;
		}
	}
	return Opacity;
}

Bool TextDesc::GetCharRange( UInt index, UInt& start, UInt& length ) const
{
	for ( UInt i = 0; i < _ranges.Size(); ++i )
	{
		const GlyphRange& range = _ranges[i];
		if ( (range.Start <= index) && (index < range.Start+range.Length) )
		{
			start = range.Start;
			length = range.Length;
			return true;
		}
	}
	return false;
}

void TextDesc::VerifyRange( UInt index ) const
{
	assert( index < _ranges.Size() );

	if ( index >= _ranges.Size() )
		throw OutOfRangeException( index, _ranges.Size() );
}


} // over


} // synkro
