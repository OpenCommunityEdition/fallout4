#include "bssystem/bssystemfile.h"

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long adwError) {
    switch (adwError) {
    case 0:
        return BSSystemFile::EC_NONE;
    case 2:
        return BSSystemFile::EC_NOT_EXIST;
    case 3:
        return BSSystemFile::EC_INVALID_PATH;
    case 19:
        return BSSystemFile::EC_NO_PERMISSION;
    case 183:
        return BSSystemFile::EC_ALREADY_EXISTS;
    default:
        return BSSystemFile::EC_FAILED;
    }
}

void BSAddTrailingSlash(char *apPath, unsigned int auiBufferLen) {
    int c = *apPath;
    if (c != 0) {
        int cp;
        do {
            ++apPath;
            cp = c;
            c = *apPath;
        } while (c != 0);
        if (cp == 92)
            return;
    }
    *apPath = '\\';
    apPath[1] = '\0';
}
