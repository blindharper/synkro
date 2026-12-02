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
// Purpose: DX12 plain texture implementation.
//==============================================================================
#include "config.h"
#include "Dx12PlainTexture.h"
#include <gfx/Dx/DxGi.h>


//------------------------------------------------------------------------------

using namespace synkro::img;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12PlainTexture::Dx12PlainTexture( ID3D12Device* device, const DataUsage& usage, UInt width, UInt height, const PixelFormat& format, UInt levelCount, UInt elementCount ) :
	PlainTextureImpl<IPlainTexture>( width, height, format, levelCount, elementCount ),
	/*Dx12ResourceImpl<Dx12Resource>(context),*/
	_device( device ),
	_texture( nullptr )
{
	HRESULT hr = S_OK;

	D3D12_HEAP_PROPERTIES props = {};
	props.Type					= D3D12_HEAP_TYPE_DEFAULT;
	props.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	props.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	props.CreationNodeMask		= 1;
	props.VisibleNodeMask		= 1;
	
	// Create texture.
	DXGI_FORMAT fmt = DxGi::Convert( format );
	D3D12_RESOURCE_DESC desc = {};
	desc.Width				= width;
	desc.Height				= height;
	desc.MipLevels			= levelCount;
	desc.DepthOrArraySize	= elementCount;
	desc.Format				= fmt;
	desc.SampleDesc.Count	= 1;
	desc.SampleDesc.Quality	= 0;
	desc.Flags				= D3D12_RESOURCE_FLAG_NONE;
	desc.Dimension			= D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	if ( FAILED(hr = _device->CreateCommittedResource(&props, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, nullptr, __uuidof(ID3D12Resource), (void**)&_texture)) )
		throw GraphicsException( L"Failed to create texture.", String::Format(L"Width = {0}, Height = {1}, Pixel format = {2}", width, height, DxGi::ToString(fmt)), Dx12::ToString(hr) );

	// Create resource view.
    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MipLevels = desc.MipLevels;
	_device->CreateShaderResourceView( _texture, nullptr, _srv );

	// Remember level count.
	_levelCount = levelCount;
}

Dx12PlainTexture::~Dx12PlainTexture()
{
	SafeRelease( _texture );
}

void Dx12PlainTexture::GenerateLevels()
{
	// TODO: Dx12ResourceImpl<Dx12Resource>::GenerateMipmaps();
}

Bool Dx12PlainTexture::SetData( UInt element, UInt level, UInt width, UInt height, UInt stride, const PixelFormat& format, const Byte* data )
{
	assert( level < _levelCount );

	// TODO: Uncomment!!!
	/*UINT subres = D3D12CalcSubresource(level, element, _levelCount);
	_device->UpdateSubresource( _texture, subres, nullptr, data, stride, 0 );*/
	return true;
}


} // gfx


} // synkro
