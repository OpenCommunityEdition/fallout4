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
    NameChangedEvent(const char * apFullName, bool abCommitted);
    const char * pFullName;  // 0x0
    bool bCommitted;  // 0x8
};

}  // namespace SPECIALMenuEvent

class SPECIALMenu : public GameMenuBase {
public:
    SPECIALMenu(const UIMessage &);
    virtual ~SPECIALMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool OnButtonEventRelease(const BSFixedString & arEventName);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    void SetPlayerName(const char * astrNewName);
    void SetVirtualKeyboardPendingEvt(bool abPending);
    bool GetVirtualKeyboardPendingEvt();
    static void VirtualKeyboardDone(void * apData, const char * apEnteredText);
    static void VirtualKeyboardUserCancelled(void * apData, const char * apEnteredText);
    void OnVirtualKeyboardCancel();
protected:
    void InitMenu(Scaleform::GFx::Value & arDataArray);
    void UpdateMenu();
    void PlayPerkSound(const char * astrSoundName);
    void StopPerkSound();
    void ConfirmReset();
    void TryAccept();
private:
    bool bVirtualKeyboardPendingEvt;  // 0xe0
    Scaleform::GFx::Value DataArray;  // 0xe8
    BSSoundHandle hPerkSound;  // 0x108
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBackgroundBrackets_mc;  // 0x110
};
