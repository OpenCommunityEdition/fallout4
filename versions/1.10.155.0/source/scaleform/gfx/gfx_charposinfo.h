#pragma once
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render { class FilterSet; }}

namespace Scaleform {

namespace GFx {

struct CharPosInfoFlags {
    CharPosInfoFlags(unsigned short);
    CharPosInfoFlags();
    void SetMatrixFlag();
    void SetCxFormFlag();
    void SetBlendModeFlag();
    void SetFiltersFlag();
    void SetDepthFlag();
    void SetClipDepthFlag();
    void SetRatioFlag();
    void SetCharacterIdFlag();
    void SetClassNameFlag();
    void SetVisibilityFlag();
    bool HasMatrix() const;
    bool HasCxform() const;
    bool HasBlendMode() const;
    bool HasFilters() const;
    bool HasDepth() const;
    bool HasClipDepth() const;
    bool HasRatio() const;
    bool HasCharacterId() const;
    bool HasClassName() const;
    bool HasVisibility() const;
    unsigned short Flags;  // 0x0
};

class CharPosInfo {
public:
    CharPosInfo(Scaleform::GFx::ResourceId, int, bool, const Scaleform::Render::Cxform &, bool, const Scaleform::Render::Matrix2x4<float> &, const char *, float, unsigned short, bool, Scaleform::Render::BlendMode);
    CharPosInfo();
    void SetMatrixFlag();
    void SetCxFormFlag();
    void SetBlendModeFlag();
    void SetFiltersFlag();
    void SetDepthFlag();
    void SetClipDepthFlag();
    void SetRatioFlag();
    void SetCharacterIdFlag();
    void SetClassNameFlag();
    void SetVisibilityFlag();
    bool HasMatrix() const;
    bool HasCxform() const;
    bool HasBlendMode() const;
    bool HasFilters() const;
    bool HasDepth() const;
    bool HasClipDepth() const;
    bool HasRatio() const;
    bool HasCharacterId() const;
    bool HasClassName() const;
    bool HasVisibility() const;
    Scaleform::Render::Cxform ColorTransform;  // 0x0
    Scaleform::Render::Matrix2x4<float> Matrix_1;  // 0x20
    Scaleform::Ptr<Scaleform::Render::FilterSet> pFilters;  // 0x40
    float Ratio;  // 0x48
    int Depth;  // 0x4c
    Scaleform::GFx::ResourceId CharacterId;  // 0x50
    const char * ClassName;  // 0x58
    unsigned short ClipDepth;  // 0x60
    Scaleform::GFx::CharPosInfoFlags Flags;  // 0x62
    unsigned char BlendMode;  // 0x64
    unsigned char Visible;  // 0x65
};

}  // namespace GFx

}  // namespace Scaleform
