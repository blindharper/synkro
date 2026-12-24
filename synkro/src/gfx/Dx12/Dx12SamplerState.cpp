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
// Purpose: DX12 based sampler state implementation.
//==============================================================================
#include "config.h"
#include "Dx12SamplerState.h"
#include "Dx12.h"
#include <float.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12SamplerState::Dx12SamplerState( ID3D12Device* device ) :
	_device( device ),
	_state( nullptr )
{
}

Dx12SamplerState::Dx12SamplerState( const Dx12SamplerState& other ) :
	_device( other._device ),
	_state( nullptr )
{
	_dirty			= true;
	_filterMin		= other._filterMin;
	_filterMag		= other._filterMag;
	_filterMip		= other._filterMip;
	_anisotropy		= other._anisotropy;
	_addressU		= other._addressU;
	_addressV		= other._addressV;
	_addressW		= other._addressW;
	_borderColor	= other._borderColor;
}

Dx12SamplerState::~Dx12SamplerState()
{
	Destroy();
}

ISamplerState* Dx12SamplerState::Clone() const
{
	return new Dx12SamplerState( *this );
}

void Dx12SamplerState::Destroy()
{
	// TODO: SafeRelease( _state );
}

void Dx12SamplerState::Prepare()
{
	HRESULT hr = S_OK;

	/*D3D12_SAMPLER_DESC desc;
	desc.Filter			= Dx12::Convert( _filterMin, _filterMag, _filterMip );
	desc.MaxAnisotropy	= (UINT)_anisotropy;
	desc.AddressU		= Dx12::Convert( _addressU );
	desc.AddressV		= Dx12::Convert( _addressV );
	desc.AddressW		= Dx12::Convert( _addressW );
	desc.BorderColor[0]	= _borderColor.x;
	desc.BorderColor[1]	= _borderColor.y;
	desc.BorderColor[2]	= _borderColor.z;
	desc.BorderColor[3]	= _borderColor.w;
	desc.MipLODBias		= 0.0f;
	desc.ComparisonFunc	= D3D12_COMPARISON_NEVER;
	desc.MinLOD			= 0.0f;
	desc.MaxLOD			= FLT_MAX;
	
	if ( FAILED(hr = _device->CreateSamplerState(&desc, &_state)) )
		throw GraphicsException( Str::SamplerStateCreateFail, String::Format(Str::CallFail, L"ID3D12Device::CreateSamplerState()"), Dx12::ToString(hr) );*/
}

void* Dx12SamplerState::GetState()
{
	if ( _dirty )
	{
		Destroy();
		Prepare();
		_dirty = false;
	}

	/*//return _state;*/
	return nullptr;
}


} // gfx


} // synkro
