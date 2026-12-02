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
// Purpose: DX12 based vertex buffer set implementation.
//==============================================================================
SYNKRO_INLINE void Dx12VertexBufferSet::Bind()
{
	if ( _views.Size() > 0 )
	{
		_commandList->IASetVertexBuffers( 0, _views.Size(), _views.Begin() );
	}
}
