#pragma once
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bssystem/bssystemfile.h"
#include <string.h>

class BSSystemDir;

class BSSystemDir {
    BSSystemDir(const BSSystemDir &apcPath);
    BSSystemDir();
public:
    BSSystemDir(const char *apcPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode QLastError() const { return eLastError; }
    BSSystemFile::ErrorCode NextEntry(bool &abIsComplete);
    const char *QName() const { return FindData_.cFileName; }
    bool QRegular() const { return (FindData_.dwFileAttributes & 0x2A0) != 0; }
    bool QDirectory() const { return (FindData_.dwFileAttributes >> 4) & 1; }
    bool GetInfo(BSSystemFile::Info &arInfo) const;

    // Calls the functor with the path of each file in a directory until it returns Stop.
    template <class Functor>
    static BSContainer::ForEachResult ForEachFile(const char *apPath, const Functor &aFunctor, bool abRecurse);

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

// Declared here because filepathutilities.cpp has no header of its own.
namespace FilePathUtilities {
bool Join(const char *apPath, const char *apFile, BSStaticStringT<260> &arResult);
}

template <class Functor>
BSContainer::ForEachResult BSSystemDir::ForEachFile(const char *apPath, const Functor &aFunctor, bool abRecurse) {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSSystemDir dir(apPath);
    if (dir.QLastError() == BSSystemFile::EC_NONE) {
        bool bComplete = false;
        while (!bComplete && dir.QLastError() == BSSystemFile::EC_NONE && eResult == BSContainer::Continue) {
            if (dir.NextEntry(bComplete) != BSSystemFile::EC_NONE || bComplete)
                continue;
            if (dir.QDirectory() && abRecurse) {
                if (_stricmp(dir.QName(), ".") && _stricmp(dir.QName(), "..")) {
                    BSStaticStringT<260> path;
                    FilePathUtilities::Join(apPath, dir.QName(), path);
                    eResult = ForEachFile(path.QString(), aFunctor, true);
                }
            } else if (dir.QRegular()) {
                char cPath[260];
                BSsprintf(cPath, sizeof(cPath), "%s/%s", apPath, dir.QName());
                eResult = aFunctor(cPath);
            }
        }
    }
    return eResult;
}
