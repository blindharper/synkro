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
// Purpose: DX12 based sampler state implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12SAMPLERSTATE_
#define _SYNKRO_GFX_DX12SAMPLERSTATE_


#include "config.h"
#include <gfx/SamplerStateImpl.h>
#include <gfx/ISamplerState.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 based sampler state implementation.
class Dx12SamplerState :
	public SamplerStateImpl<ISamplerState>
{
public:
	// Constructors & destructor.
	Dx12SamplerState( ID3D12Device* device );
	Dx12SamplerState( const Dx12SamplerState& other );
	~Dx12SamplerState();

	// ISamplerState methods.
	ISamplerState*											Clone() const;

	// Other methods.
	void*													GetState();

private:
	ID3D12Device*											_device;
	void*													_state;

	void													Destroy();
	void													Prepare();
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12SAMPLERSTATE_
