#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsdevices/bsdevicesenums.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/pc/bspcorbisgamepaddevice.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"

extern const char OrbisGamepadString[271];

void BSPCOrbisGamepadDevice::Initialize() {
    NiMemStream kMemStream(OrbisGamepadString, 271);
    LoadButtonInfoFromStream(kMemStream);
    ControlMap::QInstance().SwitchGamepadBindings(PCPAD_ORBIS);
}

void BSPCOrbisGamepadDevice::ClearInputState() {
    memset(&PrevState, 0, 144);
    memset(&CurrState, 0, 144);
}
