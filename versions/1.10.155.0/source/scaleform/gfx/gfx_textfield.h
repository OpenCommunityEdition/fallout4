#pragma once
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_twips.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class Range; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V, class W, class X> class StringHashLH; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayDH; template <class T> class RangeData; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASStringManager; class AvmTextFieldBase; class EventId; class FontResource; class MovieDefImpl; class MovieImpl; class ResourceBinding; class ResourceId; class Sprite; class TextField; }}
namespace Scaleform { namespace GFx { namespace Text { class EditorKit; class StyleManager; }}}
namespace Scaleform { namespace Render { class FilterSet; class TreeNode; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}
namespace Scaleform { namespace Render { namespace Text { class EditorKitBase; class ParagraphFormat; class StyleManagerBase; class TextFormat; struct ImageDesc; struct TextFilter; }}}

namespace Scaleform {

namespace GFx {

class TextField : public Scaleform::GFx::InteractiveObject {
    enum {
        Flags_AutoSize = 1,
        Flags_Html = 2,
        Flags_Password = 4,
        Flags_NoTranslate = 8,
        Flags_CondenseWhite = 0x10,
        Flags_HandCursor = 0x20,
        Flags_NextFrame = 0x40,
        Flags_MouseWheelEnabled = 0x80,
        Flags_UseRichClipboard = 0x100,
        Flags_AlwaysShowSelection = 0x200,
        Flags_NoAutoSelection = 0x400,
        Flags_IMEDisabled = 0x800,
        Flags_OriginalIsHtml = 0x1000,
        Flags_NeedUpdateGeomData = 0x2000,
        Flags_ForceOneTimeAdvance = 0x4000,
        Flags_ForceAdvance = 0x8000,
        Flags_NeedUpdateLayout = 0x10000
    };

public:
    enum LinkEvent {
        Link_press,
        Link_release,
        Link_rollover,
        Link_rollout,
    };
    struct ShadowParams : public Scaleform::NewOverrideBase<323> {
        ShadowParams(Scaleform::GFx::ASStringManager * psm) : ShadowColor(0, 0, 0, 255), ShadowStyleStr(psm->CreateEmptyString()) { }
        Scaleform::Render::Color ShadowColor;  // 0x0
        Scaleform::GFx::ASString ShadowStyleStr;  // 0x8
        Scaleform::ArrayLH<Scaleform::Render::Point<float>, 2, Scaleform::ArrayDefaultPolicy> ShadowOffsets;  // 0x10
        Scaleform::ArrayLH<Scaleform::Render::Point<float>, 2, Scaleform::ArrayDefaultPolicy> TextOffsets;  // 0x28
    };
    class TextDocumentListener : public Scaleform::Render::Text::DocView::DocumentListener {
        Scaleform::GFx::TextField * GetTextField() const;
    public:
        TextDocumentListener();
        void TranslatorChanged();
        void OnScroll(Scaleform::Render::Text::DocView &);
        virtual void View_OnHScroll(Scaleform::Render::Text::DocView &, unsigned int);
        virtual void View_OnVScroll(Scaleform::Render::Text::DocView &, unsigned int);
        virtual void View_OnMaxScrollChanged(Scaleform::Render::Text::DocView &);
        virtual bool View_OnLineFormat(Scaleform::Render::Text::DocView &, Scaleform::Render::Text::DocView::LineFormatDesc &);
        virtual void View_OnChanged(Scaleform::Render::Text::DocView &);
        virtual bool View_PrepareBidiText(Scaleform::Render::Text::DocView &, const wchar_t *, unsigned __int64, wchar_t *, unsigned int *, bool *);
        virtual void Editor_OnChanged(Scaleform::Render::Text::EditorKitBase &);
        virtual void Editor_OnCursorMoved(Scaleform::Render::Text::EditorKitBase &);
        virtual void Editor_OnCursorBlink(Scaleform::Render::Text::EditorKitBase &, bool);
        virtual bool Editor_OnInsertingText(Scaleform::Render::Text::EditorKitBase &, unsigned __int64, unsigned __int64, const wchar_t *);
        virtual bool Editor_OnRemovingText(Scaleform::Render::Text::EditorKitBase &, unsigned __int64, unsigned __int64);
        virtual Scaleform::String GetCharacterPath();
    };
    struct CSSHolderBase : public Scaleform::NewOverrideBase<323> {
        struct UrlZone {
            UrlZone() : HitCount(0), OverCount(0) { }
            bool operator==(const Scaleform::GFx::TextField::CSSHolderBase::UrlZone & other) const {
                return SavedFmt == other.SavedFmt && HitCount == other.HitCount && OverCount == other.OverCount;
            }

