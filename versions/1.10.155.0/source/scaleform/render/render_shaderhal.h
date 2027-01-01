#pragma once
#include "scaleform/render/d3d1x/d3d1x_shader.h"
#include "scaleform/render/render_hal.h"

namespace Scaleform { namespace Render { struct VertexFormat; }}

namespace Scaleform {

namespace Render {

// The part of the HAL that is the same on all platforms with shaders.
template <class ShaderManager, class ShaderInterface>
class ShaderHAL : public HAL {
public:
    typename ShaderInterface::Shader Shader;
    ShaderManager SManager;
    ShaderInterface ShaderData;

    ShaderHAL(ThreadCommandQueue *commandQueue) : HAL(commandQueue), SManager(&Profiler), ShaderData(getThis()) {
        memset(MappedXY16iAlphaTexture, 0, sizeof(MappedXY16iAlphaTexture));
        memset(MappedXY16iAlphaSolid, 0, sizeof(MappedXY16iAlphaSolid));
    }

    virtual bool BeginScene();
    virtual bool EndScene();

    virtual unsigned GetMaximumBatchCount(Primitive *prim);
    virtual void drawUncachedFilter(const FilterStackEntry &e);
    virtual void drawCachedFilter(FilterPrimitive *primitive);
    virtual void PushBlendMode(BlendPrimitive *prim);
    virtual void PopBlendMode();
    virtual void DrawProcessedPrimitive(Primitive *pprimitive, PrimitiveBatch *pstart, PrimitiveBatch *pend);
    virtual void DrawProcessedComplexMeshes(ComplexMesh *complexMesh, const StrideArray<MatrixPoolImpl::HMatrix> &matrices);

    virtual void DrawableCxform(Texture **tex, const Matrix2x4<float> *texgen, const Cxform *cx);
    virtual void DrawableCompare(Texture **tex, const Matrix2x4<float> *texgen);
    virtual void DrawableCopyChannel(Texture **tex, const Matrix2x4<float> *texgen, const Matrix4x4<float> *cxmul) {
        DrawableMerge(tex, texgen, cxmul);
    }
    virtual void DrawableMerge(Texture **tex, const Matrix2x4<float> *texgen, const Matrix4x4<float> *cxmul);
    virtual void DrawableCopyPixels(Texture **tex, const Matrix2x4<float> *texgen, const Matrix2x4<float> &mvp, bool mergeAlpha,
                                    bool destAlpha);
    virtual void DrawablePaletteMap(Texture **tex, const Matrix2x4<float> *texgen, const Matrix2x4<float> &mvp, unsigned channelMask,
                                    const UInt32 *values);
    virtual void DrawableCopyback(Texture *tex, const Matrix2x4<float> &mvp, const Matrix2x4<float> &texgen, unsigned fillflags);

protected:
    virtual void drawFilter(const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets,
        unsigned *shaders,
                            unsigned pass, unsigned passes, const VertexFormat *pvf, BlurFilterState &leBlur);
    virtual void drawBlendPrimitive(BlendPrimitive *prim, Texture *tex0, Texture *tex1, Texture *tex2);

    // For platforms with vertex streams.
    virtual void setBatchUnitSquareVertexStream() = 0;
    virtual void setBatchUnitSquareVertexStreamPerDraw() { }
    virtual UPInt setVertexArray(PrimitiveBatch *pbatch, MeshCacheItem *pmesh) = 0;
    virtual UPInt setVertexArray(const ComplexMesh::FillRecord &fr, unsigned formatIndex, MeshCacheItem *pmesh) = 0;
    virtual void setLinearStreamSource(PrimitiveBatch::BatchType) { }
    virtual void setInstancedStreamSource(UPInt, UPInt) { }

    virtual void drawPrimitive(unsigned indexCount, unsigned meshCount) = 0;
    virtual void drawIndexedPrimitive(unsigned indexCount, unsigned vertexCount, unsigned meshCount, UPInt indexPtr, UPInt vertexOffset) =
        0;
    virtual void drawIndexedInstanced(unsigned indexCount, unsigned vertexCount, unsigned meshCount, UPInt indexPtr, UPInt vertexOffset) =
        0;

    bool initHAL(const HALInitParams &params);
    bool shutdownHAL();

    virtual void drawMaskClearRectangles(const Matrix2x4<float> *matrices, UPInt count);
    virtual void clearSolidRectangle(const Rect<int> &r, Color color, bool blend);

    virtual void profilerDrawCacheablePrimArea(const CacheablePrimitive *prim);
    void profilerApplyUniform(ProfilerUniform uniform, unsigned components, float *values);

