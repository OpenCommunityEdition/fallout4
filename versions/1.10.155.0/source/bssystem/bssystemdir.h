#pragma once
#include <windows.h>
#include "bssystem/bssystemfile.h"

class BSSystemDir;

class BSSystemDir {
    BSSystemDir(const BSSystemDir &apcPath);
    BSSystemDir();
public:
    BSSystemDir(const char *apcPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode QLastError() const { return eLastError; }
    BSSystemFile::ErrorCode NextEntry(bool &abIsComplete);
    const char *QName() const;
    bool QRegular() const { return (FindData_.dwFileAttributes & 0x2A0) != 0; }
    bool QDirectory() const { return (FindData_.dwFileAttributes >> 4) & 1; }
    bool GetInfo(BSSystemFile::Info &arInfo) const;
    static BSSystemFile::ErrorCode MakeDir(const char *apcPath);
    static bool MakePartialDirPath(const char *apPath, unsigned __int64 aStartLoc);
    static bool MakeEntireDirPath(const char *apPath);
    static char QSeparator() { return cSep; }
private:
    const BSSystemDir &operator=(const BSSystemDir &);
    BSSystemFile::ErrorCode DoOpen(const char *apcPath);
    BSSystemFile::ErrorCode DoClose();
    static const char cSep;
    char DirPath_[260];
    void *Handle_;
    _WIN32_FIND_DATAA FindData_;
    bool bFirstFile;
    BSSystemFile::ErrorCode eLastError;
    unsigned __int64 uiEntryPos;
};
