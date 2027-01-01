#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsdevices/bsdevicesenums.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/pc/bspcorbisgamepaddevice.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"

extern const char OrbisGamepadString[271];
const unsigned int STICK_CENTER = 0x80;
const unsigned int STICK_DEADZONE = 17;

unsigned int FilterRawStickValue(unsigned int auiRaw) {
    unsigned int uivalue = auiRaw;
    if (auiRaw >= STICK_CENTER - STICK_DEADZONE && auiRaw <= STICK_CENTER + STICK_DEADZONE)
        uivalue = STICK_CENTER;
    return uivalue;
}

void BSPCOrbisGamepadDevice::NormalizeThumbstickValue(int aiXHardware, int aiYHardware, float &arfXOut, float &arfYOut) const {
    float fValue = FLerp(-1.0f, 1.0f, 0.0f, 255.0f, aiXHardware);
    arfXOut = fValue > 1.0f ? 1.0f : fValue < -1.0f ? -1.0f : fValue;
    float fOtherValue = FLerp(-1.0f, 1.0f, 255.0f, 0.0f, aiYHardware);
    arfYOut = fOtherValue > 1.0f ? 1.0f : fOtherValue < -1.0f ? -1.0f : fOtherValue;
}

void BSPCOrbisGamepadDevice::Initialize() {
    NiMemStream kMemStream(OrbisGamepadString, 271);
    LoadButtonInfoFromStream(kMemStream);
    ControlMap::QInstance().SwitchGamepadBindings(PCPAD_ORBIS);
}

void BSPCOrbisGamepadDevice::ClearInputState() {
    memset(&PrevState, 0, 144);
    memset(&CurrState, 0, 144);
}
