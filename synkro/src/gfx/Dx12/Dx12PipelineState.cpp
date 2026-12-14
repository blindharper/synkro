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
#include "config.h"
#include "Dx12PipelineState.h"
#include <gfx/GraphicsException.h>
#include <gfx/IBlendState.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12PipelineState::Dx12PipelineState( ID3D12Device* device, ID3D12GraphicsCommandList* commandList ) :
	_device( device ),
	_commandList( commandList ),
	_state( nullptr )
{
}

Dx12PipelineState::~Dx12PipelineState()
{
	Destroy();
}

void Dx12PipelineState::Bind()
{
	// TODO: !!!
	/*if ( _dirty )
	{
		Destroy();
		Prepare();
		_dirty = false;
	}*/

	_commandList->SetPipelineState( _state );
}

void Dx12PipelineState::Destroy()
{
	SafeRelease( _state );
}

void Dx12PipelineState::Prepare()
{
	HRESULT hr = S_OK;

	D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = {};
	Set( desc.RasterizerState );
	Set( desc.DepthStencilState );
	Set( desc.BlendState );
	if ( FAILED(hr = _device->CreateGraphicsPipelineState(&desc, __uuidof(ID3D12PipelineState), (void**)&_state)) )
		throw GraphicsException( Str::PipelineStateCreateFail, String::Format(Str::CallFail, L"ID3D12Device::CreateGraphicsPipelineState()"), Dx12::ToString(hr) );
}

void Dx12PipelineState::Set( D3D12_RASTERIZER_DESC& state )
{
	state = {};
	state.FillMode				= Dx12::Convert( _rasterizerState->GetFillMode() );
	state.CullMode				= Dx12::Convert( _rasterizerState->GetCullMode() );
	state.FrontCounterClockwise	= FALSE;
	state.DepthBias				= _rasterizerState->GetDepthBias();
	state.DepthBiasClamp		= _rasterizerState->GetDepthBiasClamp();
	state.SlopeScaledDepthBias	= _rasterizerState->GetSlopeScaledDepthBias();
	state.DepthClipEnable		= TRUE;
	state.MultisampleEnable		= _rasterizerState->IsMultisampleEnabled() ? TRUE : FALSE;
	state.AntialiasedLineEnable	= _rasterizerState->IsAntialiasingEnabled() ? TRUE : FALSE;
}

void Dx12PipelineState::Set( D3D12_DEPTH_STENCIL_DESC& state )
{
	state.DepthEnable					= _depthStencilState->IsDepthEnabled() ? TRUE : FALSE;
	state.DepthWriteMask				= _depthStencilState->IsDepthWriteEnabled() ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO;
	state.DepthFunc						= Dx12::Convert( _depthStencilState->GetDepthFunction() );
	state.StencilEnable					= _depthStencilState->IsStencilEnabled() ? TRUE : FALSE;
	state.StencilReadMask				= _depthStencilState->GetReadMask();
	state.StencilWriteMask				= _depthStencilState->GetWriteMask();
	state.FrontFace.StencilFailOp		= Dx12::Convert( _depthStencilState->GetFrontFailOperation() );
	state.FrontFace.StencilDepthFailOp	= Dx12::Convert( _depthStencilState->GetFrontDepthFailOperation() );
	state.FrontFace.StencilPassOp		= Dx12::Convert( _depthStencilState->GetFrontPassOperation() );
	state.FrontFace.StencilFunc			= Dx12::Convert( _depthStencilState->GetFrontStencilFunction() );
	state.BackFace.StencilFailOp		= Dx12::Convert( _depthStencilState->GetBackFailOperation() );
	state.BackFace.StencilDepthFailOp	= Dx12::Convert( _depthStencilState->GetBackDepthFailOperation() );
	state.BackFace.StencilPassOp		= Dx12::Convert( _depthStencilState->GetBackPassOperation() );
	state.BackFace.StencilFunc			= Dx12::Convert( _depthStencilState->GetBackStencilFunction() );
}

void Dx12PipelineState::Set( D3D12_BLEND_DESC& state )
{
	state.IndependentBlendEnable		= TRUE;
	state.AlphaToCoverageEnable			= _blendStates->IsAlphaToCoverageEnabled();
	UInt cnt = _blendStates->GetSize();
	for ( UInt i = 0; i < cnt; ++i )
	{
		IBlendState* blendState = _blendStates->Get( i );
		D3D12_RENDER_TARGET_BLEND_DESC& target = state.RenderTarget[i];
		target.BlendEnable				= blendState->IsEnabled() ? TRUE : FALSE;
		target.BlendOp					= Dx12::Convert( blendState->GetColorOperation() );
		target.SrcBlend					= Dx12::Convert( blendState->GetColorSrcMode() );
		target.DestBlend				= Dx12::Convert( blendState->GetColorDstMode() );
		target.BlendOpAlpha				= Dx12::Convert( blendState->GetAlphaOperation() );
		target.SrcBlendAlpha			= Dx12::Convert( blendState->GetAlphaSrcMode() );
		target.DestBlendAlpha			= Dx12::Convert( blendState->GetAlphaDstMode() );
		target.RenderTargetWriteMask	= Dx12::Convert( blendState->GetWriteChannels() );
	}
}


} // gfx


} // synkro
