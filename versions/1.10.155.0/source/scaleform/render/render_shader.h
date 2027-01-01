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
#include "scaleform/render/render_profiler.h"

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
    void BeginPrimitive() {
        if (!PrimitiveOpen) {
            PrimitiveOpen = true;
            memset(UniformSet, 0, sizeof(UniformSet));
            memset(Textures, 0, sizeof(Textures));
        }
    }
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

template <class Uniforms, class ShaderPair>
unsigned ShaderInterfaceBase<Uniforms, ShaderPair>::GetParameterStage(const ShaderPair &sd, unsigned var, int offset) const {
    if ((sd->pVDesc->BatchUniforms[var].Offset >= 0 && offset < sd->pVDesc->BatchUniforms[var].Size) ||
        (sd->pVDesc->Uniforms[var].Location >= 0 && offset < sd->pVDesc->Uniforms[var].Size))
        return 0x10000 | (offset / sd->pVDesc->Uniforms[var].ElementSize);
    if ((sd->pFDesc->BatchUniforms[var].Offset >= 0 && offset < sd->pFDesc->BatchUniforms[var].Size) ||
        (sd->pFDesc->Uniforms[var].Location >= 0 && offset < sd->pFDesc->Uniforms[var].Size))
        return 0x20000 | (offset / sd->pVDesc->Uniforms[var].ElementSize);  // the size is the one of the vertex shader
    return 0;
}

template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetUniform0(const ShaderPair &sd, unsigned var, const float *v, unsigned n, unsigned index,
                                                            unsigned batch) {
    SF_UNUSED(batch);
    if (sd->pVDesc->Uniforms[var].Size)
        memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset + index * sd->pVDesc->Uniforms[var].ElementSize, v, n * sizeof(float));
    if (sd->pFDesc->Uniforms[var].Size)
        memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset + index * sd->pFDesc->Uniforms[var].ElementSize, v, n * sizeof(float));
    UniformSet[var] = 1;
}

// A uniform that differs between the meshes of a batch is a part of an array.
template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetUniform(const ShaderPair &sd, unsigned var, const float *v, unsigned n, unsigned index,
                                                           unsigned batch) {
    if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
        SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
                    sd->pVDesc->BatchUniforms[var].Offset + index + batch * sd->pVDesc->Uniforms[sd->pVDesc->BatchUniforms[var].Array].BatchSize, 0);
    else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
        SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
                    sd->pFDesc->BatchUniforms[var].Offset + index + batch * sd->pFDesc->Uniforms[sd->pFDesc->BatchUniforms[var].Array].BatchSize, 0);
    else
        SetUniform0(sd, var, v, n, index, batch);
}

template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetColor(const ShaderPair &sd, unsigned var, Color c, unsigned index, unsigned batch) {
    const float mult = 1.0f / 255.0f;
    float v[4];
    v[0] = c.GetRed() * mult;
    v[1] = c.GetGreen() * mult;
    v[2] = c.GetBlue() * mult;
    v[3] = c.GetAlpha() * mult;
    SetUniform(sd, var, v, 4, index, batch);
}

template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetMatrix(const ShaderPair &sd, unsigned var, const Matrix2x4<float> &m, unsigned index, unsigned batch) {
    SetUniform(sd, var, &m.M[0][0], 8, index * 2, batch);
}

template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetMatrix(const ShaderPair &sd, unsigned var, const Matrix2x4<float> &m0, const MatrixPoolImpl::HMatrix &m1,
                                                          const MatrixState *mst, unsigned index, unsigned batch) {
    if (m1.Has3D()) {
        Matrix3x4<float> m3(m1.GetMatrix3D(), m0);
        Matrix4x4<float> m(mst->GetUVP(), m3);
        SetUniform(sd, var, m, 16, index, batch);
    } else {
        Matrix2x4<float> m(m0, m1.GetMatrix2D(), mst->UserView);
        SetMatrix(sd, var, m, index, batch);
    }
}

template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetCxform(const ShaderPair &sd, const Cxform &cx, unsigned index, unsigned batch) {
    SetUniform(sd, Uniforms::SU_cxmul, &cx.M[0][0], 4, index, batch);
    SetUniform(sd, Uniforms::SU_cxadd, &cx.M[1][0], 4, index, batch);
}

