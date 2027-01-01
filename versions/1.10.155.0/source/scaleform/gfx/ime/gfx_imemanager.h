#pragma once
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class Log; template <class T, class U, class V, class W, class X> class HashSet; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace GFx { class ASIMEManager; class ASString; class DisplayObject; class FileOpenerBase; class IMECandidateListStyle; class IMEEvent; class InteractiveObject; class Loader; class Movie; class Sprite; class TextField; class Value; }}
namespace Scaleform { namespace Render { template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class IMECandidateListStyle : public Scaleform::NewOverrideBase<327> {
    enum {
        Flag_TextColor = 1,
        Flag_BackgroundColor,
        Flag_IndexBackgroundColor = 4,
        Flag_SelectedTextColor = 8,
        Flag_SelectedBackgroundColor = 0x10,
        Flag_SelectedIndexBackgroundColor = 0x20,
        Flag_FontSize = 0x40,
        Flag_ReadingWindowTextColor = 0x80,
        Flag_ReadingWindowBackgroundColor = 0x100,
        Flag_ReadingWindowFontSize = 0x200
    };

public:
    IMECandidateListStyle() : Flags(0) {}
    void SetTextColor(unsigned long textColor) {
        Flags |= 1;
        TextColor = textColor;
    }
    unsigned long GetTextColor() const {
        if ((Flags & 1) != 0)
            return TextColor;
        return 0;
    }
    void ClearTextColor();
    bool HasTextColor() const { return Flags & 1; }
    void SetBackgroundColor(unsigned long backgroundColor) {
        Flags |= 2;
        BackgroundColor = backgroundColor;
    }
    unsigned long GetBackgroundColor() const { return HasBackgroundColor() ? BackgroundColor : 0; }
    void ClearBackgroundColor();
    bool HasBackgroundColor() const { return (Flags >> 1) & 1; }
    void SetIndexBackgroundColor(unsigned long indexBackgroundColor) {
        Flags |= 4;
        IndexBackgroundColor = indexBackgroundColor;
    }
    unsigned long GetIndexBackgroundColor() const { return HasIndexBackgroundColor() ? IndexBackgroundColor : 0; }
    void ClearIndexBackgroundColor();
    bool HasIndexBackgroundColor() const { return (Flags >> 2) & 1; }
    void SetSelectedTextColor(unsigned long selectedTextColor) {
        Flags |= 8;
        SelectedTextColor = selectedTextColor;
    }
    unsigned long GetSelectedTextColor() const { return HasSelectedTextColor() ? SelectedTextColor : 0; }
    void ClearSelectedTextColor();
    bool HasSelectedTextColor() const { return (Flags >> 3) & 1; }
    void SetSelectedBackgroundColor(unsigned long selectedBackgroundColor) {
        Flags |= 0x10;
        SelectedBackgroundColor = selectedBackgroundColor;
    }
    unsigned long GetSelectedBackgroundColor() const { return HasSelectedBackgroundColor() ? SelectedBackgroundColor : 0; }
    void ClearSelectedBackgroundColor();
    bool HasSelectedBackgroundColor() const { return (Flags >> 4) & 1; }
    void SetSelectedIndexBackgroundColor(unsigned long selectedIndexBackgroundColor) {
        Flags |= 0x20;
        SelectedIndexBackgroundColor = selectedIndexBackgroundColor;
    }
    unsigned long GetSelectedIndexBackgroundColor() const {
        return HasSelectedIndexBackgroundColor() ? SelectedIndexBackgroundColor : 0;
    }

    void ClearSelectedIndexBackgroundColor();
    bool HasSelectedIndexBackgroundColor() const { return (Flags >> 5) & 1; }
    void SetFontSize(unsigned int fontSize) {
        Flags |= 0x40;
        FontSize = fontSize;
    }
    unsigned int GetFontSize() const { return HasFontSize() ? FontSize : 0; }
    void ClearFontSize();
    bool HasFontSize() const { return (Flags >> 6) & 1; }
    void SetReadingWindowTextColor(unsigned int readingWindowTextColor) {
        ReadingWindowTextColor = readingWindowTextColor;
        Flags |= 0x80;
    }
    unsigned int GetReadingWindowTextColor() const { return HasReadingWindowTextColor() ? ReadingWindowTextColor : 0; }
    void ClearReadingWindowTextColor();
    bool HasReadingWindowTextColor() const { return (Flags >> 7) & 1; }
    void SetReadingWindowBackgroundColor(unsigned int readingWindowBackgroundColor) {
        ReadingWindowBackgroundColor = readingWindowBackgroundColor;
        Flags |= 0x100;
    }
    unsigned int GetReadingWindowBackgroundColor() const {
        return HasReadingWindowBackgroundColor() ? ReadingWindowBackgroundColor : 0;
    }

