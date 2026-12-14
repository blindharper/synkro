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
// Purpose: DX12 based output buffer set implementation.
//==============================================================================
#include "config.h"
#include "Dx12OutputBufferSet.h"


//------------------------------------------------------------------------------

using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12OutputBufferSet::Dx12OutputBufferSet( ID3D12GraphicsCommandList* commandList ) :
	_views( A(D3D12_STREAM_OUTPUT_BUFFER_VIEW) ),
	_commandList( commandList )
{
}

void Dx12OutputBufferSet::AddBuffer( Dx12OutputBuffer* buffer )
{
	assert( buffer != nullptr );

	_buffers.Add( buffer );
	_views.Add( buffer->_bufferView );
}


} // gfx


} // synkro