    VertexFormat *MappedXY16iAlphaTexture[3];
    VertexFormat *MappedXY16iAlphaSolid[3];
};

template <class ShaderManager, class ShaderInterface>
bool ShaderHAL<ShaderManager, ShaderInterface>::BeginScene() {
    if (!HAL::BeginScene())
        return false;
    SManager.BeginScene();
    ShaderData.BeginScene();
    return true;
}

template <class ShaderManager, class ShaderInterface>
bool ShaderHAL<ShaderManager, ShaderInterface>::EndScene() {
    if (!HAL::EndScene())
        return false;
    SManager.EndScene();
    return true;
}

// Each mesh of a batch needs its own matrices in the uniforms.
template <class ShaderManager, class ShaderInterface>
unsigned ShaderHAL<ShaderManager, ShaderInterface>::GetMaximumBatchCount(Primitive *prim) {
    if (!prim) {
        {
            static bool warned = false;
            if (!warned)
                warned = true;
        }
        return 1;
    }
    const PrimitiveFill *pfill = prim->GetFill();
    unsigned rowsPerInstance = 4;
    if (prim->GetMatrix(0).Has3D())
        rowsPerInstance = 6;
    if (pfill)
        rowsPerInstance += pfill->GetTextureMatrixCount() * 2;
    return Alg::Min<unsigned>(24, SManager.GetNumberOfUniforms() / rowsPerInstance);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::drawFilter(
    const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets, unsigned *shaders, unsigned pass,
    unsigned passes, const VertexFormat *pvf, BlurFilterState &) {
    SManager.SetFilterFill(mvp, cx, filter, targets, shaders, pass, passes, pvf, &ShaderData);
    setBatchUnitSquareVertexStreamPerDraw();
    drawPrimitive(6, 1);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCxform(Texture **tex, const Matrix2x4<float> *texgen, const Cxform *cx) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICxform), "HAL::DrawableCxform");
    RenderTarget *prt = RenderTargetStack.Back().pRenderTarget;
    SManager.SetDrawableCxform(tex, texgen, prt->GetRect().GetSize(), cx, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                               ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCompare(Texture **tex, const Matrix2x4<float> *texgen) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICompare), "HAL::DrawableCompare");
    RenderTarget *prt = RenderTargetStack.Back().pRenderTarget;
    SManager.SetDrawableCompare(tex, texgen, prt->GetRect().GetSize(), MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                                ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableMerge(
    Texture **tex, const Matrix2x4<float> *texgen, const Matrix4x4<float> *cxmul) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DIMerge), "HAL::DrawableMerge");
    RenderTarget *prt = RenderTargetStack.Back().pRenderTarget;
    SManager.SetDrawableMergeFill(tex, texgen, prt->GetRect().GetSize(), cxmul, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch],
        &ShaderData,
                                  ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCopyPixels(
    Texture **tex, const Matrix2x4<float> *texgen, const Matrix2x4<float> &mvp, bool mergeAlpha, bool destAlpha) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICopyPixels), "HAL::DrawableCopyPixels");
    RenderTarget *prt = RenderTargetStack.Back().pRenderTarget;
    SManager.SetDrawableCopyPixelsFill(tex, texgen, prt->GetRect().GetSize(), mvp, mergeAlpha, destAlpha,
                                       MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                                           ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

// The palette is a texture with a row for each channel. A channel that is not mapped gets its own values.
template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawablePaletteMap(
    Texture **tex, const Matrix2x4<float> *texgen, const Matrix2x4<float> &mvp, unsigned channelMask, const UInt32 *values) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DIPaletteMap), "HAL::DrawablePaletteMap");
    ImageData data;
    TextureManager *pmanager = GetTextureManager();
    Ptr<Texture> ppalette = *pmanager->CreateTexture(pmanager->GetDrawableImageFormat(), 1, Size<UInt32>(256, 4),
                                                     ImageUse_Map_Mask, 0, 0);
    if (ppalette && ppalette->Map(&data, 0, 1)) {
        for (unsigned channel = 0; channel < 4; channel++) {
            UInt32 *pdest = (UInt32 *)data.GetScanline(channel);
            if (channelMask & (1 << channel))
                memcpy(pdest, values + channel * 256, 256 * sizeof(UInt32));
            else {
                for (unsigned i = 0; i < 256; i++)
                    pdest[i] = i << (channel * 8);
            }
        }
        if (ppalette->Unmap()) {
            applyBlendMode(Blend_OverwriteAll, true, true);
            RenderTarget *prt = RenderTargetStack.Back().pRenderTarget;
            SManager.SetDrawablePaletteMap(tex, texgen, prt->GetRect().GetSize(), mvp, ppalette,
                                           MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                                           ShaderManager::GetDrawableImageFlags());
            drawScreenQuad();
        }
    }
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCopyback(
    Texture *tex, const Matrix2x4<float> &mvp, const Matrix2x4<float> &texgen, unsigned) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICopyback), "HAL::DrawableCopyback");
    unsigned fillflags = 0;
    const typename ShaderInterface::Shader &pso =
        SManager.SetFill(PrimFill_Texture, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch],
            &ShaderData);
    Matrix2x4<float> m(mvp);
    ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, m);
    ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_texgen, texgen);
    ShaderData.SetTexture(pso, ShaderManager::UniformType::SU_tex, tex, ImageFillMode(), 0);
    ShaderData.Finish(1);
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
bool ShaderHAL<ShaderManager, ShaderInterface>::initHAL(const HALInitParams &params) {
    if (!HAL::initHAL(params))
        return false;
    MapVertexFormat(PrimFill_Texture, &VertexXY16iAlpha::Format, (const VertexFormat **)&MappedXY16iAlphaTexture[PrimitiveBatch::DP_Single],
                    (const VertexFormat **)&MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch],
                    (const VertexFormat **)&MappedXY16iAlphaTexture[PrimitiveBatch::DP_Instanced], 0);
    MapVertexFormat(PrimFill_SolidColor, &VertexXY16iAlpha::Format,
        (const VertexFormat **)&MappedXY16iAlphaSolid[PrimitiveBatch::DP_Single],
                    (const VertexFormat **)&MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch],
                    (const VertexFormat **)&MappedXY16iAlphaSolid[PrimitiveBatch::DP_Instanced], 0);
    return true;
}

