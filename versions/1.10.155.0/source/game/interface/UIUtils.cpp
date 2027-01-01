#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/controlmap.h"
#include "bsmenu/idebugtext.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/interface/uiutils.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/ai/actorvalue.h"

namespace { extern const ActorValueInfo *pSPECIAL_ActorValues[7]; }
namespace UIUtils { extern NiAVObject *pScreenTarget; }

namespace UIUtils {

void ShowTrainingMenu(Actor *apTrainer) {}

bool GetButtonFromUserEvent(const BSFixedString &arEventName, BSFixedStringCS &arOutButtonName, unsigned int aInputContextIdx) {
    if (BSInputDeviceManager::QInstance().QUsingGamepad())
        ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_GAMEPAD, aInputContextIdx, arOutButtonName);
    else if (!ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_KEYBOARD, aInputContextIdx, arOutButtonName))
        ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_MOUSE, aInputContextIdx, arOutButtonName);
    return arOutButtonName.QLength() != 0;
}

void GetAllButtonsForUserEvent(const BSFixedString &arEventName, BSFixedStringCS &arOutPCKey, BSFixedStringCS &arOutGamepadButton) {
    if (!ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_KEYBOARD, 0xFFFFFFFF, arOutPCKey))
        ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_MOUSE, 0xFFFFFFFF, arOutPCKey);
    ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_GAMEPAD, 0xFFFFFFFF, arOutGamepadButton);
}

const ActorValueInfo &GetSPECIALActorValueInfo(unsigned int auiIndex) {
    return *pSPECIAL_ActorValues[auiIndex];
}

void SetScreenGeometry(NiAVObject *apMouseTarget) {
    pScreenTarget = apMouseTarget;
}

void DisplayMouseScreenPos(IDebugText *apDebugText) {}

}  // namespace UIUtils

UpdateHPGainFunctor::UpdateHPGainFunctor() : fHPGain(0.0f) {}

float UpdateHPGainFunctor::QHPGain() const {
    return fHPGain;
}
