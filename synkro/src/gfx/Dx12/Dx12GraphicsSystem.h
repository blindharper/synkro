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
// Purpose: DirectX 12 graphics system implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12GRAPHICSSYSTEM_
#define _SYNKRO_GFX_DX12GRAPHICSSYSTEM_


#include "config.h"
#include <gfx/GraphicsSystemImpl.h>
#include <gfx/IGraphicsSystem.h>
#include <combaseapi.h>


struct IDXGIDebug1;
struct IDXGIFactory4;
// struct IDXGIAdapter1; TODO: Remove???


namespace synkro
{


namespace gfx
{


// DirectX 12 graphics system implementation.
class Dx12GraphicsSystem :
	public GraphicsSystemImpl<IGraphicsSystem>
{
public:
	// Constructor & destructor.
	Dx12GraphicsSystem( diag::ILog* log );
	~Dx12GraphicsSystem();

	// IGraphicsSystem methods.
	IGraphicsDevice*										CreateDevice( UInt index );

private:
	lang::Vector<IUnknown*>									_adapters;
	HMODULE													_dllDxGi;
	HMODULE													_dllDx10;
	HMODULE													_dllDx12;
	HMODULE													_dllDComp;
	IDXGIDebug1*											_debug;
	IDXGIFactory4*											_factory;

	HMODULE													LoadLib( const lang::String& lib, UInt version );
	FARPROC													GetEntryPoint( HMODULE module, const char* name );
	Bool													GetCaps( IUnknown* adapter, GraphicsDeviceDesc& desc );
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12GRAPHICSSYSTEM_
