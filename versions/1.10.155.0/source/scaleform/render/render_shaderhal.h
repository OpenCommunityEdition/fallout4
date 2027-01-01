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
    typedef typename ShaderInterface::Shader Shader;

    ShaderManager SManager;
    ShaderInterface ShaderData;

    ShaderHAL(ThreadCommandQueue *commandQueue);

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

}  // namespace Render

}  // namespace Scaleform
