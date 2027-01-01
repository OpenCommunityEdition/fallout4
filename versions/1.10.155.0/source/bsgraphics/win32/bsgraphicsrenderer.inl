#pragma once

namespace BSGraphics {

// The context that the thread records into, and the one of the renderer for threads without.
extern __declspec(thread) ID3D11DeviceContext *pContext;
extern __declspec(thread) Context *pCurContext;
extern Context *pDefaultContext;

void CheckCurrentThread();

// The bits of RendererShadowState::uiDirty: what is to be set before the next draw call.
enum {
    DIRTY_RENDER_TARGET = 0,
    DIRTY_VIEWPORT = 1,
    DIRTY_DEPTH_STENCIL_STATE = 2,
    DIRTY_RASTER_STATE = 3,
    DIRTY_ALPHA_BLEND_STATE = 4,
    DIRTY_VERTEX_DESC = 5,
    DIRTY_TOPOLOGY = 6,
};

inline ID3D11Buffer *&GetShaderConstantBuffer(unsigned int auiIndex) { return pCurContext->ShaderConstantBuffer[auiIndex]; }
inline ConstantGroup &GetMiscConstantGroup() { return pCurContext->MiscConstantGroup; }

inline RendererShadowState &GetRendererShadowState() {
    return pCurContext ? pCurContext->ShadowState : pDefaultContext->ShadowState;
}

inline RendererShadowState &GetLastDrawCallRendererShadowState() {
    return pCurContext ? pCurContext->LastDrawCallShadowState : pDefaultContext->LastDrawCallShadowState;
}

inline ConstantGroup &GetConstantGroup(VertexShader *apShader, ConstantGroupLevel aeLevel) {
    return pCurContext->GetConstantBuffer(apShader, aeLevel);
}
inline ConstantGroup &GetConstantGroup(PixelShader *apShader, ConstantGroupLevel aeLevel) {
    return pCurContext->GetConstantBuffer(apShader, aeLevel);
}
inline ConstantGroup &GetConstantGroup(DomainShader *apShader, ConstantGroupLevel aeLevel) {
    return pCurContext->GetConstantBuffer(apShader, aeLevel);
}
inline ConstantGroup &GetConstantGroup(HullShader *apShader, ConstantGroupLevel aeLevel) {
    return pCurContext->GetConstantBuffer(apShader, aeLevel);
}
inline ConstantGroup &GetConstantGroup(ComputeShader *apShader, ConstantGroupLevel aeLevel) {
    return pCurContext->GetConstantBuffer(apShader, aeLevel);
}

inline bool Renderer::QInitialized() { return Data.bInitialized; }
inline bool Renderer::QFullScreen() { return Data.bAppFullScreen; }

inline void Renderer::SyncRenderTarget(const unsigned int auiTargetC, const unsigned int auiSlotC) {}
inline void Renderer::SyncDepthTarget(const unsigned int auiDepthTargetC) {}

inline void Renderer::SetUsesVertexIndexBuffer(bool aUsesVertexIndexBuffer) {
    RendererShadowState &rState = GetRendererShadowState();
    if (aUsesVertexIndexBuffer != rState.UsesVertexIndexBuffer) {
        rState.UsesVertexIndexBuffer = aUsesVertexIndexBuffer;
        rState.SetDirty(DIRTY_VERTEX_DESC);
    }
}

inline void Renderer::SetDepthStencilTarget(RendererShadowState &arShadowState, int auiTarget, SetRenderTargetMode aeMode, int aiSlice,
                                            bool abUseHTILE) {
    if (arShadowState.iDepthStencil != auiTarget || arShadowState.eSetDepthStencilMode != aeMode || aeMode != 3 ||
        arShadowState.iDepthStencilSlice != aiSlice) {
        arShadowState.iDepthStencil = auiTarget;
        arShadowState.eSetDepthStencilMode = aeMode;
        arShadowState.iDepthStencilSlice = aiSlice;
        arShadowState.SetDirty(DIRTY_RENDER_TARGET);
    }
}

inline void Renderer::SetDepthToDepthWrite() {
    RendererShadowState &rState = GetRendererShadowState();
    rState.bReadOnlyDepth = false;
    rState.SetDirty(DIRTY_RENDER_TARGET);
}

inline void Renderer::SetCubeMapRenderTarget(RendererShadowState &arShadowState, int aiTarget, SetRenderTargetMode aeMode, int aiView) {
    if (arShadowState.iCubeMapRenderTarget != aiTarget || arShadowState.eSetCubeMapRenderTargetMode != aeMode ||
        arShadowState.iCubeMapRenderTargetView != aiView) {
        arShadowState.iCubeMapRenderTarget = aiTarget;
        arShadowState.iCubeMapRenderTargetView = aiView;
        arShadowState.eSetCubeMapRenderTargetMode = aeMode;
        arShadowState.SetDirty(DIRTY_RENDER_TARGET);
    }
    UpdateViewPort(arShadowState, 0, 0, false);
}

inline void Renderer::AlphaBlendStateSetMode(AlphaBlendMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eAlphaBlendMode != aeMode) {
        rState.eAlphaBlendMode = aeMode;
        rState.SetDirty(DIRTY_ALPHA_BLEND_STATE);
    }
}

