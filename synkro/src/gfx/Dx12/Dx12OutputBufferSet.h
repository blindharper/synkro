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
// Purpose: DX12 based output buffer set implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12OUTPUTBUFFERSET_
#define _SYNKRO_GFX_DX12OUTPUTBUFFERSET_


#include "config.h"
#include <gfx/DataBufferSetImpl.h>
#include <gfx/IDataBufferSet.h>
#undef new
#include "Dx12.h"
#include "Dx12OutputBuffer.h"


namespace synkro
{


namespace gfx
{


// DX12 based output buffer set.
class Dx12OutputBufferSet :
	public DataBufferSetImpl<IDataBufferSet, Dx12OutputBuffer>
{
public:
	// Constructor.
	Dx12OutputBufferSet( ID3D12GraphicsCommandList* commandList );

	// IDataBufferSet methods.
	void													Bind();

	// Other methods.
	void													AddBuffer( Dx12OutputBuffer* buffer );

private:
	lang::Vector<D3D12_STREAM_OUTPUT_BUFFER_VIEW>			_views;
	ID3D12GraphicsCommandList*								_commandList;
};


#include "Dx12OutputBufferSet.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12OUTPUTBUFFERSET_
