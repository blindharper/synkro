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
// Purpose: Generic DX12 resource implementation.
//=============================================================================
#ifndef _SYNKRO_GFX_DX12RESOURCEIMPL_
#define _SYNKRO_GFX_DX12RESOURCEIMPL_


#include "config.h"
#include <d3d12.h>
#include <internal/SafeRelease.h>


namespace synkro
{


namespace gfx
{


// Generic DX12 base resource implementation.
template <class T>
class Dx12ResourceImpl :
	public T
{
public:
	// Constructor and destructor.
	Dx12ResourceImpl( /*Dx12Context* context*/ );
	virtual ~Dx12ResourceImpl();

	// Dx12Resource methods.
	virtual void											GenerateMipmaps();
	virtual D3D12_CPU_DESCRIPTOR_HANDLE						AsDx12ShaderResourceView() const;

protected:
	/*Dx12Context												_context;*/
	D3D12_CPU_DESCRIPTOR_HANDLE								_srv;
};


#include "Dx12ResourceImpl.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12RESOURCEIMPL_
