#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render { class Color; class ComplexMesh; class Cxform; class HAL; class Primitive; class ProfileModifier; }}
#ifndef SF_BUILD_SHIPPING
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrixpool.h"
namespace Scaleform { namespace Render { class BlendPrimitive; class CacheablePrimitive; class FilterPrimitive; class MaskPrimitive; class PrimitiveBatch; class PrimitiveFill; struct BeginDisplayData; template <class T> class Rect; template <class T> class StrideArray; }}
#endif

namespace Scaleform {

namespace Render {

enum DrawModeType {
    DrawMode_Fill,
    DrawMode_Mask,
    DrawMode_CachedPrim,
    DrawMode_Clear,
    DrawMode_Count,
};

enum ProfilerModes {
    Profile_None,
    Profile_Overdraw,
    Profile_Batch,
    Profile_Blending,
    Profile_TextureDensity,
    Profile_Count,
    Profile_All = -1,
};

enum ProfilerFlags {
    ProfileFlag_NoFilterCaching = 1,
    ProfileFlag_NoBlendCaching,
    ProfileFlag_NoBatching = 4,
    ProfileFlag_NoInstancing = 8,
    ProfileFlag_All = -1,
};

enum ProfilerUniform {
    ProfileUniform_TextureSize,
    ProfileUniform_TextureMips,
};

class ProfileModifier : public Scaleform::NewOverrideBase<65> {
public:
    virtual ~ProfileModifier() {}
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::DrawModeType aeDrawModeType, Scaleform::Render::Color aColor) const {
        return aColor;
    }
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::DrawModeType aeDrawModeType, Scaleform::Render::BlendMode aeBlendMode) const {
        return aeBlendMode;
    }
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::DrawModeType aeDrawModeType, Scaleform::Render::PrimitiveFillType aePrimitiveFillType) const {
        return aePrimitiveFillType;
    }
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::DrawModeType aeDrawModeType, Scaleform::Render::Color aColor) const {
        return aColor;
    }
    virtual bool IsCxformChanged(Scaleform::Render::DrawModeType) const { return true; }
    virtual Scaleform::Render::Cxform GetCxform(Scaleform::Render::DrawModeType, const Scaleform::Render::Cxform &) const;
    virtual void SetFillFlags(Scaleform::Render::DrawModeType aeDrawModeType, unsigned int auiValue) { FillFlags = auiValue; }
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::Primitive *, unsigned int) {}
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::ComplexMesh *, unsigned int) {}
    virtual bool ShouldDrawMaskVisible() const { return false; }
    virtual bool ShouldDrawCachedPrimArea() const { return false; }
    virtual void BeginScene() {}
    ProfileModifier() : FillFlags(0) {}
protected:
    unsigned int FillFlags;  // 0x8
};

#ifndef SF_BUILD_SHIPPING
class ProfileModifierOverdraw : public Scaleform::Render::ProfileModifier {
public:
    ProfileModifierOverdraw();
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::DrawModeType, Scaleform::Render::BlendMode) const;
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::DrawModeType, Scaleform::Render::PrimitiveFillType) const;
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual bool IsCxformChanged(Scaleform::Render::DrawModeType) const;
    virtual Scaleform::Render::Cxform GetCxform(Scaleform::Render::DrawModeType, const Scaleform::Render::Cxform &) const;
    virtual bool ShouldDrawMaskVisible() const;
    virtual bool ShouldDrawCachedPrimArea() const;
private:
    Scaleform::Render::Cxform DrawModeCx[4];  // 0x10
};

class ProfileModifierBatch : public Scaleform::Render::ProfileModifier {
public:
    virtual void SetHighlightedBatch(int);
    ProfileModifierBatch();
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::DrawModeType, Scaleform::Render::PrimitiveFillType) const;
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual bool IsCxformChanged(Scaleform::Render::DrawModeType) const;
    virtual Scaleform::Render::Cxform GetCxform(Scaleform::Render::DrawModeType, const Scaleform::Render::Cxform &) const;
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::ComplexMesh *, unsigned int);
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::Primitive *, unsigned int);
    virtual bool ShouldDrawMaskVisible() const;
    virtual bool ShouldDrawCachedPrimArea() const;
    virtual void BeginScene();
protected:
    void setBatchHelper(Scaleform::Render::DrawModeType, void *, unsigned int);
    Scaleform::Render::Color NextBatchColor;  // 0x10
    int SceneBatchCount;  // 0x14
    bool MaskStencilRender;  // 0x18
    int HighlightBatch;  // 0x1c
};

class ProfileModifierBlending : public Scaleform::Render::ProfileModifier {
public:
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::DrawModeType, Scaleform::Render::BlendMode) const;
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::DrawModeType, Scaleform::Render::PrimitiveFillType) const;
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual bool IsCxformChanged(Scaleform::Render::DrawModeType) const;
    virtual Scaleform::Render::Cxform GetCxform(Scaleform::Render::DrawModeType, const Scaleform::Render::Cxform &) const;
    virtual bool ShouldDrawCachedPrimArea() const;
};

