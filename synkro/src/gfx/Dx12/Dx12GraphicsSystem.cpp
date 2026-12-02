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
#include "config.h"
#include "Dx12GraphicsSystem.h"
#include "Dx12GraphicsDevice.h"
#include "Dx12.h"
#include <gfx/Dx/DxGi.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::diag;
using namespace synkro::io;
using namespace synkro::lang;

//------------------------------------------------------------------------------


// DXGI library name.
#define DXGI_DLL L"dxgi.dll"

// Direct3D 10 library name.
#define D3D10_DLL L"d3d10.dll"

// Direct3D 12 library name.
#define D3D12_DLL L"d3d12.dll"

// Direct3D compiler library name.
#define D3D_COMPILER_DLL L"d3dcompiler"


namespace synkro
{


namespace gfx
{


Dx12GraphicsSystem::Dx12GraphicsSystem( ILog* log ) :
	GraphicsSystemImpl<IGraphicsSystem>( L"Direct3D 12", nullptr, log ),
	_adapters( A(IUnknown*) ),
	_dllDxGi( nullptr ),
	_dllDx12( nullptr ),
	_dllDComp( nullptr ),
	_debug( nullptr ),
	_factory( nullptr )
{
	HRESULT hr = S_OK;

	// Make sure DXGI is installed.
	if ( (_dllDxGi = ::LoadLibrary(DXGI_DLL)) == nullptr )
		throw GraphicsException( String::Format(Str::InitializeFail, L"DXGI"), String::Format(Str::NotFound, DXGI_DLL), String::Empty );

	// Initialize DXGI.
	LogInfo( MessagePriority::Lowest, Formatter::Format(Str::Initializing, L"DXGI") );

	UINT dwFlags = 0;

#ifdef SYNKRO_DEBUG
	LPDXGIGETDEBUGINTERFACE1 pDXGIGetDebugInterface1 = (LPDXGIGETDEBUGINTERFACE1)::GetProcAddress( _dllDxGi, "DXGIGetDebugInterface1" );
	if ( (pDXGIGetDebugInterface1 == nullptr) || FAILED(hr = pDXGIGetDebugInterface1(0, __uuidof(IDXGIDebug1), (void**)(&_debug))) )
		throw GraphicsException( String::Format(Str::InitializeFail, L"DXGI"), DxGi::ToString(hr) );

	// Enable debug layers.
	_debug->EnableLeakTrackingForThread();
	dwFlags |= DXGI_CREATE_FACTORY_DEBUG;
#endif // SYNKRO_DEBUG

	LPCREATEDXGIFACTORY2 pCreateDXGIFactory2 = (LPCREATEDXGIFACTORY2)::GetProcAddress( _dllDxGi, "CreateDXGIFactory2" );
	if ( (pCreateDXGIFactory2 == nullptr) || FAILED(hr = pCreateDXGIFactory2(dwFlags, __uuidof(IDXGIFactory4), (void**)(&_factory))) )
		throw GraphicsException( String::Format(Str::InitializeFail, L"DXGI"), DxGi::ToString(hr) );
	
	LogInfo( MessagePriority::Lowest, Formatter::Format(Str::Done) );

	// Make sure Direct3D 12 runtime is installed.
	LogInfo( MessagePriority::Lowest, Formatter::Format(Str::Initializing, L"Direct3D 12") );
	if ( (_dllDx12 = ::LoadLibrary(D3D12_DLL)) == nullptr )
		throw GraphicsException( String::Format(Str::InitializeFail, L"Direct3D 12"), String::Format(Str::NotFound, D3D12_DLL) );
	Dx12::CreateDevice = (LPD3D12CREATEDEVICE)::GetProcAddress( _dllDx12, "D3D12CreateDevice" );

	// Make sure Direct3D 10 runtime is installed.
	if ( (_dllDx10 = ::LoadLibrary(D3D10_DLL)) == nullptr )
		throw GraphicsException( String::Format(Str::InitializeFail, L"Direct3D 12"), String::Format(Str::NotFound, D3D10_DLL), String::Empty );

	// Make sure Direct3D compiler is installed.
	if ( (_dllDComp = LoadLib(D3D_COMPILER_DLL, 50)) == nullptr )
		throw GraphicsException( String::Format(Str::InitializeFail, L"Direct3D 12"), String::Format(Str::NotFound, D3D_COMPILER_DLL), String::Empty );

	// Find required entry points.
	Dx12::CreateBlob = (LPD3D10CREATEBLOB)GetEntryPoint( _dllDx10, "D3D10CreateBlob" );
	Dx12::Reflect = (LPD3DREFLECT)GetEntryPoint( _dllDComp, "D3DReflect" );
	Dx12::Compile = (LPD3DCOMPILE)GetEntryPoint(_dllDComp, "D3DCompile");
	LogInfo( MessagePriority::Lowest, Formatter::Format(Str::Done) );

	// Find available hardware devices.
	UINT i = 0;
	IDXGIAdapter1* hardwareAdapter = nullptr;
	IDXGIFactory6* factory6 = nullptr;
	Bool foundHardware = false;
	if ( SUCCEEDED(hr = _factory->QueryInterface(__uuidof(IDXGIFactory6), (void**)(&factory6))) )
	{
		for ( UINT i = 0; SUCCEEDED(hr = factory6->EnumAdapterByGpuPreference(i, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, __uuidof(IDXGIAdapter1), (void**)(&hardwareAdapter))); ++i )
		{
			DXGI_ADAPTER_DESC1 ad;
			hardwareAdapter->GetDesc1( &ad );

			// Skip Basic Render Driver adapter.
			if ( ad.Flags & DXGI_ADAPTER_FLAG_SOFTWARE )
			{
				hardwareAdapter->Release();
				continue;
			}

			GraphicsDeviceDesc desc( ad.Description, ad.DedicatedVideoMemory, GraphicsDeviceType::Hardware );
			if ( GetCaps(hardwareAdapter, desc) )
			{
				_devices.Add( desc );
				_adapters.Add( hardwareAdapter );
				foundHardware = true;
				break;
			}
		}
	}
	SafeRelease( factory6 );

	if ( !foundHardware )
	{
		for ( UINT i = 0; SUCCEEDED(hr = _factory->EnumAdapters1(i, &hardwareAdapter)); ++i )
		{
			DXGI_ADAPTER_DESC1 ad;
			hardwareAdapter->GetDesc1( &ad );

			// Skip Basic Render Driver adapter.
			if ( ad.Flags & DXGI_ADAPTER_FLAG_SOFTWARE )
			{
				hardwareAdapter->Release();
				continue;
			}

			GraphicsDeviceDesc desc( ad.Description, ad.DedicatedVideoMemory, GraphicsDeviceType::Hardware );
			if ( GetCaps(hardwareAdapter, desc) )
			{
				_devices.Add( desc );
				_adapters.Add( hardwareAdapter );
				foundHardware = true;
				break;
			}
		}
	}
	
	// Add software rasterizer.
	IDXGIAdapter* softwareAdapter = nullptr;
	GraphicsDeviceDesc desc( L"Software Rasterizer", 0, GraphicsDeviceType::Software );
	if ( SUCCEEDED(hr = _factory->EnumWarpAdapter(__uuidof(IDXGIAdapter), (void**)(&softwareAdapter))) )
	{
		if ( GetCaps(softwareAdapter, desc) )
		{
			_devices.Add( desc );
			_adapters.Add( softwareAdapter );
		}
	}
}

Dx12GraphicsSystem::~Dx12GraphicsSystem()
{
	SafeRelease( _factory );

	for ( UInt i = 0; i < _adapters.Size(); ++i )
	{
		SafeRelease( _adapters[i] );
	}

	::FreeLibrary( _dllDComp );
	::FreeLibrary( _dllDx12 );
	::FreeLibrary( _dllDx10 );
	::FreeLibrary( _dllDxGi );
}

IGraphicsDevice* Dx12GraphicsSystem::CreateDevice( UInt index )
{
	return new Dx12GraphicsDevice( _factory, _adapters[index], _devices[index], _log );
}

HMODULE Dx12GraphicsSystem::LoadLib( const String& lib, UInt version )
{
	HMODULE module = nullptr;
	Char buf[32] = {};
	for ( UInt i = version; i > 0; --i )
	{
		String str = String::Format( L"{0}_{1}.dll", lib, i );
		str.GetChars( 0, 32, buf );
		if ( (module = ::LoadLibrary(buf)) != nullptr )
		{
			LogInfo( MessagePriority::Highest, Formatter::Format(L"Loaded {0}", str) );
			break;
		}
	}
	return module;
}

FARPROC Dx12GraphicsSystem::GetEntryPoint( HMODULE module, const char* name )
{
	FARPROC proc = ::GetProcAddress( module, name );
	if ( proc == nullptr )
		throw GraphicsException( String::Format(Str::InitializeFail, L"Direct3D 12"), String::Format(Str::NotFound, name), String::Empty );
	return proc;
}

Bool Dx12GraphicsSystem::GetCaps( IUnknown* adapter, GraphicsDeviceDesc& desc )
{
	HRESULT hr = S_OK;
	D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;

	// Create device.
	hr = S_OK;
	if ( (Dx12::CreateDevice == nullptr) || FAILED(hr = Dx12::CreateDevice(adapter, level, __uuidof(ID3D12Device), (void**)nullptr)) )
		return false;

	// Get device capabilities.
	desc.LevelMajor			= (level & 0xf000) >> 12;
	desc.LevelMinor			= (level & 0x0f00) >> 8;
	desc.TopDown			= false;
	desc.RenderTargetCount	= D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT;

	return true;
}


} // gfx


} // synkro
