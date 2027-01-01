#pragma once
#include "bsdevices/bsinputdefines.h"

class BSInputDevice;

class BSInputDeviceFactory {
public:
    static BSInputDevice * CreateInputDevice(INPUT_DEVICE aeDeviceID);
};
