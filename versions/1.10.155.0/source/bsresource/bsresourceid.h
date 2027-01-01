#pragma once
#include "bscore/bstsingleton.h"

namespace BSResource { class RemapTable; struct FileID; struct ID; }

namespace BSResource {

class RemapTable : public BSTSingletonImplicit<BSResource::RemapTable> {
public:
    RemapTable();
    ~RemapTable();
    const char * QTable() const;
    int RemapChar(int aiChar) const;
private:
    char TableA[256];  // 0x0
};

struct FileID {
    FileID(const char * aRhs);
    FileID(const BSResource::FileID & aRhs);
    FileID(unsigned int auiFile, unsigned int auiExt);
    FileID();
    const BSResource::FileID & operator=(const BSResource::FileID & aRhs);
    unsigned int QFile() const;
    unsigned int QExt() const;
    unsigned __int64 QFileAndExt() const;
    bool operator==(const BSResource::FileID &) const;
    bool operator!=(const BSResource::FileID &) const;
protected:
    void SetFileAndExt(unsigned __int64 aulFileAndExt);
private:
    unsigned int uiFile;  // 0x0
    unsigned int uiExt;  // 0x4
};

struct ID : public BSResource::FileID {
    ID(const char * apDir, const char * apFile);
    ID(const char * aRhs);
    ID(const BSResource::ID & aRhs);
    ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt);
    ID();
    const BSResource::ID & operator=(const BSResource::ID & aRhs);
    bool operator==(const BSResource::ID & aRhs) const;
    bool operator!=(const BSResource::ID & aRhs) const;
    unsigned int QDir() const;
    bool QIsEmpty() const;
    const BSResource::ID & Set(const char * apPath);
private:
    static void GenerateFromPath(BSResource::ID & aResult, const char * apPath);
    unsigned int uiDir;  // 0x8
};

}  // namespace BSResource