            bool operator!=(const Scaleform::GFx::TextField::CSSHolderBase::UrlZone &) const;
            Scaleform::Ptr<Scaleform::Render::Text::StyledText> SavedFmt;  // 0x0
            unsigned int HitCount;  // 0x8
            unsigned int OverCount;  // 0xc
        };
        struct MouseStateType {
            MouseStateType() : UrlZoneIndex(0), OverBit(false), HitBit(false) { }
            unsigned int UrlZoneIndex;  // 0x0
            bool OverBit;  // 0x4
            bool HitBit;  // 0x5
        };
        virtual ~CSSHolderBase() { }
        virtual bool HasASStyleSheet() const = 0;
        virtual const Scaleform::Render::Text::StyleManagerBase * GetTextStyleManager() const = 0;
        Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy> > UrlZones;  // 0x8
        Scaleform::GFx::TextField::CSSHolderBase::MouseStateType MouseState[1];  // 0x20
    };
    void SetDirtyFlag();
    void SetAutoSize(bool v) {
        if (v)
            Flags |= Flags_AutoSize;
        else
            Flags &= ~Flags_AutoSize;
    }

    void ClearAutoSize() { Flags &= ~0x1; }
    bool IsAutoSize() const { return Flags & 1; }
    void SetHtml(bool v) {
        if (v)
            Flags |= Flags_Html;
        else
            Flags &= ~Flags_Html;
    }

    void ClearHtml() { SetHtml(false); }
    bool IsHtml() const { return (Flags >> 1) & 1; }
    void SetOriginalHtml(bool v) {
        if (v)
            Flags |= Flags_OriginalIsHtml;
        else
            Flags &= ~Flags_OriginalIsHtml;
    }

    void ClearOriginalHtml() { SetOriginalHtml(false); }
    bool IsOriginalHtml() const { return (Flags >> 12) & 1; }
    void SetPassword(bool v) {
        if (v)
            Flags |= Flags_Password;
        else
            Flags &= ~Flags_Password;
    }

    void ClearPassword() { SetPassword(false); }
    bool IsPassword() const { return (Flags >> 2) & 1; }
    void SetCondenseWhite(bool v) {
        if (v)
            Flags |= Flags_CondenseWhite;
        else
            Flags &= ~Flags_CondenseWhite;
    }

    void ClearCondenseWhite() { SetCondenseWhite(false); }
    bool IsCondenseWhite() const { return (Flags >> 4) & 1; }
    void SetHandCursor(bool v) {
        if (v)
            Flags |= Flags_HandCursor;
        else
            Flags &= ~Flags_HandCursor;
    }

    void ClearHandCursor() { Flags &= ~0x20; }
    bool IsHandCursor() const { return (Flags >> 5) & 1; }
    void SetMouseWheelEnabled(bool v) {
        if (v)
            Flags |= Flags_MouseWheelEnabled;
        else
            Flags &= ~Flags_MouseWheelEnabled;
    }

    void ClearMouseWheelEnabled() { SetMouseWheelEnabled(false); }
    bool IsMouseWheelEnabled() const { return (Flags >> 7) & 1; }
    void SetSelectable(bool);
    void ClearSelectable();
    bool IsSelectable() const;
    void SetNoTranslate(bool v) {
        if (v)
            Flags |= Flags_NoTranslate;
        else
            Flags &= ~Flags_NoTranslate;
    }

    void ClearNoTranslate() { SetNoTranslate(false); }
    bool IsNoTranslate() const { return (Flags >> 3) & 1; }
    bool IsReadOnly() const;
    void SetUseRichClipboard(bool v) {
        if (v)
            Flags |= Flags_UseRichClipboard;
        else
            Flags &= ~Flags_UseRichClipboard;
    }

    void ClearUseRichClipboard() { SetUseRichClipboard(false); }
    bool DoesUseRichClipboard() const { return (Flags >> 8) & 1; }
    void SetAlwaysShowSelection(bool v) {
        if (v)
            Flags |= Flags_AlwaysShowSelection;
        else
            Flags &= ~Flags_AlwaysShowSelection;
    }

