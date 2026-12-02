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
// Purpose: DX12 based vertex buffer set implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12VERTEXBUFFERSET_
#define _SYNKRO_GFX_DX12VERTEXBUFFERSET_


#include "config.h"
#include <gfx/DataBufferSetImpl.h>
#include <gfx/IDataBufferSet.h>
#undef new
#include "Dx12.h"
#include "Dx12VertexBuffer.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 based vertex buffer set.
class Dx12VertexBufferSet :
	public DataBufferSetImpl<IDataBufferSet, Dx12VertexBuffer>
{
public:
	// Constructor.
	Dx12VertexBufferSet( ID3D12GraphicsCommandList* commandList );

	// IDataBufferSet methods.
	void													Bind();

	// Other methods.
	void													AddBuffer( Dx12VertexBuffer* buffer );
	void													UpdateBuffer( Dx12VertexBuffer* buffer );

private:
	lang::Vector<ID3D12Resource*>							_items;
	lang::Vector<D3D12_VERTEX_BUFFER_VIEW>					_views;
	ID3D12GraphicsCommandList*								_commandList;
};


#include "Dx12VertexBufferSet.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12VERTEXBUFFERSET_
