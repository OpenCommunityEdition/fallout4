#pragma once
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx { class ASIMEManager; class DisplayObject; class IMEManagerBase; class InteractiveObject; class Movie; class Sprite; class TextField; }}

namespace Scaleform {

namespace GFx {

class ASIMEManager : public Scaleform::RefCountBase<Scaleform::GFx::ASIMEManager, 513> {
public:
    class IMEFuncHandler : public Scaleform::GFx::FunctionHandler {
    public:
        IMEFuncHandler(Scaleform::GFx::IMEManagerBase * pmanager) : pimeManager(pmanager) { }
        virtual void Call(const Scaleform::GFx::FunctionHandler::Params &);
        Scaleform::GFx::IMEManagerBase * pimeManager;  // 0x10
    };
    virtual void ShutDown() { pMovie = 0; }
    virtual void ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite> psprite) { }
    virtual void IMECommand(Scaleform::GFx::Movie *, const char *, const char *) {}
    virtual void BroadcastIMEConversion(const wchar_t *) {}
    virtual void BroadcastSwitchLanguage(const char *) {}
    virtual void BroadcastSetSupportedLanguages(const char *) {}
    virtual void BroadcastSetSupportedIMEs(const char *) {}
    virtual void BroadcastSetCurrentInputLanguage(const char *) {}
    virtual void BroadcastSetIMEName(const char *) {}
    virtual void BroadcastSetConversionStatus(const char *) {}
    virtual void BroadcastRemoveStatusWindow(const char *) {}
    virtual void BroadcastDisplayStatusWindow(const char *) {}
    virtual bool IsCandidateListLoaded() const { return false; }
    virtual bool IsTextFieldFocused() const { return false; }
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int) { return false; }
    virtual Scaleform::GFx::InteractiveObject * HandleFocus(Scaleform::GFx::Movie *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *) {
        return 0;
    }
    virtual void OnOpenCandidateList() { }
    virtual bool AcquireCandidateList() { return false; }
    virtual void SetIMEMoviePath(const char *) { }
    virtual void SetActiveMovie(Scaleform::GFx::Movie * pmovie) { pMovie = pmovie; }
    virtual void SetIMEManager(Scaleform::GFx::IMEManagerBase * value) { pimeManager = value; }
    ASIMEManager() {
        pMovie = NULL;
        pTextField = NULL;
        pLangContext2 = NULL;
        pStatusContext2 = NULL;
    }

    virtual ~ASIMEManager() { }
    bool IsTextFieldFocused(Scaleform::GFx::InteractiveObject *) const { return false; }
    void SetTextFieldPtr(Scaleform::GFx::TextField * ptextField) { pTextField = ptextField; }
    Scaleform::GFx::IMEManagerBase * GetIMEManager() { return pimeManager; }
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
