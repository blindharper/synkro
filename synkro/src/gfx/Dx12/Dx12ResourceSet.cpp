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
// Purpose: DX12 based resource set implementation.
//==============================================================================
#include "config.h"
#include "Dx12ResourceSet.h"
#include <gfx/ProgramStageTypeConst.h>


//------------------------------------------------------------------------------

using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12ResourceSet::Dx12ResourceSet( /*Dx12Context* context,*/ ID3D12ShaderReflection* reflect, const ProgramStageType& type, UINT startSlot ) :
	ResourceSetImpl<IResourceSet, Dx12Resource>( type ),
	_views( A(D3D12_CPU_DESCRIPTOR_HANDLE) ),
	_nulls( A(D3D12_CPU_DESCRIPTOR_HANDLE) ),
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
			case D3D_SIT_TEXTURE:
			case D3D_SIT_STRUCTURED:
				_resources.Add( nullptr );
				// TODO:
				/*_views.Add(nullptr);
				_nulls.Add( nullptr );*/
				break;

			default:
				break;
		}
	}
}

Dx12ResourceSet::Dx12ResourceSet( const Dx12ResourceSet& other ) :
	ResourceSetImpl<IResourceSet, Dx12Resource>( other._type ),
	_views( A(D3D12_CPU_DESCRIPTOR_HANDLE) ),
	_nulls( A(D3D12_CPU_DESCRIPTOR_HANDLE) ),
	_startSlot( other._startSlot )/*,
	_context( &other._context )*/
{
	for ( UInt i = 0; i < other._resources.Size(); ++i )
	{
		_resources.Add( other._resources[i] );
		_views.Add( other._views[i] );
		_nulls.Add( other._nulls[i] );
	}
}

void Dx12ResourceSet::Set( UInt index, IResource* resource )
{
	// Call base implementation.
	ResourceSetImpl<IResourceSet, Dx12Resource>::Set( index, resource );

	if ( resource != nullptr )
	{
		Dx12Resource* tex = AsDx12Resource( resource );
		_views[index] = tex->AsDx12ShaderResourceView();
	}
	else
	{
		// TODO: _views[index] = nullptr;
	}
}

void Dx12ResourceSet::Bind()
{
	// TODO: DoBind( _views.Begin() );
}

void Dx12ResourceSet::Unbind()
{
	// TODO: DoBind( _nulls.Begin() );
}

IResourceSet* Dx12ResourceSet::Clone( UInt ownerID ) const
{
	return new Dx12ResourceSet( *this );
}

void Dx12ResourceSet::DoBind( D3D12_CPU_DESCRIPTOR_HANDLE** views )
{
	/*if ( _views.Size() > 0 )
	{
		switch ( _type )
		{
			case PROGRAM_STAGE_TYPE_VERTEX:
				_context->VSSetShaderResources( _startSlot, _views.Size(), views );
				break;

			case PROGRAM_STAGE_TYPE_HULL:
				_context->HSSetShaderResources( _startSlot, _views.Size(), views );
				break;

			case PROGRAM_STAGE_TYPE_DOMAIN:
				_context->DSSetShaderResources( _startSlot, _views.Size(), views );
				break;

			case PROGRAM_STAGE_TYPE_GEOMETRY:
				_context->GSSetShaderResources( _startSlot, _views.Size(), views );
				break;

			case PROGRAM_STAGE_TYPE_FRAGMENT:
				_context->PSSetShaderResources( _startSlot, _views.Size(), views );
				break;
		}
	}*/
}


} // gfx


} // synkro
