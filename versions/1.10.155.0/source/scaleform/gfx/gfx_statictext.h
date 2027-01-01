#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_filterdesc.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class InteractiveObject; class MovieDefImpl; class ResourceId; class StaticTextCharacter; class StaticTextDef; }}
namespace Scaleform { namespace Render { class Color; class FilterSet; class Font; class TreeNode; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

class StaticTextCharacter : public Scaleform::GFx::DisplayObject {
    enum {
        Flags_FontsResolved = 1,
        Flags_NextFrame
    };

public:
    class HighlightDesc : public Scaleform::NewOverrideBase<325> {
    public:
        Scaleform::Render::Text::Highlighter & GetManager() { return HighlightManager; }
        bool IsEmpty() const;
        void Invalidate();
        void Validate() { HighlightManager.Validate(); }
        bool IsValid() const { return HighlightManager.IsValid(); }
        void SetSelectColor(const Scaleform::Render::Color & color) { HighlightManager.SetSelectColor(color); }
    private:
        Scaleform::Render::Text::Highlighter HighlightManager;  // 0x0
    };
    virtual void SetTextFilters(const Scaleform::Render::Text::TextFilter & filter) {
        Filter = filter;
        RecreateVisibleTextLayout();
    }

    StaticTextCharacter(Scaleform::GFx::StaticTextDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~StaticTextCharacter();
    virtual void AdvanceFrame(bool nextFrame, float framePos) {
        if (nextFrame)
            Flags |= Flags_NextFrame;
        else
            Flags &= ~Flags_NextFrame;
    }

    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::StaticText; }
    virtual const Scaleform::Render::Matrix2x4<float> & GetMatrix() const;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
    virtual void SetFilters(const Scaleform::Render::FilterSet *);
    bool HasHighlights();
    Scaleform::GFx::StaticTextCharacter::HighlightDesc * CreateTextHighlighter();
    Scaleform::GFx::StaticTextCharacter::HighlightDesc * GetTextHighlighter() { return pHighlight; }
    Scaleform::GFx::StaticTextDef * GetStaticTextDef() const;
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return pDef; }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return transform.EncloseTransform(pDef->GetBoundsLocal(0));
    }

    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return transform.EncloseTransform(pDef->GetRectBoundsLocal(0));
    }

    virtual bool PointTestLocal(const Scaleform::Render::Point<float> & pt, unsigned char hitTestMask) const {
        return pDef->DefPointTestLocal(pt, (hitTestMask & HitTest_TestShape) != 0, this);
    }

    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> & pt, Scaleform::GFx::DisplayObjectBase::TopMostDescr * pdescr) {
        pdescr->pResult = GetTopMostMouseEntityDef(pDef, pt, pdescr->TestAll, pdescr->pIgnoreMC);
        return pdescr->pResult ? TopMost_Found : TopMost_FoundNothing;
    }

protected:
    virtual Scaleform::Ptr<Scaleform::Render::TreeNode> CreateRenderNode(Scaleform::Render::ContextImpl::Context &) const;
    void RecreateVisibleTextLayout();
private:
    Scaleform::Ptr<Scaleform::GFx::StaticTextDef> pDef;  // 0x90
    Scaleform::Render::Matrix2x4<float> OrigMatrix;  // 0xa0
public:
    Scaleform::Render::Text::LineBuffer TextGlyphRecords;  // 0xc0
    Scaleform::Render::Text::TextFilter Filter;  // 0x120
    Scaleform::GFx::StaticTextCharacter::HighlightDesc * pHighlight;  // 0x170
    unsigned char Flags;  // 0x178
};

class StaticTextSnapshotData : public Scaleform::NewOverrideBase<325> {
public:
    class GlyphVisitor {
    public:
        virtual ~GlyphVisitor() { }
        virtual void OnVisit() = 0;
        const char * GetFontName() { return pFont->GetName(); }
        unsigned __int64 GetRunIndex() { return RunIdx; }
        const Scaleform::Render::Color & GetColor() { return ColorValue; }
        float GetHeight() { return Height; }
        const Scaleform::Render::Matrix2x4<float> & GetMatrix() { return Matrix; }
        const Scaleform::Render::Rect<float> & GetCorners() { return Corners; }
        bool IsSelected() { return bSelected; }
    private:
        Scaleform::Render::Matrix2x4<float> Matrix;  // 0x10
        Scaleform::Render::Rect<float> Corners;  // 0x30
        Scaleform::Render::Text::LineBuffer::GlyphEntry * pGlyph;  // 0x40
        Scaleform::Render::Font * pFont;  // 0x48
        unsigned __int64 RunIdx;  // 0x50
        float Height;  // 0x58
        Scaleform::Render::Color ColorValue;  // 0x5c
        bool bSelected;  // 0x60
    };
    struct CharRef {
        Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> pChar;  // 0x0
        unsigned __int64 CharCount;  // 0x8
    };
    StaticTextSnapshotData();
    void Add(Scaleform::GFx::StaticTextCharacter *);
    unsigned __int64 GetCharCount() const;
    Scaleform::String GetSubString(unsigned __int64, unsigned __int64, bool) const;
    Scaleform::String GetSelectedText(bool) const;
    int FindTextA(unsigned __int64, const char *, bool) const;
    bool IsSelected(unsigned __int64, unsigned __int64) const;
    void SetSelected(unsigned __int64, unsigned __int64, bool) const;
    void SetSelectColor(const Scaleform::Render::Color &);
    int HitTestTextNearPos(float, float, float) const;
    void Visit(Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor *, unsigned __int64, unsigned __int64) const;
private:
    Scaleform::ArrayLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2, Scaleform::ArrayDefaultPolicy> StaticTextCharRefs;  // 0x0
    Scaleform::StringLH SnapshotString;  // 0x18
    Scaleform::Render::Color SelectColor;  // 0x20
};

}  // namespace GFx

}  // namespace Scaleform
