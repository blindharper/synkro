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
// Purpose: Defines DX12 vertex buffer.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12VERTEXBUFFER_
#define _SYNKRO_GFX_DX12VERTEXBUFFER_


#include "config.h"
#include <gfx/DataBufferImpl.h>
#include <gfx/IDataBuffer.h>
#undef new
#include "Dx12.h"
#include "Dx12Classes.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 vertex buffer.
class Dx12VertexBuffer :
	public DataBufferImpl<IDataBuffer>
{
public:
	// Constructor & destructor.
	Dx12VertexBuffer( ID3D12Device* device, Dx12VertexBufferSet* set, const DataUsage& usage, const DataAccess& access, UINT stride, UINT count );
	~Dx12VertexBuffer();

	// IDataBuffer methods.
	Bool													Map( const MapMode& mode );
	Bool													Unmap();
	void													Resize( UInt count );

private:
	friend class Dx12VertexBufferSet;

	ID3D12Device*											_device;
	Dx12VertexBufferSet*									_set;
	ID3D12Resource*											_buffer;
	D3D12_VERTEX_BUFFER_VIEW								_bufferView;
	Bool													_update;

	void													Destroy();
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12VERTEXBUFFER_
