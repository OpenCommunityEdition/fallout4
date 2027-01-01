#pragma once
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/iuimessagedata.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace Scaleform { namespace GFx { class Event; }}

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), uiData(0) {}
    virtual ~BSUIMessageData();
    static void SendUIMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData);
    static void SendUIStringMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString & arFixedString);
    static void SendUIStringBoolMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString & arFixedString, bool abBoolData);
    static void SendUIStringUIntMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString & arFixedString, unsigned int auiData);
    static void SendUIStringFloatMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString & arFixedString, float afData);
    static void SendUIBoolMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag);
    static void SendUIPtrMessage(const BSFixedString & arMenuName, UI_MESSAGE_TYPE aeType, void * apData);
    BSStringT<char, -1, DynamicMemoryManagementPol> * pString;  // 0x18
    BSFixedString FixedString;  // 0x20
    union {
        unsigned int uiData;  // 0x28
        void * pData;  // 0x28
        float fData;  // 0x28
        bool bData;  // 0x28
    };
};

class BSUIScaleformData : public IUIMessageData {
public:
    BSUIScaleformData() : pScaleformEvent(0) {}
    static void SendUIScaleformEvent(const BSFixedString & arMenuName, Scaleform::GFx::Event * apEvent);
    Scaleform::GFx::Event * pScaleformEvent;  // 0x18
};