inline AlphaBlendMode Renderer::AlphaBlendStateGetMode() const { return GetRendererShadowState().eAlphaBlendMode; }

inline void Renderer::AlphaBlendStateSetAlphaToCoverage(AlphaBlendAlphaToCoverage aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eAlphaBlendAlphaToCoverage != aeMode) {
        rState.eAlphaBlendAlphaToCoverage = aeMode;
        rState.SetDirty(DIRTY_ALPHA_BLEND_STATE);
    }
}

inline void Renderer::AlphaBlendStateSetWriteMode(AlphaBlendWriteMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eAlphaBlendWriteMode != aeMode) {
        rState.eAlphaBlendWriteMode = aeMode;
        rState.SetDirty(DIRTY_ALPHA_BLEND_STATE);
    }
}

inline AlphaBlendWriteMode Renderer::AlphaBlendStateGetWriteMode() const { return GetRendererShadowState().eAlphaBlendWriteMode; }

inline void Renderer::DepthStencilStateSetDepthMode(DepthStencilDepthMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eDepthStencilDepthMode != aeMode) {
        rState.eDepthStencilDepthMode = aeMode;
        rState.SetDirty(DIRTY_DEPTH_STENCIL_STATE);
    }
}

inline DepthStencilDepthMode Renderer::DepthStencilStateGetDepthMode() const { return GetRendererShadowState().eDepthStencilDepthMode; }

inline void Renderer::DepthStencilStateSetStencilMode(DepthStencilStencilMode aeMode, unsigned int auiRef) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eDepthStencilStencilMode != aeMode || rState.uiStencilRef != auiRef) {
        rState.eDepthStencilStencilMode = aeMode;
        rState.uiStencilRef = auiRef;
        rState.SetDirty(DIRTY_DEPTH_STENCIL_STATE);
    }
}

inline void Renderer::DepthStencilStateSetExMode(DepthStencilExtraMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eDepthStencilExMode != aeMode) {
        rState.eDepthStencilExMode = aeMode;
        rState.SetDirty(DIRTY_DEPTH_STENCIL_STATE);
    }
}

inline void Renderer::RasterStateSetFillMode(RasterStateFillMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eRasterStateFillMode != aeMode) {
        rState.eRasterStateFillMode = aeMode;
        rState.SetDirty(DIRTY_RASTER_STATE);
    }
}

inline RasterStateFillMode Renderer::RasterStateGetFillMode() const { return GetRendererShadowState().eRasterStateFillMode; }

inline void Renderer::RasterStateSetCullMode(RasterStateCullMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eRasterStateCullMode != aeMode) {
        rState.eRasterStateCullMode = aeMode;
        rState.SetDirty(DIRTY_RASTER_STATE);
    }
}

inline RasterStateCullMode Renderer::RasterStateGetCullMode() { return GetRendererShadowState().eRasterStateCullMode; }

