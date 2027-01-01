#pragma once
#include <memory>
#include "bsaudio/bssoundhandle.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSGFxShaderFXTarget;
class UIMessage;

namespace SPECIALMenuEvent {

struct NameChangedEvent {
    NameChangedEvent(const char *apFullName, bool abCommitted) : pFullName(apFullName), bCommitted(abCommitted) {}
    const char *pFullName;
    bool bCommitted;
};

}  // namespace SPECIALMenuEvent

extern char g_pSPECIALMenuNameA[];

class SPECIALMenu : public GameMenuBase {
public:
    SPECIALMenu(const UIMessage &);
    virtual ~SPECIALMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    void SetPlayerName(const char *astrNewName);
    void SetVirtualKeyboardPendingEvt(bool abPending);
    bool GetVirtualKeyboardPendingEvt();
    static void VirtualKeyboardDone(void *apData, const char *apEnteredText);
    static void VirtualKeyboardUserCancelled(void *apData, const char *apEnteredText);
    void OnVirtualKeyboardCancel();
protected:
    void InitMenu(Scaleform::GFx::Value &arDataArray);
    void UpdateMenu();
    void PlayPerkSound(const char *astrSoundName);
    void StopPerkSound();
    void ConfirmReset();
    void TryAccept();
private:
    bool bVirtualKeyboardPendingEvt;
    Scaleform::GFx::Value DataArray;
    BSSoundHandle hPerkSound;
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundBrackets_mc;
};

namespace nsSPECIALMenu {

void ShowMenu();

}  // namespace nsSPECIALMenu
