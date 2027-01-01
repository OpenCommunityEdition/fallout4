#include <windows.h>
#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long adwError);

BSSystemFile::ErrorCode BSSystemDir::MakeDir(const char *apcPath) {
    if (!CreateDirectoryA(apcPath, 0))
        return BSTranslateFileError(GetLastError());
    return BSSystemFile::EC_NONE;
}
