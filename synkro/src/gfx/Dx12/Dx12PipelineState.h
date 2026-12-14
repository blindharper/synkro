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
// Purpose: Defines DX12 pipeline state.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12PIPELINESTATE_
#define _SYNKRO_GFX_DX12PIPELINESTATE_


#include "config.h"
#include <gfx/PipelineStateImpl.h>
#include <gfx/IPipelineState.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW

namespace synkro
{


namespace gfx
{


// DX12 based pipeline state implementation.
class Dx12PipelineState :
	public PipelineStateImpl<IPipelineState>
{
public:
	// Constructor & destructor.
	Dx12PipelineState( ID3D12Device* device, ID3D12GraphicsCommandList* commandList );
	~Dx12PipelineState();

	// IPipelineState methods.
	void													Bind();

private:
	ID3D12Device*											_device;
	ID3D12GraphicsCommandList*								_commandList;
	ID3D12PipelineState*									_state;

	void													Destroy();
	void													Prepare();
	void													Set( D3D12_RASTERIZER_DESC& state );
	void													Set( D3D12_DEPTH_STENCIL_DESC& state );
	void													Set( D3D12_BLEND_DESC& state );
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12PIPELINESTATE_
