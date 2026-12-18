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
// Purpose: DX12 view rendering window implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12VIEWRENDERWINDOW_
#define _SYNKRO_GFX_DX12VIEWRENDERWINDOW_


#include "config.h"
#include "Dx12Classes.h"
#include <gfx/ViewRenderWindowImpl.h>
#include <gfx/IViewRenderWindow.h>
#include "Dx12.h"


namespace synkro
{


namespace gfx
{


// DirectX 12 view rendering window implementation.
class Dx12ViewRenderWindow :
	public ViewRenderWindowImpl<IViewRenderWindow>
{
public:
	// Constructor & destructor.
	Dx12ViewRenderWindow( IDXGIFactory4* factory, ID3D12CommandQueue* commandQueue, ID3D12GraphicsCommandList* commandList, Dx12GraphicsDevice* device, win::IViewWindow* window, const img::PixelFormat& format, Bool vsync, UInt sampleCount, UInt sampleQuality );
	~Dx12ViewRenderWindow();

	// IRenderWindow methods.
	Bool													Bind();
	void													Clear();
	Bool													Present();

private:
	IDXGIFactory4*											_factory;
	ID3D12Device*											_device;
	ID3D12CommandQueue*										_commandQueue;
	ID3D12GraphicsCommandList*								_commandList;
	IDXGISwapChain1*										_swapChain;
	ID3D12Resource*											_renderTarget;
	D3D12_CPU_DESCRIPTOR_HANDLE								_rtv;
	D3D12_VIEWPORT											_viewport;
	DXGI_SWAP_CHAIN_DESC1									_sd;
	UINT													_syncInterval;
};


#include "Dx12ViewRenderWindow.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12VIEWRENDERWINDOW_
