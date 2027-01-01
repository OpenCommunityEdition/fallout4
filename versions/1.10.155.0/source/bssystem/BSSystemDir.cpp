#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"

BSSystemDir::BSSystemDir(const char *apcPath) {
    BSSystemFile::ErrorCode eValue = DoOpen(apcPath);
    uiEntryPos = 0;
    eLastError = eValue;
}

BSSystemDir::~BSSystemDir() {
    DoClose();
}

bool BSSystemDir::MakeEntireDirPath(const char *apPath) {
    return MakePartialDirPath(apPath, 0);
}
