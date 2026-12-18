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
// Purpose: DX12 typed buffer implementation.
//==============================================================================
#include "config.h"
#include "Dx12TypedBuffer.h"
#include <gfx/Dx/DxGi.h>
#include "../ProgramDataTypeConst.h"


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::img;
using namespace synkro::lang;
using namespace synkro::math;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12TypedBuffer::Dx12TypedBuffer( ID3D12Device* device, const DataUsage& usage, const ProgramDataType& dataType, UInt count ) :
	TypedBufferImpl<ITypedBuffer>( dataType, count ),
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
	desc.Width					= count*dataType.Size();
	if ( FAILED(hr = device->CreateCommittedResource(&props, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, nullptr, __uuidof(ID3D12Resource), (void**)&_buffer)) )
		throw GraphicsException( L"Failed to create typed buffer resource.", String::Format(Str::CallFail, L"ID3D12Device::CreateCommittedResource()"), Dx12::ToString(hr) );

	// Create resource view.
	D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
	viewDesc.Format						= DXGI_FORMAT_UNKNOWN;
	viewDesc.ViewDimension				= D3D12_SRV_DIMENSION_BUFFER;
	viewDesc.Shader4ComponentMapping	= D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
	viewDesc.Buffer.FirstElement		= 0;
	viewDesc.Buffer.NumElements			= count;
	viewDesc.Buffer.StructureByteStride	= count*GetElementFactor( dataType );

	// TODO: allocate _srv.ptr !!!
	device->CreateShaderResourceView( _buffer, &viewDesc, _srv );
}

Dx12TypedBuffer::~Dx12TypedBuffer()
{
	SafeRelease( _buffer );
}

void Dx12TypedBuffer::Set( const Float* value, UInt count )
{
	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;

	Byte* data = nullptr;
	HRESULT hr = _buffer->Map( 0, &range, (void**)&data );
	if ( SUCCEEDED(hr) )
	{
		Copy<Float>( (Float*)data, value, count );
		_buffer->Unmap( 0, nullptr );
	}
}

void Dx12TypedBuffer::Set( const Vector2* value, UInt count )
{
	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;

	Byte* data = nullptr;
	HRESULT hr = _buffer->Map( 0, &range, (void**)&data );
	if ( SUCCEEDED(hr) )
	{
		Copy<Vector2>( (Vector2*)data, value, count );
		_buffer->Unmap( 0, nullptr );
	}
}

void Dx12TypedBuffer::Set( const Vector3* value, UInt count )
{
	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;

	Byte* data = nullptr;
	HRESULT hr = _buffer->Map( 0, &range, (void**)&data );
	if ( SUCCEEDED(hr) )
	{
		Copy<Vector3>( (Vector3*)data, value, count );
		_buffer->Unmap( 0, nullptr );
	}
}

void Dx12TypedBuffer::Set( const Vector4* value, UInt count )
{
	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;

	Byte* data = nullptr;
	HRESULT hr = _buffer->Map( 0, &range, (void**)&data );
	if ( SUCCEEDED(hr) )
	{
		Copy<Vector4>( (Vector4*)data, value, count );
		_buffer->Unmap( 0, nullptr );
	}
}

void Dx12TypedBuffer::Set( const Matrix4x4* value, UInt count )
{
	D3D12_RANGE range = {};
	range.Begin	= 0;
	range.End	= 0;

	Byte* data = nullptr;
	HRESULT hr = _buffer->Map( 0, &range, (void**)&data );
	if ( SUCCEEDED(hr) )
	{
		Copy<Matrix4x4>( (Matrix4x4*)data, value, count );
		_buffer->Unmap( 0, nullptr );
	}
}

DXGI_FORMAT Dx12TypedBuffer::GetFormat( const ProgramDataType& dataType )
{
	switch ( dataType )
	{
		case PROGRAM_DATA_TYPE_BOOL:					return DXGI_FORMAT_R8_UINT;
		case PROGRAM_DATA_TYPE_INT:						return DXGI_FORMAT_R8_UINT;
		case PROGRAM_DATA_TYPE_FLOAT:					return DXGI_FORMAT_R32_FLOAT;
		case PROGRAM_DATA_TYPE_VECTOR2:					return DXGI_FORMAT_R32G32_FLOAT;
		case PROGRAM_DATA_TYPE_VECTOR3:					return DXGI_FORMAT_R32G32B32_FLOAT;
		case PROGRAM_DATA_TYPE_VECTOR4:					return DXGI_FORMAT_R32G32B32A32_FLOAT;
		case PROGRAM_DATA_TYPE_MATRIX3X3:				return DXGI_FORMAT_R32G32B32_FLOAT;
		case PROGRAM_DATA_TYPE_MATRIX4X4:				return DXGI_FORMAT_R32G32B32A32_FLOAT;
		case PROGRAM_DATA_TYPE_MATRIX4X4_TRANSPOSED:	return DXGI_FORMAT_R32G32B32A32_FLOAT;
	}

	return DXGI_FORMAT_UNKNOWN;
}

UInt Dx12TypedBuffer::GetElementFactor( const ProgramDataType& dataType )
{
	switch ( dataType )
	{
		case PROGRAM_DATA_TYPE_MATRIX3X3:				return 3;
		case PROGRAM_DATA_TYPE_MATRIX4X4:				return 4;
		case PROGRAM_DATA_TYPE_MATRIX4X4_TRANSPOSED:	return 4;
	}

	return 1;
}

} // gfx


} // synkro
