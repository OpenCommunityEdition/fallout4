#include "bsdevices/controlmap.h"
#include "bsmain/xinisetting.h"

extern const char ControlMapString[7835];

SettingT<INISettingCollection> sControlsRemapFile("sControlsRemapFile", "ControlMap_Custom.txt");

void ControlMap::LoadControlMapFile() {
    DoLoadControlMapFile(ControlMapString);
}

void ControlMap::LoadRemappingsFromProfile(const unsigned char *apDataArrayA, unsigned int auiNumBytes) {}