    void ClearReadingWindowBackgroundColor();
    bool HasReadingWindowBackgroundColor() const { return (Flags >> 8) & 1; }
    void SetReadingWindowFontSize(unsigned int readingWindowFontSize) {
        ReadingWindowFontSize = readingWindowFontSize;
        Flags |= 0x200;
    }
    unsigned int GetReadingWindowFontSize() const { return HasReadingWindowFontSize() ? ReadingWindowFontSize : 0; }
    void ClearReadingWindowFontSize();
    bool HasReadingWindowFontSize() const { return (Flags >> 9) & 1; }
private:
    unsigned long TextColor;  // 0x0
    unsigned long BackgroundColor;  // 0x4
    unsigned long IndexBackgroundColor;  // 0x8
    unsigned long SelectedTextColor;  // 0xc
    unsigned long SelectedBackgroundColor;  // 0x10
    unsigned long SelectedIndexBackgroundColor;  // 0x14
    unsigned long ReadingWindowTextColor;  // 0x18
    unsigned long ReadingWindowBackgroundColor;  // 0x1c
    unsigned int FontSize;  // 0x20
    unsigned int ReadingWindowFontSize;  // 0x24
    unsigned short Flags;  // 0x28
};

class IMEManagerBase : public Scaleform::GFx::State {
public:
    enum TextHighlightStyle {
        THS_CompositionSegment,
        THS_ClauseSegment,
        THS_ConvertedSegment,
        THS_PhraseLengthAdj,
        THS_LowConfSegment,
    };
    typedef Scaleform::Hash<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>, Scaleform::AllocatorGH<Scaleform::GFx::Movie *, 2>, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeHashF, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::Movie *, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeHashF> > > MovieASIMEManagerHashDef;
    virtual unsigned long Init(Scaleform::Log * plog, Scaleform::GFx::FileOpenerBase * pfileOpener, const char * xmlFileName, bool checkIMEExists) {
        bCheckIMEExists = checkIMEExists;
        return 1;
    }

    virtual void IMECommand(Scaleform::GFx::Movie *, const char *, const char *) { }
    virtual void ProcessIMEMessage(const Scaleform::GFx::FunctionHandler::Params &) { }
    virtual unsigned int HandleIMEEvent(Scaleform::GFx::Movie *, const Scaleform::GFx::IMEEvent &);
    virtual void ClearCandidateListPath() { }
    virtual bool SetConversionMode(const unsigned long convMode) { return false; }
    virtual const char * GetConversionMode() { return "UNKNOWN"; }
    virtual bool SetEnabled(bool) { return false; }
    virtual bool GetEnabled() { return false; }
    virtual const Scaleform::String GetInputLanguage() { return "UNKNOWN"; }
    virtual void BroadcastIMEConversion(const wchar_t * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastIMEConversion(pstr);
    }

    virtual void BroadcastSwitchLanguage(const char * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastSwitchLanguage(pstr);
    }

    virtual void BroadcastSetSupportedLanguages(const char * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastSetSupportedLanguages(pstr);
    }

    virtual void BroadcastSetSupportedIMEs(const char * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastSetSupportedIMEs(pstr);
    }

    virtual void BroadcastSetCurrentInputLanguage(const char * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastSetCurrentInputLanguage(pstr);
    }

    virtual void BroadcastSetIMEName(const char * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastSetIMEName(pstr);
    }

    virtual void BroadcastSetConversionStatus(const char * pstr) {
        if (pASIMEManager)
            pASIMEManager->BroadcastSetConversionStatus(pstr);
    }

    virtual void BroadcastRemoveStatusWindow() {
        if (pASIMEManager)
            pASIMEManager->BroadcastRemoveStatusWindow("");
    }

    virtual void BroadcastDisplayStatusWindow() {
        if (pASIMEManager)
            pASIMEManager->BroadcastDisplayStatusWindow("");
    }