inline void Renderer::RasterStateSetDepthBias(RasterStateDepthBiasMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eRasterStateDepthBiasMode != aeMode) {
        rState.eRasterStateDepthBiasMode = aeMode;
        rState.SetDirty(DIRTY_RASTER_STATE);
    }
}

inline RasterStateDepthBiasMode Renderer::RasterStateGetDepthBias() const { return GetRendererShadowState().eRasterStateDepthBiasMode; }

inline void Renderer::RasterStateSetScissorMode(RasterStateScissorMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eRasterStateScissorMode != aeMode) {
        rState.eRasterStateScissorMode = aeMode;
        rState.SetDirty(DIRTY_RASTER_STATE);
    }
}

inline void Renderer::SetTextureAddressMode(unsigned int auiStage, TextureAddressMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.ePSTextureAddressMode[auiStage] != aeMode) {
        rState.ePSTextureAddressMode[auiStage] = aeMode;
        rState.SetTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetTextureFilterMode(unsigned int auiStage, TextureFilterMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.ePSTextureFilterMode[auiStage] != aeMode) {
        rState.ePSTextureFilterMode[auiStage] = aeMode;
        rState.SetTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.ePSTextureAddressMode[auiStage] != aeAddrMode) {
        rState.ePSTextureAddressMode[auiStage] = aeAddrMode;
        rState.SetTextureStateDirty(auiStage);
    }
    if (rState.ePSTextureFilterMode[auiStage] != aeFilterMode) {
        rState.ePSTextureFilterMode[auiStage] = aeFilterMode;
        rState.SetTextureStateDirty(auiStage);
    }
}

inline bool Renderer::CheckCompatibleWithArray(const TextureHeader &arLhs, const Texture *apArray) {
    const TextureHeader &rHeader = apArray->Header;
    return arLhs.uiHeight == rHeader.uiHeight && arLhs.uiWidth == rHeader.uiWidth && arLhs.uiFormat == rHeader.uiFormat &&
           arLhs.uiFlags == rHeader.uiFlags && arLhs.uiMipCount >= rHeader.uiMipCount;
}
inline bool Renderer::CheckCompatibleWithArray(const Texture *arLhs, const Texture *apArray) {
    return CheckCompatibleWithArray(arLhs->Header, apArray);
}

inline void Renderer::DecompressDepthStencilTarget(unsigned int auiTarget) {}
inline void Renderer::ResummarizeHTileDepthStencilTarget(unsigned int aTarget) {}

