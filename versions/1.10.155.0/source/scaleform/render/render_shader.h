#pragma once
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render { class ProfileViews; class Texture; struct SourceFormatHash; struct VertexFormat; }}
namespace Scaleform { namespace Render { namespace D3D1x { struct ShaderPair; }}}

namespace Scaleform {

namespace Render {

enum VertexFormatFlags {
    MVF_AlignVertexStride = 1,
    MVF_AlignVertexAttrs,
    MVF_Align,
    MVF_ReverseColor,
    MVF_HasInstancing = 8,
    MVF_NoBatching = 16,
    MVF_EndianSwapFactors = 32,
};

template <class T, class U>
class ShaderInterfaceBase {
    // TODO ShaderInterfaceBase: DEPENDENT ShaderInterfaceBase()
    // TODO GetParameterStage: DEPENDENT GetParameterStage(const U &, DEPENDENT, DEPENDENT)
    // TODO BeginPrimitive: DEPENDENT BeginPrimitive()
    // TODO Finish: DEPENDENT Finish(DEPENDENT)
    // TODO SetUniform0: DEPENDENT SetUniform0(const U &, DEPENDENT, const DEPENDENT *, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO SetUniform: DEPENDENT SetUniform(const U &, DEPENDENT, const DEPENDENT *, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO SetColor: DEPENDENT SetColor(const U &, DEPENDENT, Scaleform::Render::Color, DEPENDENT, DEPENDENT)
    // TODO SetMatrix: DEPENDENT SetMatrix(const U &, DEPENDENT, const Scaleform::Render::Matrix2x4<DEPENDENT> &, const Scaleform::Render::MatrixPoolImpl::HMatrix &, const Scaleform::Render::MatrixState *, DEPENDENT, DEPENDENT)
    // TODO SetMatrix: DEPENDENT SetMatrix(const U &, DEPENDENT, const Scaleform::Render::Matrix2x4<DEPENDENT> &, DEPENDENT, DEPENDENT)
    // TODO SetCxform: DEPENDENT SetCxform(const U &, const Scaleform::Render::Cxform &, DEPENDENT, DEPENDENT)
    // TODO GetUniformSize: DEPENDENT GetUniformSize(const U &, DEPENDENT)
    // TODO IsBuiltinUniform: DEPENDENT IsBuiltinUniform(DEPENDENT)
    // TODO SetUserUniforms: DEPENDENT SetUserUniforms(const U &, const Scaleform::Render::MatrixPoolImpl::HMatrix &, DEPENDENT)
    // TODO BeginScene: DEPENDENT BeginScene()
    // TODO UniformData: its type differs between instantiations, such as ?
    // TODO UniformSet: its type differs between instantiations, such as ?
    // TODO PrimitiveOpen: its type differs between instantiations, such as bool
protected:
    Scaleform::Render::Texture * Textures[4];
};

struct SourceFormatHash {
    SourceFormatHash(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, unsigned int);
    bool operator==(const Scaleform::Render::SourceFormatHash &) const;
    Scaleform::Render::PrimitiveFillType FillType;  // 0x0
    unsigned int FormatFlags;  // 0x4
    const Scaleform::Render::VertexFormat * SourceFormat;  // 0x8
};

struct ResultFormat {
    const Scaleform::Render::VertexFormat * single;  // 0x0
    const Scaleform::Render::VertexFormat * batch;  // 0x8
    const Scaleform::Render::VertexFormat * instanced;  // 0x10
};

template <class T, class U, class V, class W, class X>
class StaticShaderManager {
public:
    enum DrawableImageFlags {
        CPF_HalfPixelOffset = 1,
        CPF_InvertedViewport,
    };
    typedef const Scaleform::Render::D3D1x::ShaderPair Shader;
    // TODO ~StaticShaderManager: DEPENDENT ~StaticShaderManager()
    virtual Scaleform::Render::D3D1x::ShaderDesc::ShaderVersion GetShaderVersion() const;
    // TODO GetNumberOfUniforms: DEPENDENT GetNumberOfUniforms()
    // TODO StaticShaderManager: DEPENDENT StaticShaderManager(Scaleform::Render::ProfileViews *)
    // TODO StaticShaderForFill: Scaleform::Render::D3D1x::ShaderDesc::ShaderType StaticShaderForFill(Scaleform::Render::PrimitiveFillType, DEPENDENT &, DEPENDENT)
    // TODO StaticShaderForFill: Scaleform::Render::D3D1x::ShaderDesc::ShaderType StaticShaderForFill(Scaleform::Render::PrimitiveFill *, DEPENDENT &, DEPENDENT)
    // TODO GetVertexFormat: const Scaleform::Render::VertexFormat * GetVertexFormat(Scaleform::Render::VertexElement *, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO MapVertexFormat: DEPENDENT MapVertexFormat(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, DEPENDENT)
    // TODO SetPrimitiveFill: const Scaleform::Render::D3D1x::ShaderPair & SetPrimitiveFill(Scaleform::Render::PrimitiveFill *, DEPENDENT &, DEPENDENT, const Scaleform::Render::VertexFormat *, DEPENDENT, const Scaleform::Render::MatrixState *, const Scaleform::Render::Primitive::MeshEntry *, W *)
    // TODO SetFill: const Scaleform::Render::D3D1x::ShaderPair & SetFill(Scaleform::Render::PrimitiveFillType, DEPENDENT &, DEPENDENT, const Scaleform::Render::VertexFormat *, W *)
    // TODO SetFilterFill: DEPENDENT SetFilterFill(const Scaleform::Render::Matrix2x4<DEPENDENT> &, const Scaleform::Render::Cxform &, const Scaleform::Render::Filter *, Scaleform::Ptr<Scaleform::Render::RenderTarget> *, DEPENDENT *, DEPENDENT, DEPENDENT, const Scaleform::Render::VertexFormat *, W *)
    // TODO GetFilterPasses: DEPENDENT GetFilterPasses(const Scaleform::Render::Filter *, DEPENDENT, DEPENDENT *)
    // TODO SetupFilter: DEPENDENT SetupFilter(const Scaleform::Render::Filter *, DEPENDENT, DEPENDENT *, Scaleform::Render::BlurFilterState &)
    // TODO SetDrawableCopyPixelsFill: DEPENDENT SetDrawableCopyPixelsFill(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Size<DEPENDENT>, const Scaleform::Render::Matrix2x4<DEPENDENT> &, DEPENDENT, DEPENDENT, const Scaleform::Render::VertexFormat *, W *, DEPENDENT)
    // TODO SetDrawableMergeFill: DEPENDENT SetDrawableMergeFill(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Size<DEPENDENT>, const Scaleform::Render::Matrix4x4<DEPENDENT> *, const Scaleform::Render::VertexFormat *, W *, DEPENDENT)
    // TODO SetDrawableCxform: DEPENDENT SetDrawableCxform(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Size<DEPENDENT>, const Scaleform::Render::Cxform *, const Scaleform::Render::VertexFormat *, W *, DEPENDENT)
    // TODO SetDrawableCompare: DEPENDENT SetDrawableCompare(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Size<DEPENDENT>, const Scaleform::Render::VertexFormat *, W *, DEPENDENT)
    // TODO SetDrawablePaletteMap: DEPENDENT SetDrawablePaletteMap(Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Size<DEPENDENT>, const Scaleform::Render::Matrix2x4<DEPENDENT> &, Scaleform::Render::Texture *, const Scaleform::Render::VertexFormat *, W *, DEPENDENT)
    // TODO DrawableFinish: DEPENDENT DrawableFinish(DEPENDENT, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::Size<DEPENDENT>, const Scaleform::Render::Matrix2x4<DEPENDENT> &, W *, DEPENDENT)
    // TODO SetBlendFill: DEPENDENT SetBlendFill(Scaleform::Render::BlendMode, const Scaleform::Render::Matrix2x4<DEPENDENT> &, Scaleform::Render::Texture **, const Scaleform::Render::Matrix2x4<DEPENDENT> *, const Scaleform::Render::VertexFormat *, W *)
    // TODO BeginScene: DEPENDENT BeginScene()
    // TODO EndScene: DEPENDENT EndScene()
    // TODO VFormats: its type differs between instantiations, such as ?
    // TODO VertexFormatComputedHash: its type differs between instantiations, such as ?
    static const DEPENDENT MaximumBlurKernel;
    static const DEPENDENT MaximumQuality;
    static const DEPENDENT MaximumFilterPasses;
protected:
    Scaleform::Render::ProfileViews * Profiler;
};

}  // namespace Render

}  // namespace Scaleform
