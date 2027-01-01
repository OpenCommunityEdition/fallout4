#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_styledtext.h"
#include "scaleform/src/gfx/gfx_drawtext.h"

namespace Scaleform { class MemoryHeap; class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; }
namespace Scaleform { namespace GFx { class DrawTextManager; class FontManager; class FontManagerStates; class LoaderImpl; class MovieDef; class ResourceWeakLib; class StateBagImpl; }}
namespace Scaleform { namespace Render { class Color; class Cxform; class TreeRoot; class TreeText; template <class T> class Matrix2x4; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class DocView; }}}

namespace Scaleform {

namespace GFx {

class DrawTextManagerImpl : public Scaleform::NewOverrideBase<325> {
public:
    DrawTextManagerImpl();
    ~DrawTextManagerImpl();
    void ShutdownRendering(bool);
    bool IsShutdownRenderingComplete() const;
    Scaleform::Ptr<Scaleform::Render::TreeRoot> pRootNode;  // 0x0
    Scaleform::Ptr<Scaleform::GFx::StateBagImpl> pStateBag;  // 0x8
    Scaleform::Ptr<Scaleform::GFx::MovieDef> pMovieDef;  // 0x10
    Scaleform::Ptr<Scaleform::Render::Text::Allocator> pTextAllocator;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::FontManager> pFontManager;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::FontManagerStates> pFontStates;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> pWeakLib;  // 0x30
    Scaleform::GFx::DrawTextManager::TextParams DefaultTextParams;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::LoaderImpl> pLoaderImpl;  // 0x60
    unsigned char RTFlags;  // 0x68
    Scaleform::Render::ContextImpl::Context RenderContext;  // 0x70
    Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> DispHandle;  // 0x180
};

class DrawTextImpl : public Scaleform::GFx::DrawText {
public:
    DrawTextImpl(Scaleform::GFx::DrawTextManager *);
    virtual ~DrawTextImpl();
    virtual void SetText(const Scaleform::String &);
    virtual void SetText(const wchar_t *, unsigned __int64);
    virtual void SetText(const char *, unsigned __int64);
    virtual Scaleform::String GetText() const;
    virtual void SetHtmlText(const Scaleform::String &);
    virtual void SetHtmlText(const wchar_t *, unsigned __int64);
    virtual void SetHtmlText(const char *, unsigned __int64);
    virtual Scaleform::String GetHtmlText() const;
    virtual void SetRect(const Scaleform::Render::Rect<float> &);
    virtual Scaleform::Render::Rect<float> GetRect() const;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
    virtual Scaleform::Render::Matrix2x4<float> GetMatrix() const;
    virtual void SetCxform(const Scaleform::Render::Cxform &);
    virtual const Scaleform::Render::Cxform & GetCxform() const;
    virtual void SetColor(Scaleform::Render::Color, unsigned __int64, unsigned __int64);
    virtual void SetFont(const char *, unsigned __int64, unsigned __int64);
    virtual void SetFontSize(float, unsigned __int64, unsigned __int64);
    virtual void SetLetterSpacing(float, unsigned __int64, unsigned __int64);
    virtual void SetFontStyle(Scaleform::GFx::DrawText::FontStyle, unsigned __int64, unsigned __int64);
    virtual void SetUnderline(bool, unsigned __int64, unsigned __int64);
    virtual void SetMultiline(bool);
    virtual bool IsMultiline() const;
    virtual void SetWordWrap(bool);
    virtual bool IsWordWrap() const;
    virtual void SetAlignment(Scaleform::GFx::DrawText::Alignment);
    virtual Scaleform::GFx::DrawText::Alignment GetAlignment() const;
    virtual void SetVAlignment(Scaleform::GFx::DrawText::VAlignment);
    virtual Scaleform::GFx::DrawText::VAlignment GetVAlignment() const;
    virtual void SetBorderColor(const Scaleform::Render::Color &);
    virtual Scaleform::Render::Color GetBorderColor() const;
    virtual void SetBackgroundColor(const Scaleform::Render::Color &);
    virtual Scaleform::Render::Color GetBackgroundColor() const;
    virtual void SetAAMode(Scaleform::GFx::DrawText::AAMode);
    virtual Scaleform::GFx::DrawText::AAMode GetAAMode() const;
    virtual void SetFilters(const Scaleform::GFx::DrawText::Filter *, unsigned __int64);
    virtual void ClearFilters();
    virtual void SetDepth(unsigned int);
    virtual unsigned int GetDepth() const;
    virtual void SetVisible(bool);
    virtual bool IsVisible() const;
    Scaleform::Render::Text::DocView * GetDocView() const;
    static void ProcessImageTags(Scaleform::Render::Text::DocView *, const Scaleform::GFx::DrawTextManager *, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> &);
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> pDrawTextCtxt;  // 0x10
    Scaleform::Ptr<Scaleform::Render::TreeText> pTextNode;  // 0x18
    Scaleform::MemoryHeap * pHeap;  // 0x20
};

}  // namespace GFx

}  // namespace Scaleform