inline void Renderer::SetDSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eDSTextureAddressMode[auiStage] != aeAddrMode) {
        rState.eDSTextureAddressMode[auiStage] = aeAddrMode;
        rState.SetDSTextureStateDirty(auiStage);
    }
    if (rState.eDSTextureFilterMode[auiStage] != aeFilterMode) {
        rState.eDSTextureFilterMode[auiStage] = aeFilterMode;
        rState.SetDSTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetCSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eCSTextureAddressMode[auiStage] != aeAddrMode) {
        rState.eCSTextureAddressMode[auiStage] = aeAddrMode;
        rState.SetCSTextureStateDirty(auiStage);
    }
    if (rState.eCSTextureFilterMode[auiStage] != aeFilterMode) {
        rState.eCSTextureFilterMode[auiStage] = aeFilterMode;
        rState.SetCSTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetVSTexture(unsigned int auiStage, Texture *apTexture) {
    ID3D11ShaderResourceView *pView = apTexture ? apTexture->pSRView : nullptr;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pVSTexture[auiStage] != pView) {
        rState.pVSTexture[auiStage] = pView;
        rState.SetVSTextureDirty(auiStage);

        if (apTexture && rState.uiVSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
            rState.uiVSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
            rState.SetVSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetVSTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, bool abCopy) {
    ID3D11ShaderResourceView *pView =
        abCopy ? Data.pRenderTargetsA[aiRenderTarget].pCopySRView : Data.pRenderTargetsA[aiRenderTarget].pSRView;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pVSTexture[auiStage] != pView) {
        rState.pVSTexture[auiStage] = pView;
        rState.SetVSTextureDirty(auiStage);

        if (rState.uiVSTextureMinLodMode[auiStage] != 0) {
            rState.uiVSTextureMinLodMode[auiStage] = 0;
            rState.SetVSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetVSTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, TextureAddressMode aeMode, bool abCopy) {
    SetVSTextureRenderTarget(auiStage, aiRenderTarget, abCopy);
    SetVSTextureAddressMode(auiStage, aeMode);
}

inline void Renderer::SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget) {
    ID3D11ShaderResourceView *pView = Data.pDepthStencilTargetsA[aiDepthStencilTarget].pSRViewDepth;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pVSTexture[auiStage] != pView) {
        rState.pVSTexture[auiStage] = pView;
        rState.SetVSTextureDirty(auiStage);
        rState.bReadOnlyDepth = true;
        rState.SetDirty(DIRTY_RENDER_TARGET);

        if (rState.uiVSTextureMinLodMode[auiStage] != 0) {
            rState.uiVSTextureMinLodMode[auiStage] = 0;
            rState.SetVSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode) {
    SetVSTextureDepthStencil(auiStage, aiDepthStencilTarget);
    SetVSTextureAddressMode(auiStage, aeMode);
}

inline void Renderer::SetVSTextureAddressMode(unsigned int auiStage, TextureAddressMode aeMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eVSTextureAddressMode[auiStage] != aeMode) {
        rState.eVSTextureAddressMode[auiStage] = aeMode;
        rState.SetVSTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetVSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.eVSTextureAddressMode[auiStage] != aeAddrMode) {
        rState.eVSTextureAddressMode[auiStage] = aeAddrMode;
        rState.SetVSTextureStateDirty(auiStage);
    }
    if (rState.eVSTextureFilterMode[auiStage] != aeFilterMode) {
        rState.eVSTextureFilterMode[auiStage] = aeFilterMode;
        rState.SetVSTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetTexture(unsigned int auiStage, Texture *apTexture) {
    ID3D11ShaderResourceView *pView = apTexture ? apTexture->pSRView : nullptr;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage] != pView) {
        rState.pPSTexture[auiStage] = pView;
        rState.SetTextureDirty(auiStage);

        if (apTexture && rState.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
            rState.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
            rState.SetTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetTexture(unsigned int auiStage, Texture *apTexture, unsigned int auiMinLOD) {
    ID3D11ShaderResourceView *pView = apTexture ? apTexture->pSRView : nullptr;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage] != pView) {
        rState.pPSTexture[auiStage] = pView;
        rState.SetTextureDirty(auiStage);
    }

    unsigned int uiMinLOD = BSMAX((unsigned int)apTexture->uiMinLOD, auiMinLOD);
    if (rState.uiPSTextureMinLodMode[auiStage] != uiMinLOD) {
        rState.uiPSTextureMinLodMode[auiStage] = uiMinLOD;
        rState.SetTextureStateDirty(auiStage);
    }
}

inline void Renderer::SetCSUnorderedAccessTarget(unsigned int auiStage, int aiRenderTarget) {
    CheckCurrentThread();
    ID3D11UnorderedAccessView *pView = nullptr;
    if (aiRenderTarget != -1)
        pView = Data.pRenderTargetsA[aiRenderTarget].pUAView;

    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pCSUAV[auiStage] != pView) {
        rState.pCSUAV[auiStage] = pView;
        rState.SetCSUAVDirty(auiStage);
    }
}

inline void Renderer::SetTexture(unsigned int auiStage, Texture *apTexture, TextureAddressMode auiMinLOD) {
    SetTexture(auiStage, apTexture);
    SetTextureAddressMode(auiStage, auiMinLOD);
}

inline void Renderer::SetDSTexture(unsigned int auiStage, Texture *apTexture) {
    ID3D11ShaderResourceView *pView = apTexture ? apTexture->pSRView : nullptr;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pDSTexture[auiStage] != pView) {
        rState.pDSTexture[auiStage] = pView;
        rState.SetDSTextureDirty(auiStage);

        if (apTexture && rState.uiDSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
            rState.uiDSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
            rState.SetDSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetCSTexture(unsigned int auiStage, Texture *apTexture) {
    ID3D11ShaderResourceView *pView = apTexture ? apTexture->pSRView : nullptr;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pCSTexture[auiStage] != pView) {
        rState.pCSTexture[auiStage] = pView;
        rState.SetCSTextureDirty(auiStage);

        if (apTexture && rState.uiCSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
            rState.uiCSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
            rState.SetCSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, bool abCopy) {
    ID3D11ShaderResourceView *pView =
        abCopy ? Data.pRenderTargetsA[aiRenderTarget].pCopySRView : Data.pRenderTargetsA[aiRenderTarget].pSRView;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage] != pView) {
        rState.pPSTexture[auiStage] = pView;
        rState.SetTextureDirty(auiStage);

        if (rState.uiPSTextureMinLodMode[auiStage] != 0) {
            rState.uiPSTextureMinLodMode[auiStage] = 0;
            rState.SetTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetCSTextureRenderTarget(unsigned int auiStage, unsigned int aiRenderTarget, bool abCopy) {
    ID3D11ShaderResourceView *pView =
        abCopy ? Data.pRenderTargetsA[aiRenderTarget].pCopySRView : Data.pRenderTargetsA[aiRenderTarget].pSRView;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pCSTexture[auiStage] != pView) {
        rState.pCSTexture[auiStage] = pView;
        rState.SetCSTextureDirty(auiStage);

        if (rState.uiCSTextureMinLodMode[auiStage] != 0) {
            rState.uiCSTextureMinLodMode[auiStage] = 0;
            rState.SetCSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetTextureRenderTarget(unsigned int auiStage, int aiRenderTarget, TextureAddressMode aeMode, bool abCopy) {
    SetTextureRenderTarget(auiStage, aiRenderTarget, abCopy);
    SetTextureAddressMode(auiStage, aeMode);
}

inline void Renderer::SetTextureDepth(unsigned int auiStage, int aiDepthStencilTarget) {
    ID3D11ShaderResourceView *pView = Data.pDepthStencilTargetsA[aiDepthStencilTarget].pSRViewDepth;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage] != pView) {
        rState.pPSTexture[auiStage] = pView;
        rState.SetTextureDirty(auiStage);
        rState.bReadOnlyDepth = true;
        rState.SetDirty(DIRTY_RENDER_TARGET);

        if (rState.uiPSTextureMinLodMode[auiStage] != 0) {
            rState.uiPSTextureMinLodMode[auiStage] = 0;
            rState.SetTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetTextureDepth(unsigned int auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode) {
    SetTextureDepth(auiStage, aiDepthStencilTarget);
    SetTextureAddressMode(auiStage, aeMode);
}

inline void Renderer::SetTextureStencil(unsigned int auiStage, int aiDepthStencilTarget) {
    ID3D11ShaderResourceView *pView = Data.pDepthStencilTargetsA[aiDepthStencilTarget].pSRViewStencil;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage] != pView) {
        rState.pPSTexture[auiStage] = pView;
        rState.SetTextureDirty(auiStage);
        rState.bReadOnlyStencil = true;
        rState.SetDirty(DIRTY_RENDER_TARGET);

        if (rState.uiPSTextureMinLodMode[auiStage] != 0) {
            rState.uiPSTextureMinLodMode[auiStage] = 0;
            rState.SetTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetTextureStencil(unsigned int auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode) {
    SetTextureStencil(auiStage, aiDepthStencilTarget);
    SetTextureAddressMode(auiStage, aeMode);
}

inline void Renderer::SetCSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget) {
    ID3D11ShaderResourceView *pView = Data.pDepthStencilTargetsA[aiDepthStencilTarget].pSRViewDepth;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pCSTexture[auiStage] != pView) {
        rState.pCSTexture[auiStage] = pView;
        rState.SetCSTextureDirty(auiStage);
        rState.bReadOnlyDepth = true;
        rState.SetDirty(DIRTY_RENDER_TARGET);

        if (rState.uiCSTextureMinLodMode[auiStage] != 0) {
            rState.uiCSTextureMinLodMode[auiStage] = 0;
            rState.SetCSTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::ClearTextureDepth(unsigned int auiStage) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage]) {
        rState.pPSTexture[auiStage] = nullptr;
        rState.SetTextureDirty(auiStage);
        rState.bReadOnlyDepth = false;
        rState.SetDirty(DIRTY_RENDER_TARGET);
    }
}

inline void Renderer::ClearTextureStencil(unsigned int auiStage) {
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage]) {
        rState.pPSTexture[auiStage] = nullptr;
        rState.SetTextureDirty(auiStage);
        rState.bReadOnlyStencil = false;
        rState.SetDirty(DIRTY_RENDER_TARGET);
    }
}

inline void Renderer::SetTextureCubeMapRenderTarget(unsigned int auiStage, int aiCubeMapRenderTarget) {
    ID3D11ShaderResourceView *pView = Data.pCubeMapRenderTargetsA[aiCubeMapRenderTarget].pSRView;
    RendererShadowState &rState = GetRendererShadowState();
    if (rState.pPSTexture[auiStage] != pView) {
        rState.pPSTexture[auiStage] = pView;
        rState.SetTextureDirty(auiStage);

        if (rState.uiPSTextureMinLodMode[auiStage] != 0) {
            rState.uiPSTextureMinLodMode[auiStage] = 0;
            rState.SetTextureStateDirty(auiStage);
        }
    }
}

inline void Renderer::SetPosAdjust(const NiPoint3 &arPos) const { GetRendererShadowState().PosAdjust = arPos; }
inline const NiPoint3A &Renderer::QPosAdjust() const { return GetRendererShadowState().PosAdjust; }
inline void Renderer::SetPreviousPosAdjust(const NiPoint3 &arPos) const { GetRendererShadowState().PreviousPosAdjust = arPos; }
inline const NiPoint3A &Renderer::QPreviousPosAdjust() const { return GetRendererShadowState().PreviousPosAdjust; }
inline void Renderer::Set1stPersonProjMatrix(const DirectX::XMMATRIX &arProjMat) {
    GetRendererShadowState().CameraData.kInv1stPersonProjMat = arProjMat;
}
inline ViewData &Renderer::QViewData() { return GetRendererShadowState().CameraData; }
inline const ViewData &Renderer::QViewData() const { return GetRendererShadowState().CameraData; }

inline unsigned int Renderer::GetShaderID(const VertexShader *apShader) { return apShader->uiID; }
inline unsigned int Renderer::GetShaderID(const PixelShader *apShader) { return apShader->uiID; }
inline unsigned int Renderer::GetShaderID(const DomainShader *apShader) { return apShader->uiID; }
inline unsigned int Renderer::GetShaderID(const HullShader *apShader) { return apShader->uiID; }
inline unsigned int Renderer::GetShaderID(const ComputeShader *apShader) { return apShader->uiID; }

inline ConstantGroup *Renderer::GetShaderConstantGroup(VertexShader *apShader, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    ConstantGroup &rGroup = pCurContext->GetConstantBuffer(apShader, aeLevel);
    if (rGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        pContext->Map(rGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        rGroup.pData = static_cast<float *>(mapped.pData);
    }
    return &rGroup;
}

inline ConstantGroup *Renderer::GetShaderConstantGroup(PixelShader *apShader, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    ConstantGroup &rGroup = pCurContext->GetConstantBuffer(apShader, aeLevel);
    if (rGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        pContext->Map(rGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        rGroup.pData = static_cast<float *>(mapped.pData);
    }
    return &rGroup;
}

inline ConstantGroup *Renderer::GetShaderConstantGroup(HullShader *apShader, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    ConstantGroup &rGroup = pCurContext->GetConstantBuffer(apShader, aeLevel);
    if (rGroup.pBuffer) {
        pContext->HSSetConstantBuffers(aeLevel, 1, &rGroup.pBuffer);
        D3D11_MAPPED_SUBRESOURCE mapped;
        pContext->Map(rGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        rGroup.pData = static_cast<float *>(mapped.pData);
    }
    return &rGroup;
}

inline ConstantGroup *Renderer::GetShaderConstantGroup(DomainShader *apShader, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    ConstantGroup &rGroup = pCurContext->GetConstantBuffer(apShader, aeLevel);
    if (rGroup.pBuffer) {
        pContext->DSSetConstantBuffers(aeLevel, 1, &rGroup.pBuffer);
        D3D11_MAPPED_SUBRESOURCE mapped;
        pContext->Map(rGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        rGroup.pData = static_cast<float *>(mapped.pData);
    }
    return &rGroup;
}

inline ConstantGroup *Renderer::GetShaderConstantGroup(ComputeShader *apShader, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    ConstantGroup &rGroup = pCurContext->GetConstantBuffer(apShader, aeLevel);
    if (rGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        pContext->Map(rGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        rGroup.pData = static_cast<float *>(mapped.pData);
    }
    return &rGroup;
}

inline ConstantGroup *Renderer::GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float **apfData) {
    ConstantGroup &rGroup = GetMiscConstantGroup();
    rGroup.pBuffer = GetShaderConstantBuffer(auiNumRegisters);
    D3D11_MAPPED_SUBRESOURCE mapped;
    pContext->Map(rGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    *apfData = static_cast<float *>(mapped.pData);
    return &rGroup;
}

template <class T>
inline bool Renderer::IsShaderConstantUsed(T *apShader, unsigned int auiConstantIndex) {
    return apShader->ConstantTable[auiConstantIndex] != 0xff;
}

inline unsigned int Renderer::GetTextureDegradeLevel(const Texture *apTexture) const { return apTexture->uiDegradeLevel; }

// A constant that the shader does not use goes to a place of no account.
inline float *Renderer::GetShaderConstantPointer(VertexShader *apShader, ConstantGroup *apGroup, unsigned int auiConstantIndex,
                                                unsigned int) {
    if (apShader->ConstantTable[auiConstantIndex] != 0xff) {
        return apGroup->pData + apShader->ConstantTable[auiConstantIndex];
    } else {
        static float tmp[16];
        return tmp;
    }
}

// A constant that the shader does not use goes to a place of no account.
inline float *Renderer::GetShaderConstantPointer(PixelShader *apShader, ConstantGroup *apGroup, unsigned int auiConstantIndex,
                                                unsigned int) {
    if (apShader->ConstantTable[auiConstantIndex] != 0xff) {
        return apGroup->pData + apShader->ConstantTable[auiConstantIndex];
    } else {
        static float tmp[16];
        return tmp;
    }
}

inline float *Renderer::GetShaderConstantPointer(HullShader *apShader, ConstantGroup *apGroup, unsigned int auiConstantIndex,
                                                unsigned int) {
    return apGroup->pData + apShader->ConstantTable[auiConstantIndex];
}
inline float *Renderer::GetShaderConstantPointer(DomainShader *apShader, ConstantGroup *apGroup, unsigned int auiConstantIndex,
                                                unsigned int) {
    return apGroup->pData + apShader->ConstantTable[auiConstantIndex];
}
inline float *Renderer::GetShaderConstantPointer(ComputeShader *apShader, ConstantGroup *apGroup, unsigned int auiConstantIndex,
                                                unsigned int) {
    return apGroup->pData + apShader->ConstantTable[auiConstantIndex];
}

inline unsigned int Renderer::GetConstantBufferOffset(VertexShader *apShader, unsigned int auiConstantIndex) {
    return apShader->ConstantTable[auiConstantIndex];
}
inline unsigned int Renderer::GetConstantBufferOffset(PixelShader *apShader, unsigned int auiConstantIndex) {
    return apShader->ConstantTable[auiConstantIndex];
}

inline void Renderer::FlushConstantGroup(ConstantGroup *apConstantGroup) {
    if (apConstantGroup->pBuffer)
        pContext->Unmap(apConstantGroup->pBuffer, 0);
}

inline void Renderer::FlushConstantGroup(ConstantGroup *apConstantGroup1, ConstantGroup *apConstantGroup2) {
    CheckCurrentThread();
    if (apConstantGroup1->pBuffer)
        pContext->Unmap(apConstantGroup1->pBuffer, 0);
    if (apConstantGroup2->pBuffer)
        pContext->Unmap(apConstantGroup2->pBuffer, 0);
}

inline void Renderer::ApplyConstantGroupVS(ConstantGroup *apConstantGroup, ConstantGroupLevel aeLevel) {
    RendererShadowState &rState = GetRendererShadowState();
    if (aeLevel >= 3 || apConstantGroup->pBuffer != rState.pVertexConstantBuffer[aeLevel]) {
        pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < 3)
            rState.pVertexConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
    }
}

inline void Renderer::ApplyConstantGroupPS(ConstantGroup *apConstantGroup, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    RendererShadowState &rState = GetRendererShadowState();
    if (aeLevel >= 3 || apConstantGroup->pBuffer != rState.pPixelConstantBuffer[aeLevel]) {
        pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < 3)
            rState.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
    }
}

inline void Renderer::ApplyConstantGroupHS(ConstantGroup *apConstantGroup, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    pContext->HSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
}

inline void Renderer::ApplyConstantGroupDS(ConstantGroup *apConstantGroup, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    pContext->DSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
}

inline void Renderer::ApplyConstantGroupCS(ConstantGroup *apConstantGroup, ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    pContext->CSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
}

inline void Renderer::ApplyConstantGroupVSPS(ConstantGroup *apConstantGroupVS, ConstantGroup *apConstantGroupPS,
                                             ConstantGroupLevel aeLevel) {
    CheckCurrentThread();
    RendererShadowState &rState = GetRendererShadowState();
    if (aeLevel >= 3 || apConstantGroupVS->pBuffer != rState.pVertexConstantBuffer[aeLevel]) {
        pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroupVS->pBuffer);
        if (aeLevel < 3)
            rState.pVertexConstantBuffer[aeLevel] = apConstantGroupVS->pBuffer;
    }
    if (aeLevel >= 3 || apConstantGroupPS->pBuffer != rState.pPixelConstantBuffer[aeLevel]) {
        pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroupPS->pBuffer);
        if (aeLevel < 3)
            rState.pPixelConstantBuffer[aeLevel] = apConstantGroupPS->pBuffer;
    }
}

inline void Renderer::LockForTriShapeDataAccess() {}
inline void Renderer::UnlockForTriShapeDataAccess() {}

// A context that records for later needs no lock.
inline void Renderer::LockForShaderResourceUpdate() {
    if (!pCurContext->pDeferredContext)
        Lock();
}
inline void Renderer::UnlockForShaderResourceUpdate() {
    if (!pCurContext->pDeferredContext)
        Unlock();
}

inline void *Renderer::GetTriShapeVertexData(TriShapeDataAccess *apTSDA) { return apTSDA->pData; }

// One buffer may hold the vertices and, after them, the indices.
inline unsigned short *Renderer::GetTriShapeIndexData(TriShapeDataAccess *apTSDA) {
    if (apTSDA->pQuery)
        return reinterpret_cast<unsigned short *>(static_cast<char *>(apTSDA->pData) + apTSDA->uiVBSize);
    else
        return apTSDA->pIndices;
}

inline void Renderer::LockForCompute(ComputeMode aeComputeMode, bool abAssumeRendererLocked) {
    if (aeComputeMode == 0) {
        if (!abAssumeRendererLocked && !pCurContext->pDeferredContext)
            Lock();
    }
}
inline void Renderer::UnlockForCompute(ComputeMode aeComputeMode, bool abAssumeRendererLocked) {
    if (aeComputeMode == 0) {
        if (!abAssumeRendererLocked && !pCurContext->pDeferredContext)
            Unlock();
    }
}

inline void Renderer::BeginCompute(ComputeMode, unsigned __int64) {}
inline void Renderer::FinishCompute(unsigned __int64 *) {}
inline void Renderer::SyncAsyncComputeToRender() {}

}  // namespace BSGraphics