    void ClearAlwaysShowSelection() { SetAlwaysShowSelection(false); }
    bool DoesAlwaysShowSelection() const { return (Flags >> 9) & 1; }
    void SetNoAutoSelection(bool v) {
        if (v)
            Flags |= Flags_NoAutoSelection;
        else
            Flags &= ~Flags_NoAutoSelection;
    }

    void ClearNoAutoSelection() { SetNoAutoSelection(false); }
    bool IsNoAutoSelection() const { return (Flags >> 10) & 1; }
    void SetIMEDisabledFlag(bool v) {
        if (v)
            Flags |= Flags_IMEDisabled;
        else
            Flags &= ~Flags_IMEDisabled;
    }

    void ClearIMEDisabledFlag() { SetIMEDisabledFlag(false); }
    bool IsIMEDisabledFlag() const { return (Flags >> 11) & 1; }
    void SetForceOneTimeAdvance(bool v) {
        if (v)
            Flags |= Flags_ForceOneTimeAdvance;
        else
            Flags &= ~Flags_ForceOneTimeAdvance;
    }

    void ClearForceOneTimeAdvance() { Flags &= ~0x4000; }
    bool IsForceOneTimeAdvance() const { return (Flags >> 14) & 1; }
    void SetForceAdvance(bool v) {
        if (v)
            Flags |= Flags_ForceAdvance;
        else
            Flags &= ~Flags_ForceAdvance;
    }

    void ClearForceAdvance() { SetForceAdvance(false); }
    bool IsForceAdvance() const { return (Flags >> 15) & 1; }
    void SetNeedUpdateLayoutFlag(bool v) {
        if (v)
            Flags |= Flags_NeedUpdateLayout;
        else
            Flags &= ~Flags_NeedUpdateLayout;
    }

    void ClearNeedUpdateLayoutFlag() { Flags &= ~0x10000; }
    bool IsNeedUpdateLayoutFlag() const { return (Flags & Flags_NeedUpdateLayout) != 0; }
    Scaleform::Ptr<Scaleform::GFx::Text::EditorKit> CreateEditorKit();
    Scaleform::GFx::AvmTextFieldBase * GetAvmTextField() { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    const Scaleform::GFx::AvmTextFieldBase * GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    TextField(Scaleform::GFx::TextFieldDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~TextField();
    void SetCSSData(Scaleform::GFx::TextField::CSSHolderBase *);
    Scaleform::GFx::TextField::CSSHolderBase * GetCSSData() const;
    virtual void UpdateTransform3D();
    virtual void AdvanceFrame(bool, float);
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return GetBounds(transform);
    }

    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return pDef; }
    virtual unsigned int GetCursorType() const;
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::TextField; }
    virtual double GetX() const;
    virtual double GetY() const;
    virtual Scaleform::Ptr<Scaleform::Render::TreeNode> CreateRenderNode(Scaleform::Render::ContextImpl::Context &) const;
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual void SetRotation(double);
    virtual void SetStateChangeFlags(unsigned char);
    virtual void SetHeight(double);
    virtual void SetWidth(double);
    virtual void SetX(double);
    virtual void SetY(double);
    virtual void SetXScale(double);
    virtual void SetYScale(double);
    virtual void SetFilters(const Scaleform::Render::FilterSet *);
    virtual const Scaleform::Render::FilterSet * GetFilters() const;
    virtual int CheckAdvanceStatus(bool);
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const;
    virtual bool IsFocusRectEnabled() const { return false; }
    virtual bool IsTabable() const;
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnCharEvent(unsigned long, unsigned int);
    virtual bool IsFocusAllowed(Scaleform::GFx::MovieImpl *, unsigned int);
    virtual bool IsFocusAllowed(Scaleform::GFx::MovieImpl *, unsigned int) const;
    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnMouseWheelEvent(int);
    virtual void PropagateMouseEvent(const Scaleform::GFx::EventId &);
    void AddIdImageDescAssoc(const char *, Scaleform::Render::Text::ImageDesc *);
    void AppendText(const char * putf8str, unsigned __int64 length) {
        pDocument->AppendText(putf8str, length);
        SetNeedUpdateLayoutFlag(true);
    }

    void AppendText(const wchar_t * pstr, unsigned __int64 length) {
        pDocument->AppendText(pstr, length);
        SetNeedUpdateLayoutFlag(true);
    }

