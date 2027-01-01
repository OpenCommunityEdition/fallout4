#pragma once
#include "bsdevices/bsinterfacedevice.h"

class BSControllerDevice : public BSInterfaceDevice {
public:
    BSControllerDevice();
    virtual ~BSControllerDevice();
protected:
    unsigned int uiUserPort;  // 0x18
};
