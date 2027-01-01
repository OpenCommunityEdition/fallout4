#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystemutilities/bssystemutilitiesstrings.h"

BSSystemUtilitiesStrings::~BSSystemUtilitiesStrings() {}

void BSSystemUtilitiesStrings::Initialize() {
    Destroy();
}

void BSSystemUtilitiesStrings::Destroy() {
    for (unsigned int i = 0; i < 16; ++i) {
        char *item = pcStrings[i];
        if (item) {
            delete[] item;
            pcStrings[i] = 0;
        }
    }
}

void BSSystemUtilitiesStrings::SetString(BSSystemUtilitiesStrings::STRING aeType, const char *apcString) {
    char *old = pcStrings[aeType];
    if (old) {
        delete[] old;
        pcStrings[aeType] = 0;
    }
    if (apcString) {
        unsigned __int64 isize = BSstrlen(apcString) + 1;
        pcStrings[aeType] = new char[isize];
        BSmemset(pcStrings[aeType], 0, isize);
        BSstrcpy(pcStrings[aeType], isize, apcString);
    }
}