    void AppendHtml(const char * putf8str, unsigned __int64 utf8Len, bool condenseWhite, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> * pimgInfoArr) {
        pDocument->AppendHtml(putf8str, utf8Len, condenseWhite, pimgInfoArr);
        SetNeedUpdateLayoutFlag(true);
    }

    void AppendHtml(const wchar_t * pwstr, unsigned __int64 strLen, bool condenseWhite, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> * pimgInfoArr) {
        pDocument->AppendHtml(pwstr, strLen, condenseWhite, pimgInfoArr);
        SetNeedUpdateLayoutFlag(true);
    }

    bool ChangeUrlFormat(Scaleform::GFx::TextField::LinkEvent, unsigned int, const Scaleform::Range *);
    void ClearAAForReadability() { pDocument->ClearAAForReadability(); }
    void ClearAutoFit();
    void ClearAutoSizeX() { pDocument->ClearAutoSizeX(); }
    void ClearAutoSizeY() { pDocument->ClearAutoSizeY(); }
    void ClearIdImageDescAssoc();
    void ClearImageSubstitutor() { pDocument->ClearImageSubstitutor(); }
    void ClearMultiline() { pDocument->ClearMultiline(); }
    void ClearPasswordMode() { pDocument->ClearPasswordMode(); }
    void ClearUseDeviceFont() { pDocument->ClearUseDeviceFont(); }
    void ClearWordWrap() { pDocument->ClearWordWrap(); }
    void ClearUrlZones();
    void CollectUrlZones();
    Scaleform::Render::Text::DocView::ImageSubstitutor * CreateImageSubstitutor() { return pDocument->CreateImageSubstitutor(); }
    bool DoesUseDeviceFont() const { return pDocument->DoesUseDeviceFont(); }
    void EnableSoftShadow();
    void EnableBidirectionalText(bool enable) {
        if (enable)
            pDocument->EnableBidirectionalText();
        else
            pDocument->DisableBidirectionalText();
    }

    void ForceCompleteReformat() { pDocument->SetCompleteReformatReq(); }
    void ForceReformat() { pDocument->SetReformatReq(); }
    Scaleform::Render::Text::DocView::ViewAlignment GetAlignment() const { return pDocument->GetAlignment(); }
    Scaleform::Render::Rect<float> GetCursorBounds(unsigned __int64, float *, float *);
    __int64 GetCaretIndex() const;
    Scaleform::Render::Color GetBackgroundColor() const { return pDocument->GetBackgroundColor(); }
    unsigned long GetBackgroundColor24() const { return pDocument->GetBackgroundColor() & 0xFFFFFF; }
    unsigned long GetBackgroundColor32() const { return pDocument->GetBackgroundColor(); }
    float GetBlurX() const;
    float GetBlurY() const;
    float GetBlurStrength() const;
    float GetOutline() const;
    Scaleform::Render::Color GetBorderColor() const { return pDocument->GetBorderColor(); }
    unsigned long GetBorderColor24() const { return pDocument->GetBorderColor() & 0xFFFFFF; }
    unsigned long GetBorderColor32() const { return pDocument->GetBorderColor(); }
    unsigned int GetBottomVScroll() const { return pDocument->GetBottomVScroll(); }
    unsigned __int64 GetBeginIndex() const;
    bool GetCharBoundaries(Scaleform::Render::Rect<float> * pcharRect, unsigned __int64 indexPos) {
        return pDocument->GetCharBoundaries(pcharRect, indexPos);
    }

    unsigned __int64 GetCharIndexAtPoint(float x, float y) { return pDocument->GetCharIndexAtPoint(x, y); }
    __int64 GetCursorPos() const;
    const Scaleform::Render::Text::TextFormat * GetDefaultTextFormat() const { return pDocument->GetDefaultTextFormat(); }
    const Scaleform::Render::Text::ParagraphFormat * GetDefaultParagraphFormat() const { return pDocument->GetDefaultParagraphFormat(); }
    Scaleform::GFx::Text::EditorKit * GetEditorKit() const { return static_cast<Text::EditorKit *>(pDocument->GetEditorKit()); }
    unsigned __int64 GetEndIndex() const;
    bool GetExactCharBoundaries(Scaleform::Render::Rect<float> * pcharRect, unsigned __int64 indexPos) {
        return pDocument->GetExactCharBoundaries(pcharRect, indexPos);
    }

