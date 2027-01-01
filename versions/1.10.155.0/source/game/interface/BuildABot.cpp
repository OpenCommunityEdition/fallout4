#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/interface/buildabot.h"
#include "game/interface/buildabot.local.h"
#include "shared/animation/bgssynchronizedanimationmanager.local.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BuildABot { extern bool bEnabled; }
namespace BuildABot { extern bool QueuedPreviewMod; }
namespace BuildABot { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hBuildRobot; }
namespace BuildABot { void QueuePreviewMod(const BGSMod::Attachment::Mod *, const BGSMod::Attachment::Mod *); }
namespace BuildABot { extern bool QueueRevertMod; }

namespace BuildABot {

ChangeRegistrationForTransformDelta::ChangeRegistrationForTransformDelta(Actor &arActor, bool abRegisterScene) : rActor(arActor),
                                                                         bRegisterScene(abRegisterScene) {}

void SetBuildRobot(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahBuildRobot) {
    hBuildRobot = ahBuildRobot;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot() {
    return hBuildRobot;
}

bool HasBuildRobot() {
    return hBuildRobot != BSUntypedPointerHandle<21, 5>::hNull;
}

bool QEnabled() {
    return bEnabled;
}

InputHandler::InputHandler() : fTimeDelta(0.0f), bMouseRotation(false) {}

InputHandler::~InputHandler() {}

SettingT<INISettingCollection> fBuildABotMouseRotationScalar("fBuildABotMouseRotationScalar:Interface", 0.1f);

void ShowOriginalMods() {}

bool QModPreviewQueued() {
    return QueuedPreviewMod;
}

void RevertMod() {
    QueuePreviewMod(0, 0);
    QueueRevertMod = true;
}

}  // namespace BuildABot
