#pragma once

class BSDevice {
public:
    virtual ~BSDevice();
protected:
    virtual void Init();
    virtual void Update();
    virtual void CheckConnection(void *);
public:
    BSDevice();
    bool QConnected();
    unsigned int QVendorId();
    unsigned int QProductId();
protected:
    bool bConnected;  // 0x8
    unsigned int uiVendorId;  // 0xc
    unsigned int uiProductId;  // 0x10
};
