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
// Purpose: DX12 based program.
//==============================================================================
#ifndef _SYNKRO_GFX_DX12PROGRAM_
#define _SYNKRO_GFX_DX12PROGRAM_


#include "config.h"
#include <gfx/ProgramImpl.h>
#include <gfx/IProgram.h>
#undef new
#include "Dx12.h"
#include "Dx12Classes.h"
#include "Dx12GraphicsDevice.h"
#include <d3d12shader.h>
#define new SYNKRO_NEW


namespace synkro
{


namespace gfx
{


// DX12 based program.
class Dx12Program :
	public ProgramImpl<IProgram>
{
public:
	// Constructor & destructor.
	Dx12Program( Dx12GraphicsDevice* device, IProgram* parent, IDataFormat* inputFormat, IDataFormat* outputFormat, io::IStream* vertexProgram, io::IStream* hullProgram, io::IStream* domainProgram, io::IStream* geometryProgram, io::IStream* fragmentProgram );
	~Dx12Program();

	// IProgram methods.
	void													Bind();
	void													Save( io::IStream* vertexProgram, io::IStream* hullProgram, io::IStream* domainProgram, io::IStream* geometryProgram, io::IStream* fragmentProgram );

private:
	friend class Dx12Primitive;

	void													Save( ID3DBlob* blob, io::IStream* stream );
	void													PrepareShader( Dx12GraphicsDevice* device, const ProgramStageType& type, io::IStream* program, ID3DBlob** code, ID3D12ShaderReflection** reflect );

	/*ID3D12InputLayout* _layout;
	ID3D12InputLayout*										_layoutInterleaved;*/
	ID3DBlob*												_vertexCode;
	ID3DBlob*												_hullCode;
	ID3DBlob*												_domainCode;
	ID3DBlob*												_geometryCode;
	ID3DBlob*												_fragmentCode;
};


#include "Dx12Program.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_DX12PROGRAM_
