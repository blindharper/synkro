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
// Purpose: DX12 resource.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12RESOURCE_
#define _SYNKRO_GFX_DX12RESOURCE_


#include "config.h"
#include <d3d12.h>


namespace synkro
{


namespace gfx
{


// DirectX 12 base resource.
class Dx12Resource
{
public:
	// Generates full set of mipmap levels.
	virtual void											GenerateMipmaps() = 0;

	// Returns underlying DX12 resource view.
	virtual D3D12_CPU_DESCRIPTOR_HANDLE						AsDx12ShaderResourceView() const = 0;
};


// Casts object to Dx12Resource.
#define AsDx12Resource( OBJ ) dynamic_cast<Dx12Resource*>( OBJ )


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12RESOURCE_
