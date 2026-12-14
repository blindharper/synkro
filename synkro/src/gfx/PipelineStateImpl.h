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
#ifndef _SYNKRO_GFX_PIPELINESTATEIMPL_
#define _SYNKRO_GFX_PIPELINESTATEIMPL_


#include "config.h"
#include <core/ObjectImpl.h>
#include <gfx/IBlendStateSet.h>
#include <gfx/IDepthStencilState.h>
#include <gfx/IRasterizerState.h>
#include <gfx/IProgram.h>


namespace synkro
{


namespace gfx
{


// Generic pipeline state implementation.
template <class T>
class PipelineStateImpl :
	public core::ObjectImpl<T>
{
public:
	// Constructor & destructor.
	PipelineStateImpl();
	virtual ~PipelineStateImpl();

	// IPipelineState methods.
	virtual void											SetBlendStates( IBlendStateSet* states );
	virtual void											SetDepthStencilState( IDepthStencilState* state );
	virtual void											SetRasterizerState( IRasterizerState* state );
	virtual IBlendStateSet*									GetBlendStates() const;
	virtual IDepthStencilState*								GetDepthStencilState() const;
	virtual IRasterizerState*								GetRasterizerState() const;
	virtual IProgram*										GetProgram() const;

protected:
	P(IBlendStateSet)										_blendStates;
	P(IDepthStencilState)									_depthStencilState;
	P(IRasterizerState)										_rasterizerState;
	P(IProgram)												_program;
};


#include "PipelineStateImpl.inl"


} // gfx


} // synkro


#endif // _SYNKRO_GFX_PIPELINESTATEIMPL_
