#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsarchive.h"

void BSHash::MakeHashString(char *apString) {
    if (apString)
        BSsprintf(apString, 32, "%c%02X%c%c%08X", static_cast<unsigned int>(cFirst), static_cast<unsigned int>(cLength),
            static_cast<unsigned int>(cLast2), static_cast<unsigned int>(cLast), iCRC);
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
