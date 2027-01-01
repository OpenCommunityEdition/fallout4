#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/imenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/startmenu_inputmapping.local.h"
#include "game/interface/menus/startmenubase.h"
#include "scaleform/gfx/gfx_player.h"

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

void StartMenuBase::SendInputMappings(Scaleform::GFx::Value &arEntryList) {
    nsStartMenu_InputMapping::DoSendInputMappings(*pUIMovie, arEntryList);
}