class ProfileModifierTDensity : public Scaleform::Render::ProfileModifier {
public:
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::DrawModeType, Scaleform::Render::BlendMode) const;
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual bool IsCxformChanged(Scaleform::Render::DrawModeType) const;
    virtual Scaleform::Render::Cxform GetCxform(Scaleform::Render::DrawModeType, const Scaleform::Render::Cxform &) const;
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::ComplexMesh *, unsigned int);
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::Primitive *, unsigned int);
    virtual bool ShouldDrawCachedPrimArea() const;
protected:
    void setUniforms(Scaleform::Render::HAL *, Scaleform::Render::PrimitiveFill *);
};
#endif

class ProfileViews : public Scaleform::NewOverrideBase<65> {
public:
    virtual ~ProfileViews() {}
    virtual Scaleform::Render::DrawModeType GetDrawMode() const { return Scaleform::Render::DrawMode_Count; }
    virtual void SetDrawMode(Scaleform::Render::DrawModeType) {}
    virtual bool IsFilterCachingEnabled() const { return true; }
    virtual bool IsBlendCachingEnabled() const { return true; }
    virtual const Scaleform::Render::ProfileModifier & GetCurrentProfileModifier() const { return PMDefault; }
    virtual Scaleform::Render::ProfileModifier & GetCurrentProfileModifier() { return PMDefault; }
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::Color aColor) const { return aColor; }
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::BlendMode aeBlendMode) const { return aeBlendMode; }
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::PrimitiveFillType aePrimitiveFillType) const {
        return aePrimitiveFillType;
    }
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::Color aColor) const { return aColor; }
    virtual bool IsCxformChanged() const { return false; }
    virtual Scaleform::Render::Cxform GetCxform(const Scaleform::Render::Cxform &) const;
    virtual void SetFillFlags(unsigned int) {}
    virtual void SetBatch(Scaleform::Render::HAL *, Scaleform::Render::Primitive *, unsigned int) {}
    virtual void SetBatch(Scaleform::Render::HAL *, Scaleform::Render::ComplexMesh *, unsigned int) {}
    virtual bool ShouldDrawMaskVisible() const { return false; }
    virtual bool ShouldDrawCachedPrimArea() const { return false; }
    bool IsModeAvailable(Scaleform::Render::ProfilerModes) const;
    bool IsFlagAvailable(unsigned int) const;
    void SetModeAvailability(unsigned int) {}
    void SetFlagAvailability(unsigned int) {}
    void SetProfileMode(Scaleform::Render::ProfilerModes);
    Scaleform::Render::ProfilerModes GetProfileMode() const { return Scaleform::Render::Profile_None; }
    void SetProfileFlags(unsigned int);
    void SetProfileFlag(unsigned int, bool);
    unsigned int GetProfileFlag(unsigned int) const { return 0; }
    void SetHighlightedBatch(unsigned int);
    void BeginScene(Scaleform::Render::HAL *);
protected:
#ifndef SF_BUILD_SHIPPING
    ProfilerModes ProfileMode;  // 0x8
    ProfilerModes NextProfileMode;  // 0xc
    unsigned int ProfileFlags;  // 0x10
    unsigned int NextProfileFlags;  // 0x14
    int HighlightBatch;  // 0x18
    DrawModeType CurrentDrawMode;  // 0x1c
    ProfileModifierOverdraw PMOverdraw;  // 0x20
    ProfileModifierBatch PMBatch;  // 0xb0
    ProfileModifierBlending PMBlending;  // 0xd0
    ProfileModifierTDensity PMTDensity;  // 0xe0
    unsigned int AvailableModes;  // 0xf0
    unsigned int AvailableFlags;  // 0xf4
#endif
    Scaleform::Render::ProfileModifier PMDefault;  // 0x8
#ifdef BETAVERSION
public:
    ProfileViews();
#endif
};

template <class T>
class ProfilerHAL : public T {
    // TODO ProfilerHAL: DEPENDENT ProfilerHAL(Scaleform::Render::ThreadCommandQueue *)
    // TODO ~ProfilerHAL: DEPENDENT ~ProfilerHAL()
#ifndef SF_BUILD_SHIPPING
public:
    virtual bool BeginScene();
    virtual void beginDisplay(BeginDisplayData *);
    virtual void PushMask_BeginSubmit(MaskPrimitive *);
    virtual void EndMaskSubmit();
    virtual void DrawProcessedPrimitive(Primitive *, PrimitiveBatch *, PrimitiveBatch *);
    virtual void DrawProcessedComplexMeshes(ComplexMesh *, const StrideArray<MatrixPoolImpl::HMatrix> &);
    virtual void PushFilters(FilterPrimitive *);
    virtual void PopFilters();
    virtual void PushBlendMode(BlendPrimitive *);
    virtual void PopBlendMode();
    virtual void PrepareCacheable(CacheablePrimitive *, bool);
    virtual void clearSolidRectangle(const Rect<int> &, Color, bool);
protected:
    virtual bool shouldRenderFilters(const FilterPrimitive *) const;
    virtual bool shouldRenderTargetBlend(const BlendPrimitive *) const;
#endif
};

}  // namespace Render

}  // namespace Scaleform
