#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsdevices/pc/bspcorbisgamepaddevice.h"

void BSPCOrbisGamepadDevice::ClearInputState() {
    memset(&PrevState, 0, 144);
    memset(&CurrState, 0, 144);
}