template <class ShaderManager, class ShaderInterface>
bool ShaderHAL<ShaderManager, ShaderInterface>::shutdownHAL() {
    if (!HAL::shutdownHAL())
        return false;
    for (unsigned i = 0; i < PrimitiveBatch::DP_DrawableCount; i++) {
        if (MappedXY16iAlphaTexture[i])
            MappedXY16iAlphaTexture[i]->pSysFormat = 0;
        MappedXY16iAlphaTexture[i] = 0;
        if (MappedXY16iAlphaSolid[i])
            MappedXY16iAlphaSolid[i]->pSysFormat = 0;
        MappedXY16iAlphaSolid[i] = 0;
    }
    return true;
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::drawMaskClearRectangles(const Matrix2x4<float> *matrices, UPInt count) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_MaskClear), "HAL::drawMaskClearRectangles");
    unsigned fillflags = 0;
    const typename ShaderInterface::Shader &pso =
        SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch],
            &ShaderData);
    setBatchUnitSquareVertexStream();

    unsigned drawCount = Alg::Min<unsigned>((unsigned)count, 24);
    for (UPInt i = 0; i < count; i += drawCount) {
        if (i)
            ShaderData.BeginPrimitive();
        for (unsigned j = 0; j < drawCount; j++) {
            ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, matrices[i + j], 0, j);
            float colorf[4];
            Profiler.GetClearColor(Color(0xFF00007F)).GetRGBAFloat(&colorf[0], &colorf[1], &colorf[2], &colorf[3]);
            ShaderData.SetUniform(pso, ShaderManager::UniformType::SU_cxmul, colorf, 4, 0, j);
        }
        ShaderData.Finish(drawCount);
        setBatchUnitSquareVertexStreamPerDraw();
        drawPrimitive(drawCount * 6, drawCount);
    }
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::clearSolidRectangle(const Rect<int> &r, Color color, bool blend) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_Clear), "HAL::clearSolidRectangle");
    applyRasterMode(RasterMode_Solid);
    HALBlendState oldState = CurrentBlendState;
    if (blend)
        applyBlendMode(Blend_Normal, false, true);
    else
        applyBlendMode(Blend_OverwriteAll, false, false);

    color = Profiler.GetClearColor(color);
    float colorf[4];
    color.GetRGBAFloat(&colorf[0], &colorf[1], &colorf[2], &colorf[3]);
    Matrix2x4<float> m((float)r.Width(), 0, (float)r.x1, 0, (float)r.Height(), (float)r.y1);
    Matrix2x4<float> mvp(m, Matrices->UserView);

    unsigned fillflags = 0;
    const typename ShaderInterface::Shader &pso =
        SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch],
            &ShaderData);
    ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, mvp);
    ShaderData.SetUniform(pso, ShaderManager::UniformType::SU_cxmul, colorf, 4);
    ShaderData.Finish(1);
    drawScreenQuad();

    applyBlendMode(oldState);
    applyRasterMode(CurrentSceneRasterMode);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::profilerDrawCacheablePrimArea(const CacheablePrimitive *prim) {
    Profiler.SetDrawMode(DrawMode_CachedPrim);
    float colorf[4];
    Profiler.GetColor(Color(0xFFFFFFFF)).GetRGBAFloat(&colorf[0], &colorf[1], &colorf[2], &colorf[3]);
    unsigned fillflags = 0;
    const typename ShaderInterface::Shader &pso =
        SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch],
            &ShaderData);
    Matrix2x4<float> mvp(prim->GetAreaMatrix(0).GetMatrix2D(), Matrices->UserView);
    ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, mvp);
    ShaderData.SetUniform(pso, ShaderManager::UniformType::SU_cxmul, colorf, 4);
    ShaderData.Finish(1);
    setBatchUnitSquareVertexStream();
    drawPrimitive(6, 1);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::profilerApplyUniform(ProfilerUniform uniform, unsigned components, float *values) {
    const typename ShaderInterface::Shader &pso = ShaderData.GetCurrentShaders();
    switch (uniform) {
    case ProfileUniform_TextureSize:
        ShaderData.SetUniform(pso, ShaderManager::UniformType::SU_textureSize, values, components);
        break;
    case ProfileUniform_TextureMips:
        ShaderData.SetUniform(pso, ShaderManager::UniformType::SU_mipLevels, values, components);
        break;
    }
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::PushBlendMode(BlendPrimitive *prim) {
    if (!checkState(HS_InDisplay, __FUNCTION__))
        return;

    BlendMode mode = prim->GetBlendMode();
    BlendStackEntry e;
    e.pPrimitive = prim;
    e.LayerAlphaCleared = false;
    e.NoLayerParent = false;
    BlendModeStack.PushBack(e);

    // Nothing is drawn inside of a filter or a blend that is cached.
    if (HALState & HS_InCachedTarget)
        return;

    BlendStackEntry &entry = BlendModeStack.Back();
    if (BlendState::IsTargetAllocationNeededForBlendMode(prim->GetBlendMode())) {
        if (prim->GetCacheState() == CacheablePrimitive::Cache_Uncached) {
            const Matrix2x4<float> &area = entry.pPrimitive->GetAreaMatrix(0).GetMatrix2D();
            Size<UInt32> size((UInt32)area.Sx(), (UInt32)area.Sy());
            BGSTextureUseDebug::LogTextureUse("PushBlendMode-Uncached", size);
            entry.pRenderTarget = *CreateTempRenderTarget(size, prim->GetMaskPresent());
            if (entry.pRenderTarget)
                PushRenderTarget(Rect<float>(area.Tx(), area.Ty(), area.Tx() + area.Sx(), area.Ty() + area.Sy()), entry.pRenderTarget, 0,
                    Color(0));
            if (prim->GetBlendMode() == Blend_Layer) {
                Size<UInt32> alphaSize((UInt32)area.Sx(), (UInt32)area.Sy());
                BGSTextureUseDebug::LogTextureUse("PushBlendMode-Layer", alphaSize);
                entry.pLayerAlpha = *CreateTempRenderTarget(alphaSize, false);
            }
            mode = Blend_Normal;
        } else {
            HALState |= HS_InCachedBlend;
            CacheableIndex = (int)BlendModeStack.GetSize() - 1;
            GetRQProcessor().SetQueueEmitFilter(RenderQueueProcessor::QPF_CacheableOnly);
            return;
        }
    } else if (prim->GetBlendMode() == Blend_Alpha || prim->GetBlendMode() == Blend_Erase) {
        // These two change the alpha of the layer that they are in.
        int layer = (int)BlendModeStack.GetSize() - 1;
        while (layer >= 0 && BlendModeStack[layer].pPrimitive->GetBlendMode() != Blend_Layer)
            layer--;
        {
            static bool warned = false;
            if (!warned)
                warned = layer < 0;
        }
        if (layer >= 0) {
            BlendStackEntry &parent = BlendModeStack[layer];
            const Matrix2x4<float> &area = parent.pPrimitive->GetAreaMatrix(0).GetMatrix2D();
            PushRenderTarget(Rect<float>(area.Tx(), area.Ty(), area.Tx() + area.Sx(), area.Ty() + area.Sy()), parent.pLayerAlpha,
                             parent.LayerAlphaCleared ? PRT_NoClear : 0, Color(prim->GetMaskPresent() ? 0 : 0xFF000000));
            parent.LayerAlphaCleared = true;
        } else {
            mode = Blend_Ignore;
            entry.NoLayerParent = true;
        }
    }
    applyBlendMode(mode, false, (HALState & HS_InRenderTarget) != 0);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::PopBlendMode() {
    if (!checkState(HS_InDisplay, __FUNCTION__))
        return;

    BlendStackEntry e = BlendModeStack.Back();
    BlendModeStack.PopBack();

    if (HALState & HS_InCachedFilter)
        return;
    if ((HALState & HS_InCachedTarget) && CacheableIndex < (int)BlendModeStack.GetSize())
        return;

    BlendMode lastMode = getLastBlendModeOrDefault();
    bool cached = (HALState & HS_InCachedTarget) != 0;
    CacheableIndex = -1;
    BlendMode mode = e.pPrimitive->GetBlendMode();

    if (BlendState::IsTargetAllocationNeededForBlendMode(mode)) {
        Ptr<RenderTarget> pblend;
        Ptr<RenderTarget> palpha;
        Ptr<RenderTarget> presult;
        if (!cached) {
            pblend = RenderTargetStack.Back().pRenderTarget;
            palpha = e.pLayerAlpha;
            presult = pblend;
            if (!e.pRenderTarget || (mode == Blend_Layer && !e.pLayerAlpha)) {
                applyBlendMode(lastMode, false, (HALState & HS_InRenderTarget) != 0);
                return;
            }

            // A layer with an alpha of its own, and modes that need the destination, are put together in another target.
            bool direct = mode == Blend_Layer && !e.LayerAlphaCleared;
            PopRenderTarget(direct ? 0 : PRT_NoSet);
            if (!direct) {
                Ptr<RenderTarget> pdest = RenderTargetStack.Back().pRenderTarget;
                presult = *CreateTempRenderTarget(pblend->GetBufferSize(), false);
                if (!presult) {
                    applyBlendMode(lastMode, false, (HALState & HS_InRenderTarget) != 0);
                    return;
                }
                Size<UInt32> size = presult->GetSize();
                PushRenderTarget(Rect<float>(0, 0, (float)size.Width, (float)size.Height), presult, 0, Color(0));
                {
                    static bool warned = false;
                    if (!warned)
                        warned = mode != Blend_Layer && (!pdest || !pdest->GetTexture());
                }
                if ((pdest && pdest->GetTexture()) || (e.pLayerAlpha && e.pLayerAlpha->GetTexture())) {
                    applyBlendMode(Blend_OverwriteAll, false, true);
                    Texture *ptexAlpha = e.pLayerAlpha ? e.pLayerAlpha->GetTexture() : 0;
                    Texture *ptexDest = mode != Blend_Layer ? pdest->GetTexture() : 0;
                    drawBlendPrimitive(e.pPrimitive, pblend->GetTexture(), ptexDest, ptexAlpha);
                }
                PopRenderTarget(0);
            }
        } else {
            RenderTarget *results[2];
            e.pPrimitive->GetCacheResults(results, 2);
            presult = results[0];
            palpha = results[1];
        }

        Matrix2x4<float> mvp(Matrices->UserView * e.pPrimitive->GetAreaMatrix(0).GetMatrix2D());
        const Rect<int> &rect = presult->GetRect();
        Matrix2x4<float> texgen;
        texgen.AppendTranslation((float)rect.x1, (float)rect.y1);
        texgen.AppendScaling((float)rect.Width() / presult->GetBufferSize().Width, (float)rect.Height() / presult->GetBufferSize().Height);
        applyBlendMode(mode == Blend_Layer ? Blend_Layer : Blend_OverwriteAll, true, (HALState & HS_InRenderTarget) != 0);
        DrawableCopyback(presult->GetTexture(), mvp, texgen, 0);

        if (!cached) {
            RenderBuffer::RenderTargetData *pdata = presult->GetRenderTargetData();
            if (Profiler.IsBlendCachingEnabled()) {
                RenderTarget *results[1] = { presult };
                e.pPrimitive->SetCacheResults(CacheablePrimitive::Cache_Target, results, 1);
                pdata->CacheID = (UPInt)e.pPrimitive.GetPtr();
            }
        } else if (!Profiler.IsBlendCachingEnabled())
            e.pPrimitive->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);

        if (pblend)
            pblend->SetInUse(RTUse_Unused);
        if (palpha)
            palpha->SetInUse(RTUse_Unused);
        presult->SetInUse(RTUse_Unused_Cacheable);
    } else if (mode == Blend_Alpha || mode == Blend_Erase) {
        if (!e.NoLayerParent)
            PopRenderTarget(0);
        else
            lastMode = Blend_Normal;
    }

    if (cached) {
        GetRQProcessor().SetQueueEmitFilter(RenderQueueProcessor::QPF_All);
        HALState &= ~HS_InCachedTarget;
    }
    applyBlendMode(lastMode, false, (HALState & HS_InRenderTarget) != 0);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::drawBlendPrimitive(BlendPrimitive *prim, Texture *tex0, Texture *tex1, Texture *tex2) {
    Matrix2x4<float> mvp(Matrices->GetFullViewportMatrix(RenderTargetStack.Back().pRenderTarget->GetRect().GetSize()));
    Texture *textures[3] = { tex0, tex1, tex2 };
    Matrix2x4<float> texgen[3];
    const Matrix2x4<float> &area = prim->GetAreaMatrix(0).GetMatrix2D();

    texgen[0].AppendScaling(area.Sx() / tex0->ImgSize.Width, area.Sy() / tex0->ImgSize.Height);
    if (tex2)
        texgen[2].AppendScaling(area.Sx() / tex2->ImgSize.Width, area.Sy() / tex2->ImgSize.Height);
    if (tex1) {
        // the part of the destination that is below the primitive
        texgen[1].AppendScaling(area.Sx() / tex1->ImgSize.Width, area.Sy() / tex1->ImgSize.Height);
        RenderTargetEntry e = RenderTargetStack.Back();
        texgen[1].AppendTranslation((area.Tx() - e.OldViewRect.x1) / tex1->ImgSize.Width, (area.Ty() - e.OldViewRect.y1)
            / tex1->ImgSize.Height);
    }
    SManager.SetBlendFill(prim->GetBlendMode(), mvp, textures, texgen, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData);
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawProcessedPrimitive(
    Primitive *pprimitive, PrimitiveBatch *pstart, PrimitiveBatch *pend) {
    if (!checkState(HS_InDisplay, "HAL::DrawProcessedPrimitive"))
        return;
    if (pprimitive->GetMeshCount() == 0)
        return;

    ScopedRenderEvent GPUEvent(GetEvent(Event_DrawPrimitive), "HAL::DrawProcessedPrimitive");
    PrimitiveBatch *pbatch = pstart ? pstart : pprimitive->Batches.GetFirst();
    unsigned batchIndex = 0;
    while (pbatch != pend) {
        MeshCacheItem *pmesh = pbatch->GetCacheItem();
        unsigned meshIndex = pbatch->GetMeshIndex();
        unsigned meshCount = pbatch->GetMeshCount();
        if (pmesh) {
            unsigned fillFlags = FillFlags;
            if (meshCount > 0)
                fillFlags |= pprimitive->GetMatrix(0).Has3D() ? FF_3DProjection : 0;

            ShaderData.BeginPrimitive();
            Profiler.SetBatch(this, pprimitive, batchIndex);
            const typename ShaderInterface::Shader &pso =
                SManager.SetPrimitiveFill(pprimitive->GetFill(), fillFlags, pbatch->Type, pbatch->pFormat, meshCount, Matrices,
                                          &pprimitive->Meshes[meshIndex], &ShaderData);
            if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                setLinearStreamSource(pbatch->Type);
            else
                setInstancedStreamSource(pbatch->GetMeshCount(), pmesh->IndexCount);
            ShaderData.Finish(meshCount);

            if ((HALState & HS_ViewValid) && pso) {
                applyBlendModeEnable((fillFlags & FF_Blending) != 0);
                UPInt indexOffset = setVertexArray(pbatch, pmesh);
                if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                    drawIndexedPrimitive(pmesh->IndexCount, pmesh->VertexCount, pmesh->MeshCount, indexOffset, 0);
                else
                    drawIndexedInstanced(pmesh->IndexCount, pmesh->VertexCount, pbatch->GetMeshCount(), indexOffset, 0);
            }
            if (GetRenderSync())
                pmesh->GPUFence = GetRenderSync()->InsertFence();
            pmesh->MoveToCacheListFront(MCL_ThisFrame);
        }
        pbatch = pbatch->GetNext();
        batchIndex++;
    }
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawProcessedComplexMeshes(
    ComplexMesh *complexMesh, const StrideArray<MatrixPoolImpl::HMatrix> &matrices) {
    MeshCacheItem *pmesh = complexMesh->GetCacheItem();
    if (!checkState(HS_InDisplay, "HAL::DrawProcessedComplexMeshes") || !pmesh)
        return;

    ScopedRenderEvent GPUEvent(GetEvent(Event_DrawComplex), "HAL::DrawProcessedComplexMeshes");
    const ComplexMesh::FillRecord *fillRecords = complexMesh->GetFillRecords();
    unsigned fillCount = complexMesh->GetFillRecordCount();
    unsigned instanceCount = (unsigned)matrices.GetSize();
    const Matrix2x4<float> *textureMatrices = complexMesh->GetFillMatrixCache();
    unsigned maxDrawCount = 1;

    for (unsigned fillIndex = 0; fillIndex < fillCount; fillIndex++) {
        const ComplexMesh::FillRecord &fr = fillRecords[fillIndex];

        // instances if there is more than one, and the hardware can do it
        unsigned formatIndex;
        PrimitiveBatch::BatchType batchType;
        if (instanceCount > 1 && SManager.HasInstancingSupport() && fr.pFormats[1]) {
            maxDrawCount = Alg::Min(instanceCount, GetMeshCache().GetParams().MaxBatchInstances);
            batchType = PrimitiveBatch::DP_Instanced;
            formatIndex = 1;
        } else {
            batchType = PrimitiveBatch::DP_Single;
            formatIndex = 0;
            setLinearStreamSource(PrimitiveBatch::DP_Single);
        }

        unsigned fillFlags = FillFlags;
        if (instanceCount > 0) {
            fillFlags |= matrices[0].Has3D() ? FF_3DProjection : 0;
            for (unsigned i = 0; i < instanceCount; i++) {
                const MatrixPoolImpl::HMatrix &hm = matrices[i];
                Cxform cx = Profiler.GetCxform(hm.GetCxform());
                if (!(cx == Cxform::Identity))
                    fillFlags |= FF_Cxform;
                if (cx.M[0][3] < 1.0f)
                    fillFlags |= FF_Blending;
            }
        }

        PrimitiveFillType fillType = Profiler.GetFillType(fr.pFill->GetType());
        const typename ShaderInterface::Shader &pso = SManager.SetFill(fillType, fillFlags, batchType, fr.pFormats[formatIndex],
            &ShaderData);
        Profiler.SetBatch(this, complexMesh, fillIndex);
        applyBlendModeEnable((fillFlags & FF_Blending) != 0 || fr.pFill->RequiresBlend());
        Profiler.SetFillFlags(fillFlags);

        UByte textureCount = fr.pFill->GetTextureCount();
        bool solid = PrimitiveFill::IsSolid(fillType);
        for (unsigned i = 0; i < instanceCount; i++) {
            const MatrixPoolImpl::HMatrix &hm = matrices[i];
            unsigned batch = i % maxDrawCount;
            ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, complexMesh->GetVertexMatrix(), hm, Matrices, 0, batch);
            if (solid) {
                ShaderData.SetColor(pso, ShaderManager::UniformType::SU_cxmul, Profiler.GetColor(fr.pFill->GetSolidColor()), 0, batch);
                textureCount = 0;
            } else if (fillFlags & FF_Cxform)
                ShaderData.SetCxform(pso, Profiler.GetCxform(hm.GetCxform()), 0, batch);

            for (unsigned tm = 0, stage = 0; tm < textureCount; tm++) {
                ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_texgen, textureMatrices[fr.FillMatrixIndex[tm]], tm, batch);
                Texture *ptexture = fr.pFill->GetTexture(tm);
                ShaderData.SetTexture(pso, ShaderManager::UniformType::SU_tex, ptexture, fr.pFill->GetFillMode(tm), stage);
                stage += ptexture->GetTextureStageCount();
            }

            bool last = i == instanceCount - 1;
            if (batchType != PrimitiveBatch::DP_Instanced) {
                ShaderData.Finish(1);
                UPInt indexOffset = setVertexArray(fr, formatIndex, pmesh);
                drawIndexedPrimitive(fr.IndexCount, fr.VertexCount, 1, indexOffset + fr.IndexOffset, 0);
            } else {
                unsigned rest = (i + 1) % maxDrawCount;
                if ((rest != 0 || i == 0) && !last)
                    continue;
                unsigned drawCount = maxDrawCount;
                if (last && rest)
                    drawCount = rest;
                setInstancedStreamSource(drawCount, fr.IndexCount);
                ShaderData.Finish(drawCount);
                UPInt indexOffset = setVertexArray(fr, formatIndex, pmesh);
                drawIndexedInstanced(fr.IndexCount, fr.VertexCount, drawCount, indexOffset + fr.IndexOffset, 0);
            }
            AccumulatedStats.Primitives++;
            if (!last)
                ShaderData.BeginPrimitive();
        }
    }

    if (GetRenderSync())
        pmesh->GPUFence = GetRenderSync()->InsertFence();
    pmesh->MoveToCacheListFront(MCL_ThisFrame);
}

// Draws the filters of the entry one after another into temporary targets; the last pass goes to the target below.
template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::drawUncachedFilter(const FilterStackEntry &e) {
    const FilterSet *filters = e.pPrimitive->GetFilters();
    unsigned filterCount = filters->GetFilterCount();
    unsigned pass = 0, passes = 0;
    const Filter *filter = 0;
    if (!e.pPrimitive || !e.pRenderTarget)
        return;

    Ptr<RenderTarget> targets[Target_Count];
    Size<UInt32> size = e.pRenderTarget->GetSize();
    BGSTextureUseDebug::LogTextureUse("drawUncachedFilter", size);
    targets[Target_Source] = e.pRenderTarget;

    setBatchUnitSquareVertexStream();
    applyDepthStencilMode(DepthStencil_Disabled, 0);
    applyBlendMode(Blend_FilterBlend, true, false);
    applyBlendModeEnable(true);

    unsigned shaders[ShaderManager::MaximumFilterPasses];
    BlurFilterState leBlur(8);
    const Cxform *cx = &Cxform::Identity;
    for (unsigned i = 0; i < filterCount; i++) {
        filter = filters->GetFilter(i);
        passes = SManager.SetupFilter(filter, FillFlags, shaders, leBlur);

        // these filters draw the unfiltered picture in their last pass
        bool requireSource = false;
        if (filter->GetFilterType() >= Filter_Shadow && filter->GetFilterType() <= Filter_Blur_End) {
            if (targets[Target_Original] && targets[Target_Original] != targets[Target_Source] &&
                targets[Target_Original] != targets[Target_Destination])
                targets[Target_Original]->SetInUse(RTUse_Unused_Cacheable);
            targets[Target_Original] = targets[Target_Source];
            requireSource = true;
        }

        for (pass = 0; pass < passes; pass++) {
            if (pass == passes - 1 && i == filterCount - 1)
                break;

            if (!targets[Target_Destination])
                targets[Target_Destination] = *CreateTempRenderTarget(size, false);
            if (!targets[Target_Destination]) {
                targets[Target_Source]->SetInUse(RTUse_Unused);
                targets[Target_Source] = 0;
                i = filterCount;
                break;
            }

            RenderTarget *pdest = targets[Target_Destination];
            const Rect<int> &rect = pdest->GetRect();
            PushRenderTarget(Rect<float>((float)rect.x1, (float)rect.y1, (float)rect.x2, (float)rect.y2), pdest, 0, Color(0));
            Matrix2x4<float> mvp(Matrices->GetFullViewportMatrix(Size<int>(pdest->GetBufferSize().Width, pdest->GetBufferSize().Height)));
            drawFilter(mvp, Cxform::Identity, filter, targets, shaders, pass, passes, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch],
                leBlur);

            if (requireSource && pass == 0) {
                targets[Target_Source] = *CreateTempRenderTarget(size, false);
                if (!targets[Target_Source]) {
                    targets[Target_Source]->SetInUse(RTUse_Unused);
                    targets[Target_Source] = 0;
                    i = filterCount;
                    break;
                }
            }
            PopRenderTarget(PRT_NoSet);
            Alg::Swap(targets[Target_Source], targets[Target_Destination]);
        }
    }

    bool finished = passes == 0;
    if (targets[Target_Source] && (Profiler.IsFilterCachingEnabled() || finished)) {
        RenderTarget *results[2] = { targets[Target_Source], targets[Target_Original] };
        e.pPrimitive->SetCacheResults(finished ? CacheablePrimitive::Cache_Target : CacheablePrimitive::Cache_PreTarget, results,
                                      finished ? 1 : 2);
        results[0]->GetRenderTargetData()->CacheID = (UPInt)e.pPrimitive.GetPtr();
        if (results[1])
            results[1]->GetRenderTargetData()->CacheID = (UPInt)e.pPrimitive.GetPtr();
    } else
        e.pPrimitive->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);

    PopRenderTarget(0);
    if (MaskStackTop) {
        unsigned stencilRef = MaskStackTop;
        bool drawingMask = (HALState & HS_DrawingMask) != 0;
        if (drawingMask)
            stencilRef--;
        if (StencilAvailable)
            applyDepthStencilMode(drawingMask ? DepthStencil_StencilIncrementEqual : DepthStencil_StencilTestLessEqual, stencilRef);
        else if (DepthBufferAvailable)
            applyDepthStencilMode(drawingMask ? DepthStencil_DepthWrite : DepthStencil_DepthTestEqual, stencilRef);
    }
    applyRasterModeImpl(CurrentSceneRasterMode);

    if (passes > 0) {
        Matrix2x4<float> mvp(Matrices->UserView * e.pPrimitive->GetAreaMatrix(0).GetMatrix2D());
        if (e.pPrimitive->GetAreaMatrix(0).HasCxform())
            cx = &e.pPrimitive->GetAreaMatrix(0).GetCxform();
        applyBlendMode(getLastBlendModeOrDefault(), true, true);
        drawFilter(mvp, *cx, filter, targets, shaders, pass, passes, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], leBlur);
        applyBlendMode(getLastBlendModeOrDefault(), false, (HALState & HS_InRenderTarget) != 0);
    } else
        drawCachedFilter(e.pPrimitive);

    for (unsigned i = 0; i < Target_Count; i++) {
        if (targets[i])
            targets[i]->SetInUse(RTUse_Unused);
    }
    AccumulatedStats.Filters += filters->GetFilterCount();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::drawCachedFilter(FilterPrimitive *primitive) {
    setBatchUnitSquareVertexStream();
    applyBlendModeEnable(true);
    BlurFilterState leBlur(8);

    switch (primitive->GetCacheState()) {
    case CacheablePrimitive::Cache_Target: {
        // the finished picture
        unsigned fillFlags = FillFlags | FF_Cxform | FF_AlphaWrite;
        const typename ShaderInterface::Shader &pso = SManager.SetFill(PrimFill_Texture, fillFlags, PrimitiveBatch::DP_Batch,
                                                                       MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData);
        RenderTarget *presult;
        primitive->GetCacheResults(&presult, 1);
        Texture *ptexture = presult->GetTexture();
        const MatrixPoolImpl::HMatrix &area = primitive->GetAreaMatrix(0);
        Matrix2x4<float> mvp(Matrices->UserView * area.GetMatrix2D());
        const Rect<int> &rect = presult->GetRect();
        Matrix2x4<float> texgen;
        texgen.AppendTranslation((float)rect.x1, (float)rect.y1);
        texgen.AppendScaling((float)rect.Width() / ptexture->ImgSize.Width, (float)rect.Height() / ptexture->ImgSize.Height);
        ShaderData.SetCxform(pso, area.GetCxform());
        ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, mvp);
        ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_texgen, texgen);
        ShaderData.SetTexture(pso, ShaderManager::UniformType::SU_tex, ptexture, ImageFillMode(Wrap_Clamp, Sample_Linear), 0);
        ShaderData.Finish(1);

        applyRasterModeImpl(CurrentSceneRasterMode);
        if (MaskStackTop) {
            unsigned stencilRef = MaskStackTop;
            bool drawingMask = (HALState & HS_DrawingMask) != 0;
            if (drawingMask)
                stencilRef--;
            if (StencilAvailable)
                applyDepthStencilMode(drawingMask ? DepthStencil_StencilIncrementEqual : DepthStencil_StencilTestLessEqual, stencilRef);
            else if (DepthBufferAvailable)
                applyDepthStencilMode(drawingMask ? DepthStencil_DepthWrite : DepthStencil_DepthTestEqual, stencilRef);
        }
        applyBlendMode(getLastBlendModeOrDefault(), true, true);
        setBatchUnitSquareVertexStreamPerDraw();
        drawPrimitive(6, 1);
        applyBlendMode(getLastBlendModeOrDefault(), false, (HALState & HS_InRenderTarget) != 0);
        presult->SetInUse(RTUse_Unused_Cacheable);
        if (!Profiler.IsFilterCachingEnabled())
            primitive->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);
        break;
    }

    case CacheablePrimitive::Cache_PreTarget: {
        // all but the last pass
        const FilterSet *filters = primitive->GetFilters();
        const Filter *filter = filters->GetFilter(filters->GetFilterCount() - 1);
        unsigned shaders[ShaderManager::MaximumFilterPasses];
        unsigned passes = SManager.SetupFilter(filter, FillFlags, shaders, leBlur);

        Ptr<RenderTarget> targets[Target_Count];
        RenderTarget *results[2];
        primitive->GetCacheResults(results, 2);
        targets[Target_Source] = results[0];
        Size<UInt32> size = targets[Target_Source]->GetSize();
        BGSTextureUseDebug::LogTextureUse("drawCachedFilter", size);
        targets[Target_Destination] = *CreateTempRenderTarget(size, false);
        targets[Target_Original] = results[1];

        PushRenderTarget(Rect<float>(0, 0, (float)size.Width, (float)size.Height), targets[Target_Destination], 0, Color(0));
        Matrix2x4<float> mvp(Matrices->GetFullViewportMatrix(Size<int>(size.Width, size.Height)));
        applyBlendMode(Blend_Normal, true, true);
        drawFilter(mvp, Cxform::Identity, filter, targets, shaders, passes - 1, passes, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch],
            leBlur);
        PopRenderTarget(0);

        RenderTarget *presult = targets[Target_Destination];
        primitive->SetCacheResults(CacheablePrimitive::Cache_Target, &presult, 1);
        presult->GetRenderTargetData()->CacheID = (UPInt)primitive;
        drawCachedFilter(primitive);
        for (unsigned i = 0; i < Target_Count; i++) {
            if (targets[i])
                targets[i]->SetInUse(RTUse_Unused);
        }
        break;
    }
    }
}

}  // namespace Render

}  // namespace Scaleform
