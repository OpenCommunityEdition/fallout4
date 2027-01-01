#pragma once
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_profiler.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render { class Color; class ComplexMesh; class Cxform; class HAL; class Primitive; class PrimitiveFill; }}

namespace Scaleform {

namespace Render {

#ifdef SF_BUILD_SHIPPING  // otherwise they are in scaleform/render/render_profiler.h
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

}  // namespace Render

}  // namespace Scaleform
