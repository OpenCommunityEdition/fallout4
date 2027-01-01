#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"

extern const char ControlMapString[7835];

SettingT<INISettingCollection> sControlsRemapFile("sControlsRemapFile", "ControlMap_Custom.txt");

void ControlMap::LoadControlMapFile() {
    DoLoadControlMapFile(ControlMapString);
}

void ControlMap::LoadRemappingsFromProfile(const unsigned char *apDataArrayA, unsigned int auiNumBytes) {}

void ControlMap::DoPS3AcceptButtonSwap(int &arInputKey) const {}

void ControlMap::ClearRemappings() {
    DoLoadControlMapFile(ControlMapString);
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

void ControlMap::SetTextEntryMode(bool abAllow) {
    if (abAllow)
        ++byTextEntryCount;
    else if (byTextEntryCount != 0)
        --byTextEntryCount;
}
