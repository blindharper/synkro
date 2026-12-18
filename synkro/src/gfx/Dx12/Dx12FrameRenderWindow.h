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
// Purpose: DX12 frame rendering window implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12FRAMERENDERWINDOW_
#define _SYNKRO_GFX_DX12FRAMERENDERWINDOW_


#include "config.h"
#include "Dx12Classes.h"
#include <gfx/FrameRenderWindowImpl.h>
#include <gfx/IFrameRenderWindow.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DirectX 12 frame rendering window implementation.
class Dx12FrameRenderWindow :
	public FrameRenderWindowImpl<IFrameRenderWindow>
{
public:
	// Constructor & destructor.
	Dx12FrameRenderWindow( IDXGIFactory4* factory, ID3D12CommandQueue* commandQueue, ID3D12GraphicsCommandList* commandList, Dx12GraphicsDevice* device, win::IFrameWindow* window, const DisplayMode& displayMode, Bool vsync, UInt sampleCount, UInt sampleQuality );
	~Dx12FrameRenderWindow();

	// IRenderWindow methods.
	Bool													Bind();
	void													Clear();
	Bool													Present();

	// IFrameRenderWindow methods.
	Bool													SetDisplayMode( const DisplayMode& displayMode );

private:
	IDXGIFactory4*											_factory;
	ID3D12Device*											_device;
	ID3D12DescriptorHeap*									_rtvHeap;
	ID3D12CommandQueue*										_commandQueue;
	ID3D12GraphicsCommandList*								_commandList;
	IDXGISwapChain1*										_swapChain;
	ID3D12Resource*											_renderTarget;
	D3D12_CPU_DESCRIPTOR_HANDLE								_rtv;
	D3D12_VIEWPORT											_viewport;
	DXGI_SWAP_CHAIN_DESC1									_sd;
	UINT													_sampleCount;
	UINT													_sampleQuality;
	UINT													_syncInterval;
};


#include "Dx12FrameRenderWindow.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12FRAMERENDERWINDOW_
