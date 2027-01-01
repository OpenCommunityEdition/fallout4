#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

class BSTArrayHeapAllocator;

namespace BTar {

class SourceFile {
public:
    SourceFile(const BSFixedString &aFileOnDisk, const BSFixedString &aTarName);
    SourceFile(const BSFixedString &aFileOnDisk);
    const BSFixedString &QFileOnDisk() const { return FileOnDisk; }
    const BSFixedString &QTarName() const { return TarName; }
private:
    BSFixedString FileOnDisk;
    BSFixedString TarName;
};

struct ArchiveInfo {
    struct FileInfo {
        FileInfo(const BSFixedString &aName, const unsigned __int64 aSize) : Name(aName), Size(aSize) {}
        BSFixedString Name;
        unsigned __int64 Size;
    };
    ArchiveInfo();
    BSTArray<FileInfo, BSTArrayHeapAllocator> Files;
    unsigned short Version;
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

}