    bool GetFauxBold() const;
    bool GetFauxItalic() const;
    unsigned __int64 GetFirstCharInParagraph(unsigned __int64 indexOfChar) { return pDocument->GetFirstCharInParagraph(indexOfChar); }
    unsigned int GetFocusedControllerIdx() const;
    float GetFontScaleFactor() const;
    Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > * GetImageDescAssoc() const {
        return pImageDescAssoc;
    }
    double GetHScrollOffset() const { return Render::TwipsToPixels(double(pDocument->GetHScrollOffset())); }
    double GetMaxHScroll() const { return Render::TwipsToPixels(double(pDocument->GetMaxHScroll())); }
    unsigned int GetLineIndexAtPoint(float x, float y) { return pDocument->GetLineIndexAtPoint(x, y); }
    unsigned int GetLineIndexOfChar(unsigned __int64 indexOfChar) { return pDocument->GetLineIndexOfChar(indexOfChar); }
    unsigned __int64 GetLineLength(unsigned int lineIndex, bool * phasNewLine) { return pDocument->GetLineLength(lineIndex, phasNewLine); }
    bool GetLineMetrics(unsigned int lineIndex, Scaleform::Render::Text::DocView::LineMetrics * pmetrics) {
        return pDocument->GetLineMetrics(lineIndex, pmetrics);
    }

    unsigned __int64 GetLineOffset(unsigned int lineIndex) { return pDocument->GetLineOffset(lineIndex); }
    const wchar_t * GetLineText(unsigned int lineIndex, unsigned __int64 * plen) { return pDocument->GetLineText(lineIndex, plen); }
    unsigned int GetLinesCount() const { return pDocument->GetLinesCount(); }
    unsigned int GetMaxLength() const { return static_cast<unsigned>(pDocument->GetMaxLength()); }
    unsigned int GetMaxVScroll() const { return pDocument->GetMaxVScroll(); }
    const Scaleform::StringLH & GetOriginalTextValue() const;
    Scaleform::GFx::ASString GetText(bool) const;
    Scaleform::GFx::ASString GetHtml() const;
    Scaleform::Render::Text::DocView::ViewTextAutoSize GetTextAutoSize() const { return pDocument->GetTextAutoSize(); }
    unsigned __int64 GetTextLength() const { return pDocument->GetStyledText()->GetLength(); }
    Scaleform::GFx::TextFieldDef * GetTextFieldDef() const { return pDef; }
    void GetInitialFormats(Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::ParagraphFormat *);
    __int64 GetParagraphLength(unsigned __int64 indexOfChar) { return pDocument->GetParagraphLength(indexOfChar); }
    void GetPosition(Scaleform::GFx::Value::DisplayInfo *);
    unsigned long GetSelectedBackgroundColor() const;
    unsigned long GetSelectedTextColor() const;
    float GetShadowAlpha() const;
    float GetShadowAngle() const;
    float GetShadowBlurX() const;
    float GetShadowBlurY() const;
    Scaleform::Render::Color GetShadowColor() const;
    unsigned long GetShadowColor32() const;
    float GetShadowDistance() const;
    unsigned int GetShadowQuality() const;
    float GetShadowStrength() const;
    Scaleform::GFx::ASString GetShadowStyle() const;
    const Scaleform::GFx::Text::StyleManager * GetStyleSheet() const;
    bool GetTextAndParagraphFormat(const Scaleform::Render::Text::TextFormat ** pptextFormat, const Scaleform::Render::Text::ParagraphFormat ** ppparaFormat, unsigned __int64 pos) {
        return pDocument->GetTextAndParagraphFormat(pptextFormat, ppparaFormat, pos);
    }

    void GetTextAndParagraphFormat(Scaleform::Render::Text::TextFormat * ptextFormat, Scaleform::Render::Text::ParagraphFormat * pparaFormat, unsigned __int64 startPos, unsigned __int64 endPos) {
        pDocument->GetTextAndParagraphFormat(ptextFormat, pparaFormat, startPos, endPos);
    }

