#pragma once
#include <string.h>
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_filtersle.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_vertex.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render { class Filter; class MatrixState; class ProfileViews; class RenderTarget; class Texture; }}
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

// Collects the values of the uniforms, and hands them to the shader when something is drawn.
template <class Uniforms, class ShaderPair>
class ShaderInterfaceBase {
public:
    ShaderInterfaceBase() : PrimitiveOpen(false) {
        memset(Textures, 0, sizeof(Textures));
        memset(UniformSet, 0, sizeof(UniformSet));
    }

    unsigned GetParameterStage(const ShaderPair &sd, unsigned var, int offset = 0) const;
    void BeginPrimitive();
    void Finish(unsigned meshCount) {
        SF_UNUSED(meshCount);
        PrimitiveOpen = false;
    }

    void SetUniform0(const ShaderPair &sd, unsigned var, const float *v, unsigned n, unsigned index = 0, unsigned batch = 0);
    void SetUniform(const ShaderPair &sd, unsigned var, const float *v, unsigned n, unsigned index = 0, unsigned batch = 0);
    void SetColor(const ShaderPair &sd, unsigned var, Color c, unsigned index = 0, unsigned batch = 0);
    void SetMatrix(const ShaderPair &sd, unsigned var, const Matrix2x4<float> &m, unsigned index = 0, unsigned batch = 0);
    void SetMatrix(const ShaderPair &sd, unsigned var, const Matrix2x4<float> &m0, const MatrixPoolImpl::HMatrix &m1,
                   const MatrixState *mst, unsigned index = 0, unsigned batch = 0);
    void SetCxform(const ShaderPair &sd, const Cxform &cx, unsigned index = 0, unsigned batch = 0);

    unsigned GetUniformSize(const ShaderPair &sd, unsigned var);
    static bool IsBuiltinUniform(unsigned var) { return (Uniforms::UniformFlags[var] & Uniforms::Uniform_Builtin) != 0; }
    void SetUserUniforms(const ShaderPair &sd, const MatrixPoolImpl::HMatrix &m, int batch);

    void BeginScene() {
        memset(Textures, 0, sizeof(Textures));
        PrimitiveOpen = false;
    }

protected:
    float UniformData[Uniforms::SU_TotalSize];
    UByte UniformSet[Uniforms::SU_Count];
    Texture *Textures[4];
    bool PrimitiveOpen;
};

struct SourceFormatHash {
    SourceFormatHash(PrimitiveFillType fill, const VertexFormat *source, unsigned flags) : FillType(fill), FormatFlags(flags), SourceFormat(source) { }
    bool operator==(const SourceFormatHash &other) const {
        return FillType == other.FillType && SourceFormat == other.SourceFormat && FormatFlags == other.FormatFlags;
    }
    Scaleform::Render::PrimitiveFillType FillType;  // 0x0
    unsigned int FormatFlags;  // 0x4
    const Scaleform::Render::VertexFormat * SourceFormat;  // 0x8
};

struct ResultFormat {
    const Scaleform::Render::VertexFormat * single;  // 0x0
    const Scaleform::Render::VertexFormat * batch;  // 0x8
    const Scaleform::Render::VertexFormat * instanced;  // 0x10
};

// Chooses the shaders that were built with the program, and sets their uniforms for fills, filters and drawable images.
template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
class StaticShaderManager {
public:
    enum DrawableImageFlags {
        CPF_HalfPixelOffset = 1,
        CPF_InvertedViewport,
    };
    typedef typename ShaderInterface::Shader Shader;

    StaticShaderManager(ProfileViews *prof) : Profiler(prof) { }
    virtual ~StaticShaderManager();  // empty in the original; the compiler stops under wibo if the body is here

    virtual typename ShaderDesc::ShaderVersion GetShaderVersion() const;
    unsigned GetNumberOfUniforms() const;

    static typename ShaderDesc::ShaderType StaticShaderForFill(PrimitiveFill *pfill, unsigned &fillflags, unsigned batchType);
    static typename ShaderDesc::ShaderType StaticShaderForFill(PrimitiveFillType fill, unsigned &fillflags, unsigned batchType);

    const VertexFormat *GetVertexFormat(VertexElement *elements, unsigned count, unsigned size, unsigned alignment);
    void MapVertexFormat(PrimitiveFillType fill, const VertexFormat *sourceFormat, const VertexFormat **single, const VertexFormat **batch,
                         const VertexFormat **instanced, unsigned flags);

    Shader &SetPrimitiveFill(PrimitiveFill *pfill, unsigned &fillflags, unsigned batchType, const VertexFormat *pFormat, unsigned meshCount,
                             const MatrixState *matrices, const Primitive::MeshEntry *pmeshes, ShaderInterface *psi);
    Shader &SetFill(PrimitiveFillType fillType, unsigned &fillflags, unsigned batchType, const VertexFormat *pFormat, ShaderInterface *psi);

    bool SetFilterFill(const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets, unsigned *shaders,
                       unsigned pass, unsigned passes, const VertexFormat *pvf, ShaderInterface *psi);
    unsigned GetFilterPasses(const Filter *filter, unsigned fillFlags, unsigned *passes) const;
    unsigned SetupFilter(const Filter *filter, unsigned fillFlags, unsigned *passes, BlurFilterState &leBlur) const;

    bool SetDrawableCopyPixelsFill(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix2x4<float> &mvp,
                                   bool mergeAlpha, bool destAlpha, const VertexFormat *pvf, ShaderInterface *psi, unsigned fillflags);
    bool SetDrawableMergeFill(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix4x4<float> *cxmul,
                              const VertexFormat *pvf, ShaderInterface *psi, unsigned fillflags);
    bool SetDrawableCxform(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Cxform *cx, const VertexFormat *pvf,
                           ShaderInterface *psi, unsigned fillflags);
    bool SetDrawableCompare(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const VertexFormat *pvf,
                            ShaderInterface *psi, unsigned fillflags);
    bool SetDrawablePaletteMap(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix2x4<float> &mvp,
                               Texture *palette, const VertexFormat *pvf, ShaderInterface *psi, unsigned fillflags);
    bool DrawableFinish(unsigned passes, Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix2x4<float> &mvp,
                        ShaderInterface *psi, unsigned fillflags);
    void SetBlendFill(BlendMode mode, const Matrix2x4<float> &mvp, Texture **tex, const Matrix2x4<float> *texgen, const VertexFormat *pvf,
                      ShaderInterface *psi);

    void BeginScene();
    void EndScene();

protected:
    MultiKeyCollection<VertexElement, VertexFormat, 32, 8> VFormats;
    ProfileViews *Profiler;
    HashLH<SourceFormatHash, ResultFormat> VertexFormatComputedHash;

    static const unsigned MaximumBlurKernel;
    static const unsigned MaximumQuality;
    static const unsigned MaximumFilterPasses;
};

}  // namespace Render

}  // namespace Scaleform
