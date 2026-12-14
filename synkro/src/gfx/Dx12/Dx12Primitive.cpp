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
#include "config.h"
#include "Dx12Primitive.h"
#include "Dx12VertexBuffer.h"
#include "Dx12IndexBuffer.h"
#include "Dx12VertexBufferSet.h"
#include "Dx12OutputBufferSet.h"
#include "Dx12Program.h"


//------------------------------------------------------------------------------

using namespace synkro::lang;

//------------------------------------------------------------------------------


namespace synkro
{


namespace gfx
{


Dx12Primitive::Dx12Primitive( ID3D12Device* device, ID3D12GraphicsCommandList* commandList, IProgram* program, const DataUsage& usage, const DataAccess& access, const PrimitiveType& type, const IndexType& indexType, UInt vertexCount, UInt indexCount, UInt instanceCount, UInt pointCount, Bool interleaved, Bool adjacency ) :
	PrimitiveImpl<IPrimitive>( program, indexType, type, vertexCount, indexCount, instanceCount, pointCount, adjacency ),
	_device( device ),
	_commandList( commandList ),
	_first( true )
{
	HRESULT hr = S_OK;

	// TODO:
	/*// Get vertex declaration.
	Dx12Program* dx12Program = dynamic_cast<Dx12Program*>( program );
	_layout = interleaved ? dx12Program->_layoutInterleaved : dx12Program->_layout;
	if ( _layout != nullptr )
	{
		_layout->AddRef();
	}*/

	// Calculate the total number of low-level primitives.
	_primitiveType = Dx12::Convert( type, pointCount, adjacency );

	// Create input buffers.
	IDataFormat* format = program->GetInputFormat();
	Dx12VertexBufferSet* inputBuffers = new Dx12VertexBufferSet( _commandList );
	if ( interleaved )
	{
		UInt vertexSize = 0;
		for ( UInt i = 0; i < format->GetVertexStreamCount(); ++i )
		{
			vertexSize += format->GetVertexStreamDataType( i ).Size();
		}
		inputBuffers->AddBuffer( new Dx12VertexBuffer(_device, inputBuffers, usage, access, vertexSize, vertexCount) );
	}
	else
	{
		for ( UInt i = 0; i < format->GetVertexStreamCount(); ++i )
		{
			UInt size = format->GetVertexStreamDataType( i ).Size();
			inputBuffers->AddBuffer( new Dx12VertexBuffer(_device, inputBuffers, usage, access, size, vertexCount) );
		}
	}

	if ( format->GetInstanceStreamCount() > 0 )
	{
		UInt instanceSize = 0;
		for ( UInt i = 0; i < format->GetInstanceStreamCount(); ++i )
		{
			instanceSize += format->GetInstanceStreamDataType( i ).Size();
		}
		inputBuffers->AddBuffer( new Dx12VertexBuffer(_device, inputBuffers, usage, access, instanceSize, instanceCount) );
	}
	_inputBuffers = inputBuffers;

	if ( indexType != IndexType::None )
	{
		_indexBuffer = new Dx12IndexBuffer( _device, _commandList, usage, access, indexType, indexCount );
	}

	// Create output buffers.
	if ( (program->GetGeometryStage() != nullptr) && (program->GetOutputFormat() != nullptr) )
	{
		Dx12OutputBufferSet* outputBuffers = new Dx12OutputBufferSet( _commandList );
		IDataFormat* outputFormat = program->GetOutputFormat();
		outputBuffers->AddBuffer( new Dx12OutputBuffer(_device, outputFormat, vertexCount) );
		_outputBuffers = outputBuffers;
	}
}

Dx12Primitive::~Dx12Primitive()
{
	/*// TODO: SafeRelease( _layout );*/
}

UInt Dx12Primitive::Draw( UInt startElement, UInt elementCount, UInt startInstance, UInt instanceCount )
{
	// TODO: !!!
	/*_context->IASetInputLayout(_layout);
	_context->IASetPrimitiveTopology( _primitiveType );*/

	UInt primitiveCount = PrimitiveType::GetPrimitiveCount( _primitiveType, elementCount );
	if ( _indexCount != 0 )
		_commandList->DrawIndexedInstanced( elementCount, _instanceCount, startElement, 0, startInstance );
	else
		_commandList->DrawInstanced( elementCount, _instanceCount, startElement, startInstance );

	return instanceCount * primitiveCount;
}

void Dx12Primitive::Resize( UInt vertexCount, UInt indexCount, UInt instanceCount )
{
	if ( vertexCount != _vertexCount )
	{
		UInt cnt = (_instanceCount > 0) ? _inputBuffers->GetSize()-1 : _inputBuffers->GetSize();
		for ( UInt i = 0; i < cnt; ++i )
		{
			_inputBuffers->Get( i )->Resize( vertexCount );
		}
		_vertexCount = vertexCount;
	}

	if ( indexCount != _indexCount )
	{
		if ( _indexBuffer != nullptr )
		{
			_indexBuffer->Resize( indexCount );
		}
		_indexCount = indexCount;
	}

	if ( instanceCount != _instanceCount )
	{
		UInt idx = _inputBuffers->GetSize()-1;
		_inputBuffers->Get( idx )->Resize( instanceCount );
		_instanceCount = instanceCount;
	}
}


} // gfx


} // synkro
