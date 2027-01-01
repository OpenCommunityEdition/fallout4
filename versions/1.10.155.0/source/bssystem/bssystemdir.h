#pragma once
#include <windows.h>
#include "bssystem/bssystemfile.h"

class BSSystemDir;

class BSSystemDir {
    BSSystemDir(const BSSystemDir & apcPath);
    BSSystemDir();
public:
    BSSystemDir(const char * apcPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode QLastError() const;
    BSSystemFile::ErrorCode NextEntry(bool & abIsComplete);
    const char * QName() const;
    bool QRegular() const;
    bool QDirectory() const;
    bool GetInfo(BSSystemFile::Info & arInfo) const;
    static BSSystemFile::ErrorCode MakeDir(const char * apcPath);
    static bool MakePartialDirPath(const char * apPath, unsigned __int64 aStartLoc);
    static bool MakeEntireDirPath(const char * apPath);
    static char QSeparator();
private:
    const BSSystemDir & operator=(const BSSystemDir &);
    BSSystemFile::ErrorCode DoOpen(const char * apcPath);
    BSSystemFile::ErrorCode DoClose();
    static const char cSep;
    char DirPath_[260];  // 0x0
    void * Handle_;  // 0x108
    _WIN32_FIND_DATAA FindData_;  // 0x110
    bool bFirstFile;  // 0x250
    BSSystemFile::ErrorCode eLastError;  // 0x254
    unsigned __int64 uiEntryPos;  // 0x258
};
