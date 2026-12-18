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
#include "config.h"
#include "Dx12FrameRenderWindow.h"
#include "Dx12GraphicsDevice.h"
#include <gfx/Dx/DxGi.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::img;
using namespace synkro::lang;
using namespace synkro::win;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12FrameRenderWindow::Dx12FrameRenderWindow( IDXGIFactory4* factory, ID3D12CommandQueue* commandQueue, ID3D12GraphicsCommandList* commandList, Dx12GraphicsDevice* device, IFrameWindow* window, const DisplayMode& displayMode, Bool vsync, UInt sampleCount, UInt sampleQuality ) :
	FrameRenderWindowImpl<IFrameRenderWindow>( device, window, sampleCount ),
	_factory( factory ),
	_device( device->_device ),
	_rtvHeap( device->_rtvHeap ),
	_commandQueue( commandQueue ),
	_commandList( commandList ),
	_swapChain( nullptr ),
	_renderTarget( nullptr ),
	_sampleCount( sampleCount ),
	_sampleQuality( sampleQuality ),
	_syncInterval( vsync ? 1 : 0 )
{
	Zero( &_sd );
	SetDisplayMode( displayMode );
}

Dx12FrameRenderWindow::~Dx12FrameRenderWindow()
{
	/*SafeRelease(_rtv);*/
	SafeRelease( _renderTarget );

	if ( _swapChain != nullptr )
	{
		// Put swap chain to windowed mode before releasing it.
		_swapChain->SetFullscreenState( FALSE, nullptr );
		_swapChain->Release();
		_swapChain = nullptr;
	}
}

Bool Dx12FrameRenderWindow::SetDisplayMode( const DisplayMode& displayMode )
{
	// Release references to device resources.
	/*SafeRelease(_rtv);*/
	SafeRelease( _renderTarget );

	if ( _swapChain != nullptr )
	{
		// Put swap chain to windowed mode before releasing it.
		_swapChain->SetFullscreenState( FALSE, nullptr );
		_swapChain->Release();
		_swapChain = nullptr;
	}

	// Prepare presentation parameters.
	DXGI_SWAP_CHAIN_DESC1 sd = {};
	PixelFormat format		= (displayMode.Depth == 32) ? PixelFormat::R8G8B8A8 : PixelFormat::R5G6B5;
	sd.Width				= displayMode.Width;
	sd.Height				= displayMode.Height;
	sd.Format				= DxGi::Convert( format );
	sd.SampleDesc.Count		= _sampleCount;
	sd.SampleDesc.Quality	= _sampleQuality;
	sd.BufferUsage			= DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.BufferCount			= 2;
	sd.SwapEffect			= DXGI_SWAP_EFFECT_FLIP_DISCARD;
	sd.Flags				= DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	HRESULT hr = S_OK;
	if ( FAILED(hr = _factory->CreateSwapChainForHwnd(_commandQueue, (HWND)_window->GetHandle(), &sd, nullptr, nullptr, &_swapChain)) )
		throw GraphicsException( Str::RenderWindowFail, String::Format(Str::CallFail, L"IDXGIFactory2::CreateSwapChainForHwnd()"), Dx12::ToString(hr) );

	// Create back buffer resource.
	if ( FAILED(hr = _swapChain->GetBuffer(0, __uuidof(ID3D12Resource), (void**)&_renderTarget)) )
		throw GraphicsException( Str::RenderWindowFail, String::Format(Str::CallFail, L"IDXGISwapChain::GetBuffer()"), Dx12::ToString(hr) );

	// Create render target view.
	D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
	rtvDesc.Format			= sd.Format;
	rtvDesc.ViewDimension	= D3D12_RTV_DIMENSION_TEXTURE2D;
	_rtv = _rtvHeap->GetCPUDescriptorHandleForHeapStart();
	_device->CreateRenderTargetView( _renderTarget, &rtvDesc, _rtv );

	if ( displayMode.Fullscreen != _displayMode.Fullscreen )
	{
		if ( FAILED(hr = _swapChain->SetFullscreenState((BOOL)displayMode.Fullscreen, nullptr)) )
			return false;
	}

	// TODO: !!!
	/*// Adjust window size to get the desired client area size.
	if ( !displayMode.Fullscreen )
	{
		if ( FAILED(hr = _swapChain->ResizeTarget(&sd.BufferDesc)) )
			return false;
	}*/

	// Create viewport.
	_viewport.TopLeftX		= 0.0f;
	_viewport.TopLeftY		= 0.0f;
	_viewport.Width			= displayMode.Width;
	_viewport.Height		= displayMode.Height;
	_viewport.MinDepth		= 0.0f;
	_viewport.MaxDepth		= 1.0f;

	// Remember presentation parameters.
	_displayMode = displayMode;
	_clientFormat = (displayMode.Depth == 32) ? PixelFormat::B8G8R8A8 : PixelFormat::R5G6B5;
	_format = format;
	_sd = sd;

	// Signal success.
	return true;
}


} // gfx


} // synkro
