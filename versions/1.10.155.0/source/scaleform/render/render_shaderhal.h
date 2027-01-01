#pragma once
#include "scaleform/render/d3d1x/d3d1x_shader.h"
#include "scaleform/render/render_hal.h"

namespace Scaleform { namespace Render { struct VertexFormat; }}

namespace Scaleform {

namespace Render {

template <class T, class U>
class ShaderHAL : public Scaleform::Render::HAL {
    // TODO drawFilter: DEPENDENT drawFilter(const Scaleform::Render::Matrix2x4<DEPENDENT> &, const Scaleform::Render::Cxform &, const Scaleform::Render::Filter *, Scaleform::Ptr<Scaleform::Render::RenderTarget> *, DEPENDENT *, DEPENDENT, DEPENDENT, const Scaleform::Render::VertexFormat *, Scaleform::Render::BlurFilterState &)
    // TODO drawBlendPrimitive: DEPENDENT drawBlendPrimitive(Scaleform::Render::BlendPrimitive *, Scaleform::Render::Texture *, Scaleform::Render::Texture *, Scaleform::Render::Texture *)
    // TODO setBatchUnitSquareVertexStream: DEPENDENT setBatchUnitSquareVertexStream()
    // TODO setBatchUnitSquareVertexStreamPerDraw: DEPENDENT setBatchUnitSquareVertexStreamPerDraw()
    // TODO setVertexArray: DEPENDENT setVertexArray(Scaleform::Render::PrimitiveBatch *, Scaleform::Render::MeshCacheItem *)
    // TODO setVertexArray: DEPENDENT setVertexArray(const Scaleform::Render::ComplexMesh::FillRecord &, DEPENDENT, Scaleform::Render::MeshCacheItem *)
    // TODO setLinearStreamSource: DEPENDENT setLinearStreamSource(Scaleform::Render::PrimitiveBatch::BatchType)
    // TODO setInstancedStreamSource: DEPENDENT setInstancedStreamSource(DEPENDENT, DEPENDENT)
    // TODO drawPrimitive: DEPENDENT drawPrimitive(DEPENDENT, DEPENDENT)
    // TODO drawIndexedPrimitive: DEPENDENT drawIndexedPrimitive(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO drawIndexedInstanced: DEPENDENT drawIndexedInstanced(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO ShaderHAL: DEPENDENT ShaderHAL(Scaleform::Render::ThreadCommandQueue *)
    // TODO BeginScene: DEPENDENT BeginScene()
    // TODO EndScene: DEPENDENT EndScene()
    // TODO GetMaximumBatchCount: DEPENDENT GetMaximumBatchCount(Scaleform::Render::Primitive *)
    // TODO drawUncachedFilter: DEPENDENT drawUncachedFilter(const Scaleform::Render::HAL::FilterStackEntry &)
    // TODO drawCachedFilter: DEPENDENT drawCachedFilter(Scaleform::Render::FilterPrimitive *)
    // TODO PushBlendMode: DEPENDENT PushBlendMode(Scaleform::Render::BlendPrimitive *)
    // TODO PopBlendMode: DEPENDENT PopBlendMode()
    // TODO DrawProcessedPrimitive: DEPENDENT DrawProcessedPrimitive(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *)
    // TODO DrawProcessedComplexMeshes: DEPENDENT DrawProcessedComplexMeshes(Scaleform::Render::ComplexMesh *, const Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix> &)
    // TODO DrawableCxform: DEPENDENT DrawableCxform(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Cxform *)
    // TODO DrawableCompare: DEPENDENT DrawableCompare(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *)
    // TODO DrawableCopyChannel: DEPENDENT DrawableCopyChannel(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Matrix4x4<DEPENDENT> *)
    // TODO DrawableMerge: DEPENDENT DrawableMerge(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Matrix4x4<DEPENDENT> *)
    // TODO DrawableCopyPixels: DEPENDENT DrawableCopyPixels(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Matrix2x4<DEPENDENT> &, DEPENDENT, DEPENDENT)
    // TODO DrawablePaletteMap: DEPENDENT DrawablePaletteMap(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Matrix2x4<DEPENDENT> &, DEPENDENT, const DEPENDENT *)
    // TODO DrawableCopyback: DEPENDENT DrawableCopyback(Scaleform::Render::Texture *, const Scaleform::Render::Matrix2x4<DEPENDENT> &, const Scaleform::Render::Matrix2x4<DEPENDENT> &, DEPENDENT)
    // TODO initHAL: DEPENDENT initHAL(const Scaleform::Render::HALInitParams &)
    // TODO shutdownHAL: DEPENDENT shutdownHAL()
    // TODO drawMaskClearRectangles: DEPENDENT drawMaskClearRectangles(const Scaleform::Render::Matrix2x4<DEPENDENT> *, DEPENDENT)
    // TODO clearSolidRectangle: DEPENDENT clearSolidRectangle(const Scaleform::Render::Rect<DEPENDENT> &, Scaleform::Render::Color, DEPENDENT)
    // TODO profilerDrawCacheablePrimArea: DEPENDENT profilerDrawCacheablePrimArea(const Scaleform::Render::CacheablePrimitive *)
    // TODO profilerApplyUniform: DEPENDENT profilerApplyUniform(Scaleform::Render::ProfilerUniform, DEPENDENT, DEPENDENT *)
public:
    const Scaleform::Render::D3D1x::ShaderPair Shader;
    T SManager;
    U ShaderData;
protected:
    Scaleform::Render::VertexFormat * MappedXY16iAlphaTexture[3];
    Scaleform::Render::VertexFormat * MappedXY16iAlphaSolid[3];
};

}  // namespace Render

}  // namespace Scaleform
