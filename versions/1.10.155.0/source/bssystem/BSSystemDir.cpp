#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"

BSSystemDir::BSSystemDir(const char *apcPath) {
    BSSystemFile::ErrorCode eDoOpen = DoOpen(apcPath);
    uiEntryPos = 0;
    eLastError = eDoOpen;
}

BSSystemDir::~BSSystemDir() {
    DoClose();
}

bool BSSystemDir::MakeEntireDirPath(const char *apPath) {
    return MakePartialDirPath(apPath, 0);
}
