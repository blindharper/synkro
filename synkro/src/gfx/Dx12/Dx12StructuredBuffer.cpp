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
// Purpose: DX12 typed structured implementation.
//==============================================================================
#include "config.h"
#include "Dx12StructuredBuffer.h"
#include <gfx/Dx/DxGi.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12StructuredBuffer::Dx12StructuredBuffer( ID3D12Device* device, const DataUsage& usage, UInt stride, UInt count ) :
	StructuredBufferImpl<IStructuredBuffer>( stride, count ),
	Dx12ResourceImpl<Dx12Resource>( /*context*/ ),
	_buffer( nullptr )
{
	HRESULT hr = S_OK;

	D3D12_HEAP_PROPERTIES props = {};
	props.Type					= D3D12_HEAP_TYPE_DEFAULT;
	props.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	props.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	props.CreationNodeMask		= 1;
	props.VisibleNodeMask		= 1;

	// Create buffer.
	D3D12_RESOURCE_DESC desc;
	desc.Alignment				= 0;
	desc.DepthOrArraySize		= 1;
	desc.Dimension				= D3D12_RESOURCE_DIMENSION_BUFFER;
	desc.Flags					= D3D12_RESOURCE_FLAG_NONE;
	desc.Format					= DXGI_FORMAT_UNKNOWN;
	desc.Height					= 1;
	desc.Layout					= D3D12_TEXTURE_LAYOUT_UNKNOWN;
	desc.MipLevels				= 1;
	desc.SampleDesc.Count		= 1;
	desc.SampleDesc.Quality		= 0;
	desc.Width					= stride*count;
	if ( FAILED(hr = device->CreateCommittedResource(&props, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, nullptr, __uuidof(ID3D12Resource), (void**)&_buffer)) )
		throw GraphicsException( L"Failed to create structured buffer resource.", String::Format(Str::CallFail, L"ID3D12Device::CreateCommittedResource()"), Dx12::ToString(hr) );

	// Create resource view.
	D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
	viewDesc.Format						= DXGI_FORMAT_UNKNOWN;
	viewDesc.ViewDimension				= D3D12_SRV_DIMENSION_BUFFER;
	viewDesc.Shader4ComponentMapping	= D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
	viewDesc.Buffer.FirstElement		= 0;
	viewDesc.Buffer.NumElements			= count;
	viewDesc.Buffer.StructureByteStride	= stride;

	// TODO: allocate _srv.ptr !!!
	device->CreateShaderResourceView( _buffer, &viewDesc, _srv );
}

Dx12StructuredBuffer::~Dx12StructuredBuffer()
{
	SafeRelease( _buffer );
}

void Dx12StructuredBuffer::Set( const Byte* value, UInt size )
{
	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;

	Byte* data = nullptr;
	HRESULT hr = _buffer->Map( 0, &range, (void**)&data );
	if ( SUCCEEDED(hr) )
	{
		Copy<Byte>( (Byte*)data, value, size );
		_buffer->Unmap( 0, nullptr );
	}
}


} // gfx


} // synkro
