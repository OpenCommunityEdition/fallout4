#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class Log; class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; }
namespace Scaleform { namespace Render { class Color; class TreeCacheNode; template <class T> class Rect; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class Entry; template <class T> struct NonlocalCloneArg; }}}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class DocView; class FontManagerBase; class ParagraphFormat; class TextFormat; }}}

namespace Scaleform {

namespace Render {

class TreeText : public Scaleform::Render::TreeNode {
public:
    class NodeData : public Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> {
    public:
        typedef Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> BaseClass;
        NodeData(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData>);
        NodeData();
        virtual ~NodeData();
        virtual bool PropagateUp(Scaleform::Render::ContextImpl::Entry *) const;
        virtual Scaleform::Render::TreeCacheNode * updateCache(Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeNode *, unsigned short) const;
        virtual Scaleform::Render::TreeNode * CloneCreate(Scaleform::Render::ContextImpl::Context *) const;
        Scaleform::Ptr<Scaleform::Render::Text::DocView> pDocView;  // 0x90
        Scaleform::Ptr<Scaleform::Render::TextLayout> pLayout;  // 0x98
        unsigned char TextFlags;  // 0xa0
    };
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
    struct Filter {
        Filter(Scaleform::Render::TreeText::FilterType);
        Filter() : Type(0) { InitByDefaultValues(); }
        void SetFilterType(Scaleform::Render::TreeText::FilterType);
        void InitByDefaultValues();
        void SetKnockOut();
        void ClearKnockOut();
        void SetHideObject();
        void ClearHideObject();
        unsigned int Type;  // 0x0
        union {
            struct {
                float BlurX;
                float BlurY;
                float Strength;
            } Blur;
            struct {
                float BlurX;
                float BlurY;
                float Strength;
                unsigned long Color;
                unsigned char Flags;
            } Glow;
            struct {
                float BlurX;
                float BlurY;
                float Strength;
                unsigned long Color;
                unsigned char Flags;
                float Angle;
                float Distance;
            } DropShadow;
        };
    };
    Scaleform::Render::TreeText::NodeData *GetWritableData(unsigned int auiValue) {
        return static_cast<Scaleform::Render::TreeText::NodeData *>(getWritableData(auiValue));
    }
    const Scaleform::Render::TreeText::NodeData * GetReadOnlyData() const;
    const Scaleform::Render::TreeText::NodeData * GetDisplayData() const;
    void SetLayout(const Scaleform::Render::TextLayout::Builder &);
    const Scaleform::Render::TextLayout * GetLayout() const;
    Scaleform::Render::Text::DocView * GetDocView() const;
    void Init(Scaleform::Render::Text::DocView *);
    void Init(Scaleform::Render::Text::Allocator *, Scaleform::Render::Text::FontManagerBase *, Scaleform::Log *);
    void SetBounds(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> GetBounds() const;
    void SetBorderColor(unsigned long);
    void SetBorderColor(const Scaleform::Render::Color &);
    Scaleform::Render::Color GetBorderColor() const;
    void SetBackgroundColor(unsigned long);
    void SetBackgroundColor(const Scaleform::Render::Color &);
    Scaleform::Render::Color GetBackgroundColor() const;
    void SetAlignment(Scaleform::Render::TreeText::Alignment);
    Scaleform::Render::TreeText::Alignment GetAlignment() const;
    void SetVAlignment(Scaleform::Render::TreeText::VAlignment);
    Scaleform::Render::TreeText::VAlignment GetVAlignment() const;
    void SetText(const Scaleform::String &);
    void SetText(const wchar_t *, unsigned __int64);
    void SetText(const char *, unsigned __int64);
    Scaleform::String GetText() const;
    void SetHtmlText(const Scaleform::String &, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    void SetHtmlText(const wchar_t *, unsigned __int64, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    void SetHtmlText(const char *, unsigned __int64, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    Scaleform::String GetHtmlText() const;
    void SetColor(Scaleform::Render::Color, unsigned __int64, unsigned __int64);
    void SetFont(const char *, unsigned __int64, unsigned __int64);
    void SetFontSize(float, unsigned __int64, unsigned __int64);
    void SetLetterSpacing(float, unsigned __int64, unsigned __int64);
    void SetFontStyle(Scaleform::Render::TreeText::FontStyle, unsigned __int64, unsigned __int64);
    void SetUnderline(bool, unsigned __int64, unsigned __int64);
    void SetMultiline(bool);
    bool IsMultiline() const;
    void SetWordWrap(bool);
    bool IsWordWrap() const;
    void SetAAMode(Scaleform::Render::TreeText::AAMode);
    Scaleform::Render::TreeText::AAMode GetAAMode() const;
    void SetFilters(const Scaleform::Render::TreeText::Filter *, unsigned __int64);
    unsigned __int64 GetFilters(Scaleform::Render::TreeText::Filter *, unsigned __int64);
    void ClearFilters();
    Scaleform::Render::Size<float> GetTextSize();
    void NotifyLayoutChanged();
private:
    void UpdateDefaultTextFormat(Scaleform::Render::Text::DocView *, const Scaleform::Render::Text::TextFormat &);
    void UpdateDefaultParagraphFormat(Scaleform::Render::Text::DocView *, const Scaleform::Render::Text::ParagraphFormat &);
};

}  // namespace Render

}  // namespace Scaleform
