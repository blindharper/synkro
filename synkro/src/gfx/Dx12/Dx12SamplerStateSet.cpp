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
// Purpose: DX12 sampler state set implementation.
//==============================================================================
#include "config.h"
#include "Dx12SamplerStateSet.h"
#include <gfx/ProgramStageTypeConst.h>


//------------------------------------------------------------------------------

using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12SamplerStateSet::Dx12SamplerStateSet( /*Dx12Context* context,*/ ID3D12ShaderReflection* reflect, const ProgramStageType& type, UINT startSlot) :
	SamplerStateSetImpl<ISamplerStateSet>( type ),
	//_samplers( A(ID3D12SamplerState*) ),
	_startSlot( startSlot )/*,
	_context( context )*/
{
	D3D12_SHADER_DESC desc;
	reflect->GetDesc( &desc );
	for ( UINT i = 0; i < desc.BoundResources; ++i )
	{
		D3D12_SHADER_INPUT_BIND_DESC paramDesc;
		reflect->GetResourceBindingDesc( i, &paramDesc );
		switch ( paramDesc.Type )
		{
			case D3D_SIT_SAMPLER:
				/*_states.Add(new Dx12SamplerState(_context.Device()));
				_samplers.Add( nullptr );*/
				break;

			default:
				break;
		}
	}
}

Dx12SamplerStateSet::Dx12SamplerStateSet( const Dx12SamplerStateSet& other ) :
	SamplerStateSetImpl<ISamplerStateSet>( other._type ),
	//_samplers( other._samplers ),
	_startSlot( other._startSlot )/*,
	_context( &other._context )*/
{
	for ( UInt i = 0; i < other._states.Size(); ++i )
	{
		_states.Add( ((Dx12SamplerState*)other._states[i].AsPtr())->Clone() );
	}
}

void Dx12SamplerStateSet::Bind()
{
	/*for ( UInt i = 0; i < _states.Size(); ++i )
	{
		_samplers[i] = ((Dx12SamplerState*)_states[i].AsPtr())->GetState();
	}*/

	if ( _states.Size() > 0 )
	{
		/*switch ( _type )
		{
			case PROGRAM_STAGE_TYPE_VERTEX:
				_context->VSSetSamplers( _startSlot, _states.Size(), _samplers.Begin() );
				break;

			case PROGRAM_STAGE_TYPE_HULL:
				_context->HSSetSamplers( _startSlot, _states.Size(), _samplers.Begin() );
				break;

			case PROGRAM_STAGE_TYPE_DOMAIN:
				_context->DSSetSamplers( _startSlot, _states.Size(), _samplers.Begin() );
				break;

			case PROGRAM_STAGE_TYPE_GEOMETRY:
				_context->GSSetSamplers( _startSlot, _states.Size(), _samplers.Begin() );
				break;

			case PROGRAM_STAGE_TYPE_FRAGMENT:
				_context->PSSetSamplers( _startSlot, _states.Size(), _samplers.Begin() );
				break;
		}*/
	}
}

ISamplerStateSet* Dx12SamplerStateSet::Clone( UInt ownerID ) const
{
	return new Dx12SamplerStateSet( *this );
}


} // gfx


} // synkro
