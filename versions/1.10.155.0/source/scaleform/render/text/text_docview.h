#pragma once
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_log.h"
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
        InsertCharCommand(UPInt posAt, wchar_t ch) : PosAt(posAt), CharCode(ch) { }
        unsigned __int64 PosAt;  // 0x0
        wchar_t CharCode;  // 0x8
    };
    struct InsertPlainTextCommand {
        InsertPlainTextCommand(UPInt posAt, const wchar_t *pstr, UPInt length) : PosAt(posAt), pStr(pstr), Length(length) { }
        unsigned __int64 PosAt;  // 0x0
        const wchar_t * pStr;  // 0x8
        unsigned __int64 Length;  // 0x10
    };
    struct InsertStyledTextCommand {
        InsertStyledTextCommand(UPInt posAt, const StyledText *ptext) : PosAt(posAt), pText(ptext) { }
        unsigned __int64 PosAt;  // 0x0
        const Scaleform::Render::Text::StyledText * pText;  // 0x8
    };
    struct DeleteCharCommand {
        DeleteCharCommand(UPInt posAt) : PosAt(posAt) { }
        unsigned __int64 PosAt;  // 0x0
    };
    struct DeleteTextCommand {
        DeleteTextCommand(UPInt beginPos, UPInt endPos) : BeginPos(beginPos), EndPos(endPos) { }
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
    };
    struct ReplaceTextByCharCommand {
        ReplaceTextByCharCommand(UPInt beginPos, UPInt endPos, wchar_t ch) : BeginPos(beginPos), EndPos(endPos), CharCode(ch) { }
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
        wchar_t CharCode;  // 0x10
    };
    struct ReplaceTextByPlainTextCommand {
        ReplaceTextByPlainTextCommand(UPInt beginPos, UPInt endPos, const wchar_t *pstr, UPInt length) :
            BeginPos(beginPos),
            EndPos(endPos),
            pStr(pstr),
            Length(length) {
        }
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
        const wchar_t * pStr;  // 0x10
        unsigned __int64 Length;  // 0x18
    };
    struct ReplaceTextByStyledTextCommand {
        ReplaceTextByStyledTextCommand(UPInt beginPos, UPInt endPos, const StyledText *ptext) : BeginPos(beginPos), EndPos(endPos), pText(ptext) { }
        unsigned __int64 BeginPos;  // 0x0
        unsigned __int64 EndPos;  // 0x8
        const Scaleform::Render::Text::StyledText * pText;  // 0x10
    };
    struct LineFormatDesc {
        enum {
                Align_Left,
                Align_Right,
                Align_Center,
                Align_Justify,
            };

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
    enum {
        Mask_OnLineFormat = 1,
        Mask_OnScroll = 2,
        Mask_OnMaxScrollChanged = 4,
        Mask_OnViewChanged = 8,
        Mask_BidirectionalText = 0x10,
        Mask_All = 0xF,
    };

        // Each handler is called only when its bit is in the mask. A result of true means that the listener did the work.
        virtual bool View_OnLineFormat(DocView &, LineFormatDesc &) { return false; }
        virtual bool View_PrepareBidiText(DocView &, const wchar_t *, UPInt, wchar_t *, unsigned *, bool *) { return false; }
        virtual void View_OnHScroll(DocView &, unsigned) { }
        virtual void View_OnVScroll(DocView &, unsigned) { }
        virtual void View_OnMaxScrollChanged(DocView &) { }
        virtual void View_OnChanged(DocView &) { }

        virtual unsigned Editor_OnKey(EditorKitBase &, unsigned keyCode) { return keyCode; }
        virtual wchar_t Editor_OnCharacter(EditorKitBase &, wchar_t wc) { return wc; }
        virtual void Editor_OnChanged(EditorKitBase &) { }
        virtual void Editor_OnCursorMoved(EditorKitBase &) { }
        virtual void Editor_OnCursorBlink(EditorKitBase &, bool) { }
        virtual bool Editor_OnInsertingText(EditorKitBase &, UPInt, UPInt, const wchar_t *) { return true; }
        virtual bool Editor_OnRemovingText(EditorKitBase &, UPInt, UPInt) { return true; }

        virtual String GetCharacterPath() { return String(); }

        DocumentListener(UByte handlersMask = Mask_All) : HandlersMask(handlersMask) { }
        bool DoesHandleLineFormat() const { return (HandlersMask & Mask_OnLineFormat) != 0; }
        bool DoesHandleOnScroll() const { return (HandlersMask & Mask_OnScroll) != 0; }
        bool DoesHandleOnMaxScrollChanged() const { return (HandlersMask & Mask_OnMaxScrollChanged) != 0; }
        bool DoesHandleOnViewChanged() const { return (HandlersMask & Mask_OnViewChanged) != 0; }
        bool DoesHandleBidirectionalText() const { return (HandlersMask & Mask_BidirectionalText) != 0; }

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
    typedef Scaleform::HashIdentityDH<const Scaleform::Render::Text::TextFormat *, Scaleform::Ptr<Scaleform::Render::Text::FontHandle>, 74, Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat *> > FontCache;
    struct FindFontInfo {
        FindFontInfo(FontCache *pcache) : pFontCache(pcache) { init(); }
        void init() {
            pCurrentFormat = pPrevFormat = 0;
            pCurrentFont = 0;
        }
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
        DocumentText(DocView *pdoc, Allocator *pallocator) : StyledText(pallocator), pDocument(pdoc) { }
        virtual void OnParagraphRemoving(const Scaleform::Render::Text::Paragraph &);
        virtual void OnTextInserting(unsigned __int64, unsigned __int64, const char *);
        virtual void OnTextInserting(unsigned __int64, unsigned __int64, const wchar_t *);
        virtual void OnTextRemoving(unsigned __int64, unsigned __int64);
    private:
        Scaleform::Render::Text::DocView * pDocument;  // 0x48
    };
    struct HighlightDescLoc : public Scaleform::NewOverrideBase<74> {
        HighlightDescLoc() : HScrollOffset(-1), VScrollOffset(-1), FormatCounter(0) { }
        void Invalidate() { HighlightManager.Invalidate(); }
        void Validate() { HighlightManager.Validate(); }
        bool IsValid() const { return HighlightManager.IsValid(); }
        Scaleform::Render::Text::Highlighter HighlightManager;  // 0x0
        float HScrollOffset;  // 0x38
        float VScrollOffset;  // 0x3c
        unsigned short FormatCounter;  // 0x40
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    virtual void OnDocumentChanged(unsigned int);
    virtual void OnDocumentParagraphRemoving(const Scaleform::Render::Text::Paragraph &);
    Allocator *GetAllocator() { return pDocument->GetAllocator(); }
protected:
    void ClearReformatReq() { RTFlags &= ~(RTFlags_ReformatReq | RTFlags_CompleteReformatReq); }
    void ClearCompleteReformatReq() { RTFlags &= ~RTFlags_CompleteReformatReq; }
    bool IsCompleteReformatReq() const { return (RTFlags & RTFlags_CompleteReformatReq) != 0; }
    Scaleform::Render::Text::FontHandle * FindFont(Scaleform::Render::Text::DocView::FindFontInfo *, bool);
    unsigned __int64 GetCursorPosInLineByOffset(unsigned int, float);
    StyledText::NewLinePolicy GetNewLinePolicy() const {
        return (RTFlags & RTFlags_CompressCRLF) ? StyledText::NLP_CompressCRLF : StyledText::NLP_ReplaceCRLF;
    }
public:
    void SetViewRect(const Rect<float> &rect) { SetViewRect(rect, UseExternally); }
protected:
    void SetViewRect(const Scaleform::Render::Rect<float> &, Scaleform::Render::Text::DocView::UseType);
    Scaleform::Render::Text::HighlightDesc * GetSelectionHighlighterDesc() const;
    Scaleform::Render::Text::HighlightDesc * GetSelectionHighlighterDesc();
    unsigned __int64 TextPos2GlyphOffset(unsigned __int64);
    unsigned __int64 TextPos2GlyphPos(unsigned __int64);
    unsigned __int64 GlyphPos2TextPos(unsigned __int64);
    bool ContainsNonLeftAlignment() const;
    void SetBitmapFontFlag() { RTFlags |= RTFlags_BitmapFontUsed; }
    void ClearBitmapFontFlag() { RTFlags &= ~RTFlags_BitmapFontUsed; }
    bool IsBitmapFontFlagSet() const { return (RTFlags & RTFlags_BitmapFontUsed) != 0; }
    void SetBidirectionalTextRTFlag() { RTFlags |= RTFlags_HasBidirectionalText; }
    void ClearBidirectionalTextRTFlag() { RTFlags &= ~RTFlags_HasBidirectionalText; }
    bool IsBidirectionalTextRTFlagSet() const { return (RTFlags & RTFlags_HasBidirectionalText) != 0; }
public:
    DocView(Scaleform::Render::Text::Allocator *, Scaleform::Render::Text::FontManagerBase *, Scaleform::Log *);
    virtual ~DocView();
    bool IsReformatReq() const { return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0; }
    MemoryHeap *GetHeap() const { return pDocument->GetHeap(); }
    UPInt GetLength() const { return pDocument->GetLength(); }
    Scaleform::String & GetText(Scaleform::String *) const;
    Scaleform::String GetText() const;
    Scaleform::StringBuffer & GetHtml(Scaleform::StringBuffer *) const;
    Scaleform::String & GetHtml(Scaleform::String *) const;
    Scaleform::String GetHtml() const;
    StyledText *GetStyledText() const { return pDocument; }
    FontManagerBase *GetFontManager() const { return pFontManager; }
    void SetText(const wchar_t *, unsigned __int64);
    void SetText(const char *, unsigned __int64);
    void ParseHtml(const wchar_t *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    void ParseHtml(const char *apString, unsigned __int64 aiValue, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *apArrayDH, const Scaleform::Render::Text::StyleManagerBase *apStyleManagerBase, const Scaleform::Render::Text::TextFormat *apTextFormat, const Scaleform::Render::Text::ParagraphFormat *apParagraphFormat) {
        ParseHtml(apString, aiValue, false, apArrayDH, apStyleManagerBase, apTextFormat, apParagraphFormat);
    }
    void ParseHtml(const char *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    void ParseHtml(const Scaleform::String &, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
    void SetTextFormat(const Scaleform::Render::Text::TextFormat &, unsigned __int64, unsigned __int64);
    void SetParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &, unsigned __int64, unsigned __int64);
    bool GetTextAndParagraphFormat(const TextFormat **ppdestTextFmt, const ParagraphFormat **ppdestParaFmt, UPInt pos) {
        return pDocument->GetTextAndParagraphFormat(ppdestTextFmt, ppdestParaFmt, pos);
    }
    void GetTextAndParagraphFormat(TextFormat *pdestTextFmt, ParagraphFormat *pdestParaFmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT) {
        pDocument->GetTextAndParagraphFormat(pdestTextFmt, pdestParaFmt, startPos, endPos);
    }
    void ClearAndSetTextFormat(const Scaleform::Render::Text::TextFormat &, unsigned __int64, unsigned __int64);
    void SetDefaultTextFormat(const TextFormat &fmt) { pDocument->SetDefaultTextFormat(fmt); }
    void SetDefaultTextFormat(const TextFormat *pfmt) { pDocument->SetDefaultTextFormat(pfmt); }
    void SetDefaultParagraphFormat(const ParagraphFormat &fmt) { pDocument->SetDefaultParagraphFormat(fmt); }
    void SetDefaultParagraphFormat(const ParagraphFormat *pfmt) { pDocument->SetDefaultParagraphFormat(pfmt); }
    const TextFormat *GetDefaultTextFormat() const { return pDocument->GetDefaultTextFormat(); }
    const ParagraphFormat *GetDefaultParagraphFormat() const { return pDocument->GetDefaultParagraphFormat(); }
    void SetDocumentListener(DocumentListener *plistener) { pDocumentListener = plistener; }
    DocumentListener *GetDocumentListener() const { return pDocumentListener; }
    void AppendText(const char *, unsigned __int64);
    void AppendText(const wchar_t *, unsigned __int64);
    void AppendHtml(const char *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    void AppendHtml(const wchar_t *, unsigned __int64, bool, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    unsigned __int64 InsertText(const wchar_t *, unsigned __int64, unsigned __int64);
    unsigned __int64 ReplaceTextA(const wchar_t *, unsigned __int64, unsigned __int64, unsigned __int64);
    void RemoveText(UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT) { pDocument->Remove(startPos, endPos >= startPos ? endPos - startPos : 0); }
    UPInt InsertStyledText(const StyledText &text, UPInt pos, UPInt length = SF_MAX_UPINT) { return pDocument->InsertStyledText(text, pos, length); }
    unsigned __int64 EditCommand(Scaleform::Render::Text::DocView::CommandType, const void *);
    ImageSubstitutor *CreateImageSubstitutor() {
        if (!pImageSubstitutor)
            pImageSubstitutor = new ImageSubstitutor;
        return pImageSubstitutor;
    }
    ImageSubstitutor *GetImageSubstitutor() const { return pImageSubstitutor; }
    void ClearImageSubstitutor() {
        delete pImageSubstitutor;
        pImageSubstitutor = 0;
    }
    void Close();
    void SetReformatReq() { RTFlags |= RTFlags_ReformatReq; }
    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }
    void Format();
    void CreateVisibleTextLayout(Scaleform::Render::TextLayout::Builder &);
    void SetBorderColor(unsigned long color) { BorderColor = color; }
    unsigned long GetBorderColor() const { return BorderColor; }
    void SetBackgroundColor(unsigned long color) { BackgroundColor = color; }
    unsigned long GetBackgroundColor() const { return BackgroundColor; }

    void SetAutoSizeX();
    void ClearAutoSizeX() { Flags &= ~Flags_AutoSizeX; }
    bool IsAutoSizeX() const { return (Flags & Flags_AutoSizeX) != 0; }
    void SetAutoSizeY();
    void ClearAutoSizeY() { Flags &= ~Flags_AutoSizeY; }
    bool IsAutoSizeY() const { return (Flags & Flags_AutoSizeY) != 0; }
    void SetMultiline() { Flags |= Flags_Multiline; }
    void ClearMultiline() { Flags &= ~Flags_Multiline; }
    bool IsMultiline() const { return (Flags & Flags_Multiline) != 0; }
    void SetWordWrap();
    void ClearWordWrap();
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    void SetPasswordMode() { Flags |= Flags_PasswordMode; }
    void ClearPasswordMode() { Flags &= ~Flags_PasswordMode; }
    bool IsPasswordMode() const { return (Flags & Flags_PasswordMode) != 0; }
    void SetUseDeviceFont() { Flags |= Flags_UseDeviceFont; }
    void ClearUseDeviceFont() { Flags &= ~Flags_UseDeviceFont; }
    bool DoesUseDeviceFont() const { return (Flags & Flags_UseDeviceFont) != 0; }
    void SetAAForReadability() { Flags |= Flags_AAReadability; }
    void ClearAAForReadability() { Flags &= ~Flags_AAReadability; }
    bool IsAAForReadability() const { return (Flags & Flags_AAReadability) != 0; }
    void SetAutoFit() { Flags |= Flags_AutoFit; }
    void ClearAutoFit() { Flags &= ~Flags_AutoFit; }
    bool IsAutoFit() const { return (Flags & Flags_AutoFit) != 0; }
    bool IsBidirectionalTextEnabled() const {
        return (FlagsEx & FlagsEx_BidiEnabled) && pDocumentListener && pDocumentListener->DoesHandleBidirectionalText();
    }
    void EnableBidirectionalText() { FlagsEx |= FlagsEx_BidiEnabled; }
    void DisableBidirectionalText() { FlagsEx &= ~FlagsEx_BidiEnabled; }

    bool SetFilters(const TextFilter &filter) {
        if (Filter == filter)
            return false;
        Filter = filter;
        return true;
    }
    const TextFilter &GetFilters() const { return Filter; }
    void SetDefaultShadow() { Filter.SetDefaultShadow(); }
    void EnableSoftShadow() { Filter.ShadowFlags &= ~TextFieldParam::ShadowDisabled; }
    void DisableSoftShadow() { Filter.ShadowFlags |= TextFieldParam::ShadowDisabled; }
    void SetBlurX(float);
    float GetBlurX() const { return Filter.BlurX; }
    void SetBlurY(float);
    float GetBlurY() const { return Filter.BlurY; }
    void SetFauxBold(bool);
    bool GetFauxBold() const { return (FlagsEx & FlagsEx_FauxBold) != 0; }
    void SetFauxItalic(bool);
    bool GetFauxItalic() const { return (FlagsEx & FlagsEx_FauxItalic) != 0; }
    void SetOutline(float);
    float GetOutline() const { return Outline; }
    void SetBlurStrength(float);
    float GetBlurStrength() const { return Filter.BlurStrength; }
    void SetShadowBlurX(float);
    float GetShadowBlurX() const { return Filter.ShadowParams.BlurX; }
    void SetShadowBlurY(float);
    float GetShadowBlurY() const { return Filter.ShadowParams.BlurY; }
    void SetShadowStrength(float);
    float GetShadowStrength() const { return Filter.ShadowParams.Strength; }
    void SetKnockOut(bool);
    bool IsKnockOut() const;
    void SetHideObject(bool);
    bool IsHiddenObject() const;
    void SetShadowQuality(unsigned int);
    unsigned int GetShadowQuality() const;
    void SetShadowAngle(float);
    float GetShadowAngle() const { return Filter.ShadowAngle; }
    void SetShadowDistance(float);
    float GetShadowDistance() const { return Filter.ShadowDistance; }
    void SetShadowColor(unsigned color) {
        Filter.ShadowParams.Colors[0] = Color((color & 0xFFFFFF) | ((unsigned long)Filter.ShadowAlpha << 24));
    }
    unsigned GetShadowColor() const { return Filter.ShadowParams.Colors[0].Raw & 0xFFFFFF; }
    void SetShadowAlpha(float);
    float GetShadowAlpha() const;
    const Scaleform::Render::Rect<float> & GetViewRect();
    const Rect<float> &GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    bool SetHScrollOffset(unsigned int);
    bool SetVScrollOffset(unsigned int);
    unsigned int GetHScrollOffset();
    unsigned int GetVScrollOffset();
    float GetTextWidth();
    float GetTextHeight();
    unsigned int GetLinesCount();
    unsigned int GetMaxHScroll();
    unsigned int GetMaxVScroll();
    void SetMaxLength(UPInt maxLength) { MaxLength = (unsigned)maxLength; }
    UPInt GetMaxLength() const { return MaxLength; }
    bool HasMaxLength() const { return MaxLength != 0; }
    bool ForceReformat();
    void SetAlignment(ViewAlignment align) {
        AlignProps &= ~(Align_Mask << Align_Shift);
        AlignProps |= (align & Align_Mask) << Align_Shift;
        SetReformatReq();
    }
    ViewAlignment GetAlignment() const { return (ViewAlignment)((AlignProps >> Align_Shift) & Align_Mask); }
    void SetVAlignment(ViewVAlignment align) {
        AlignProps &= ~(VAlign_Mask << VAlign_Shift);
        AlignProps |= (align & VAlign_Mask) << VAlign_Shift;
        SetReformatReq();
    }
    ViewVAlignment GetVAlignment() const { return (ViewVAlignment)((AlignProps >> VAlign_Shift) & VAlign_Mask); }
    void SetTextAutoSize(ViewTextAutoSize autoSize) {
        AlignProps &= ~(TAS_Mask << TAS_Shift);
        AlignProps |= (autoSize & TAS_Mask) << TAS_Shift;
        SetReformatReq();
    }
    ViewTextAutoSize GetTextAutoSize() const { return (ViewTextAutoSize)((AlignProps >> TAS_Shift) & TAS_Mask); }
    bool IsUrlAtPoint(float, float, Scaleform::Range *);
    bool IsReadOnly() const;
    void SetFontScaleFactor(float);
    float GetFontScaleFactor() const { return FixpToPixels((float)FontScaleFactor); }
    bool HasFontScaleFactor() const { return (RTFlags & RTFlags_HasFontScaleFactor) != 0; }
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
    void SetEditorKit(EditorKitBase *peditor) { pEditorKit = peditor; }
    const EditorKitBase *GetEditorKit() const { return pEditorKit; }
    EditorKitBase *GetEditorKit() { return pEditorKit; }
    bool HasEditorKit() const { return pEditorKit != 0; }

    UByte NewLineChar() const { return pDocument->NewLineChar(); }
    const char *NewLineStr() const { return pDocument->NewLineStr(); }
    void SetCompressCRLF() { RTFlags |= RTFlags_CompressCRLF; }
    void ClearCompressCRLF() { RTFlags &= ~RTFlags_CompressCRLF; }
    bool DoesCompressCRLF() const { return (RTFlags & RTFlags_CompressCRLF) != 0; }
    bool AddHighlight(Scaleform::Render::Text::HighlightDesc *);
    bool RemoveHighlight(int);
    Highlighter *GetHighlighterManager() const { return pHighlight ? &pHighlight->HighlightManager : 0; }
    void UpdateHighlight(const Scaleform::Render::Text::HighlightDesc &);
    void SetSelection(UPInt startPos, UPInt endPos, bool highlightSelection = true);
    void ClearSelection() { SetSelection(0, 0); }
    UPInt GetBeginSelection() const { return Alg::Min(BeginSelection, EndSelection); }
    UPInt GetEndSelection() const { return Alg::Max(BeginSelection, EndSelection); }
    void SetBeginSelection(UPInt beginPos) { SetSelection(beginPos, EndSelection); }
    void SetEndSelection(UPInt endPos) { SetSelection(BeginSelection, endPos); }
    void SetSelectionTextColor(unsigned long);
    void SetSelectionBackgroundColor(unsigned long);
    unsigned long GetSelectionTextColor() const;
    unsigned long GetSelectionBackgroundColor() const;
    const LineBuffer &GetLineBuffer() const { return mLineBuffer; }
    void SetDefaultTextAndParaFormat(unsigned __int64);
    unsigned int GetMaxHScrollValue() const;
    unsigned int GetMaxVScrollValue() const;
    unsigned GetHScrollOffsetValue() const { return mLineBuffer.GetHScrollOffset(); }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
    unsigned int GetVScrollOffsetValueInFixp() const;
    UInt16 GetFormatCounter() const { return FormatCounter; }
    Scaleform::Render::Text::Highlighter * CreateHighlighterManager();
protected:
enum {
    Align_Mask = 3,
    Align_Shift = 0,
    VAlign_Mask = 3,
    VAlign_Shift = 2,
    TAS_Mask = 3,
    TAS_Shift = 4,
};
enum {
    Flags_AutoSizeX = 1,
    Flags_AutoSizeY = 2,
    Flags_Multiline = 4,
    Flags_WordWrap = 8,
    Flags_PasswordMode = 0x10,
    Flags_UseDeviceFont = 0x20,
    Flags_AAReadability = 0x40,
    Flags_AutoFit = 0x80,
};
enum {
    FlagsEx_FauxBold = 1,
    FlagsEx_FauxItalic = 2,
    FlagsEx_BidiEnabled = 4,
};
enum {
    RTFlags_ReformatReq = 1,
    RTFlags_CompleteReformatReq = 2,
    RTFlags_HasFontScaleFactor = 4,
    RTFlags_CompressCRLF = 8,
    RTFlags_FontErrorDetected = 0x10,
    RTFlags_BitmapFontUsed = 0x20,
    RTFlags_HasBidirectionalText = 0x40,
};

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
