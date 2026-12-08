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
#ifndef _SYNKRO_OVER_POOLTEXT_
#define _SYNKRO_OVER_POOLTEXT_


#include "config.h"
#include <core/ISynkroContext.h>
#include <core/ObjectImpl.h>
#include <over/ITextAnimationController.h>
#include <over/IText.h>
#include <lang/Vector.h>
#include "TextDesc.h"
#include "BaseTextPool.h"
#include "BaseTextImpl.h"
#include "BaseText.h"


namespace synkro
{


namespace over
{


// Overlay text implementation.
class PoolText :
	public core::ObjectImpl<IText>,
	public BaseTextImpl<BaseText>
{
public:
	// Constructor.
	PoolText( BaseTextPool* pool, core::ISynkroContext* context, const img::ColorGradient& gradient, const lang::Point& location, const lang::String& text );

	// IText methods.
	ITextAnimationController*								CreateAnimationController( anim::IAnimationSet* animations, anim::AnimationListener* listener );
	ITextRange*												CreateRange( UInt start, UInt length );
	void													Show( Bool show );
	void													Clear();
	void													Wrap( Bool wrap );
	void													EnableRect( Bool enable );
	void													EnableCenter( Bool enable );
	void													SetRect( const lang::Rect& rect );
	void													SetCenter( const lang::Point& center );
	void													SetLocation( const lang::Point& location );
	void													SetLocationX( Int x );
	void													SetLocationY( Int y );
	void													SetOrientation( Float orientation );
	void													SetScale( Float scale );
	void													SetScaleX( Float scale );
	void													SetScaleY( Float scale );
	void													SetGradient( const img::ColorGradient& gradient );
	void													SetColor( const img::Color& color );
	void													SetOpacity( Float opacity );
	void													SetGroupOrder( const Order& order );
	void													SetOrder( const Order& order );
	void													SetText( const lang::String& text );
	UInt													GetRangeCount() const;
	ITextRange*												GetRange( UInt index ) const;
	Bool													IsVisible() const;
	Bool													IsWrapped() const;
	Bool													IsRectEnabled() const;
	Bool													IsCenterEnabled() const;
	void													GetRect( lang::Rect& rect ) const;
	void													GetCenter( lang::Point& center ) const;
	void													GetLocation( lang::Point& location ) const;	
	Float													GetOrientation() const;
	Float													GetScaleX() const;
	Float													GetScaleY() const;
	void													GetGradient( img::ColorGradient& gradient ) const;
	void													GetColor( img::Color& color ) const;
	Float													GetOpacity() const;
	Order													GetGroupOrder() const;
	Order													GetOrder() const;	
	lang::String											GetText() const;
	IFont*													GetFont() const;

private:
	friend class TextPool;

	core::ISynkroContext*									_context;
	P(ITextAnimationController)								_ctrlAnimation;
	lang::Vector<P(ITextRange)>								_ranges;
	TextDesc												_desc;
	Bool													_visible;
	UInt													_start;
	UInt													_oldLength;
	UInt													_glyphCount;
	Bool													_dirty;
};


#include "PoolText.inl"


} // over


} // synkro


#endif // _SYNKRO_OVER_POOLTEXT_
