#include "bsdevices/bsinputdefines.h"
#include "game/interface/menus/startmenu_inputmapping.local.h"

namespace nsStartMenu_InputMapping {

INPUT_DEVICE InputMappingCollector::QDevice() const {
    return eDevice;
}

bool RemapHandler::QInRemapMode() const {
    return spMoviePtr != 0;
}

}  // namespace nsStartMenu_InputMapping
