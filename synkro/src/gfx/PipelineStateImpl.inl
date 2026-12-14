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
// Purpose: Generic pipeline state implementation.
//==============================================================================
template <class T>
SYNKRO_INLINE PipelineStateImpl<T>::PipelineStateImpl()
{
}

template <class T>
SYNKRO_INLINE PipelineStateImpl<T>::~PipelineStateImpl()
{
}

template <class T>
SYNKRO_INLINE void PipelineStateImpl<T>::SetBlendStates( IBlendStateSet* states )
{
	assert( states != nullptr );

	_blendStates = states;
}

template <class T>
SYNKRO_INLINE void PipelineStateImpl<T>::SetDepthStencilState( IDepthStencilState* state )
{
	assert( state != nullptr );

	_depthStencilState = state;
}

template <class T>
SYNKRO_INLINE void PipelineStateImpl<T>::SetRasterizerState( IRasterizerState* state )
{
	assert( state != nullptr );

	_rasterizerState = state;
}

template <class T>
SYNKRO_INLINE IBlendStateSet* PipelineStateImpl<T>::GetBlendStates() const
{
	return _blendStates;
}

template <class T>
SYNKRO_INLINE IDepthStencilState* PipelineStateImpl<T>::GetDepthStencilState() const
{
	return _depthStencilState;
}

template <class T>
SYNKRO_INLINE IRasterizerState* PipelineStateImpl<T>::GetRasterizerState() const
{
	return _rasterizerState;
}

template <class T>
SYNKRO_INLINE IProgram* PipelineStateImpl<T>::GetProgram() const
{
	return _program;
}
