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
// Purpose: Defines pipeline state.
//==============================================================================
#ifndef _SYNKRO_GFX_IPIPELINESTATE_
#define _SYNKRO_GFX_IPIPELINESTATE_


#include "config.h"
#include <core/IObject.h>


namespace synkro
{


namespace gfx
{


/**
 * Pipeline state.
 */
iface IPipelineState :
	public core::IObject
{
public:
	/**
	 * Binds state to the pipeline.
	 */
	virtual void											Bind() = 0;

	/**
	 * Sets blend states used for rendering.
	 */
	virtual void											SetBlendStates( IBlendStateSet* states ) = 0;

	/**
	 * Sets depth-stencil state used for rendering.
	 */
	virtual void											SetDepthStencilState( IDepthStencilState* state ) = 0;

	/**
	 * Sets rasterizer state used for rendering.
	 */
	virtual void											SetRasterizerState( IRasterizerState* state ) = 0;

	/**
	 * Retrieves blend states used for rendering.
	 */
	virtual IBlendStateSet*									GetBlendStates() const = 0;

	/**
	 * Retrieves depth-stencil state used for rendering.
	 */
	virtual IDepthStencilState*								GetDepthStencilState() const = 0;

	/**
	 * Retrieves rasterizer state used for rendering.
	 */
	virtual IRasterizerState*								GetRasterizerState() const = 0;

	/**
	 * Retrieves program used for rendering.
	 */
	virtual IProgram*										GetProgram() const = 0;
};


} // gfx


} // synkro


#endif // _SYNKRO_GFX_IPIPELINESTATE_
