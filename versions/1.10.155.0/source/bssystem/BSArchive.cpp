#include "bssystem/bsarchive.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);

void BSHash::MakeHashString(char *apString) {
    if (apString)
        BSsprintf(apString, 32, "%c%02X%c%c%08X", cFirst, cLength, cLast2, cLast, iCRC);
}

BSArchiveHeader::BSArchiveHeader() {
    uiHeaderSize = 36;
    uiTag = 4281154;
    uiDirectories = 0;
    uiFiles = 0;
    uiDirectoryNamesLength = 0;
    uiFileNamesLength = 0;
    usArchiveType = 0;
    uiVersion = 104;
}

bool BSDirectoryEntry::IsFileEntryInDirectory(BSFileEntry *apFileEntry) const {
    return apFileEntry >= pFiles && apFileEntry < &pFiles[uiFiles];
}
