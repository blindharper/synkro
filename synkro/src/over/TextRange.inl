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
SYNKRO_INLINE void TextRange::SetGradient( const img::ColorGradient& gradient )
{
	_desc->SetRangeGradient( _index, gradient );
}

SYNKRO_INLINE void TextRange::SetColor( const img::Color& color )
{
	_desc->SetRangeColor( _index, color );
}

SYNKRO_INLINE void TextRange::SetOpacity( Float opacity )
{
	_desc->SetRangeOpacity( _index, opacity );
}

SYNKRO_INLINE void TextRange::GetGradient( img::ColorGradient& gradient ) const
{
	_desc->GetRangeGradient( _index, gradient );
}

SYNKRO_INLINE void TextRange::GetColor( img::Color& color ) const
{
	_desc->GetRangeColor( _index, color );
}

SYNKRO_INLINE Float TextRange::GetOpacity() const
{
	return _desc->GetRangeOpacity( _index );
}

SYNKRO_INLINE UInt TextRange::GetStart() const
{
	return _start;
}

SYNKRO_INLINE UInt TextRange::GetLength() const
{
	return _length;
}
