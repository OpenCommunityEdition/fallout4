#pragma once
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render { class FilterSet; }}

namespace Scaleform {

namespace GFx {

struct CharPosInfoFlags {
    CharPosInfoFlags(unsigned short ausValue) : Flags(ausValue) {}
    CharPosInfoFlags() : Flags(0) {}
    void SetMatrixFlag() { Flags |= 4; }
    void SetCxFormFlag() { Flags |= 8; }
    void SetBlendModeFlag() { Flags |= 0x80; }
    void SetFiltersFlag() { Flags |= 0x20; }
    void SetDepthFlag() { Flags |= 1; }
    void SetClipDepthFlag() { Flags |= 0x40; }
    void SetRatioFlag() { Flags |= 0x10; }
    void SetCharacterIdFlag() { Flags |= 2; }
    void SetClassNameFlag() { Flags |= 0x100; }
    void SetVisibilityFlag() { Flags |= 0x200; }
    bool HasMatrix() const { return (Flags >> 2) & 1; }
    bool HasCxform() const { return (Flags >> 3) & 1; }
    bool HasBlendMode() const { return (Flags >> 7) & 1; }
    bool HasFilters() const { return (Flags >> 5) & 1; }
    bool HasDepth() const { return Flags & 1; }
    bool HasClipDepth() const { return (Flags >> 6) & 1; }
    bool HasRatio() const { return (Flags >> 4) & 1; }
    bool HasCharacterId() const { return (Flags >> 1) & 1; }
    bool HasClassName() const { return (Flags >> 8) & 1; }
    bool HasVisibility() const { return (Flags >> 9) & 1; }
    unsigned short Flags;  // 0x0
};

class CharPosInfo {
public:
    CharPosInfo(Scaleform::GFx::ResourceId characterId, int depth, bool hasCxform, const Scaleform::Render::Cxform & cxform,
        bool hasMatrix, const Scaleform::Render::Matrix2x4<float> & matrix, const char * pclassName, float ratio,
        unsigned short clipDepth, bool hasBlendMode, Scaleform::Render::BlendMode blendMode) :
        ColorTransform(cxform), Matrix_1(matrix), Ratio(ratio), CharacterId(characterId) {

        if (hasMatrix)
            Flags.SetMatrixFlag();
        if (hasCxform)
            Flags.SetCxFormFlag();
        if (hasBlendMode)
            Flags.SetBlendModeFlag();
        Depth = depth;
        CharacterId = characterId;
        ClipDepth = clipDepth;
        Visible = 1;
        BlendMode = static_cast<UByte>(blendMode);
        ClassName = pclassName;
    }

    CharPosInfo() : ClipDepth(0) {
        Ratio = 0;
        Depth = 0;
        ClassName = NULL;
        BlendMode = 0;
        Visible = 1;
    }
    void SetMatrixFlag() { Flags.Flags |= 4; }
    void SetCxFormFlag() { Flags.Flags |= 8; }
    void SetBlendModeFlag() { Flags.Flags |= 0x80; }
    void SetFiltersFlag() { Flags.Flags |= 0x20; }
    void SetDepthFlag() { Flags.Flags |= 1; }
    void SetClipDepthFlag() { Flags.Flags |= 0x40; }
    void SetRatioFlag() { Flags.Flags |= 0x10; }
    void SetCharacterIdFlag() { Flags.Flags |= 2; }
    void SetClassNameFlag() { Flags.Flags |= 0x100; }
    void SetVisibilityFlag() { Flags.Flags |= 0x200; }
    bool HasMatrix() const { return (Flags.Flags >> 2) & 1; }
    bool HasCxform() const { return (Flags.Flags >> 3) & 1; }
    bool HasBlendMode() const { return (Flags.Flags >> 7) & 1; }
    bool HasFilters() const;
    bool HasDepth() const;
    bool HasClipDepth() const;
    bool HasRatio() const;
    bool HasCharacterId() const;
    bool HasClassName() const { return (Flags.Flags >> 8) & 1; }
    bool HasVisibility() const { return (Flags.Flags >> 9) & 1; }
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
