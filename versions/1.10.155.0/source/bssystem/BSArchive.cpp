#include "bssystem/bsarchive.h"

int BSsprintf(char * apDest, unsigned __int64 auiSize, const char * apFormat, ...);

void BSHash::MakeHashString(char *apString) {
    if (apString) {
        unsigned char uiValue = cLast;
        unsigned int uiValue2 = iCRC;
        unsigned char uiValue3 = cLast2;
        unsigned char uiValue4 = cLength;
        unsigned char uiValue5 = cFirst;
        BSsprintf(apString, 32, "%c%02X%c%c%08X", static_cast<unsigned int>(uiValue5), static_cast<unsigned int>(uiValue4),
            static_cast<unsigned int>(uiValue3), static_cast<unsigned int>(uiValue), uiValue2);
    }
}

bool BSDirectoryEntry::IsFileEntryInDirectory(BSFileEntry *apFileEntry) const {
    return apFileEntry >= pFiles && apFileEntry < &pFiles[uiFiles];
}
