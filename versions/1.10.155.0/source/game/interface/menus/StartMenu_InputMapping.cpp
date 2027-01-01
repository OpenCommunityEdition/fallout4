#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/startmenu_inputmapping.local.h"
#include "game/interface/menus/startmenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

extern SettingT<INISettingCollection> bInvertMovementThumbstick;
namespace nsStartMenu_InputMapping { void DoSendInputMappings(Scaleform::GFx::Movie &, Scaleform::GFx::Value &); }

namespace nsStartMenu_InputMapping {

InputMappingCollector::InputMappingCollector(Scaleform::GFx::Movie &arMovie, INPUT_DEVICE aeDevice, Scaleform::GFx::Value &arEntryList,
                                             bool abUsePCKey) : rMovie(arMovie), eDevice(aeDevice), rEntryList(arEntryList),
                                             bUsePCKey(abUsePCKey) {}

INPUT_DEVICE InputMappingCollector::QDevice() const {
    return eDevice;
}

RemapHandler::RemapHandler() : strRemapEventName(0) {}

bool RemapHandler::QInRemapMode() const {
    return spMoviePtr != 0;
}

}  // namespace nsStartMenu_InputMapping

void nsStartMenu_InputMapping::RemapHandler::StopRemapMode() {
    if (spMoviePtr) {
        EntryList.SetUndefined();
        MenuObj.SetUndefined();
        spMoviePtr = 0;
    }
}

void StartMenuBase::SendInputMappings(Scaleform::GFx::Value &arEntryList) {
    nsStartMenu_InputMapping::DoSendInputMappings(*pUIMovie, arEntryList);
}

void StartMenuBase::ResetControlsToDefaults() {
    ControlMap::QInstance().ClearRemappings();
    if (bInvertMovementThumbstick.uValue.b)
        ControlMap::QInstance().RemapButton(UserEvents::QMove(), ID_GAMEPAD, 12);
    bControlsChanged = true;
}
