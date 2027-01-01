#pragma once
#include "bsdevices/bsdevice.h"

class BSStorageDevice : public BSDevice {
protected:
    virtual bool DoGetIsMounted();
public:
    BSStorageDevice();
    virtual ~BSStorageDevice();
    const char * QDevicePath();
    bool GetIsMounted();
    static const unsigned int MAX_STORAGE_DEVICE_DRIVE_PATH;
    static const unsigned int MAX_APP_DRIVE_PATH;
protected:
    char cDevicePath[32];  // 0x18
};
