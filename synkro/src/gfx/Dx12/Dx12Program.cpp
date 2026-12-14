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
#include "config.h"
#include "Dx12Program.h"
#include "Dx12ProgramStage.h"
#include "Dx12Include.h"
#include <gfx/GraphicsException.h>
#include <io/BinaryReader.h>
#include <internal/SafeRelease.h>


//------------------------------------------------------------------------------

using namespace synkro::core;
using namespace synkro::img;
using namespace synkro::io;
using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12Program::Dx12Program( Dx12GraphicsDevice* device, IProgram* parent, IDataFormat* inputFormat, IDataFormat* outputFormat, io::IStream* vertexProgram, io::IStream* hullProgram, io::IStream* domainProgram, io::IStream* geometryProgram, io::IStream* fragmentProgram ) :
	ProgramImpl<IProgram>( parent, inputFormat, outputFormat ),
	/*_layout(nullptr),
	_layoutInterleaved( nullptr ),*/
	_vertexCode( nullptr ),
	_hullCode( nullptr ),
	_domainCode( nullptr ),
	_geometryCode( nullptr ),
	_fragmentCode( nullptr )
{
	// Prepare vertex shader.
	if ( vertexProgram != nullptr )
	{
		ID3D12ShaderReflection* reflect = nullptr;
		PrepareShader( device, ProgramStageType::Vertex, vertexProgram, &_vertexCode, &reflect );
		_vertexStage = new Dx12ProgramStage( parent, /*device,*/ reflect, ProgramStageType::Vertex);
	}

	// Prepare hull shader.
	if ( hullProgram != nullptr )
	{
		ID3D12ShaderReflection* reflect = nullptr;
		PrepareShader( device, ProgramStageType::Hull, hullProgram, &_hullCode, &reflect );
		_hullStage = new Dx12ProgramStage( parent, /*device,*/ reflect, ProgramStageType::Hull );
	}

	// Prepare domain shader.
	if ( domainProgram != nullptr )
	{
		ID3D12ShaderReflection* reflect = nullptr;
		PrepareShader( device, ProgramStageType::Domain, domainProgram, &_domainCode, &reflect );
		_domainStage = new Dx12ProgramStage( parent, /*device,*/ reflect, ProgramStageType::Domain );
	}

	// Prepare geometry shader.
	if ( geometryProgram != nullptr )
	{
		ID3D12ShaderReflection* reflect = nullptr;
		PrepareShader( device, ProgramStageType::Geometry, geometryProgram, &_geometryCode, &reflect );
		_geometryStage = new Dx12ProgramStage( parent, /*device,*/ reflect, ProgramStageType::Geometry );
	}

	// Prepare fragment shader.
	if ( fragmentProgram != nullptr )
	{
		ID3D12ShaderReflection* reflect = nullptr;
		PrepareShader( device, ProgramStageType::Fragment, fragmentProgram, &_fragmentCode, &reflect );
		_fragmentStage = new Dx12ProgramStage( parent, /*device,*/ reflect, ProgramStageType::Fragment );
	}

	// TODO: !!!
	/*// Create vertex declaration.
	HRESULT hr = S_OK;
	D3D12_INPUT_ELEMENT_DESC decl[24];
	UINT count = 0;
	count = Dx12::Convert( inputFormat, decl, false );
	if ( (_vertexCode != nullptr) && FAILED(hr = device->_device->CreateInputLayout(decl, count, _vertexCode->GetBufferPointer(), _vertexCode->GetBufferSize(), &_layout)) )
		throw GraphicsException( L"Failed to create input layout. #1", String::Format(Str::CallFail, L"ID3D12Device::CreateInputLayout()"), Dx12::ToString(hr) );

	count = Dx12::Convert( inputFormat, decl, true );
	if ( (_vertexCode != nullptr) && FAILED(hr = device->_device->CreateInputLayout(decl, count, _vertexCode->GetBufferPointer(), _vertexCode->GetBufferSize(), &_layoutInterleaved)) )
		throw GraphicsException( L"Failed to create input layout. #2", String::Format(Str::CallFail, L"ID3D12Device::CreateInputLayout()"), Dx12::ToString(hr) );
	*/
}