template <class Uniforms, class ShaderPair>
unsigned ShaderInterfaceBase<Uniforms, ShaderPair>::GetUniformSize(const ShaderPair &sd, unsigned var) {
    if (sd->pVDesc->BatchUniforms[var].Array < Uniforms::SU_Count)
        return sd->pVDesc->BatchUniforms[var].Size * sd->pVDesc->Uniforms[sd->pVDesc->BatchUniforms[var].Array].ElementSize;
    else if (sd->pVDesc->Uniforms[var].Location >= 0)
        return sd->pVDesc->Uniforms[var].Size;
    else if (sd->pFDesc->BatchUniforms[var].Array < Uniforms::SU_Count)
        return sd->pFDesc->BatchUniforms[var].Size * sd->pFDesc->Uniforms[sd->pFDesc->BatchUniforms[var].Array].ElementSize;
    else if (sd->pFDesc->Uniforms[var].Location >= 0)
        return sd->pFDesc->Uniforms[var].Size;
    return 0;
}

// Sets the uniforms that are not built in from the user data of the matrix, which holds them one after another.
template <class Uniforms, class ShaderPair>
void ShaderInterfaceBase<Uniforms, ShaderPair>::SetUserUniforms(const ShaderPair &sd, const MatrixPoolImpl::HMatrix &m, int batch) {
    const float *puserData = m.GetUserDataFloat();
    for (int i = 0; i < Uniforms::SU_Count; i++) {
        unsigned char flags = Uniforms::UniformFlags[i];
        if (flags & Uniforms::Uniform_Builtin)
            continue;
        unsigned size = GetUniformSize(sd, i);
        if (!size)
            continue;
        if ((flags & Uniforms::Uniform_TexScale) && size <= 4 && Textures[0]) {
            float scaled[4];
            scaled[0] = puserData[0] * (1.0f / Textures[0]->ImgSize.Width);
            scaled[1] = puserData[1] * (1.0f / Textures[0]->ImgSize.Height);
            scaled[2] = puserData[2];
            scaled[3] = puserData[3];
            SetUniform(sd, i, scaled, size, 0, batch);
        } else {
            SetUniform(sd, i, puserData, size, 0, batch);
        }
        puserData += size;
    }
}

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
    virtual ~StaticShaderManager() { }

    virtual typename ShaderDesc::ShaderVersion GetShaderVersion() const { return (typename ShaderDesc::ShaderVersion)0; }
    virtual unsigned GetNumberOfUniforms() const { return 256; }

    typename ShaderDesc::ShaderType StaticShaderForFill(PrimitiveFill *pfill, unsigned &fillflags, unsigned batchType);
    typename ShaderDesc::ShaderType StaticShaderForFill(PrimitiveFillType fill, unsigned &fillflags, unsigned batchType);

    const VertexFormat *GetVertexFormat(VertexElement *elements, unsigned count, unsigned size, unsigned alignment) {
        VertexFormat *pformat = VFormats.Find(elements, count);
        if (!pformat) {
            VertexElement *pstored;
            pformat = VFormats.Add(&pstored, elements, count);
            if (pformat) {
                pformat->Size = (size + alignment - 1) & ~(alignment - 1);
                pformat->pElements = pstored;
            }
        }
        return pformat;
    }
    void MapVertexFormat(PrimitiveFillType fill, const VertexFormat *sourceFormat, const VertexFormat **single, const VertexFormat **batch,
                         const VertexFormat **instanced, unsigned flags);

    Shader &SetPrimitiveFill(PrimitiveFill *pfill, unsigned &fillflags, unsigned batchType, const VertexFormat *pFormat, unsigned meshCount,
                             const MatrixState *matrices, const Primitive::MeshEntry *pmeshes, ShaderInterface *psi);
    Shader &SetFill(PrimitiveFillType fillType, unsigned &fillflags, unsigned batchType, const VertexFormat *pFormat, ShaderInterface *psi) {
        psi->SetStaticShader(StaticShaderForFill(fillType, fillflags, batchType), pFormat);
        psi->BeginPrimitive();
        return psi->GetCurrentShaders();
    }

    bool SetFilterFill(const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets, unsigned *shaders,
                       unsigned pass, unsigned passes, const VertexFormat *pvf, ShaderInterface *psi);
    unsigned GetFilterPasses(const Filter *filter, unsigned fillFlags, unsigned *passes) const;
    unsigned SetupFilter(const Filter *filter, unsigned fillFlags, unsigned *passes, BlurFilterState &) const {
        return GetFilterPasses(filter, fillFlags, passes);
    }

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

public:
    static const unsigned MaximumBlurKernel;
    static const unsigned MaximumQuality;
    static const unsigned MaximumFilterPasses = 120;
};

