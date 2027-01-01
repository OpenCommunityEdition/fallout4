#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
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
public:
    IMECandidateListStyle();
    void SetTextColor(unsigned long);
    unsigned long GetTextColor() const;
    void ClearTextColor();
    bool HasTextColor() const;
    void SetBackgroundColor(unsigned long);
    unsigned long GetBackgroundColor() const;
    void ClearBackgroundColor();
    bool HasBackgroundColor() const;
    void SetIndexBackgroundColor(unsigned long);
    unsigned long GetIndexBackgroundColor() const;
    void ClearIndexBackgroundColor();
    bool HasIndexBackgroundColor() const;
    void SetSelectedTextColor(unsigned long);
    unsigned long GetSelectedTextColor() const;
    void ClearSelectedTextColor();
    bool HasSelectedTextColor() const;
    void SetSelectedBackgroundColor(unsigned long);
    unsigned long GetSelectedBackgroundColor() const;
    void ClearSelectedBackgroundColor();
    bool HasSelectedBackgroundColor() const;
    void SetSelectedIndexBackgroundColor(unsigned long);
    unsigned long GetSelectedIndexBackgroundColor() const;
    void ClearSelectedIndexBackgroundColor();
    bool HasSelectedIndexBackgroundColor() const;
    void SetFontSize(unsigned int);
    unsigned int GetFontSize() const;
    void ClearFontSize();
    bool HasFontSize() const;
    void SetReadingWindowTextColor(unsigned int);
    unsigned int GetReadingWindowTextColor() const;
    void ClearReadingWindowTextColor();
    bool HasReadingWindowTextColor() const;
    void SetReadingWindowBackgroundColor(unsigned int);
    unsigned int GetReadingWindowBackgroundColor() const;
    void ClearReadingWindowBackgroundColor();
    bool HasReadingWindowBackgroundColor() const;
    void SetReadingWindowFontSize(unsigned int);
    unsigned int GetReadingWindowFontSize() const;
    void ClearReadingWindowFontSize();
    bool HasReadingWindowFontSize() const;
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
    virtual unsigned long Init(Scaleform::Log *, Scaleform::GFx::FileOpenerBase *, const char *, bool);
    virtual void IMECommand(Scaleform::GFx::Movie *, const char *, const char *);
    virtual void ProcessIMEMessage(const Scaleform::GFx::FunctionHandler::Params &);
    virtual unsigned int HandleIMEEvent(Scaleform::GFx::Movie *, const Scaleform::GFx::IMEEvent &);
    virtual void ClearCandidateListPath();
    virtual bool SetConversionMode(const unsigned long);
    virtual const char * GetConversionMode();
    virtual bool SetEnabled(bool);
    virtual bool GetEnabled();
    virtual const Scaleform::String GetInputLanguage();
    virtual void BroadcastIMEConversion(const wchar_t *);
    virtual void BroadcastSwitchLanguage(const char *);
    virtual void BroadcastSetSupportedLanguages(const char *);
    virtual void BroadcastSetSupportedIMEs(const char *);
    virtual void BroadcastSetCurrentInputLanguage(const char *);
    virtual void BroadcastSetIMEName(const char *);
    virtual void BroadcastSetConversionStatus(const char *);
    virtual void BroadcastRemoveStatusWindow();
    virtual void BroadcastDisplayStatusWindow();
    virtual void SendLangBarMessage(Scaleform::GFx::DisplayObject *, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    virtual bool SetCompositionString(const char *);
    virtual const wchar_t * GetCompositionString();
    virtual void OnShutdown();
    virtual void OnFinalize();
    virtual void OnCandidateListStyleChanged(const Scaleform::GFx::IMECandidateListStyle &);
    virtual void OnCandidateListLoaded(const char *);
    virtual void OnCandidateListStyleRequest(Scaleform::GFx::IMECandidateListStyle *) const;
    virtual void OnEnableIME(bool);
    virtual void SetActiveMovie(Scaleform::GFx::Movie *);
    virtual bool IsMovieActive(Scaleform::GFx::Movie *) const;
    virtual Scaleform::GFx::Movie * GetActiveMovie() const;
    virtual void ClearActiveMovie();
    virtual Scaleform::String GetWindowsVersion();
    IMEManagerBase();
    virtual ~IMEManagerBase();
    void SetLoader(Scaleform::GFx::Loader *);
    Scaleform::GFx::Loader * GetLoader();
    void ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite>);
    void SetIMEMoviePath(const char *);
    bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    Scaleform::GFx::ASIMEManager * GetASIMEManager();
    void OnMouseDown(Scaleform::GFx::Movie *, int, Scaleform::GFx::InteractiveObject *);
    void OnMouseUp(Scaleform::GFx::Movie *, int, Scaleform::GFx::InteractiveObject *);
    Scaleform::GFx::InteractiveObject * HandleFocus(Scaleform::GFx::Movie *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *);
    bool IsTextFieldFocused(Scaleform::GFx::InteractiveObject *) const;
    bool IsTextFieldFocused() const;
    void StartComposition();
    void FinalizeComposition(const wchar_t *, unsigned __int64);
    void ClearComposition();
    void ReleaseComposition();
    void SetCompositionText(const wchar_t *, unsigned __int64);
    void SetCompositionPosition();
    void SetCursorInComposition(unsigned __int64);
    void SetWideCursor(bool);
    void Reset();
    void GetMetrics(Scaleform::Render::Rect<float> *, Scaleform::Render::Rect<float> *, int);
    void HighlightText(unsigned __int64, unsigned __int64, Scaleform::GFx::IMEManagerBase::TextHighlightStyle, bool);
    void DoFinalize();
    bool SetCandidateListStyle(const Scaleform::GFx::IMECandidateListStyle &);
    bool GetCandidateListStyle(Scaleform::GFx::IMECandidateListStyle *) const;
    bool GetCandidateListErrorMsg(Scaleform::String *);
    bool IsCandidateListLoaded();
    void EnableIME(bool);
    bool CheckCandListExists();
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