Dx12Program::~Dx12Program()
{
	// TODO: Remove!!!
	/*SafeRelease(_layout);
	SafeRelease( _layoutInterleaved );*/

	SafeRelease( _vertexCode );
	SafeRelease( _hullCode );
	SafeRelease( _domainCode );
	SafeRelease( _geometryCode );
	SafeRelease( _fragmentCode );
}

void Dx12Program::Save( io::IStream* vertexProgram, io::IStream* hullProgram, io::IStream* domainProgram, io::IStream* geometryProgram, io::IStream* fragmentProgram )
{
	Save( _vertexCode, vertexProgram );
	Save( _hullCode, hullProgram );
	Save( _domainCode, domainProgram );
	Save( _geometryCode, geometryProgram );
	Save( _fragmentCode, fragmentProgram );
}

void Dx12Program::Save( ID3DBlob* blob, io::IStream* stream )
{
	if ( stream != nullptr )
	{
		stream->Write( blob->GetBufferPointer(), blob->GetBufferSize() );
	}
}

void Dx12Program::PrepareShader( Dx12GraphicsDevice* device, const ProgramStageType& type, io::IStream* program, ID3DBlob** code, ID3D12ShaderReflection** reflect )
{	
	HRESULT hr = S_OK;
	ID3DBlob* shaderCode = nullptr;
	ID3D12ShaderReflection* shaderReflect = nullptr;

	ID3DBlob* shader = (ID3DBlob*)device->GetShader( program );
	if ( shader == nullptr )
	{
		// Read code.
		BinaryReader rd( program );
		Vector<Byte> data( A(Byte), program->GetLength() );
		rd.ReadBytes( data );

		// See if we have a binary or a source code.
		if ( IsAscii(data.Begin(), data.Size()) )
		{
			// Compile program.
			UINT dwFlags = 0;
#ifdef SYNKRO_DEBUG
			dwFlags |= D3DCOMPILE_DEBUG;
#endif // SYNKRO_DEBUG

			ID3DBlob* pErrors;
			Dx12Include dx12Inc( program->GetDirectory() );
			if ( FAILED(hr = Dx12::Compile(data.Begin(), data.Size(), nullptr, nullptr, &dx12Inc, "main", Dx12::Convert(type, device->_level), dwFlags, 0, &shaderCode, &pErrors)) )
			{
				const char* error = (const char*)pErrors->GetBufferPointer();
				throw GraphicsException( String::Format(Str::ProgramCompileFail, program->GetName()), String(error), Dx12::ToString(hr) );
			}
		}
		else
		{
			// Copy shader bytecode to a BLOB.
			if ( FAILED(hr = Dx12::CreateBlob((SIZE_T)data.Size(), &shaderCode)) )
				throw GraphicsException( L"Failed to create BLOB for shader bytecode.", Dx12::ToString(hr) );

			Copy<Byte>( (Byte*)shaderCode->GetBufferPointer(), data.Begin(), data.Size() );
		}

		// Retrieve reflection interface.
		if ( FAILED(hr = Dx12::Reflect( shaderCode->GetBufferPointer(), shaderCode->GetBufferSize(), IID_ID3D12ShaderReflection, (void**)&shaderReflect )) )
			throw GraphicsException( String::Format(Str::ProgramBuildFail, program->GetName()), Dx12::ToString(hr) );

		// Add shader to cache.
		device->AddShader( program, shader, shaderReflect );
	}
	else
	{
		shader->AddRef();
		shaderReflect = (ID3D12ShaderReflection*)device->GetShaderData( program );
		shaderReflect->AddRef();
	}

	*code = shaderCode;
	*reflect = shaderReflect;
}


} // gfx


} // synkro
