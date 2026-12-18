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
#ifndef _SYNKRO_GFX_DX12RESOURCESET_
#define _SYNKRO_GFX_DX12RESOURCESET_


#include "config.h"
#include <gfx/ResourceSetImpl.h>
#include <gfx/IResourceSet.h>
#undef new
#include "Dx12.h"
#include "Dx12Resource.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 based resource set.
class Dx12ResourceSet :
	public ResourceSetImpl<IResourceSet, Dx12Resource>
{
public:
	// Constructors.
	Dx12ResourceSet( /*Dx12Context* context,*/ ID3D12ShaderReflection* reflect, const ProgramStageType& type, UINT startSlot );
	Dx12ResourceSet( const Dx12ResourceSet& other );

	// IResourceSet methods.
	void													Bind();
	void													Unbind();
	void													Set( UInt index, IResource* resource );
	IResourceSet*											Clone( UInt ownerID ) const;

private:
	lang::Vector<D3D12_CPU_DESCRIPTOR_HANDLE>				_views;
	lang::Vector<D3D12_CPU_DESCRIPTOR_HANDLE>				_nulls;
	UINT													_startSlot;
	/*Dx12Context												_context;*/

	void													DoBind( D3D12_CPU_DESCRIPTOR_HANDLE** views );
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12RESOURCESET_
