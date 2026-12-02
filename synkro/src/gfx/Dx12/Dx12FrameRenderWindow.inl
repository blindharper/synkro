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
SYNKRO_INLINE Bool Dx12FrameRenderWindow::Bind()
{
	HRESULT hr = _swapChain->Present( 0, DXGI_PRESENT_TEST );
	switch ( hr )
	{
		case DXGI_ERROR_DEVICE_REMOVED:
			return false;
	}

	_commandList->OMSetRenderTargets( 1, &_rtv, TRUE, nullptr );
	_commandList->RSSetViewports( 1, &_viewport );

	return true;
}

SYNKRO_INLINE void Dx12FrameRenderWindow::Clear()
{
	_commandList->ClearRenderTargetView( _rtv, &_defaultColor.x, 0, nullptr );
}

SYNKRO_INLINE Bool Dx12FrameRenderWindow::Present()
{
	return SUCCEEDED( _swapChain->Present(_syncInterval, 0) );
}
