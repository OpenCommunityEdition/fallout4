#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsdevicesenums.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/usereventdefines.h"
#include "bssystem/bsfixedstring.h"

class BSFixedStringCS;
class BSTArrayHeapAllocator;
class ControlMap;
class InputEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> {
public:
    struct UserEventMapping {
        UserEventMapping() :
            iInputKey(-1),
            byIndexInContext(0),
            bRemappable(false),
            bLinked(false),
            eUserEventGroupFlag(UserEvents::UEF_ALL) {
        }
        int QInputKey() const { return iInputKey; }
        BSFixedString EventID;  // 0x0
        int iInputKey;  // 0x8
        unsigned char byIndexInContext;  // 0xc
        bool bRemappable;  // 0xd
        bool bLinked;  // 0xe
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag;  // 0x10
    };
    struct InputContext {
        static const unsigned char _NumMappedDevicesCS;
        BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator> DeviceMappings[3];  // 0x0
    };
    struct LinkedMapping {
        BSFixedString strLinkedMappingName;  // 0x0
        UserEvents::INPUT_CONTEXT_ID eLinkedMappingContext;  // 0x8
        INPUT_DEVICE eDevice;  // 0xc
        UserEvents::INPUT_CONTEXT_ID eLinkFromContext;  // 0x10
        BSFixedString strLinkFromName;  // 0x18
    };
    ControlMap();
    ~ControlMap();
    void LoadControlMapFile();
    void SwitchGamepadBindings(PC_GAMEPAD_TYPE aGamePadToUse);
    bool RemapButton(const BSFixedString & aEventID, INPUT_DEVICE aeDevice, int aiButtonID);
    void SaveRemappings();
    void LoadRemappingsFromFile();
    void LoadRemappingsFromProfile(const unsigned char * apDataArrayA, unsigned int auiNumBytes);
    void ClearRemappings();
    void MapToUserEvent(InputEvent * apEvent);
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    void SetInputContext(UserEvents::INPUT_CONTEXT_ID aeContext, bool aPush);
    void SetIgnoreKeyboardMouse(bool abVal) { bIgnoreKeyboardMouse = abVal; }
    void SetIgnoreActivateDisabledEvents(bool);
    bool IsEventDefined(const BSFixedString & arSearchString);
    bool QTextEntryMode() const { return byTextEntryCount > 0; }
    void SetTextEntryMode(bool abAllow);
    bool GetButtonNameFromUserEvent(const BSFixedString & arUserEvent, const INPUT_DEVICE aeDevice, unsigned int aInputContextIdx, BSFixedStringCS & arButtonName);
    void RefreshLinkedMappings();
    unsigned char QNumMappedDevices() const { return 3; }
protected:
    void ClearControlMap();
    void ParseInputKey(const char * apcInputKeyString, BSTArray<int, BSTArrayHeapAllocator> & arInputKeyArray, INPUT_DEVICE aeDevice) const;
    void AddToLinkedMappings(BSTArray<int, BSTArrayHeapAllocator> & arInputKeyArray, const BSFixedString & arLinkedMappingName, UserEvents::INPUT_CONTEXT_ID aeLinkedMappingContext, INPUT_DEVICE aeDevice, const char * astrLinkFrom);
    bool IsValidUserEvent(const ControlMap::UserEventMapping & arMapping, INPUT_DEVICE aeDevice) const;
    bool GetMappingFromEventName(const BSFixedString & arEventName, UserEvents::INPUT_CONTEXT_ID aeContext, INPUT_DEVICE aeDevice, ControlMap::UserEventMapping & arOutMapping);
    unsigned short GetMappings(INPUT_DEVICE aeDevice, unsigned char * apDataArray, unsigned int auiNumBytes);
    void SetMappings(INPUT_DEVICE aeDevice, const unsigned char * apDataArray, unsigned int uiNumBytes);
    bool DoRemapButton(const BSFixedString & aEventID, INPUT_DEVICE aeDevice, int aiButtonID, BSFixedString & arNameMatch, int & arIDMatch);
    static bool MappingsNameEqualsFunc(const ControlMap::UserEventMapping & aItem1, const BSFixedString & aString2);
    static bool MappingsIndexEqualsFunc(const ControlMap::UserEventMapping & aItem1, unsigned char abyIndex);
    static int MappingsValueCompFunc(const ControlMap::UserEventMapping & aItem1, const ControlMap::UserEventMapping & aItem2);
    void DoPS3AcceptButtonSwap(int & arInputKey) const;
    void DoLoadControlMapFile(const char * strMappings);
    static const char c_cMaxActiveInputContexts;
    static const unsigned char CURRENT_VERSION;
    ControlMap::InputContext * pControlMapA[33];  // 0x8
    BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator> LinkedMappingsA;  // 0x110
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> ContextPriorityStack;  // 0x128
    unsigned char byTextEntryCount;  // 0x140
    bool bIgnoreKeyboardMouse;  // 0x141
    bool bIgnoreActivateDisabledEvents;  // 0x142
    PC_GAMEPAD_TYPE pcGamePadMapType;  // 0x144
};

#ifdef BETAVERSION
struct ContentStackEvent {
    ContentStackEvent(BSTArray<UserEvents::INPUT_CONTEXT_ID> &arStack);
    BSTArray<UserEvents::INPUT_CONTEXT_ID> *pContextPriorityStack;
};
#endif
