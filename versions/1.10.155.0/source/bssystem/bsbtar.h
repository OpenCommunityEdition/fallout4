#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

class BSTArrayHeapAllocator;

namespace BTar {

class SourceFile {
public:
    SourceFile(const BSFixedString & aFileOnDisk, const BSFixedString & aTarName);
    SourceFile(const BSFixedString & aFileOnDisk);
    const BSFixedString & QFileOnDisk() const;
    const BSFixedString & QTarName() const;
private:
    BSFixedString FileOnDisk;  // 0x0
    BSFixedString TarName;  // 0x8
};

struct ArchiveInfo {
    struct FileInfo {
        FileInfo(const BSFixedString & aName, const unsigned __int64 aSize);
        BSFixedString Name;  // 0x0
        unsigned __int64 Size;  // 0x8
    };
    ArchiveInfo();
    BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator> Files;  // 0x0
    unsigned short Version;  // 0x18
};

enum Result {
    SUCCESS,
    BAD_HEADER,
    NO_FILES,
    CANT_READ,
    CANT_CREATE_DEST_DIR,
    CANT_CREATE_FILE,
    FILE_WRITE_FAIL,
};

}  // namespace BTar
