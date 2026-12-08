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
#ifndef _SYNKRO_OVER_TEXTDESC_
#define _SYNKRO_OVER_TEXTDESC_


#include "config.h"
#include <lang/String.h>
#include <lang/Point.h>
#include <lang/Rect.h>
#include <lang/Vector.h>
#include <img/ColorGradient.h>


namespace synkro
{


namespace over
{


// Text description.
class TextDesc
{
public:
	// Constructors.
	TextDesc( const lang::String& text, const lang::Point& location, const img::ColorGradient& gradient );
	TextDesc();

	// Methods.
	UInt													AddRange( UInt start, UInt length );
	void													SetRangeGradient( UInt index, const img::ColorGradient& gradient );
	void													SetRangeColor( UInt index, const img::Color& color );
	void													SetRangeOpacity( UInt index, Float opacity );
	void													GetRangeGradient( UInt index, img::ColorGradient& gradient ) const;
	void													GetRangeColor( UInt index, img::Color& color ) const;
	Float													GetRangeOpacity( UInt index ) const;
	void													GetCharGradient( UInt index, img::ColorGradient& gradient ) const;
	void													GetCharColor( UInt index, img::Color& color ) const;
	Float													GetCharOpacity( UInt index ) const;
	Bool													GetCharRange( UInt index, UInt& start, UInt& length ) const;

	lang::String											Text;
	lang::Point												Location;
	Float													Orientation;	// In radians
	Float													ScaleX;
	Float													ScaleY;
	lang::Rect												Rect;
	lang::Point												Center;
	Bool													CenterEnabled;
	img::ColorGradient										Gradient;		// Gradient.Start stores color for monochrome texts
	Float													Opacity;
	Bool													Wrapped;

private:
	struct GlyphRange
	{
		GlyphRange( UInt start, UInt length ) :
			Start( start ),
			Length( length ),
			Color( img::Color::White ),
			Opacity( 1.0f )
		{
		}

		GlyphRange() :
			Start( 0 ),
			Length( 0 ),
			Color( img::Color::Black ),
			Opacity( 0.0f )
		{
		}

		Bool Overlaps( const GlyphRange& other )
		{
			if ( (this->Start >= other.Start+other.Length) || (other.Start >= this->Start+this->Length) )
				return false;
			
			return true;
		}

		UInt				Start;
		UInt				Length;
		img::ColorGradient	Gradient;
		img::Color			Color;
		Float				Opacity;
	};

	lang::Vector<GlyphRange>								_ranges;

	void													VerifyRange( UInt index ) const;
};


} // over


} // synkro


#endif // _SYNKRO_OVER_TEXTDESC_
