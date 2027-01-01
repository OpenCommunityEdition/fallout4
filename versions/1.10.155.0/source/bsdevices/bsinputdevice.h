#pragma once
#include "bscore/bsthashmap.h"
#include "bsdevices/bsinputdefines.h"
#include "bssystem/bsfixedstring.h"

class NiBinaryStream;
template <class T, class U> struct BSTDefaultScatterTable;

class BSInputDevice {
public:
    struct InputButton {
        InputButton() : fHeldDownSecs(0.0f), uiKeyCode(0) {}
        BSFixedStringCS strName;  // 0x0
        float fHeldDownSecs;  // 0x8
        unsigned int uiKeyCode;  // 0xc
    };
    struct InputButtonClearFunctor {
        void operator()(unsigned int auiValue, BSInputDevice::InputButton *apInputButton) { delete apInputButton; }
    };
    virtual void Initialize() = 0;
    virtual void Poll(float) = 0;
    virtual void Shutdown() = 0;
    virtual bool IsConnected() const { return true; }
    virtual ~BSInputDevice();
    virtual void ClearInputState() = 0;
    bool GetButtonNameFromID(int aiButtonID, BSFixedStringCS & aOutName) const;
    unsigned int GetButtonIDFromName(const BSFixedStringCS & arButtonName) const;
    bool GetKeyCodeFromID(int aiButtonID, unsigned int & auiOutCode) const;
    BSInputDevice() : eDeviceType(ID_NONE), _DeviceID(0) {}
    INPUT_DEVICE QDeviceType() const;
    int QID() const;
protected:
    bool LoadButtonInfoFromStream(NiBinaryStream & arStream);
    bool LoadButtonInfoFromFile(const char * apFilenameA);
    void ParseFileLine(const char * apLineA, unsigned int auiFileLine);
    void ClearButtonMap();
    void CreateButtonEvent(int aiButtonID, float afDelta, float abPrevPressed, float abCurrPressed);
    void CreateButtonEvent(int aiButtonID, float afDelta, bool abPrevPressed, bool abCurrPressed);
    INPUT_DEVICE eDeviceType;  // 0x8
    int _DeviceID;  // 0xc
    BSTHashMap<unsigned int, BSInputDevice::InputButton *, BSTDefaultScatterTable> DeviceButtons;  // 0x10
    BSTHashMap<BSFixedStringCS, unsigned int, BSTDefaultScatterTable> ButtonNameIDMap;  // 0x40
};
