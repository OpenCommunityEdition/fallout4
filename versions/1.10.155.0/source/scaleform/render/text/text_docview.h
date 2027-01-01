#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_filterdesc.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class Log; class MemoryHeap; class Range; class String; class StringBuffer; struct ArrayDefaultPolicy; template <class T, class U, int V, class W> class HashIdentityDH; template <class T, int U, class V> class ArrayDH; template <class T> class IdentityHash; }
namespace Scaleform { namespace Render { template <class T> class Matrix2x4; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class CompositionStringBase; class DocView; class EditorKitBase; class FontHandle; class FontManagerBase; class Paragraph; class ParagraphFormat; class StyleManagerBase; class TextFormat; struct HighlightDesc; struct ImageDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

class CompositionStringBase : public Scaleform::RefCountBase<Scaleform::Render::Text::CompositionStringBase, 74> {
public:
    virtual unsigned __int64 GetPosition() const = 0;
    virtual unsigned __int64 GetLength() const = 0;
    virtual const wchar_t * GetText() const = 0;
    virtual Scaleform::Render::Text::TextFormat * GetTextFormat(unsigned __int64) = 0;
    virtual Scaleform::Render::Text::Allocator * GetAllocator() const = 0;
};

class EditorKitBase : public Scaleform::RefCountBase<Scaleform::Render::Text::EditorKitBase, 74> {
public:
    virtual void AddDrawCursorInfo(Scaleform::Render::TextLayout::Builder &) = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool HasCompositionString() const = 0;
    virtual unsigned __int64 TextPos2GlyphOffset(unsigned __int64) = 0;
    virtual unsigned __int64 TextPos2GlyphPos(unsigned __int64) = 0;
    virtual unsigned __int64 GlyphPos2TextPos(unsigned __int64) = 0;
    virtual Scaleform::Render::Text::CompositionStringBase * GetCompositionString() = 0;
    virtual ~EditorKitBase() {}
};

class DocView : public Scaleform::RefCountBase<Scaleform::Render::Text::DocView, 74> {
public:
    enum CommandType {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar,
    };
    enum ViewAlignment {
        Align_Left,
        Align_Right,
        Align_Center,
    };
    enum ViewVAlignment {
        VAlign_None,
        VAlign_Top,
        VAlign_Bottom,
        VAlign_Center,
    };
    enum ViewTextAutoSize {
        TAS_None,
        TAS_Shrink,
        TAS_Fit,
    };
    struct InsertCharCommand {
        InsertCharCommand(unsigned __int64, wchar_t);
        unsigned __int64 PosAt;  // 0x0
        wchar_t CharCode;  // 0x8
    };
    struct InsertPlainTextCommand {
        InsertPlainTextCommand(unsigned __int64, const wchar_t *, unsigned __int64);
        unsigned __int64 PosAt;  // 0x0
        const wchar_t * pStr;  // 0x8
        unsigned __int64 Length;  // 0x10
    };
    struct InsertStyledTextCommand {
        InsertStyledTextCommand(unsigned __int64, const Scaleform::Render::Text::StyledText *);
        unsigned __int64 PosAt;  // 0x0
        const Scaleform::Render::Text::StyledText * pText;  // 0x8
    };
    struct DeleteCharCommand {
        DeleteCharCommand(unsigned __int64);
        unsigned __int64 PosAt;  // 0x0
    };
    struct DeleteTextCommand {
        DeleteTextCommand(unsigned __int64, unsigned __int64);
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
    };
    struct ReplaceTextByCharCommand {
        ReplaceTextByCharCommand(unsigned __int64, unsigned __int64, wchar_t);
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
        wchar_t CharCode;  // 0x10
    };
    struct ReplaceTextByPlainTextCommand {
        ReplaceTextByPlainTextCommand(unsigned __int64, unsigned __int64, const wchar_t *, unsigned __int64);
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
        const wchar_t * pStr;  // 0x10
        unsigned __int64 Length;  // 0x18
    };
    struct ReplaceTextByStyledTextCommand {
        ReplaceTextByStyledTextCommand(unsigned __int64, unsigned __int64, const Scaleform::Render::Text::StyledText *);
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
        const Scaleform::Render::Text::StyledText * pText;  // 0x10
    };
    struct LineFormatDesc {
        const wchar_t * pParaText;  // 0x0
        unsigned __int64 ParaTextLen;  // 0x8
        float * pWidths;  // 0x10
        unsigned __int64 LineStartPos;  // 0x18
        unsigned __int64 NumCharsInLine;  // 0x20
        float VisibleRectWidth;  // 0x28
        float CurrentLineWidth;  // 0x2c
        float LineWidthBeforeWordWrap;  // 0x30
        float DashSymbolWidth;  // 0x34
        unsigned char Alignment;  // 0x38
        unsigned __int64 ProposedWordWrapPoint;  // 0x40
        bool UseHyphenation;  // 0x48
    };
    class DocumentListener : public Scaleform::RefCountBaseNTS<Scaleform::Render::Text::DocView::DocumentListener, 74> {
    public:
        virtual bool View_OnLineFormat(Scaleform::Render::Text::DocView &, Scaleform::Render::Text::DocView::LineFormatDesc &);
        virtual bool View_PrepareBidiText(Scaleform::Render::Text::DocView &, const wchar_t *, unsigned __int64, wchar_t *, unsigned int *, bool *);
        virtual void View_OnHScroll(Scaleform::Render::Text::DocView &, unsigned int);
        virtual void View_OnVScroll(Scaleform::Render::Text::DocView &, unsigned int);
        virtual void View_OnMaxScrollChanged(Scaleform::Render::Text::DocView &);
        virtual void View_OnChanged(Scaleform::Render::Text::DocView &);
        virtual unsigned int Editor_OnKey(Scaleform::Render::Text::EditorKitBase &, unsigned int);
        virtual wchar_t Editor_OnCharacter(Scaleform::Render::Text::EditorKitBase &, wchar_t);
        virtual void Editor_OnChanged(Scaleform::Render::Text::EditorKitBase &);
        virtual void Editor_OnCursorMoved(Scaleform::Render::Text::EditorKitBase &);
        virtual void Editor_OnCursorBlink(Scaleform::Render::Text::EditorKitBase &, bool);
        virtual bool Editor_OnInsertingText(Scaleform::Render::Text::EditorKitBase &, unsigned __int64, unsigned __int64, const wchar_t *);
        virtual bool Editor_OnRemovingText(Scaleform::Render::Text::EditorKitBase &, unsigned __int64, unsigned __int64);
        virtual Scaleform::String GetCharacterPath();
        DocumentListener(unsigned char);
        bool DoesHandleLineFormat() const;
        bool DoesHandleOnScroll() const;
        bool DoesHandleOnMaxScrollChanged() const;
        bool DoesHandleOnViewChanged() const;
        bool DoesHandleBidirectionalText() const;
    protected:
        unsigned char HandlersMask;  // 0x10
    };
    struct ImageSubstitutor : public Scaleform::NewOverrideBase<74> {
        struct Element {
            wchar_t SubString[20];  // 0x0
            Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> pImageDesc;  // 0x28
            unsigned char SubStringLen;  // 0x30
        };
        Scaleform::Render::Text::ImageDesc * FindImageDesc(const wchar_t *, unsigned __int64, unsigned __int64 *);
        void AddImageDesc(const Scaleform::Render::Text::DocView::ImageSubstitutor::Element &);
        void RemoveImageDesc(Scaleform::Render::Text::ImageDesc *);
        Scaleform::ArrayLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2, Scaleform::ArrayDefaultPolicy> Elements;  // 0x0
    };
    struct FindFontInfo {
        FindFontInfo(Scaleform::HashIdentityDH<const Scaleform::Render::Text::TextFormat *, Scaleform::Ptr<Scaleform::Render::Text::FontHandle>, 74, Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat *> > *);
        void init();
        Scaleform::HashIdentityDH<const Scaleform::Render::Text::TextFormat *, Scaleform::Ptr<Scaleform::Render::Text::FontHandle>, 74, Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat *> > * pFontCache;  // 0x0
        const Scaleform::Render::Text::TextFormat * pCurrentFormat;  // 0x8
        const Scaleform::Render::Text::TextFormat * pPrevFormat;  // 0x10
        Scaleform::Ptr<Scaleform::Render::Text::FontHandle> pCurrentFont;  // 0x18
    };
    enum UseType {
        UseInternally,
        UseExternally,
    };
    enum ViewNotificationMasks {
        ViewNotify_SignificantMask = 256,
        ViewNotify_FormatChange = 1,
        ViewNotify_TextChange,
        ViewNotify_ScrollingParamsChange = 4,
        ViewNotify_SignificantFormatChange = 257,
        ViewNotify_SignificantTextChange,
    };
    struct LineMetrics {
        unsigned int Width;  // 0x0
        unsigned int Height;  // 0x4
        unsigned int Ascent;  // 0x8
        unsigned int Descent;  // 0xc
        int FirstCharXOff;  // 0x10
        int Leading;  // 0x14
    };
    class DocumentText : public Scaleform::Render::Text::StyledText {
    public:
        DocumentText(Scaleform::Render::Text::DocView *, Scaleform::Render::Text::Allocator *);
        virtual void OnParagraphRemoving(const Scaleform::Render::Text::Paragraph &);
        virtual void OnTextInserting(unsigned __int64, unsigned __int64, const char *);
        virtual void OnTextInserting(unsigned __int64, unsigned __int64, const wchar_t *);
        virtual void OnTextRemoving(unsigned __int64, unsigned __int64);
    private:
        Scaleform::Render::Text::DocView * pDocument;  // 0x48
    };
    struct HighlightDescLoc : public Scaleform::NewOverrideBase<74> {
        HighlightDescLoc();
        void Invalidate();
        void Validate();
        bool IsValid() const;
        Scaleform::Render::Text::Highlighter HighlightManager;  // 0x0
        float HScrollOffset;  // 0x38
        float VScrollOffset;  // 0x3c
        unsigned short FormatCounter;  // 0x40
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    typedef Scaleform::HashIdentityDH<const Scaleform::Render::Text::TextFormat *, Scaleform::Ptr<Scaleform::Render::Text::FontHandle>, 74, Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat *> > FontCache;
    virtual void OnDocumentChanged(unsigned int);
    virtual void OnDocumentParagraphRemoving(const Scaleform::Render::Text::Paragraph &);
    Scaleform::Render::Text::Allocator * GetAllocator();
protected:
    void ClearReformatReq();
    void ClearCompleteReformatReq();
    bool IsCompleteReformatReq() const;
    Scaleform::Render::Text::FontHandle * FindFont(Scaleform::Render::Text::DocView::FindFontInfo *, bool);
    unsigned __int64 GetCursorPosInLineByOffset(unsigned int, float);
    Scaleform::Render::Text::StyledText::NewLinePolicy GetNewLinePolicy() const;
public:
    void SetViewRect(const Scaleform::Render::Rect<float> &);
protected:
    void SetViewRect(const Scaleform::Render::Rect<float> &, Scaleform::Render::Text::DocView::UseType);
    Scaleform::Render::Text::HighlightDesc * GetSelectionHighlighterDesc() const;
    Scaleform::Render::Text::HighlightDesc * GetSelectionHighlighterDesc();
    unsigned __int64 TextPos2GlyphOffset(unsigned __int64);
    unsigned __int64 TextPos2GlyphPos(unsigned __int64);
    unsigned __int64 GlyphPos2TextPos(unsigned __int64);
    bool ContainsNonLeftAlignment() const;
    void SetBitmapFontFlag();
    void ClearBitmapFontFlag();
    bool IsBitmapFontFlagSet() const;
    void SetBidirectionalTextRTFlag();
    void ClearBidirectionalTextRTFlag();
    bool IsBidirectionalTextRTFlagSet() const;
public:
    DocView(Scaleform::Render::Text::Allocator *, Scaleform::Render::Text::FontManagerBase *, Scaleform::Log *);
    virtual ~DocView();
    bool IsReformatReq() const;
    Scaleform::MemoryHeap * GetHeap() const;
    unsigned __int64 GetLength() const;
    Scaleform::String & GetText(Scaleform::String *) const;
    Scaleform::String GetText() const;
    Scaleform::StringBuffer & GetHtml(Scaleform::StringBuffer *) const;
    Scaleform::String & GetHtml(Scaleform::String *) const;
    Scaleform::String GetHtml() const;
    Scaleform::Render::Text::StyledText * GetStyledText() const;
    Scaleform::Render::Text::FontManagerBase * GetFontManager() const;
    void SetText(const wchar_t *, unsigned __int64);
    void SetText(const char *, unsigned __int64);
    void ParseHtml(const wchar_t *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    void ParseHtml(const char *, unsigned __int64, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    void ParseHtml(const char *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    void ParseHtml(const Scaleform::String &, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    bool MayHaveUrl() const;
    void SetTextFormat(const Scaleform::Render::Text::TextFormat &, unsigned __int64, unsigned __int64);
    void SetParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &, unsigned __int64, unsigned __int64);
    bool GetTextAndParagraphFormat(const Scaleform::Render::Text::TextFormat **, const Scaleform::Render::Text::ParagraphFormat **, unsigned __int64);
    void GetTextAndParagraphFormat(Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::ParagraphFormat *, unsigned __int64, unsigned __int64);
    void ClearAndSetTextFormat(const Scaleform::Render::Text::TextFormat &, unsigned __int64, unsigned __int64);
    void SetDefaultTextFormat(const Scaleform::Render::Text::TextFormat &);
    void SetDefaultTextFormat(const Scaleform::Render::Text::TextFormat *);
    void SetDefaultParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &);
    void SetDefaultParagraphFormat(const Scaleform::Render::Text::ParagraphFormat *);
    const Scaleform::Render::Text::TextFormat * GetDefaultTextFormat() const;
    const Scaleform::Render::Text::ParagraphFormat * GetDefaultParagraphFormat() const;
    void SetDocumentListener(Scaleform::Render::Text::DocView::DocumentListener *);
    Scaleform::Render::Text::DocView::DocumentListener * GetDocumentListener() const;
    void AppendText(const char *, unsigned __int64);
    void AppendText(const wchar_t *, unsigned __int64);
    void AppendHtml(const char *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    void AppendHtml(const wchar_t *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    unsigned __int64 InsertText(const wchar_t *, unsigned __int64, unsigned __int64);
    unsigned __int64 ReplaceTextA(const wchar_t *, unsigned __int64, unsigned __int64, unsigned __int64);
    void RemoveText(unsigned __int64, unsigned __int64);
    unsigned __int64 InsertStyledText(const Scaleform::Render::Text::StyledText &, unsigned __int64, unsigned __int64);
    unsigned __int64 EditCommand(Scaleform::Render::Text::DocView::CommandType, const void *);
    Scaleform::Render::Text::DocView::ImageSubstitutor * CreateImageSubstitutor();
    Scaleform::Render::Text::DocView::ImageSubstitutor * GetImageSubstitutor() const;
    void ClearImageSubstitutor();
    void Close();
    void SetReformatReq();
    void SetCompleteReformatReq();
    void Format();
    void CreateVisibleTextLayout(Scaleform::Render::TextLayout::Builder &);
    void SetBorderColor(unsigned long);
    unsigned long GetBorderColor() const;
    void SetBackgroundColor(unsigned long);
    unsigned long GetBackgroundColor() const;
    void SetAutoSizeX();
    void ClearAutoSizeX();
    bool IsAutoSizeX() const;
    void SetAutoSizeY();
    void ClearAutoSizeY();
    bool IsAutoSizeY() const;
    void SetMultiline();
    void ClearMultiline();
    bool IsMultiline() const;
    void SetWordWrap();
    void ClearWordWrap();
    bool IsWordWrap() const;
    void SetPasswordMode();
    void ClearPasswordMode();
    bool IsPasswordMode() const;
    void SetUseDeviceFont();
    void ClearUseDeviceFont();
    bool DoesUseDeviceFont() const;
    void SetAAForReadability();
    void ClearAAForReadability();
    bool IsAAForReadability() const;
    void SetAutoFit();
    void ClearAutoFit();
    bool IsAutoFit() const;
    bool IsBidirectionalTextEnabled() const;
    void EnableBidirectionalText();
    void DisableBidirectionalText();
    bool SetFilters(const Scaleform::Render::Text::TextFilter &);
    const Scaleform::Render::Text::TextFilter & GetFilters() const;
    void SetDefaultShadow();
    void EnableSoftShadow();
    void DisableSoftShadow();
    void SetBlurX(float);
    float GetBlurX() const;
    void SetBlurY(float);
    float GetBlurY() const;
    void SetFauxBold(bool);
    bool GetFauxBold() const;
    void SetFauxItalic(bool);
    bool GetFauxItalic() const;
    void SetOutline(float);
    float GetOutline() const;
    void SetBlurStrength(float);
    float GetBlurStrength() const;
    void SetShadowBlurX(float);
    float GetShadowBlurX() const;
    void SetShadowBlurY(float);
    float GetShadowBlurY() const;
    void SetShadowStrength(float);
    float GetShadowStrength() const;
    void SetKnockOut(bool);
    bool IsKnockOut() const;
    void SetHideObject(bool);
    bool IsHiddenObject() const;
    void SetShadowQuality(unsigned int);
    unsigned int GetShadowQuality() const;
    void SetShadowAngle(float);
    float GetShadowAngle() const;
    void SetShadowDistance(float);
    float GetShadowDistance() const;
    void SetShadowColor(unsigned int);
    unsigned int GetShadowColor() const;
    void SetShadowAlpha(float);
    float GetShadowAlpha() const;
    const Scaleform::Render::Rect<float> & GetViewRect();
    const Scaleform::Render::Rect<float> & GetTextRect() const;
    bool SetHScrollOffset(unsigned int);
    bool SetVScrollOffset(unsigned int);
    unsigned int GetHScrollOffset();
    unsigned int GetVScrollOffset();
    float GetTextWidth();
    float GetTextHeight();
    unsigned int GetLinesCount();
    unsigned int GetMaxHScroll();
    unsigned int GetMaxVScroll();
    void SetMaxLength(unsigned __int64);
    unsigned __int64 GetMaxLength() const;
    bool HasMaxLength() const;
    bool ForceReformat();
    void SetAlignment(Scaleform::Render::Text::DocView::ViewAlignment);
    Scaleform::Render::Text::DocView::ViewAlignment GetAlignment() const;
    void SetVAlignment(Scaleform::Render::Text::DocView::ViewVAlignment);
    Scaleform::Render::Text::DocView::ViewVAlignment GetVAlignment() const;
    void SetTextAutoSize(Scaleform::Render::Text::DocView::ViewTextAutoSize);
    Scaleform::Render::Text::DocView::ViewTextAutoSize GetTextAutoSize() const;
    bool IsUrlAtPoint(float, float, Scaleform::Range *);
    bool IsReadOnly() const;
    void SetFontScaleFactor(float);
    float GetFontScaleFactor() const;
    bool HasFontScaleFactor() const;
    unsigned __int64 GetCharIndexAtPoint(float, float);
    unsigned __int64 GetCursorPosAtPoint(float, float);
    unsigned __int64 GetCursorPosInLine(unsigned int, float);
    unsigned __int64 GetFirstCharInParagraph(unsigned __int64);
    unsigned int GetLineIndexAtPoint(float, float);
    unsigned int GetLineIndexOfChar(unsigned __int64);
    unsigned __int64 GetLineOffset(unsigned int);
    unsigned __int64 GetLineLength(unsigned int, bool *);
    const wchar_t * GetLineText(unsigned int, unsigned __int64 *);
    __int64 GetParagraphLength(unsigned __int64);
    bool GetLineMetrics(unsigned int, Scaleform::Render::Text::DocView::LineMetrics *);
    bool GetCharBoundaries(Scaleform::Render::Rect<float> *, unsigned __int64);
    bool GetExactCharBoundaries(Scaleform::Render::Rect<float> *, unsigned __int64);
    unsigned int GetBottomVScroll();
    bool SetBottomVScroll(unsigned int);
    void SetEditorKit(Scaleform::Render::Text::EditorKitBase *);
    const Scaleform::Render::Text::EditorKitBase * GetEditorKit() const;
    Scaleform::Render::Text::EditorKitBase * GetEditorKit();
    bool HasEditorKit() const;
    unsigned char NewLineChar() const;
    const char * NewLineStr() const;
    void SetCompressCRLF();
    void ClearCompressCRLF();
    bool DoesCompressCRLF() const;
    bool AddHighlight(Scaleform::Render::Text::HighlightDesc *);
    bool RemoveHighlight(int);
    Scaleform::Render::Text::Highlighter * GetHighlighterManager() const;
    void UpdateHighlight(const Scaleform::Render::Text::HighlightDesc &);
    void SetSelection(unsigned __int64, unsigned __int64, bool);
    void ClearSelection();
    unsigned __int64 GetBeginSelection() const;
    unsigned __int64 GetEndSelection() const;
    void SetBeginSelection(unsigned __int64);
    void SetEndSelection(unsigned __int64);
    void SetSelectionTextColor(unsigned long);
    void SetSelectionBackgroundColor(unsigned long);
    unsigned long GetSelectionTextColor() const;
    unsigned long GetSelectionBackgroundColor() const;
    const Scaleform::Render::Text::LineBuffer & GetLineBuffer() const;
    void SetDefaultTextAndParaFormat(unsigned __int64);
    unsigned int GetMaxHScrollValue() const;
    unsigned int GetMaxVScrollValue() const;
    unsigned int GetHScrollOffsetValue() const;
    unsigned int GetVScrollOffsetValue() const;
    unsigned int GetVScrollOffsetValueInFixp() const;
    unsigned short GetFormatCounter() const;
    Scaleform::Render::Text::Highlighter * CreateHighlighterManager();
protected:
    Scaleform::Ptr<Scaleform::Render::Text::DocView::DocumentText> pDocument;  // 0x10
    Scaleform::Ptr<Scaleform::Render::Text::FontManagerBase> pFontManager;  // 0x18
    Scaleform::Ptr<Scaleform::Render::Text::DocView::DocumentListener> pDocumentListener;  // 0x20
    Scaleform::Render::Text::DocView::HighlightDescLoc * pHighlight;  // 0x28
    Scaleform::Render::Text::DocView::ImageSubstitutor * pImageSubstitutor;  // 0x30
    unsigned __int64 BeginSelection;  // 0x38
    unsigned __int64 EndSelection;  // 0x40
    Scaleform::Render::Text::LineBuffer mLineBuffer;  // 0x50
    Scaleform::Render::Rect<float> ViewRect;  // 0xb0
    unsigned int TextWidth;  // 0xc0
    unsigned int TextHeight;  // 0xc4
    unsigned int MaxLength;  // 0xc8
    Scaleform::Render::Text::CachedPrimValue<unsigned int> MaxVScroll;  // 0xcc
    Scaleform::Ptr<Scaleform::Render::Text::EditorKitBase> pEditorKit;  // 0xd8
    Scaleform::Render::Text::TextFilter Filter;  // 0xe0
    Scaleform::Ptr<Scaleform::Log> pLog;  // 0x130
    unsigned long BorderColor;  // 0x138
    unsigned long BackgroundColor;  // 0x13c
    unsigned short FormatCounter;  // 0x140
    unsigned short FontScaleFactor;  // 0x142
    float Outline;  // 0x144
    unsigned char Flags;  // 0x148
    unsigned char AlignProps;  // 0x149
    unsigned char FlagsEx;  // 0x14a
    unsigned char RTFlags;  // 0x14b
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