    Scaleform::Render::Color GetTextColor() const;
    unsigned long GetTextColor32() const;
    double GetTextWidth() const;
    double GetTextHeight() const;
    Scaleform::Render::Text::DocView::ViewVAlignment GetVAlignment() const { return pDocument->GetVAlignment(); }
    unsigned int GetVScrollOffset() const { return pDocument->GetVScrollOffset(); }
    bool HasBackground() const { return (pDocument->GetBackgroundColor() & 0xFF000000) != 0; }
    bool HasBorder() const { return (pDocument->GetBorderColor() & 0xFF000000) != 0; }
    bool HasEditorKit() const { return pDocument->HasEditorKit(); }
    bool HasMaxLength() const { return pDocument->HasMaxLength(); }
    bool HasStyleSheet() const;
    bool IsAAForReadability() const { return pDocument->IsAAForReadability(); }
    bool IsAutoFit() const;
    bool IsAutoSizeX() const { return pDocument->IsAutoSizeX(); }
    bool IsAutoSizeY() const { return pDocument->IsAutoSizeY(); }
    bool IsBidirectionalTextEnabled() const { return pDocument->IsBidirectionalTextEnabled(); }
    bool IsMultiline() const { return pDocument->IsMultiline(); }
    bool IsOverwriteMode() const;
    bool IsShadowHiddenObject() const;
    bool IsShadowKnockOut() const;
    bool IsUrlUnderMouseCursor(unsigned int, Scaleform::Render::Point<float> *, Scaleform::Range *);
    bool IsUrlTheSame(unsigned int, const Scaleform::Range &);
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
    void NotifyChanged();
    bool SetRestrict(const Scaleform::GFx::ASString &);
    const Scaleform::String * GetRestrict() const;
    void ClearRestrict();
    void ProcessImageTags(Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> &);
    void RemoveIdImageDescAssoc(const char *);
    void ReplaceTextA(const wchar_t *, unsigned __int64, unsigned __int64, unsigned __int64);
    void ResetBlink(bool, bool);
    void SetAAForReadability() { pDocument->SetAAForReadability(); }
    void SetAlignment(Scaleform::Render::Text::DocView::ViewAlignment align) { pDocument->SetAlignment(align); }
    void SetAutoFit();
    void SetAutoSizeX() { pDocument->SetAutoSizeX(); }
    void SetAutoSizeY() { pDocument->SetAutoSizeY(); }
    void SetBackground(bool);
    void SetBackgroundColor(const Scaleform::Render::Color &);
    void SetBackgroundColor(unsigned long);
    void SetBlurStrength(float);
    void SetBlurX(float);
    void SetBlurY(float);
    void SetBorder(bool);
    void SetBorderColor(const Scaleform::Render::Color &);
    void SetBorderColor(unsigned long);
    void SetDefaultParagraphFormat(const Scaleform::Render::Text::ParagraphFormat & fmt) {
        pDocument->SetDefaultParagraphFormat(fmt);
        SetNeedUpdateLayoutFlag(true);
    }

    void SetDefaultTextFormat(const Scaleform::Render::Text::TextFormat & fmt) {
        pDocument->SetDefaultTextFormat(fmt);
        SetNeedUpdateLayoutFlag(true);
    }

    void SetFauxBold(bool);
    void SetFauxItalic(bool);
    void SetTextFilters(const Scaleform::Render::Text::TextFilter &);
    void SetFontScaleFactor(float);
    void SetHScrollOffset(double offset) { pDocument->SetHScrollOffset(static_cast<unsigned>(Render::PixelsToTwips(offset))); }
    void SetInitialFormatsAsDefault();
    void SetMaxLength(unsigned __int64 ml) { pDocument->SetMaxLength(ml); }
    void SetMultiline() { pDocument->SetMultiline(); }
    void SetNeedUpdateGeomData() {
        Flags |= 0x2000;
        SetDirtyFlag();
    }
    void SetOverwriteMode(bool);
    void SetParagraphFormat(const Scaleform::Render::Text::ParagraphFormat & fmt, unsigned __int64 startPos, unsigned __int64 endPos) {
        pDocument->SetParagraphFormat(fmt, startPos, endPos);
    }

    void SetPasswordMode() { pDocument->SetPasswordMode(); }
    void SetSelection(__int64, __int64);
    void SetShadowAlpha(float);
    void SetShadowAngle(float);
    void SetShadowBlurX(float);
    void SetShadowBlurY(float);
    void SetShadowColor(const Scaleform::Render::Color &);
    void SetShadowColor(unsigned long);
    void SetShadowDistance(float);
    void SetShadowHideObject(bool);
    void SetShadowKnockOut(bool);
    void SetShadowQuality(unsigned int);
    void SetShadowStrength(float);
    void SetOutline(float) const;
    bool SetShadowStyle(const char *);
    void SetText(const wchar_t *, bool);
    void SetText(const char *ptext, bool reqHtml) {
        bool isHtml = (Flags & Flags_Html) != 0;
        if (reqHtml && !isHtml) {
            SetHtml(true);
            isHtml = true;
        }
        else if (!reqHtml && isHtml) {
            SetHtml(false);
            isHtml = true;
        }
        SetTextValue(ptext, reqHtml, isHtml);
    }

