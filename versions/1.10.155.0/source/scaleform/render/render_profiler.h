#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render { class Color; class ComplexMesh; class Cxform; class HAL; class Primitive; class ProfileModifier; }}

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
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::DrawModeType, Scaleform::Render::BlendMode) const;
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::DrawModeType, Scaleform::Render::PrimitiveFillType) const;
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::DrawModeType, Scaleform::Render::Color) const;
    virtual bool IsCxformChanged(Scaleform::Render::DrawModeType) const { return true; }
    virtual Scaleform::Render::Cxform GetCxform(Scaleform::Render::DrawModeType, const Scaleform::Render::Cxform &) const;
    virtual void SetFillFlags(Scaleform::Render::DrawModeType, unsigned int);
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::Primitive *, unsigned int) {}
    virtual void SetBatch(Scaleform::Render::DrawModeType, Scaleform::Render::HAL *, Scaleform::Render::ComplexMesh *, unsigned int) {}
    virtual bool ShouldDrawMaskVisible() const { return false; }
    virtual bool ShouldDrawCachedPrimArea() const { return false; }
    virtual void BeginScene() {}
    ProfileModifier() : FillFlags(0) {}
protected:
    unsigned int FillFlags;  // 0x8
};

class ProfileViews : public Scaleform::NewOverrideBase<65> {
public:
    virtual ~ProfileViews() {}
    virtual Scaleform::Render::DrawModeType GetDrawMode() const { return Scaleform::Render::DrawMode_Count; }
    virtual void SetDrawMode(Scaleform::Render::DrawModeType) {}
    virtual bool IsFilterCachingEnabled() const { return true; }
    virtual bool IsBlendCachingEnabled() const { return true; }
    virtual const Scaleform::Render::ProfileModifier & GetCurrentProfileModifier() const { return PMDefault; }
    virtual Scaleform::Render::ProfileModifier & GetCurrentProfileModifier() { return PMDefault; }
    virtual Scaleform::Render::Color GetClearColor(Scaleform::Render::Color) const;
    virtual Scaleform::Render::BlendMode GetBlendMode(Scaleform::Render::BlendMode) const;
    virtual Scaleform::Render::PrimitiveFillType GetFillType(Scaleform::Render::PrimitiveFillType) const;
    virtual Scaleform::Render::Color GetColor(Scaleform::Render::Color) const;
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
    Scaleform::Render::ProfileModifier PMDefault;  // 0x8
};

template <class T>
class ProfilerHAL : public T {
    // TODO ProfilerHAL: DEPENDENT ProfilerHAL(Scaleform::Render::ThreadCommandQueue *)
    // TODO ~ProfilerHAL: DEPENDENT ~ProfilerHAL()
};

}  // namespace Render

}  // namespace Scaleform
