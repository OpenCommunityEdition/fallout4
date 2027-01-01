#include <iosfwd>
#include <stdio.h>
#include <xmemory0>
#include <xstring>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"

extern const char ControlMapString[7835];

SettingT<INISettingCollection> sControlsRemapFile("sControlsRemapFile", "ControlMap_Custom.txt");

namespace nsControlMap {

BSReadWriteLock ContextArrayLock;

}  // namespace nsControlMap

ControlMap::~ControlMap() {
    ClearControlMap();
}

void ControlMap::LoadControlMapFile() {
    DoLoadControlMapFile(ControlMapString);
}

unsigned short ControlMap::GetMappings(INPUT_DEVICE aeDevice, unsigned char *apDataArray, unsigned int auiNumBytes) {
    *apDataArray = 5;
    unsigned short uicurrByteIndex = 3;
    for (UserEventMapping &it : pControlMapA[0]->DeviceMappings[aeDevice]) {
        if (uicurrByteIndex >= auiNumBytes)
            break;
        if (it.bRemappable) {
            apDataArray[uicurrByteIndex++] = it.byIndexInContext;
            apDataArray[uicurrByteIndex++] = it.iInputKey >> 24 & 0xFF;
            apDataArray[uicurrByteIndex++] = it.iInputKey >> 16 & 0xFF;
            apDataArray[uicurrByteIndex++] = it.iInputKey >> 8 & 0xFF;
            apDataArray[uicurrByteIndex++] = it.iInputKey & 0xFF;
        }
    }
    apDataArray[2] = uicurrByteIndex & 0xFF;
    apDataArray[1] = uicurrByteIndex >> 8 & 0xF0;
    return uicurrByteIndex;
}

void ControlMap::LoadRemappingsFromProfile(const unsigned char *apDataArrayA, unsigned int auiNumBytes) {}

void ControlMap::ParseInputKey(const char *apcInputKeyString, BSTArray<int> &arInputKeyArray, INPUT_DEVICE aeDevice) const {
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > parseString(apcInputKeyString);
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > inputKeyEntry;
    while (!parseString.empty()) {
        unsigned __int64 ORindex = parseString.find(',');
        int inewKey = 255;
        inputKeyEntry = parseString.substr(0, ORindex);
        if (ORindex != 0xffffffffffffffff)
            parseString = parseString.substr(ORindex + 1);
        else
            parseString.clear();
        sscanf_s(inputKeyEntry.c_str(), "%x", &inewKey);
        arInputKeyArray.Add(inewKey);
    }
}

void ControlMap::DoPS3AcceptButtonSwap(int &arInputKey) const {}

void ControlMap::ClearRemappings() {
    DoLoadControlMapFile(ControlMapString);
}

bool ControlMap::RemapButton(const BSFixedString &aEventID, INPUT_DEVICE aeDevice, int aiButtonID) {
    BSFixedString nameMatch;
    int iIDMatch = 255;
    bool bsuccess;
    if (static_cast<unsigned int>(aeDevice) > 1) {
        bsuccess = DoRemapButton(aEventID, aeDevice, aiButtonID, nameMatch, iIDMatch);
    } else {
        unsigned int other = !aeDevice;
        bsuccess = DoRemapButton(aEventID, aeDevice, aiButtonID, nameMatch, iIDMatch);
        if (bsuccess) {
            DoRemapButton(aEventID, static_cast<INPUT_DEVICE>(other), 255, nameMatch, iIDMatch);
            if (nameMatch.QLength() && iIDMatch != 255)
                DoRemapButton(nameMatch, static_cast<INPUT_DEVICE>(other), iIDMatch, nameMatch, iIDMatch);
        }
    }
    return bsuccess;
}

bool ControlMap::IsValidUserEvent(const ControlMap::UserEventMapping &arMapping, INPUT_DEVICE aeDevice) const {
    if (arMapping.EventID == UserEvents::QCursor())
        return BSInputEnableManager::QInstance().OtherEventEnabled(512);
    UserEvents::USER_EVENT_FLAG eUserEventGroupFlag = arMapping.eUserEventGroupFlag;
    bool bresult = (eUserEventGroupFlag & 0x10) == eUserEventGroupFlag ? true : bIgnoreActivateDisabledEvents
        && eUserEventGroupFlag & 4 ? false : bIgnoreKeyboardMouse
        && static_cast<unsigned int>(aeDevice) <= 1 ? eUserEventGroupFlag == UserEvents::UEF_ALL : (byTextEntryCount <= 0 || aeDevice)
        && (eUserEventGroupFlag == UserEvents::UEF_ALL || BSInputEnableManager::QInstance().UserEventEnabled(eUserEventGroupFlag));
    return bresult;
}

void ControlMap::SetInputContext(UserEvents::INPUT_CONTEXT_ID aeContext, bool aPush) {
    if (aPush)
        PushInputContext(aeContext);
    else
        PopInputContext(aeContext);
}

bool ControlMap::MappingsNameEqualsFunc(const ControlMap::UserEventMapping &aItem1, const BSFixedString &aString2) {
    return aItem1.EventID == aString2;
}

bool ControlMap::MappingsIndexEqualsFunc(const ControlMap::UserEventMapping &aItem1, unsigned char abyIndex) {
    return aItem1.byIndexInContext == abyIndex;
}

int ControlMap::MappingsValueCompFunc(const ControlMap::UserEventMapping &aItem1, const ControlMap::UserEventMapping &aItem2) {
    int ireturn = 0;
    if (aItem1.iInputKey < aItem2.iInputKey) {
        ireturn = -1;
    } else if (aItem1.iInputKey > aItem2.iInputKey)
        ireturn = 1;
    return ireturn;
}

bool ControlMap::GetMappingFromEventName(const BSFixedString &arEventName, UserEvents::INPUT_CONTEXT_ID aeContext,
    INPUT_DEVICE aeDevice, ControlMap::UserEventMapping &arOutMapping) {
    InputContext *pcontext = pControlMapA[aeContext];
    if (pcontext) {
        for (UserEventMapping &item : pcontext->DeviceMappings[aeDevice]) {
            if (item.EventID == arEventName) {
                arOutMapping = item;
                return true;
            }
        }
    }
    return false;
}

void ControlMap::SetTextEntryMode(bool abAllow) {
    if (abAllow)
        ++byTextEntryCount;
    else if (byTextEntryCount != 0)
        --byTextEntryCount;
}
