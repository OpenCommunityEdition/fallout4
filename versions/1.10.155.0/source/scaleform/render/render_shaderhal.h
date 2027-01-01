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
    virtual void drawFilter(const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets, unsigned *shaders,
                            unsigned pass, unsigned passes, const VertexFormat *pvf, BlurFilterState &leBlur);
    Size<int> getDestinationSize() const { return RenderTargetStack.Back().pRenderTarget->GetRect().GetSize(); }
    void drawBlendPrimitive(BlendPrimitive *prim, Texture *tex0, Texture *tex1, Texture *tex2);

    // For platforms with vertex streams.
    virtual void setBatchUnitSquareVertexStream() = 0;
    virtual void setBatchUnitSquareVertexStreamPerDraw() { }
    virtual UPInt setVertexArray(PrimitiveBatch *pbatch, MeshCacheItem *pmesh) = 0;
    virtual UPInt setVertexArray(const ComplexMesh::FillRecord &fr, unsigned formatIndex, MeshCacheItem *pmesh) = 0;
    virtual void setLinearStreamSource(PrimitiveBatch::BatchType) { }
    virtual void setInstancedStreamSource(UPInt, UPInt) { }

    virtual void drawPrimitive(unsigned indexCount, unsigned meshCount) = 0;
    virtual void drawIndexedPrimitive(unsigned indexCount, unsigned vertexCount, unsigned meshCount, UPInt indexPtr, UPInt vertexOffset) = 0;
    virtual void drawIndexedInstanced(unsigned indexCount, unsigned vertexCount, unsigned meshCount, UPInt indexPtr, UPInt vertexOffset) = 0;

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
        static bool warned = false;
        if (!warned)
            warned = true;
        return 1;
    }
    unsigned rowsPerInstance = prim->GetMatrix(0).Has3D() ? 6 : 4;
    if (prim->GetFill())
        rowsPerInstance += prim->GetFill()->GetTextureMatrixCount() * 2;
    return Alg::Min<unsigned>(SManager.GetNumberOfUniforms() / rowsPerInstance, 24);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::drawFilter(const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets, unsigned *shaders,
                    unsigned pass, unsigned passes, const VertexFormat *pvf, BlurFilterState &) {
    SManager.SetFilterFill(mvp, cx, filter, targets, shaders, pass, passes, pvf, &ShaderData);
    setBatchUnitSquareVertexStreamPerDraw();
    drawPrimitive(6, 1);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCxform(Texture **tex, const Matrix2x4<float> *texgen, const Cxform *cx) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICxform), "HAL::DrawableCxform");
    SManager.SetDrawableCxform(tex, texgen, getDestinationSize(), cx, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                               ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCompare(Texture **tex, const Matrix2x4<float> *texgen) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICompare), "HAL::DrawableCompare");
    SManager.SetDrawableCompare(tex, texgen, getDestinationSize(), MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                                ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableMerge(Texture **tex, const Matrix2x4<float> *texgen, const Matrix4x4<float> *cxmul) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DIMerge), "HAL::DrawableMerge");
    SManager.SetDrawableMergeFill(tex, texgen, getDestinationSize(), cxmul, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                                  ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCopyPixels(Texture **tex, const Matrix2x4<float> *texgen, const Matrix2x4<float> &mvp, bool mergeAlpha, bool destAlpha) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICopyPixels), "HAL::DrawableCopyPixels");
    SManager.SetDrawableCopyPixelsFill(tex, texgen, getDestinationSize(), mvp, mergeAlpha, destAlpha,
                                       MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData, ShaderManager::GetDrawableImageFlags());
    drawScreenQuad();
}

// The palette is a texture with a row for each channel. A channel that is not mapped gets its own values.
template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawablePaletteMap(Texture **tex, const Matrix2x4<float> *texgen, const Matrix2x4<float> &mvp, unsigned channelMask,
                            const UInt32 *values) {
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
            SManager.SetDrawablePaletteMap(tex, texgen, getDestinationSize(), mvp, ppalette,
                                           MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData,
                                           ShaderManager::GetDrawableImageFlags());
            drawScreenQuad();
        }
    }
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::DrawableCopyback(Texture *tex, const Matrix2x4<float> &mvp, const Matrix2x4<float> &texgen, unsigned) {
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICopyback), "HAL::DrawableCopyback");
    unsigned fillflags = 0;
    const typename ShaderInterface::Shader &pso =
        SManager.SetFill(PrimFill_Texture, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData);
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
    MapVertexFormat(PrimFill_SolidColor, &VertexXY16iAlpha::Format, (const VertexFormat **)&MappedXY16iAlphaSolid[PrimitiveBatch::DP_Single],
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
        SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch], &ShaderData);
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
        SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch], &ShaderData);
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
        SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch, MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch], &ShaderData);
    Matrix2x4<float> mvp(prim->GetAreaMatrix(0).GetMatrix2D(), Matrices->UserView);
    ShaderData.SetMatrix(pso, ShaderManager::UniformType::SU_mvp, mvp);
    ShaderData.SetUniform(pso, ShaderManager::UniformType::SU_cxmul, colorf, 4);
    ShaderData.Finish(1);
    setBatchUnitSquareVertexStream();
    drawPrimitive(6, 1);
}

template <class ShaderManager, class ShaderInterface>
void ShaderHAL<ShaderManager, ShaderInterface>::profilerApplyUniform(ProfilerUniform uniform, unsigned components, float *values) {
    switch (uniform) {
    case ProfileUniform_TextureSize:
        ShaderData.SetUniform(ShaderData.GetCurrentShaders(), ShaderManager::UniformType::SU_textureSize, values, components);
        break;
    case ProfileUniform_TextureMips:
        ShaderData.SetUniform(ShaderData.GetCurrentShaders(), ShaderManager::UniformType::SU_mipLevels, values, components);
        break;
    }
}

}  // namespace Render

}  // namespace Scaleform
