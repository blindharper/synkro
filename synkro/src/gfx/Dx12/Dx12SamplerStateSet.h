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
// Purpose: DX12 sampler state set implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12SAMPLERSTATESET_
#define _SYNKRO_GFX_DX12SAMPLERSTATESET_


#include "config.h"
#include <gfx/SamplerStateSetImpl.h>
#include <gfx/ISamplerStateSet.h>
#include <gfx/GraphicsException.h>
#undef new
#include "Dx12.h"
#include "Dx12SamplerState.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 sampler state set.
class Dx12SamplerStateSet :
	public SamplerStateSetImpl<ISamplerStateSet>
{
public:
	// Constructors.
	Dx12SamplerStateSet( /*Dx12Context* context, */ID3D12ShaderReflection*reflect, const ProgramStageType& type, UINT startSlot);
	Dx12SamplerStateSet( const Dx12SamplerStateSet& other );

	// ISamplerStateSet methods.
	void													Bind();
	ISamplerStateSet*										Clone( UInt ownerID ) const;

private:
	// TOFO: lang::Vector<ID3D12SamplerState*>						_samplers;
	UINT													_startSlot;
	/*Dx12Context												_context;*/
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12SAMPLERSTATESET_
