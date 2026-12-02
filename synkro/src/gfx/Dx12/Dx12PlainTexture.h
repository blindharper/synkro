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
#ifndef _SYNKRO_GFX_DX12PLAINTEXTURE_
#define _SYNKRO_GFX_DX12PLAINTEXTURE_


#include "config.h"
#include <gfx/PlainTextureImpl.h>
#include <gfx/IPlainTexture.h>
#undef new
#include "Dx12.h"
/*#include "Dx12Resource.h"
#include "Dx12ResourceImpl.h"*/
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DirectX 12 plain texture implementation.
class Dx12PlainTexture :
	public PlainTextureImpl<IPlainTexture>/*,
	public Dx12ResourceImpl<Dx12Resource>*/
{
public:
	// Constructor & destructor.
	Dx12PlainTexture( ID3D12Device* device, const DataUsage& usage, UInt width, UInt height, const img::PixelFormat& format, UInt levelCount, UInt elementCount );
	~Dx12PlainTexture();

	// ITexture methods.
	void													GenerateLevels();

	// IPlainTexture methods.
	Bool													SetData( UInt element, UInt level, UInt width, UInt height, UInt stride, const img::PixelFormat& format, const Byte* data );

private:
	ID3D12Device*											_device;
	ID3D12Resource*											_texture;
	D3D12_CPU_DESCRIPTOR_HANDLE								_srv;
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12PLAINTEXTURE_
