#pragma once

class BSDevices;
class BSDiscDrive;
class BSGamepad;
class BSKeyboard;
class BSMouse;
class BSUtilityDrive;

class BSDevices {
public:
    virtual ~BSDevices();
    virtual void Init() = 0;
    virtual void Terminate() = 0;
    virtual void Poll() = 0;
    virtual unsigned int QMaxUserPorts() = 0;
    virtual BSGamepad * QGamepad(unsigned int) = 0;
    virtual BSKeyboard * QKeyboard(unsigned int) = 0;
    virtual BSMouse * QMouse(unsigned int) = 0;
    virtual BSUtilityDrive * QUtilityDrive() = 0;
    virtual BSDiscDrive * QDiscDrive() = 0;
    static BSDevices & QInstance();
    const char * QAppDrivePath();
    const char * QDevHostPath();
    const char * QMemoryStickPath();
    const char * QUSBPath();
protected:
    BSDevices();
    char cAppDrivePath[1055];  // 0x8
    char cDevHostPath[32];  // 0x427
    char cMemoryStickPath[32];  // 0x447
    char cUSBPath[32];  // 0x467
};
