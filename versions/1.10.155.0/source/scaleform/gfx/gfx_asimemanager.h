#pragma once
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx { class ASIMEManager; class DisplayObject; class IMEManagerBase; class InteractiveObject; class Movie; class Sprite; class TextField; }}

namespace Scaleform {

namespace GFx {

class ASIMEManager : public Scaleform::RefCountBase<Scaleform::GFx::ASIMEManager, 513> {
public:
    class IMEFuncHandler : public Scaleform::GFx::FunctionHandler {
    public:
        IMEFuncHandler(Scaleform::GFx::IMEManagerBase *);
        virtual void Call(const Scaleform::GFx::FunctionHandler::Params &);
        Scaleform::GFx::IMEManagerBase * pimeManager;  // 0x10
    };
    virtual void ShutDown();
    virtual void ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite>);
    virtual void IMECommand(Scaleform::GFx::Movie *, const char *, const char *);
    virtual void BroadcastIMEConversion(const wchar_t *);
    virtual void BroadcastSwitchLanguage(const char *);
    virtual void BroadcastSetSupportedLanguages(const char *);
    virtual void BroadcastSetSupportedIMEs(const char *);
    virtual void BroadcastSetCurrentInputLanguage(const char *);
    virtual void BroadcastSetIMEName(const char *);
    virtual void BroadcastSetConversionStatus(const char *);
    virtual void BroadcastRemoveStatusWindow(const char *);
    virtual void BroadcastDisplayStatusWindow(const char *);
    virtual bool IsCandidateListLoaded() const;
    virtual bool IsTextFieldFocused() const;
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    virtual Scaleform::GFx::InteractiveObject * HandleFocus(Scaleform::GFx::Movie *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *);
    virtual void OnOpenCandidateList();
    virtual bool AcquireCandidateList();
    virtual void SetIMEMoviePath(const char *);
    virtual void SetActiveMovie(Scaleform::GFx::Movie *);
    virtual void SetIMEManager(Scaleform::GFx::IMEManagerBase *);
    ASIMEManager();
    virtual ~ASIMEManager();
    bool IsTextFieldFocused(Scaleform::GFx::InteractiveObject *) const;
    void SetTextFieldPtr(Scaleform::GFx::TextField *);
    Scaleform::GFx::IMEManagerBase * GetIMEManager();
    Scaleform::String CandidateSwfPath;  // 0x10
    Scaleform::String CandidateSwfErrorMsg;  // 0x18
    Scaleform::GFx::Movie * pMovie;  // 0x20
    Scaleform::GFx::Value pLangContext;  // 0x28
    Scaleform::GFx::DisplayObject * pLangContext2;  // 0x48
    Scaleform::GFx::DisplayObject * pStatusContext2;  // 0x50
    Scaleform::GFx::Value pStatusContext;  // 0x58
    Scaleform::GFx::Movie * pMovieContext;  // 0x78
    Scaleform::GFx::TextField * pTextField;  // 0x80
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler> CustomFuncCandList;  // 0x88
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler> CustomFuncLanguageBar;  // 0x90
    Scaleform::GFx::IMEManagerBase * pimeManager;  // 0x98
};

}  // namespace GFx

}  // namespace Scaleform
