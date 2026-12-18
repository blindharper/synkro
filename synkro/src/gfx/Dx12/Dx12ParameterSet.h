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
// Purpose: DX12 program parameters.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12PARAMETERSET_
#define _SYNKRO_GFX_DX12PARAMETERSET_


#include "config.h"
#include <gfx/ParameterSetImpl.h>
#include <gfx/IParameterSet.h>
#include <gfx/GraphicsException.h>
#include <lang/Vector.h>
#undef new
#include "Dx12.h"
#include "Dx12ProgramParam.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 program parameters.
class Dx12ParameterSet :
	public ParameterSetImpl<IParameterSet, Dx12ProgramParam>
{
public:
	// Constructors and destructor.
	Dx12ParameterSet( /*Dx12Context* context,*/ ID3D12ShaderReflection* reflect, const ProgramStageType& type, IParameterSet* parent, IParameterSet* grandParent, UINT startSlot);
	Dx12ParameterSet( const Dx12ParameterSet& other, Bool cloneShared );
	~Dx12ParameterSet();

	// IParameterSet methods.
	void													Bind();
	void													Set( ProgramParam* param, Bool value );
	void													Set( ProgramParam* param, const Bool* value, UInt count );
	void													Set( ProgramParam* param, Int value );
	void													Set( ProgramParam* param, const Int* value, UInt count );
	void													Set( ProgramParam* param, Float value );
	void													Set( ProgramParam* param, const Float* value, UInt count );
	void													Set( ProgramParam* param, const math::Vector2& value );
	void													Set( ProgramParam* param, const math::Vector2* value, UInt count );
	void													Set( ProgramParam* param, const math::Vector3& value );
	void													Set( ProgramParam* param, const math::Vector3* value, UInt count );
	void													Set( ProgramParam* param, const math::Vector4& value );
	void													Set( ProgramParam* param, const math::Vector4* value, UInt count );
	void													Set( ProgramParam* param, const math::Matrix4x4& value );
	void													Set( ProgramParam* param, const math::Matrix4x4* value, UInt count );
	void													Set( ProgramParam* param, const Byte* value, UInt size );
	void													Set( ProgramParam* param, const Byte* value, UInt size, UInt count );
	IParameterSet*											Clone( UInt ownerID, Bool cloneShared ) const;

private:
	typedef lang::MapPair<Pointer, ID3D12Resource*>			BufferEntry;

	lang::Vector<ID3D12Resource*>							_buffers;
	lang::Map<Pointer, ID3D12Resource*>						_dirtyBuffers;
	UINT													_startSlot;
	/*// TODO: Dx12Context												_context;*/
};


#include "Dx12ParameterSet.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12PARAMETERSET_
