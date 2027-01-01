#pragma once
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "scaleform/gfx/gfx_player.h"

class HUDPerkVaultBoySwfDisplayEvent;
class ShowingPerkVaultBoyState;
namespace Scaleform { namespace GFx { class Value; }}

class HUDPerkVaultBoy : public HUDComponentBase {
public:
    HUDPerkVaultBoy(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDPerkVaultBoy();
private:
    virtual void UpdateDisplayObject();
    void onLastFrame(const Scaleform::GFx::FunctionHandler::Params & arParams);
    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;  // 0xf8
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;  // 0x110
    bool QueueUnloadSwfAfterFadeOut;  // 0x148
};
