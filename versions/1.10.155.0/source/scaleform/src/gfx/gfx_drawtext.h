#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_treetext.h"

namespace Scaleform { class MemoryHeap; class String; }
namespace Scaleform { namespace GFx { class DrawText; class DrawTextManager; class DrawTextManagerImpl; class FontManager; class FontManagerStates; class Loader; class MovieDef; }}
namespace Scaleform { namespace Render { class Color; class Cxform; class TreeRoot; class Viewport; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; template <class T> class DisplayHandle; }}}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class DocView; class ParagraphFormat; class TextFormat; }}}

namespace Scaleform {

namespace GFx {

class DrawText : public Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawText, 325> {
public:
    enum Alignment {
        Align_Left,
        Align_Default = 0,
        Align_Right,
        Align_Center,
        Align_Justify,
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Default = 0,
        VAlign_Center,
        VAlign_Bottom,
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = 3,
    };
    enum AAMode {
        AA_Animation,
        AA_Readability,
    };
    enum FilterType {
        Filter_Unknown,
        Filter_DropShadow,
        Filter_Blur,
        Filter_Glow,
    };
    enum FilterFlagsType {
        FilterFlag_KnockOut = 32,
        FilterFlag_HideObject = 64,
        FilterFlag_FineBlur = 128,
    };
    struct Filter : public Scaleform::Render::TreeText::Filter {
        Filter(Scaleform::GFx::DrawText::FilterType);
        Filter();
        void SetFilterType(Scaleform::GFx::DrawText::FilterType);
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    typedef Scaleform::Render::Rect<float> RectF;
    typedef Scaleform::Render::Size<float> SizeF;
    typedef Scaleform::Render::Point<float> PointF;
    virtual void SetText(const char *, unsigned __int64) = 0;
    virtual void SetText(const wchar_t *, unsigned __int64) = 0;
    virtual void SetText(const Scaleform::String &) = 0;
    virtual Scaleform::String GetText() const = 0;
    virtual void SetHtmlText(const char *, unsigned __int64) = 0;
    virtual void SetHtmlText(const wchar_t *, unsigned __int64) = 0;
    virtual void SetHtmlText(const Scaleform::String &) = 0;
    virtual Scaleform::String GetHtmlText() const = 0;
    virtual void SetColor(Scaleform::Render::Color, unsigned __int64, unsigned __int64) = 0;
    virtual void SetFont(const char *, unsigned __int64, unsigned __int64) = 0;
    virtual void SetFontSize(float, unsigned __int64, unsigned __int64) = 0;
    virtual void SetLetterSpacing(float, unsigned __int64, unsigned __int64) = 0;
    virtual void SetFontStyle(Scaleform::GFx::DrawText::FontStyle, unsigned __int64, unsigned __int64) = 0;
    virtual void SetUnderline(bool, unsigned __int64, unsigned __int64) = 0;
    virtual void SetMultiline(bool) = 0;
    virtual bool IsMultiline() const = 0;
    virtual void SetWordWrap(bool) = 0;
    virtual bool IsWordWrap() const = 0;
    virtual void SetRect(const Scaleform::Render::Rect<float> &) = 0;
    virtual Scaleform::Render::Rect<float> GetRect() const = 0;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &) = 0;
    virtual Scaleform::Render::Matrix2x4<float> GetMatrix() const = 0;
    virtual void SetCxform(const Scaleform::Render::Cxform &) = 0;
    virtual const Scaleform::Render::Cxform & GetCxform() const = 0;
    virtual void SetBorderColor(const Scaleform::Render::Color &) = 0;
    virtual Scaleform::Render::Color GetBorderColor() const = 0;
    virtual void SetBackgroundColor(const Scaleform::Render::Color &) = 0;
    virtual Scaleform::Render::Color GetBackgroundColor() const = 0;
    virtual void SetAlignment(Scaleform::GFx::DrawText::Alignment) = 0;
    virtual Scaleform::GFx::DrawText::Alignment GetAlignment() const = 0;
    virtual void SetVAlignment(Scaleform::GFx::DrawText::VAlignment) = 0;
    virtual Scaleform::GFx::DrawText::VAlignment GetVAlignment() const = 0;
    virtual void SetAAMode(Scaleform::GFx::DrawText::AAMode) = 0;
    virtual Scaleform::GFx::DrawText::AAMode GetAAMode() const = 0;
    virtual void SetFilters(const Scaleform::GFx::DrawText::Filter *, unsigned __int64) = 0;
    virtual void ClearFilters() = 0;
    virtual void SetDepth(unsigned int) = 0;
    virtual unsigned int GetDepth() const = 0;
    virtual void SetVisible(bool) = 0;
    virtual bool IsVisible() const = 0;
protected:
    virtual ~DrawText();
};

class DrawTextManager : public Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>, public Scaleform::GFx::StateBag {
public:
    struct TextParams {
        TextParams();
        Scaleform::Render::Color TextColor;  // 0x0
        Scaleform::GFx::DrawText::Alignment HAlignment;  // 0x4
        Scaleform::GFx::DrawText::VAlignment VAlignment;  // 0x8
        Scaleform::GFx::DrawText::FontStyle FontStyle;  // 0xc
        float FontSize;  // 0x10
        Scaleform::String FontName;  // 0x18
        bool Underline;  // 0x20
        bool Multiline;  // 0x21
        bool WordWrap;  // 0x22
    };
protected:
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const;
    Scaleform::Render::Text::Allocator * GetTextAllocator();
    Scaleform::GFx::FontManager * GetFontManager();
    Scaleform::GFx::FontManagerStates * GetFontManagerStates();
    void CheckFontStatesChange();
    void SetBeginDisplayInvokedFlag(bool);
    void ClearBeginDisplayInvokedFlag();
    bool IsBeginDisplayInvokedFlagSet() const;
public:
    DrawTextManager(Scaleform::GFx::Loader *);
    DrawTextManager(Scaleform::GFx::MovieDef *);
    virtual ~DrawTextManager();
    void SetDefaultTextParams(const Scaleform::GFx::DrawTextManager::TextParams &);
    const Scaleform::GFx::DrawTextManager::TextParams & GetDefaultTextParams() const;
    Scaleform::GFx::DrawText * CreateText(const Scaleform::String &, const Scaleform::Render::Rect<float> &, const Scaleform::GFx::DrawTextManager::TextParams *, unsigned int);
    Scaleform::GFx::DrawText * CreateText(const wchar_t *, const Scaleform::Render::Rect<float> &, const Scaleform::GFx::DrawTextManager::TextParams *, unsigned int);
    Scaleform::GFx::DrawText * CreateText(const char *, const Scaleform::Render::Rect<float> &, const Scaleform::GFx::DrawTextManager::TextParams *, unsigned int);
    Scaleform::GFx::DrawText * CreateText();
    Scaleform::GFx::DrawText * CreateHtmlText(const Scaleform::String &, const Scaleform::Render::Rect<float> &, const Scaleform::GFx::DrawTextManager::TextParams *, unsigned int);
    Scaleform::GFx::DrawText * CreateHtmlText(const wchar_t *, const Scaleform::Render::Rect<float> &, const Scaleform::GFx::DrawTextManager::TextParams *, unsigned int);
    Scaleform::GFx::DrawText * CreateHtmlText(const char *, const Scaleform::Render::Rect<float> &, const Scaleform::GFx::DrawTextManager::TextParams *, unsigned int);
    Scaleform::Render::Size<float> GetTextExtent(const Scaleform::String &, float, const Scaleform::GFx::DrawTextManager::TextParams *);
    Scaleform::Render::Size<float> GetTextExtent(const wchar_t *, float, const Scaleform::GFx::DrawTextManager::TextParams *);
    Scaleform::Render::Size<float> GetTextExtent(const char *, float, const Scaleform::GFx::DrawTextManager::TextParams *);
    Scaleform::Render::Size<float> GetHtmlTextExtent(const Scaleform::String &, float, const Scaleform::GFx::DrawTextManager::TextParams *);
    Scaleform::Render::Size<float> GetHtmlTextExtent(const wchar_t *, float, const Scaleform::GFx::DrawTextManager::TextParams *);
    Scaleform::Render::Size<float> GetHtmlTextExtent(const char *, float, const Scaleform::GFx::DrawTextManager::TextParams *);
    void SwapDepths(Scaleform::GFx::DrawText *, Scaleform::GFx::DrawText *) const;
    void SetViewport(const Scaleform::Render::Viewport &);
    void Capture(bool);
    const Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> & GetDisplayHandle() const;
    void SetCaptureThread(void *);
    void ShutdownRendering(bool);
    bool IsShutdownRenderingComplete() const;
protected:
    void SetTextParams(Scaleform::Render::Text::DocView *, const Scaleform::GFx::DrawTextManager::TextParams &, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    Scaleform::Render::Text::DocView * CreateTempDoc(const Scaleform::GFx::DrawTextManager::TextParams &, Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::ParagraphFormat *, float, float);
    Scaleform::Render::ContextImpl::Context & GetRenderContext();
    Scaleform::Render::TreeRoot * GetRenderRoot();
    Scaleform::GFx::DrawTextManagerImpl * pImpl;  // 0x18
    Scaleform::MemoryHeap * pHeap;  // 0x20
};

}  // namespace GFx

}  // namespace Scaleform
