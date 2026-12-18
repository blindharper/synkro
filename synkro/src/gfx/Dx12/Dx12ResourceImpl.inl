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
// Purpose: Generic DX12 resource implementation.
//=============================================================================
template <class T>
SYNKRO_INLINE Dx12ResourceImpl<T>::Dx12ResourceImpl( /*Dx12Context* context*/ ) // TODO:
	/*_context(context),*/
	//_srv( nullptr )
{
}

template <class T>
SYNKRO_INLINE Dx12ResourceImpl<T>::~Dx12ResourceImpl()
{
	// TODO: SafeRelease( _srv );
}

template <class T>
SYNKRO_INLINE void Dx12ResourceImpl<T>::GenerateMipmaps()
{
	// TODO: _context->GenerateMips( _srv );
}

template <class T>
SYNKRO_INLINE D3D12_CPU_DESCRIPTOR_HANDLE Dx12ResourceImpl<T>::AsDx12ShaderResourceView() const
{
	return _srv;
}
