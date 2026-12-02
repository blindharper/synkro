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
#include "config.h"
#include "Dx12VertexBuffer.h"
#include "Dx12VertexBufferSet.h"


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12VertexBuffer::Dx12VertexBuffer( ID3D12Device* device, Dx12VertexBufferSet* set, const DataUsage& usage, const DataAccess& access, UINT stride, UINT count ) :
	DataBufferImpl<IDataBuffer>( usage, access, stride, count ),
	_device( device ),
	_set( set ),
	_buffer( nullptr ),
	_update( false )
{
	Resize( count );
	_update = true;
}

Dx12VertexBuffer::~Dx12VertexBuffer()
{
	Destroy();
}

Bool Dx12VertexBuffer::Map( const MapMode& mode )
{
	if ( _data != nullptr )
		return true;

	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;
	return SUCCEEDED( _buffer->Map(0, &range, reinterpret_cast<void**>(&_data)) );
}

Bool Dx12VertexBuffer::Unmap()
{
	if ( _data != nullptr )
	{
		_buffer->Unmap( 0, nullptr );
		_bufferView.BufferLocation	= _buffer->GetGPUVirtualAddress();
		_bufferView.StrideInBytes	= _stride;
		_bufferView.SizeInBytes		= _size*_stride;
		_data = nullptr;
		return true;
	}
	return false;
}

void Dx12VertexBuffer::Resize( UInt count )
{
	Destroy();
	_size = count;

	D3D12_HEAP_PROPERTIES props = {};
	props.Type					= D3D12_HEAP_TYPE_DEFAULT;
	props.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	props.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	props.CreationNodeMask		= 1;
	props.VisibleNodeMask		= 1;

	D3D12_RESOURCE_DESC desc = {};
	desc.Dimension			= D3D12_RESOURCE_DIMENSION_BUFFER;
	desc.Alignment			= 0;
	desc.Width				= _size*_stride;
	desc.Height				= 1;
	desc.DepthOrArraySize	= 1;
	desc.MipLevels			= 1;
	desc.Format				= DXGI_FORMAT_UNKNOWN;
	desc.SampleDesc.Count	= 1;
	desc.SampleDesc.Quality	= 0;
	desc.Layout				= D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	desc.Flags				= D3D12_RESOURCE_FLAG_NONE;

	HRESULT hr = S_OK;
	if ( FAILED(hr = _device->CreateCommittedResource(&props, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_INDEX_BUFFER, nullptr, __uuidof(ID3D12Resource), (void**)&_buffer)) )
		throw GraphicsException( L"Failed to create vertex buffer.", String::Format(Str::CallFail, L"ID3D12Device::CreateCommittedResource()"), Dx12::ToString(hr) );

	if ( _update )
	{
		_set->UpdateBuffer( this );
	}
}

void Dx12VertexBuffer::Destroy()
{
	SafeRelease( _buffer );
}


} // gfx


} // synkro