// The number of a shader is that of its kind plus the values of its options.
template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
typename ShaderDesc::ShaderType StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::StaticShaderForFill(
    PrimitiveFill *pfill, unsigned &fillflags, unsigned batchType) {
    PrimitiveFillType fill = Profiler->GetFillType(pfill->GetType());

    // Video has the planes of an image in one texture each.
    if ((fill != PrimFill_Texture && fill != PrimFill_Texture_EAlpha) || pfill->GetTextureCount() != 1 ||
        ImageData::GetFormatPlaneCount(pfill->GetTexture(0)->GetFormat()) < 3)
        return StaticShaderForFill(fill, fillflags, batchType);

    unsigned shader = ShaderDesc::ST_start_base_video;
    if (pfill->GetType() == PrimFill_Texture_EAlpha)
        shader += ShaderDesc::ST_base_video_EAlpha;
    if (ImageData::GetFormatPlaneCount(pfill->GetTexture(0)->GetFormat()) == 4)
        shader += ShaderDesc::ST_base_video_YUVA;
    if (shader != ShaderDesc::ST_Text) {
        if ((fillflags & (FF_AlphaWrite | FF_Cxform)) == (FF_AlphaWrite | FF_Cxform))
            shader += ShaderDesc::ST_base_CxformAc;
        else if (fillflags & FF_Cxform)
            shader += ShaderDesc::ST_base_Cxform;
    }
    switch (batchType) {
    case PrimitiveBatch::DP_Batch:
        shader += ShaderDesc::ST_base_Batch;
        break;
    case PrimitiveBatch::DP_Instanced:
        shader += ShaderDesc::ST_base_Instanced;
        break;
    }
    if (fillflags & FF_Multiply)
        shader += ShaderDesc::ST_base_Mul;
    if (fillflags & FF_3DProjection)
        shader += ShaderDesc::ST_base_Position3d;
    return (typename ShaderDesc::ShaderType)shader;
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
typename ShaderDesc::ShaderType StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::StaticShaderForFill(
    PrimitiveFillType fill, unsigned &fillflags, unsigned batchType) {
    unsigned shader;
    switch (fill) {
    case PrimFill_VColor:
        shader = ShaderDesc::ST_Vertex;
        break;
    case PrimFill_VColor_EAlpha:
        shader = ShaderDesc::ST_VertexEAlpha;
        break;
    case PrimFill_Texture:
        shader = ShaderDesc::ST_TexTG;
        break;
    case PrimFill_Texture_EAlpha:
        shader = ShaderDesc::ST_TexTGEAlpha;
        break;
    case PrimFill_Texture_VColor:
        shader = ShaderDesc::ST_TexTGVertex;
        break;
    case PrimFill_Texture_VColor_EAlpha:
        shader = ShaderDesc::ST_TexTGVertexEAlpha;
        break;
    case PrimFill_2Texture:
        shader = ShaderDesc::ST_start_base + ShaderDesc::ST_base_TexTGTexTG;
        break;
    case PrimFill_2Texture_EAlpha:
        shader = ShaderDesc::ST_start_base + ShaderDesc::ST_base_TexTGTexTG + ShaderDesc::ST_base_EAlpha;
        break;
    case PrimFill_UVTexture:
        shader = ShaderDesc::ST_TexUV;
        break;
    case PrimFill_UVTextureAlpha_VColor:
        fillflags |= FF_Cxform;
        shader = ShaderDesc::ST_Text;
        break;
    default:
        fillflags &= ~FF_Cxform;
        shader = ShaderDesc::ST_Solid;
        break;
    }

    if (shader != ShaderDesc::ST_Text) {
        if ((fillflags & (FF_AlphaWrite | FF_Cxform)) == (FF_AlphaWrite | FF_Cxform))
            shader += ShaderDesc::ST_base_CxformAc;
        else if (fillflags & FF_Cxform)
            shader += ShaderDesc::ST_base_Cxform;
    }
    switch (batchType) {
    case PrimitiveBatch::DP_Batch:
        shader += ShaderDesc::ST_base_Batch;
        break;
    case PrimitiveBatch::DP_Instanced:
        shader += ShaderDesc::ST_base_Instanced;
        break;
    }
    if (fillflags & FF_Multiply)
        shader += ShaderDesc::ST_base_Mul;
    if (fillflags & FF_Invert)
        shader += ShaderDesc::ST_base_Inv;
    if (fillflags & FF_3DProjection)
        shader += ShaderDesc::ST_base_Position3d;
    return (typename ShaderDesc::ShaderType)shader;
}

}  // namespace Render

}  // namespace Scaleform