    virtual void SendLangBarMessage(Scaleform::GFx::DisplayObject *, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &) { }
    virtual bool SetCompositionString(const char *) { return false; }
    virtual const wchar_t * GetCompositionString();
    virtual void OnShutdown() { }
    virtual void OnFinalize() { }
    virtual void OnCandidateListStyleChanged(const Scaleform::GFx::IMECandidateListStyle &) { }
    virtual void OnCandidateListLoaded(const char *) { }
    virtual void OnCandidateListStyleRequest(Scaleform::GFx::IMECandidateListStyle *) const;
    virtual void OnEnableIME(bool) { }
    virtual void SetActiveMovie(Scaleform::GFx::Movie *);
    virtual bool IsMovieActive(Scaleform::GFx::Movie *) const;
    virtual Scaleform::GFx::Movie * GetActiveMovie() const;
    virtual void ClearActiveMovie();
    virtual Scaleform::String GetWindowsVersion() { return "Unknown"; }
    IMEManagerBase();
    virtual ~IMEManagerBase();
    void SetLoader(Scaleform::GFx::Loader *);
    Scaleform::GFx::Loader * GetLoader() { return pLoader; }
    void ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite>);
    void SetIMEMoviePath(const char *);
    bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    Scaleform::GFx::ASIMEManager * GetASIMEManager() { return pASIMEManager; }
    void OnMouseDown(Scaleform::GFx::Movie *, int, Scaleform::GFx::InteractiveObject *);
    void OnMouseUp(Scaleform::GFx::Movie *, int, Scaleform::GFx::InteractiveObject *);
    Scaleform::GFx::InteractiveObject * HandleFocus(Scaleform::GFx::Movie * pmovie, Scaleform::GFx::InteractiveObject * poldFocusedItem, Scaleform::GFx::InteractiveObject * pnewFocusingItem, Scaleform::GFx::InteractiveObject * ptopMostItem) {
        return pASIMEManager ? pASIMEManager->HandleFocus(pmovie, poldFocusedItem, pnewFocusingItem, ptopMostItem) : pnewFocusingItem;
    }

    bool IsTextFieldFocused(Scaleform::GFx::InteractiveObject *) const { return false; }
    bool IsTextFieldFocused() const;
    void StartComposition();
    void FinalizeComposition(const wchar_t *, unsigned __int64);
    void ClearComposition();
    void ReleaseComposition();
    void SetCompositionText(const wchar_t *, unsigned __int64);
    void SetCompositionPosition();
    void SetCursorInComposition(unsigned __int64);
    void SetWideCursor(bool);
    void Reset() {
        pTextField = NULL;
        pMovie = NULL;
    }

    void GetMetrics(Scaleform::Render::Rect<float> *, Scaleform::Render::Rect<float> *, int);
    void HighlightText(unsigned __int64, unsigned __int64, Scaleform::GFx::IMEManagerBase::TextHighlightStyle, bool);
    void DoFinalize();
    bool SetCandidateListStyle(const Scaleform::GFx::IMECandidateListStyle &);
    bool GetCandidateListStyle(Scaleform::GFx::IMECandidateListStyle *) const;
    bool GetCandidateListErrorMsg(Scaleform::String *);
    bool IsCandidateListLoaded() { return pASIMEManager ? pASIMEManager->IsCandidateListLoaded() : false; }
    void EnableIME(bool);
    bool CheckCandListExists() { return bCheckIMEExists; }
private:
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager> pASIMEManager;  // 0x18
    Scaleform::GFx::Movie * pMovie;  // 0x20
    Scaleform::GFx::Loader * pLoader;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::TextField> pTextField;  // 0x30
    __int64 CursorPosition;  // 0x38
    Scaleform::String CandidateSwfPath;  // 0x40
    bool IMEDisabled;  // 0x48
    Scaleform::Hash<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>, Scaleform::AllocatorGH<Scaleform::GFx::Movie *, 2>, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeHashF, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::Movie *, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >, Scaleform::HashNode<Scaleform::GFx::Movie *, Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeHashF> > > MovieASIMEManagerHash;  // 0x50
protected:
    bool bCheckIMEExists;  // 0x58
public:
    Scaleform::Log * pLog;  // 0x60
};

}  // namespace GFx

}  // namespace Scaleform
