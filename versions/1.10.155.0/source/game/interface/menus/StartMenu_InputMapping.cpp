#include "bsdevices/bsinputdefines.h"
#include "game/interface/menus/startmenu_inputmapping.local.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsStartMenu_InputMapping {

InputMappingCollector::InputMappingCollector(Scaleform::GFx::Movie &arMovie, INPUT_DEVICE aeDevice, Scaleform::GFx::Value &arEntryList,
                                             bool abUsePCKey) : rMovie(arMovie), eDevice(aeDevice), rEntryList(arEntryList),
                                             bUsePCKey(abUsePCKey) {}

INPUT_DEVICE InputMappingCollector::QDevice() const {
    return eDevice;
}

bool RemapHandler::QInRemapMode() const {
    return spMoviePtr != 0;
}

}  // namespace nsStartMenu_InputMapping
