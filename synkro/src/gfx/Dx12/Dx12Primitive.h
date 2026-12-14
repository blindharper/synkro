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
// Purpose: DX12 primitive implementation.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12PRIMITIVE_
#define _SYNKRO_GFX_DX12PRIMITIVE_


#include "config.h"
#include <gfx/PrimitiveImpl.h>
#include <gfx/IPrimitive.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DirectX 12 primitive implementation.
class Dx12Primitive :
	public PrimitiveImpl<IPrimitive>
{
public:
	// Constructor & destructor.
	Dx12Primitive( ID3D12Device* device, ID3D12GraphicsCommandList* commandList, IProgram* program, const DataUsage& usage, const DataAccess& access, const PrimitiveType& type, const IndexType& indexType, UInt vertexCount, UInt indexCount, UInt instanceCount, UInt pointCount, Bool interleaved, Bool adjacency );
	~Dx12Primitive();

	// IPrimitive methods.
	UInt													Draw( UInt startElement, UInt elementCount, UInt startInstance, UInt instanceCount );
	UInt													Draw();
	void													Resize( UInt vertexCount, UInt indexCount, UInt instanceCount );

private:
	ID3D12Device*											_device;
	ID3D12GraphicsCommandList*								_commandList;
	/*ID3D12InputLayout* _layout;*/ // TODO: <--
	D3D12_PRIMITIVE_TOPOLOGY								_primitiveType;
	Bool													_first;
};


#include "Dx12Primitive.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12PRIMITIVE_
