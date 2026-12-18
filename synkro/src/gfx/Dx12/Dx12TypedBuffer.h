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
#ifndef _SYNKRO_GFX_DX12TYPEDBUFFER_
#define _SYNKRO_GFX_DX12TYPEDBUFFER_


#include "config.h"
#include <gfx/TypedBufferImpl.h>
#include <gfx/ITypedBuffer.h>
#undef new
#include "Dx12.h"
#include "Dx12Resource.h"
#include "Dx12ResourceImpl.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DirectX 12 typed buffer implementation.
class Dx12TypedBuffer :
	public TypedBufferImpl<ITypedBuffer>,
	public Dx12ResourceImpl<Dx12Resource>
{
public:
	// Constructor & destructor.
	Dx12TypedBuffer( ID3D12Device* device, const DataUsage& usage, const ProgramDataType& dataType, UInt count );
	~Dx12TypedBuffer();

	// ITypedBuffer methods.
	void													Set( const Float* value, UInt count );
	void													Set( const math::Vector2* value, UInt count );
	void													Set( const math::Vector3* value, UInt count );
	void													Set( const math::Vector4* value, UInt count );
	void													Set( const math::Matrix4x4* value, UInt count );

private:
	ID3D12Resource*											_buffer;
	D3D12_CPU_DESCRIPTOR_HANDLE								_srv;

	DXGI_FORMAT												GetFormat( const ProgramDataType& dataType );
	UInt													GetElementFactor( const ProgramDataType& dataType );
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12TYPEDBUFFER_
