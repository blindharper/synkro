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
// Purpose: Dx12 based vertex buffer set implementation.
//==============================================================================
#include "config.h"
#include "Dx12VertexBufferSet.h"


//------------------------------------------------------------------------------

using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12VertexBufferSet::Dx12VertexBufferSet( ID3D12GraphicsCommandList* commandList ) :
	_items( A(ID3D12Resource*) ),
	_views( A(D3D12_VERTEX_BUFFER_VIEW) ),
	_commandList( commandList )
{
}

void Dx12VertexBufferSet::AddBuffer( Dx12VertexBuffer* buffer )
{
	assert( buffer != nullptr );

	_buffers.Add( buffer );
	_items.Add( buffer->_buffer );
	_views.Add( buffer->_bufferView );
}

void Dx12VertexBufferSet::UpdateBuffer( Dx12VertexBuffer* buffer )
{
	assert( buffer != nullptr );

	UInt idx = _buffers.IndexOf( buffer );
	if ( idx != none )
	{
		_items[idx] = buffer->_buffer;
		_views[idx] = buffer->_bufferView;
	}
}


} // gfx


} // synkro
