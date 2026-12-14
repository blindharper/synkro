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
#include "config.h"
#include "Dx12OutputBuffer.h"
#include "Dx12.h"
#include <gfx/GraphicsException.h>
#include <gfx/IProgramStage.h>
#include <gfx/IDataFormat.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12OutputBuffer::Dx12OutputBuffer( ID3D12Device* device, IDataFormat* format, UInt count ) :
	_device( device ),
	_buffer( nullptr ),
	_stride( 0 ),
	_size( count )
{
	HRESULT hr = S_OK;

	// Calculate vertex size.
	UInt vertexSize = 0;
	for ( UInt i = 0; i < format->GetVertexStreamCount(); ++i )
	{
		vertexSize += format->GetVertexStreamDataType( i ).Size();
	}

	// Create buffer.
	D3D12_HEAP_PROPERTIES props = {};
	props.Type					= D3D12_HEAP_TYPE_DEFAULT;
	props.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	props.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	props.CreationNodeMask		= 1;
	props.VisibleNodeMask		= 1;

	D3D12_RESOURCE_DESC desc = {};
	desc.Dimension			= D3D12_RESOURCE_DIMENSION_BUFFER;
	desc.Alignment			= 0;
	desc.Width				= _size;
	desc.Height				= 1;
	desc.DepthOrArraySize	= 1;
	desc.MipLevels			= 1;
	desc.Format				= DXGI_FORMAT_UNKNOWN;
	desc.SampleDesc.Count	= 1;
	desc.SampleDesc.Quality	= 0;
	desc.Layout				= D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	desc.Flags				= D3D12_RESOURCE_FLAG_NONE;

	if ( FAILED(hr = _device->CreateCommittedResource(&props, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_STREAM_OUT, nullptr, __uuidof(ID3D12Resource), (void**)&_buffer)) )
		throw GraphicsException( L"Failed to create output buffer.", String::Format(Str::CallFail, L"ID3D12Device::CreateCommittedResource()"), Dx12::ToString(hr) );
}

Dx12OutputBuffer::~Dx12OutputBuffer()
{
	SafeRelease( _buffer );
}


} // gfx


} // synkro
