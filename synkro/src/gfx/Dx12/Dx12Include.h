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
// Purpose: Defines DX12 include file.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12INCLUDE_
#define _SYNKRO_GFX_DX12INCLUDE_


#include "config.h"
#include <lang/Vector.h>
#include <io/IStreamDirectory.h>
#undef new
#include "Dx12.h"
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 include file.
class Dx12Include :
	public ID3DInclude
{
public:
	// Constructor.
	Dx12Include( io::IStreamDirectory* dir );

	// ID3DInclude methods.
	HRESULT	__stdcall										Open( D3D_INCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData, UINT* pBytes );
	HRESULT __stdcall										Close( LPCVOID pData );

private:
	lang::Vector<Byte>										_data;
	io::IStreamDirectory*									_dir;
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12INCLUDE_