    void SetTextAutoSize(Scaleform::Render::Text::DocView::ViewTextAutoSize tas) { pDocument->SetTextAutoSize(tas); }
    void SetTextColor(const Scaleform::Render::Color &);
    void SetTextColor(unsigned long);
    void SetTextFormat(const Scaleform::Render::Text::TextFormat & fmt, unsigned __int64 startPos, unsigned __int64 endPos) {
        pDocument->SetTextFormat(fmt, startPos, endPos);
    }

    bool SetTextValue(const char *, bool, bool);
    void SetUseDeviceFont() { pDocument->SetUseDeviceFont(); }
    void SetVAlignment(Scaleform::Render::Text::DocView::ViewVAlignment align) { pDocument->SetVAlignment(align); }
    void SetVScrollOffset(unsigned int offset) { pDocument->SetVScrollOffset(offset); }
    void SetWideCursor(bool);
    void SetWordWrap() { pDocument->SetWordWrap(); }
    Scaleform::Render::Point<float> TransformToTextRectSpace(const Scaleform::GFx::Value::DisplayInfo &) const;
    Scaleform::GFx::DisplayObjectBase::GeomDataType & UpdateAndGetGeomData(Scaleform::GFx::DisplayObjectBase::GeomDataType *, bool);
    void UpdateUrlStyles();
    void ClearCompositionString();
    void CommitCompositionString(const wchar_t *, unsigned __int64);
    const wchar_t * GetCompositionString();
    void CreateCompositionString();
    Scaleform::GFx::FontResource * GetFontResource();
    void SetCandidateListFont(Scaleform::GFx::Sprite *);
    void HighlightCompositionStringText(unsigned __int64, unsigned __int64, Scaleform::GFx::Text::IMEStyle::Category);
    bool IsIMEEnabled() const { return (Flags & Flags_IMEDisabled) == 0 && !IsReadOnly() && (Flags & Flags_Password) == 0; }
    void ReleaseCompositionString();
    void SetCompositionStringText(const wchar_t *, unsigned __int64);
    void SetCompositionStringPosition(unsigned __int64);
    unsigned __int64 GetCompositionStringPosition() const;
    unsigned __int64 GetCompositionStringLength() const;
    void SetCursorInCompositionString(unsigned __int64);
protected:
    Scaleform::Ptr<Scaleform::GFx::TextFieldDef> pDef;  // 0xd8
    Scaleform::Ptr<Scaleform::Render::Text::DocView> pDocument;  // 0xe0
    Scaleform::GFx::ResourceBinding * pBinding;  // 0xe8
    Scaleform::Ptr<Scaleform::Render::FilterSet> pFilters;  // 0xf0
    Scaleform::GFx::TextFieldDef::alignment Alignment;  // 0xf8
    unsigned long Flags;  // 0xfc
    Scaleform::StringLH OriginalTextValue;  // 0x100
private:
    Scaleform::AutoPtr<Scaleform::GFx::TextField::CSSHolderBase> pCSSData;  // 0x108
    Scaleform::GFx::TextField::ShadowParams * pShadow;  // 0x118
    Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > * pImageDescAssoc;  // 0x120
    unsigned int FocusedControllerIdx;  // 0x128
    Scaleform::GFx::TextField::TextDocumentListener TextDocListener;  // 0x130
};

class AvmTextFieldBase : public Scaleform::GFx::AvmInteractiveObjBase {
public:
    virtual const Scaleform::GFx::Text::StyleManager * GetStyleSheet() const = 0;
    virtual bool HasStyleSheet() const = 0;
    virtual void NotifyChanged() = 0;
    virtual void OnLinkEventEx(Scaleform::GFx::TextField::LinkEvent, unsigned int, unsigned int) { }
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &) = 0;
    virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
    virtual void OnScroll() = 0;
    virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t *, unsigned int) = 0;
    virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
    virtual bool UpdateTextFromVariable() = 0;
    virtual void UpdateVariable() = 0;
};

}  // namespace GFx

}  // namespace Scaleform
