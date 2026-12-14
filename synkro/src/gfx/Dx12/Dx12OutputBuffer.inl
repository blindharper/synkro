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
// Purpose: DX12 output buffer implementation.
//==============================================================================
SYNKRO_INLINE Bool Dx12OutputBuffer::Map( const MapMode& mode )
{
	return false;
}

SYNKRO_INLINE Bool Dx12OutputBuffer::Unmap()
{
	return false;
}

SYNKRO_INLINE void Dx12OutputBuffer::Resize( UInt count )
{
	// Do nothing.
}

SYNKRO_INLINE void Dx12OutputBuffer::SetData( const Byte* data, UInt size, UInt offset, UInt start, UInt count )
{
	// Do nothing.
}

SYNKRO_INLINE void Dx12OutputBuffer::GetData( Byte* data, UInt size, UInt offset, UInt start, UInt count )
{
	// Do nothing.
}

SYNKRO_INLINE UInt Dx12OutputBuffer::GetStride() const
{
	return _stride;
}

SYNKRO_INLINE UInt Dx12OutputBuffer::GetSize() const
{
	return _size;
}
