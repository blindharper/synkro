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
// Purpose: DX12 structured buffer implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12STRUCTUREDBUFFER_
#define _SYNKRO_GFX_DX12STRUCTUREDBUFFER_


#include "config.h"
#include <gfx/StructuredBufferImpl.h>
#include <gfx/IStructuredBuffer.h>
#undef new
#include "Dx12.h"
/*#include "Dx12Resource.h"
#include "Dx12ResourceImpl.h"*/
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DirectX 12 structured buffer implementation.
class Dx12StructuredBuffer :
	public StructuredBufferImpl<IStructuredBuffer>/*,
	public Dx12ResourceImpl<Dx12Resource>*/
{
public:
	// Constructor & destructor.
	Dx12StructuredBuffer( ID3D12Device* device, const DataUsage& usage, UInt stride, UInt count );
	~Dx12StructuredBuffer();

	// IStructuredBuffer methods.
	void													Set( const Byte* value, UInt size );

private:
	ID3D12Resource*											_buffer;
	D3D12_CPU_DESCRIPTOR_HANDLE								_srv;
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12STRUCTUREDBUFFER_
