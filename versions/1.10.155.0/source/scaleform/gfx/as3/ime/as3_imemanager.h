#pragma once
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class Log; class String; }
namespace Scaleform { namespace GFx { class IMECandidateListStyle; class InteractiveObject; class Movie; class Sprite; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class IMEManager : public Scaleform::GFx::ASIMEManager {
public:
    virtual unsigned long Init(Scaleform::Log *) { return 1; }
    virtual bool SetCompositionString(const char *) { return false; }
    virtual bool IsCandidateList(const char *) { return false; }
    virtual bool IsStatusWindow(const char *) { return false; }
    virtual bool IsLangBar(const char *) { return false; }
    virtual void OnShutdown() {}
    virtual Scaleform::GFx::InteractiveObject * HandleFocus(Scaleform::GFx::Movie *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *);
    void OnMouseDown(Scaleform::GFx::Movie *, int, Scaleform::GFx::InteractiveObject *);
    void OnMouseUp(Scaleform::GFx::Movie *, int, Scaleform::GFx::InteractiveObject *);
    IMEManager();
    virtual ~IMEManager();
    virtual void ShutDown();
    void Reset();
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    bool IsTextFieldFocused(Scaleform::GFx::InteractiveObject *) const;
    virtual bool IsTextFieldFocused() const;
    virtual bool IsCandidateListLoaded() const;
    bool SetCandidateListStyle(const Scaleform::GFx::IMECandidateListStyle &);
    Scaleform::GFx::Sprite * GetCandidateListSprite();
    virtual void SetIMEMoviePath(const char *);
    bool GetIMEMoviePath(Scaleform::String &);
    virtual void ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite>);
    virtual void SetActiveMovie(Scaleform::GFx::Movie * pmovie) { pMovie = pmovie; }
    void ShowUnsupportedIMEWindows(unsigned int);
    unsigned int GetUnsupportedIMEWindowsFlag();
    virtual void BroadcastIMEConversion(const wchar_t *);
    virtual void BroadcastSwitchLanguage(const char *);
    virtual void BroadcastSetSupportedLanguages(const char *);
    virtual void BroadcastSetSupportedIMEs(const char *);
    virtual void BroadcastSetCurrentInputLanguage(const char *);
    virtual void BroadcastSetIMEName(const char *);
    virtual void BroadcastSetConversionStatus(const char *);
    virtual void BroadcastRemoveStatusWindow(const char *);
    virtual void BroadcastDisplayStatusWindow(const char *);
    virtual bool AcquireCandidateList();
    bool AcquireStatusWindowMovie();
    bool AcquireLanguageBarMovie();
    bool GetCandidateListErrorMsg(Scaleform::String *);
    bool GetCandidateListStyle(Scaleform::GFx::IMECandidateListStyle *) const;
    virtual void OnOpenCandidateList();
    virtual void IMECommand(Scaleform::GFx::Movie *, const char *, const char *) {}
private:
    void DispatchEvent(const char *, const char *, const char *);
public:
    unsigned int UnsupportedIMEWindowsFlag;  // 0xa0
    Scaleform::Log * pLog;  // 0xa8
    long CandidateListState;  // 0xb0
    Scaleform::GFx::Value CandListVal;  // 0xb8
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler> pCustomFunc;  // 0xd8
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
