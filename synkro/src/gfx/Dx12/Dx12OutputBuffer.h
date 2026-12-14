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
#ifndef _SYNKRO_GFX_DX12OUTPUTBUFFER_
#define _SYNKRO_GFX_DX12OUTPUTBUFFER_


#include "config.h"
#include <core/ObjectImpl.h>
#include <gfx/IDataBuffer.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DirectX 12 output buffer implementation.
class Dx12OutputBuffer :
	public core::ObjectImpl<IDataBuffer>
{
public:
	// Constructor & destructor.
	Dx12OutputBuffer( ID3D12Device* device, IDataFormat* format, UInt count );
	~Dx12OutputBuffer();

	// IDataBuffer methods.
	Bool													Map( const MapMode& mode );
	Bool													Unmap();
	void													Resize( UInt count );
	void													SetData( const Byte* data, UInt size, UInt offset, UInt start, UInt count );
	void													GetData( Byte* data, UInt size, UInt offset, UInt start, UInt count );
	UInt													GetStride() const;
	UInt													GetSize() const;

private:
	friend class Dx12OutputBufferSet;

	ID3D12Device*											_device;
	ID3D12Resource*											_buffer;
	D3D12_STREAM_OUTPUT_BUFFER_VIEW							_bufferView;
	UInt													_stride;
	UInt													_size;
};


#include "Dx12OutputBuffer.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12OUTPUTBUFFER_
