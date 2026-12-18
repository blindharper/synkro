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
// Purpose: Defines DX12 program parameter.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12PROGRAMPARAM_
#define _SYNKRO_GFX_DX12PROGRAMPARAM_


#include "config.h"
#include <gfx/ProgramParamEx.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 program parameter.
class Dx12ProgramParam :
	public ProgramParamEx
{
public:
	// Constructors.
	Dx12ProgramParam( const lang::String& name );
	Dx12ProgramParam();

	ID3D12Resource*											Buffer;
	UInt													BufferOffset;
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12PROGRAMPARAM_
