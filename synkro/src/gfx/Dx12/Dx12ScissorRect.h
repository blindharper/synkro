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
// Purpose: DX12 based scissor rectangle implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12SCISSORRECT_
#define _SYNKRO_GFX_DX12SCISSORRECT_


#include "config.h"
#include <gfx/RectImpl.h>
#include <gfx/IRect.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 based scissor rectangle.
class Dx12ScissorRect :
	public RectImpl<IRect>
{
public:
	// Constructor.
	Dx12ScissorRect( ID3D12GraphicsCommandList* commandList, Int left, Int top, Int right, Int bottom );

	// IRect methods.
	void													Bind();

private:
	ID3D12GraphicsCommandList*								_commandList;
	D3D12_RECT												_rc;
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12SCISSORRECT_
