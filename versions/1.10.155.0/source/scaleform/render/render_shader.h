#pragma once
#include <math.h>
#include <string.h>
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_filtersle.h"
#include "scaleform/render/render_buffer.h"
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
        return other.FillType == FillType && other.SourceFormat == SourceFormat && other.FormatFlags == FormatFlags;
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

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
void StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::MapVertexFormat(PrimitiveFillType fill, const VertexFormat *sourceFormat, const VertexFormat **single, const VertexFormat **batch,
                      const VertexFormat **instanced, unsigned flags) {
    fill = Profiler->GetFillType(fill);

    SourceFormatHash key(fill, sourceFormat, flags);
    ResultFormat result;
    if (VertexFormatComputedHash.Get(key, &result)) {
        *single = result.single;
        *batch = result.batch;
        *instanced = result.instanced;
        return;
    }

    unsigned fillflags = 0;
    typename ShaderDesc::ShaderType shader = StaticShaderForFill(fill, fillflags, 0);
    const VShaderDesc *pvdesc = VShaderDesc::GetDesc(shader, GetShaderVersion());
    if (!pvdesc) {
        *single = *batch = *instanced = 0;
        return;
    }

    // The elements that the shader reads, in its order.
    VertexElement elements[8];
    unsigned size = 0;
    unsigned maxAlignment = 4;
    int count = 0;
    int batchElement = -1;
    int batchOffset = -1;
    for (int i = 0; i < pvdesc->NumAttribs; i++) {
        unsigned attr = pvdesc->Attributes[i].Attr;
        if ((attr & (VET_Usage_Mask | VET_Index_Mask | VET_Components_Mask)) == (VET_Color | VET_Index1 | 4)) {
            // the two factors, with the index of the mesh between them
            elements[count].Offset = size;
            if (!(flags & MVF_EndianSwapFactors)) {
                elements[count++].Attribute = VET_T0Weight8;
                batchOffset = size + 2;
                elements[count].Attribute = VET_FactorAlpha8;
            } else {
                elements[count++].Attribute = VET_FactorAlpha8;
                batchOffset = size + 1;
                elements[count].Attribute = VET_T0Weight8;
            }
            batchElement = count;
            elements[count++].Offset = size + 3;
            size += 4;
        } else {
            const VertexElement *pelement = sourceFormat->GetElement(attr & (VET_Usage_Mask | VET_Index_Mask), VET_Usage_Mask | VET_Index_Mask);
            if (!pelement) {
                *single = *batch = *instanced = 0;
                return;
            }
            elements[count] = *pelement;
            elements[count].Offset = size;

            unsigned color = pelement->Attribute & (VET_Usage_Mask | VET_CompType_Mask | VET_Components_Mask);
            if (flags & MVF_ReverseColor) {
                if (color == VET_ColorRGBA8)
                    elements[count].Attribute = (pelement->Attribute & ~VET_ColorRGBA8) | VET_ColorARGB8;
            } else if (color == VET_ColorARGB8)
                elements[count].Attribute = (pelement->Attribute & ~VET_ColorARGB8) | VET_ColorRGBA8;

            maxAlignment = Alg::Max(maxAlignment, pelement->CompSize());
            size += elements[count].Size();
            if (flags & MVF_AlignVertexAttrs)
                size = (size + 3) & ~3;
            count++;
        }
    }

    unsigned alignment = (flags & MVF_AlignVertexStride) ? maxAlignment : 1;
    elements[count].Offset = 0;
    elements[count].Attribute = VET_None;
    *single = GetVertexFormat(elements, count + 1, size, alignment);

    if (flags & MVF_HasInstancing) {
        elements[count].Offset = 0;
        elements[count].Attribute = VET_Argument_Flag | VET_Instance | VET_I8 | 1;
        elements[count + 1].Offset = 0;
        elements[count + 1].Attribute = VET_None;
        *instanced = GetVertexFormat(elements, count + 2, size, alignment);
    } else
        *instanced = 0;

    if (!(flags & MVF_NoBatching)) {
        if (batchOffset >= 0) {
            for (int i = count - 1; i >= batchElement; i--)
                elements[i + 1] = elements[i];
            elements[batchElement].Attribute = VET_Instance8;
            elements[batchElement].Offset = batchOffset;
        } else {
            elements[count].Attribute = VET_Instance8;
            elements[count].Offset = (flags & MVF_EndianSwapFactors) ? size + 3 : size;
            size += elements[count].Size();
            if (flags & MVF_AlignVertexAttrs)
                size = (size + 3) & ~3;
        }
        elements[count + 1].Offset = 0;
        elements[count + 1].Attribute = VET_None;
        *batch = GetVertexFormat(elements, count + 2, size, alignment);
    } else
        *batch = 0;

    result.single = *single;
    result.batch = *batch;
    result.instanced = *instanced;
    VertexFormatComputedHash.Set(key, result);
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
typename StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::Shader &StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetPrimitiveFill(PrimitiveFill *pfill, unsigned &fillflags, unsigned batchType, const VertexFormat *pFormat,
                                                          unsigned meshCount, const MatrixState *matrices, const Primitive::MeshEntry *pmeshes,
                                                          ShaderInterface *psi) {
    PrimitiveFillType fillType = Profiler->GetFillType(pfill->GetType());
    if (!(fillflags & FF_Blending) && pfill->RequiresBlend())
        fillflags |= FF_Blending;

    // One mesh with a colour transform is enough to need it for all.
    if ((fillflags & (FF_Cxform | FF_Blending)) != (FF_Cxform | FF_Blending)) {
        for (unsigned i = 0; i < meshCount; i++) {
            Cxform cx = Profiler->GetCxform(pmeshes[i].M.GetCxform());
            if (cx != Cxform::Identity) {
                fillflags |= FF_Cxform;
                if (cx.M[0][3] < 1.0f)
                    fillflags |= FF_Blending;
                break;
            }
        }
    }

    typename ShaderDesc::ShaderType shader = StaticShaderForFill(pfill, fillflags, batchType);
    Profiler->SetFillFlags(fillflags);
    psi->SetStaticShader(shader, pFormat);
    Shader &pso = psi->GetCurrentShaders();

    if (PrimitiveFill::IsSolid(fillType))
        psi->SetColor(pso, Uniforms::SU_cxmul, Profiler->GetColor(pfill->GetSolidColor()));
    else if (fillType >= PrimFill_Texture) {
        Texture *ptexture = pfill->GetTexture(0);
        psi->SetTexture(pso, Uniforms::SU_tex, ptexture, pfill->GetFillMode(0), 0);
        if (fillType == PrimFill_2Texture || fillType == PrimFill_2Texture_EAlpha)
            psi->SetTexture(pso, Uniforms::SU_tex, pfill->GetTexture(1), pfill->GetFillMode(1), ptexture->GetTextureStageCount());
    }
    if (fillType == PrimFill_UVTextureDFAlpha_VColor) {
        for (unsigned i = 0; i < meshCount; i++)
            psi->SetUserUniforms(pso, pmeshes[i].M, i);
    }

    // A texture matrix takes two rows.
    unsigned rows = 0;
    if (pso->pVDesc->BatchUniforms[Uniforms::SU_texgen].Offset >= 0 && pso->pVDesc->BatchUniforms[Uniforms::SU_texgen].Size > 0)
        rows = pso->pVDesc->BatchUniforms[Uniforms::SU_texgen].Size;
    else if (pso->pVDesc->Uniforms[Uniforms::SU_texgen].Location >= 0 && pso->pVDesc->Uniforms[Uniforms::SU_texgen].Size > 0)
        rows = pso->pVDesc->Uniforms[Uniforms::SU_texgen].Size / pso->pVDesc->Uniforms[Uniforms::SU_texgen].ElementSize;
    else if (pso->pFDesc->BatchUniforms[Uniforms::SU_texgen].Offset >= 0 && pso->pFDesc->BatchUniforms[Uniforms::SU_texgen].Size > 0)
        rows = pso->pFDesc->BatchUniforms[Uniforms::SU_texgen].Size;
    else if (pso->pFDesc->Uniforms[Uniforms::SU_texgen].Location >= 0 && pso->pFDesc->Uniforms[Uniforms::SU_texgen].Size > 0)
        rows = pso->pFDesc->Uniforms[Uniforms::SU_texgen].Size / pso->pVDesc->Uniforms[Uniforms::SU_texgen].ElementSize;
    unsigned textureMatrixCount = rows / 2;

    for (unsigned i = 0; i < meshCount; i++) {
        psi->SetMatrix(pso, Uniforms::SU_mvp, pmeshes[i].pMesh->VertexMatrix, pmeshes[i].M, matrices, 0, i);
        if (fillType == PrimFill_Mask)
            psi->SetColor(pso, Uniforms::SU_cxmul, Profiler->GetColor(Color(128, 0, 0, 128)), 0, i);
        else if (fillflags & FF_Cxform)
            psi->SetCxform(pso, Profiler->GetCxform(pmeshes[i].M.GetCxform()), 0, i);

        for (unsigned tm = 0; tm < textureMatrixCount; tm++) {
            Matrix2x4<float> m(pmeshes[i].pMesh->VertexMatrix);
            m.Append(pmeshes[i].M.GetTextureMatrix(tm));
            psi->SetMatrix(pso, Uniforms::SU_texgen, m, tm, i);
        }
    }
    return pso;
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetFilterFill(const Matrix2x4<float> &mvp, const Cxform &cx, const Filter *filter, Ptr<RenderTarget> *targets, unsigned *shaders,
                    unsigned pass, unsigned passes, const VertexFormat *pvf, ShaderInterface *psi) {
    if (!psi->SetStaticShader((typename ShaderDesc::ShaderType)shaders[pass], pvf))
        return false;
    psi->BeginPrimitive();
    Shader &pso = psi->GetCurrentShaders();
    psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);

    bool shadow = shaders[pass] >= ShaderDesc::ST_start_shadows && shaders[pass] <= ShaderDesc::ST_end_shadows;
    Texture *ptexture = targets[Target_Source]->GetTexture();
    psi->SetTexture(pso, Uniforms::SU_tex, ptexture, ImageFillMode(Wrap_Clamp, Sample_Linear), 0);

    const Rect<int> &rect = targets[Target_Source]->GetRect();
    Matrix2x4<float> texgen;
    texgen.AppendTranslation((float)rect.x1, (float)rect.y1);
    texgen.AppendScaling((float)rect.Width() / ptexture->ImgSize.Width, (float)rect.Height() / ptexture->ImgSize.Height);
    psi->SetMatrix(pso, Uniforms::SU_texgen, texgen);

    if (filter->GetFilterType() <= Filter_Blur_End) {
        const BlurFilterParams &params = ((const BlurFilterImpl *)filter)->GetParams();
        psi->SetCxform(pso, cx);

        const float twipsToPixels = 1.0f / 20.0f;
        float texscale[2] = { 1.0f / ptexture->ImgSize.Width, 1.0f / ptexture->ImgSize.Height };
        float sizeX = Alg::Max(1.0f, floorf(params.BlurX * twipsToPixels));
        float sizeY = Alg::Max(1.0f, floorf(params.BlurY * twipsToPixels));

        // A box of both directions at once, or of one direction in each pass.
        float fsize[4];
        if (shaders[pass] >= ShaderDesc::ST_start_blurs && shaders[pass] <= ShaderDesc::ST_Box1BlurMul) {
            if (!(pass & 1)) {
                fsize[0] = (sizeX - 1.0f) * 0.5f;
                fsize[1] = 0;
                fsize[3] = 1.0f / sizeX;
                texscale[1] = 0;
            } else {
                fsize[0] = (sizeY - 1.0f) * 0.5f;
                fsize[1] = 0;
                fsize[3] = 1.0f / sizeY;
                texscale[0] = 0;
            }
        } else if (pass == passes - 1 && pass != 0) {
            fsize[0] = 0;
            fsize[1] = (sizeY - 1.0f) * 0.5f;
            fsize[3] = 1.0f / sizeY;
        } else {
            fsize[0] = (sizeX - 1.0f) * 0.5f;
            fsize[1] = (sizeY - 1.0f) * 0.5f;
            fsize[3] = 1.0f / (sizeX * sizeY);
        }
        fsize[2] = pass == passes - 1 ? params.Strength : 1.0f;
        fsize[0] = Alg::Max(1e-12f, fsize[0]);
        fsize[1] = Alg::Max(1e-12f, fsize[1]);
        psi->SetUniform(pso, Uniforms::SU_fsize, fsize, 4);
        psi->SetUniform(pso, Uniforms::SU_texscale, texscale, 2);

        if (shadow) {
            float scolor[4];
            float scolor2[4];
            params.Colors[0].GetRGBAFloat(&scolor[0], &scolor[1], &scolor[2], &scolor[3]);
            params.Colors[1].GetRGBAFloat(&scolor2[0], &scolor2[1], &scolor2[2], &scolor2[3]);
            float offset[2] = { params.Offset.x * -twipsToPixels, params.Offset.y * -twipsToPixels };

            if (!(shaders[pass] & (ShaderDesc::ST_Box2Shadowonly - ShaderDesc::ST_Box2Shadow)) &&
                !(shaders[pass] & ShaderDesc::ST_base_TexTGVertex) && targets[Target_Original]) {
                Texture *psource = targets[Target_Original]->GetTexture();
                float srctexscale[2] = { 1.0f / (psource->ImgSize.Width * texscale[0]), 1.0f / (psource->ImgSize.Height * texscale[1]) };
                psi->SetUniform(pso, Uniforms::SU_srctexscale, srctexscale, 2);
                psi->SetTexture(pso, Uniforms::SU_srctex, psource, ImageFillMode(Wrap_Clamp, Sample_Linear), 0);
            }
            psi->SetUniform(pso, Uniforms::SU_scolor, scolor, 4);
            psi->SetUniform(pso, Uniforms::SU_offset, offset, 2);
            if (filter->GetFilterType() == Filter_Bevel)
                psi->SetUniform(pso, Uniforms::SU_scolor2, scolor2, 4);
        }
    } else if (filter->GetFilterType() == Filter_ColorMatrix) {
        // The colour transform follows the matrix, and the result is multiplied with its alpha.
        const ColorMatrixFilter &matrix = *(const ColorMatrixFilter *)filter;
        float m[5][4];
        memcpy(m, &const_cast<ColorMatrixFilter &>(matrix)[0], sizeof(m));
        for (unsigned i = 0; i < 4; i++) {
            m[i][0] *= cx.M[0][0] * cx.M[0][3];
            m[i][1] *= cx.M[0][1] * cx.M[0][3];
            m[i][2] *= cx.M[0][2] * cx.M[0][3];
            m[i][3] *= cx.M[0][3];
        }
        m[4][0] = (cx.M[1][0] / 255.0f + m[4][0] * cx.M[0][0]) * cx.M[0][3];
        m[4][1] = (cx.M[1][1] / 255.0f + m[4][1] * cx.M[0][1]) * cx.M[0][3];
        m[4][2] = (cx.M[1][2] / 255.0f + m[4][2] * cx.M[0][2]) * cx.M[0][3];
        m[4][3] = (cx.M[1][3] / 255.0f + m[4][3]) * cx.M[0][3];
        psi->SetUniform(pso, Uniforms::SU_cxadd, m[4], 4);
        psi->SetUniform(pso, Uniforms::SU_cxmul, m[0], 16);
    } else if (filter->GetFilterType() == Filter_DisplacementMap) {
        const DisplacementMapFilter *pdisplacement = (const DisplacementMapFilter *)filter;
        ImageFillMode fillMode(pdisplacement->Mode == DisplacementMapFilter::DisplacementMode_Wrap ? Wrap_Repeat : Wrap_Clamp, Sample_Linear);
        Texture *pmap = pdisplacement->DisplacementMap->GetTexture(0);
        psi->SetTexture(pso, Uniforms::SU_maptex, pmap, fillMode, 0);

        float compx[4] = { 0, 0, 0, 0 };
        float compy[4] = { 0, 0, 0, 0 };
        float mapScale[4] = { 0, 0, 0, 0 };
        float scale[2] = { 0, 0 };
        switch (pdisplacement->ComponentX) {
        default:
        case DrawableImage::Channel_Red:
            compx[0] = 1.0f;
            break;
        case DrawableImage::Channel_Green:
            compx[1] = 1.0f;
            break;
        case DrawableImage::Channel_Blue:
            compx[2] = 1.0f;
            break;
        case DrawableImage::Channel_Alpha:
            compx[3] = 1.0f;
            break;
        }
        switch (pdisplacement->ComponentY) {
        default:
        case DrawableImage::Channel_Red:
            compy[0] = 1.0f;
            break;
        case DrawableImage::Channel_Green:
            compy[1] = 1.0f;
            break;
        case DrawableImage::Channel_Blue:
            compy[2] = 1.0f;
            break;
        case DrawableImage::Channel_Alpha:
            compy[3] = 1.0f;
            break;
        }
        mapScale[0] = (float)ptexture->ImgSize.Width / pmap->ImgSize.Width;
        mapScale[1] = (float)ptexture->ImgSize.Height / pmap->ImgSize.Height;
        mapScale[2] = pdisplacement->MapPoint.x / pmap->ImgSize.Width;
        mapScale[3] = pdisplacement->MapPoint.y / pmap->ImgSize.Height;
        scale[0] = pdisplacement->ScaleX / ptexture->ImgSize.Width;
        scale[1] = pdisplacement->ScaleY / ptexture->ImgSize.Height;
        psi->SetUniform(pso, Uniforms::SU_compx, compx, 4);
        psi->SetUniform(pso, Uniforms::SU_compy, compy, 4);
        psi->SetUniform(pso, Uniforms::SU_mapScale, mapScale, 4);
        psi->SetUniform(pso, Uniforms::SU_scale, scale, 2);
        if (pdisplacement->Mode == DisplacementMapFilter::DisplacementMode_Color) {
            float color[4];
            pdisplacement->ColorValue.GetRGBAFloat(&color[0], &color[1], &color[2], &color[3]);
            psi->SetUniform(pso, Uniforms::SU_boundColor, color, 4);
        }
    }
    psi->Finish(1);
    return true;
}

// The shaders for the passes of a filter. All but the last pass of a blur, shadow, glow or bevel are plain blurs.
template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
unsigned StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::GetFilterPasses(const Filter *filter, unsigned fillFlags, unsigned *passes) const {
    if (filter->GetFilterType() <= Filter_Blur_End) {
        const BlurFilterParams &params = ((const BlurFilterImpl *)filter)->GetParams();
        unsigned passCount = params.Passes;
        bool box1 = false;
        if (params.BlurX * params.BlurY >= 12800.0f) {
            // large blurs are done in one direction at a time
            passCount *= 2;
            box1 = true;
        }
        unsigned last = 0;
        for (; last < passCount - 1; last++)
            passes[last] = box1 ? ShaderDesc::ST_Box1Blur : ShaderDesc::ST_Box2Blur;

        switch (params.Mode & BlurFilterParams::Mode_FilterMask) {
        case Filter_Shadow:
        case Filter_Glow:
            if (params.Mode & BlurFilterParams::Mode_Inner) {
                if (params.Mode & (BlurFilterParams::Mode_Knockout | BlurFilterParams::Mode_HideObject))
                    passes[last] = ShaderDesc::ST_Box2InnerShadowKnockout;
                else
                    passes[last] = ShaderDesc::ST_Box2InnerShadow;
            } else if ((params.Mode & (BlurFilterParams::Mode_Knockout | BlurFilterParams::Mode_HideObject)) == BlurFilterParams::Mode_HideObject)
                passes[last] = ShaderDesc::ST_Box2Shadowonly;
            else {
                passes[last] = ShaderDesc::ST_Box2Shadow;
                if (params.Mode & BlurFilterParams::Mode_Knockout)
                    passes[last] = ShaderDesc::ST_Box2ShadowKnockout;
            }
            break;

        case Filter_Bevel:
            if (!(params.Mode & BlurFilterParams::Mode_Inner) && (params.Mode & BlurFilterParams::Mode_Highlight) &&
                (params.Mode & BlurFilterParams::Mode_Knockout))
                passes[last] = ShaderDesc::ST_Box2ShadowonlyHighlight;
            else {
                if (params.Mode & BlurFilterParams::Mode_Inner)
                    passes[last] = ShaderDesc::ST_Box2InnerShadowHighlight;
                else if (params.Mode & BlurFilterParams::Mode_Highlight)
                    passes[last] = ShaderDesc::ST_Box2FullShadowHighlight;
                else
                    passes[last] = ShaderDesc::ST_Box2ShadowHighlight;
                if (params.Mode & BlurFilterParams::Mode_Knockout)
                    passes[last] += ShaderDesc::ST_Box2ShadowKnockout - ShaderDesc::ST_Box2Shadow;
            }
            break;

        default:
            passes[last] = ShaderDesc::ST_start_blurs + (box1 ? 0 : ShaderDesc::ST_Box2Blur - ShaderDesc::ST_Box1Blur);
            break;
        }
        if (fillFlags & FF_Multiply)
            passes[last] += ShaderDesc::ST_base_Mul;
        return passCount;
    }
    if (filter->GetFilterType() == Filter_ColorMatrix) {
        passes[0] = ShaderDesc::ST_start_cmatrix;
        if (fillFlags & FF_Multiply)
            passes[0] = ShaderDesc::ST_start_cmatrix + ShaderDesc::ST_base_Mul;
        return 1;
    }
    if (filter->GetFilterType() == Filter_DisplacementMap) {
        passes[0] = ShaderDesc::ST_DisplacementMap;
        switch (((const DisplacementMapFilter *)filter)->Mode) {
        case DisplacementMapFilter::DisplacementMode_Ignore:
            passes[0] = ShaderDesc::ST_DisplacementMapDMIgnore;
            break;
        case DisplacementMapFilter::DisplacementMode_Color:
            passes[0] = ShaderDesc::ST_DisplacementMapDMColor;
            break;
        }
        return 1;
    }
    return 0;
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetDrawableCopyPixelsFill(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix2x4<float> &mvp,
                                bool mergeAlpha, bool destAlpha, const VertexFormat *pvf, ShaderInterface *psi, unsigned fillflags) {
    unsigned shader = tex[2] ? ShaderDesc::ST_DrawableCopyPixelsAlpha : ShaderDesc::ST_DrawableCopyPixels;
    if (!destAlpha)
        shader += ShaderDesc::ST_DrawableCopyPixelsNoDestAlpha - ShaderDesc::ST_DrawableCopyPixels;
    else if (mergeAlpha)
        shader += ShaderDesc::ST_DrawableCopyPixelsMergeAlpha - ShaderDesc::ST_DrawableCopyPixels;
    if (!psi->SetStaticShader((typename ShaderDesc::ShaderType)shader, pvf))
        return false;
    psi->BeginPrimitive();
    return DrawableFinish(tex[2] ? 3 : 2, tex, texgen, destSize, mvp, psi, fillflags);
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetDrawableMergeFill(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix4x4<float> *cxmul,
                           const VertexFormat *pvf, ShaderInterface *psi, unsigned fillflags) {
    if (!psi->SetStaticShader(ShaderDesc::ST_DrawableMerge, pvf))
        return false;
    psi->BeginPrimitive();
    psi->SetUniform(psi->GetCurrentShaders(), Uniforms::SU_cxmul, &cxmul[0].M[0][0], 16);
    psi->SetUniform(psi->GetCurrentShaders(), Uniforms::SU_cxmul1, &cxmul[1].M[0][0], 16);
    Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
    return DrawableFinish(2, tex, texgen, destSize, mvp, psi, fillflags);
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetDrawableCxform(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Cxform *cx, const VertexFormat *pvf,
                        ShaderInterface *psi, unsigned fillflags) {
    if (!psi->SetStaticShader(ShaderDesc::ST_TexTGCxform, pvf))
        return false;
    psi->BeginPrimitive();
    psi->SetCxform(psi->GetCurrentShaders(), *cx);
    Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
    return DrawableFinish(1, tex, texgen, destSize, mvp, psi, fillflags);
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetDrawableCompare(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const VertexFormat *pvf, ShaderInterface *psi,
                         unsigned fillflags) {
    if (!psi->SetStaticShader(ShaderDesc::ST_DrawableCompare, pvf))
        return false;
    psi->BeginPrimitive();
    Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
    return DrawableFinish(2, tex, texgen, destSize, mvp, psi, fillflags);
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetDrawablePaletteMap(Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix2x4<float> &mvp, Texture *palette,
                            const VertexFormat *pvf, ShaderInterface *psi, unsigned fillflags) {
    if (!psi->SetStaticShader(ShaderDesc::ST_DrawablePaletteMap, pvf))
        return false;
    psi->BeginPrimitive();
    psi->SetTexture(psi->GetCurrentShaders(), Uniforms::SU_srctex, palette, ImageFillMode(Wrap_Clamp, Sample_Point), 0);
    return DrawableFinish(1, tex, texgen, destSize, mvp, psi, fillflags);
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
bool StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::DrawableFinish(unsigned passes, Texture **tex, const Matrix2x4<float> *texgen, const Size<int> destSize, const Matrix2x4<float> &mvp,
                     ShaderInterface *psi, unsigned fillflags) {
    Matrix2x4<float> m(mvp);
    if (fillflags & CPF_InvertedViewport) {
        m.PrependTranslation(0, 1);
        m.PrependScaling(1, -1);
    }
    if (fillflags & CPF_HalfPixelOffset)
        m.AppendTranslation(-1.0f / destSize.Width, 1.0f / destSize.Height);

    psi->SetMatrix(psi->GetCurrentShaders(), Uniforms::SU_mvp, m);
    for (unsigned i = 0; i < passes; i++) {
        psi->SetTexture(psi->GetCurrentShaders(), Uniforms::SU_tex, tex[i], ImageFillMode(Wrap_Clamp, Sample_Point), i);
        psi->SetMatrix(psi->GetCurrentShaders(), Uniforms::SU_texgen, texgen[i], i);
    }
    psi->Finish(1);
    return true;
}

template <class ShaderDesc, class VShaderDesc, class Uniforms, class ShaderInterface, class TextureType>
void StaticShaderManager<ShaderDesc, VShaderDesc, Uniforms, ShaderInterface, TextureType>::SetBlendFill(BlendMode mode, const Matrix2x4<float> &mvp, Texture **tex, const Matrix2x4<float> *texgen, const VertexFormat *pvf,
                   ShaderInterface *psi) {
    typename ShaderDesc::ShaderType shader = ShaderDesc::ST_Solid;
    switch (mode) {
    case Blend_Layer:
        shader = ShaderDesc::ST_BlendLayer;
        break;
    case Blend_Lighten:
        shader = ShaderDesc::ST_BlendLighten;
        break;
    case Blend_Darken:
        shader = ShaderDesc::ST_BlendDarken;
        break;
    case Blend_Difference:
        shader = ShaderDesc::ST_BlendDifference;
        break;
    case Blend_Overlay:
        shader = ShaderDesc::ST_BlendOverlay;
        break;
    case Blend_HardLight:
        shader = ShaderDesc::ST_BlendHardlight;
        break;
    default: {
        static bool warned = false;
        if (!warned)
            warned = true;
        break;
    }
    }

    psi->SetStaticShader(shader, pvf);
    psi->BeginPrimitive();
    Shader &pso = psi->GetCurrentShaders();
    psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);
    psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[0]);
    psi->SetTexture(pso, Uniforms::SU_srctex, tex[0], ImageFillMode(Wrap_Clamp, Sample_Point), 0);
    if (tex[1]) {
        psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[1], 1);
        psi->SetTexture(pso, Uniforms::SU_dsttex, tex[1], ImageFillMode(Wrap_Clamp, Sample_Point), 0);
    }
    if (tex[2]) {
        psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[2], 1);
        psi->SetTexture(pso, Uniforms::SU_alphatex, tex[2], ImageFillMode(Wrap_Clamp, Sample_Point), 0);
    }
    psi->Finish(1);
}

}  // namespace Render

}  // namespace Scaleform
