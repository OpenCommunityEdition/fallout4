#pragma once
#include "bscore/bstsingleton.h"

namespace BSResource {

// The characters as they count in names of files: in lower case, and with one kind of slash.
class RemapTable : public BSTSingletonImplicit<RemapTable> {
public:
    RemapTable();
    ~RemapTable() {}

    const char *QTable() const { return TableA; }
    int RemapChar(int aiChar) const { return TableA[aiChar & 0xff]; }

private:
    char TableA[256];
};

// The name of a file without its folder: the CRC of the name, and the first four characters of the extension.
struct FileID {
public:
    FileID() : uiFile(0), uiExt(0) {}
    FileID(unsigned int auiFile, unsigned int auiExt);
    FileID(const char *__restrict aRhs);
    FileID(const FileID &aRhs) : uiFile(aRhs.uiFile), uiExt(aRhs.uiExt) {}

    const FileID &operator=(const FileID &aRhs) {
        uiFile = aRhs.uiFile;
        uiExt = aRhs.uiExt;
        return *this;
    }

    unsigned int QFile() const { return uiFile; }
    unsigned int QExt() const { return uiExt; }
    unsigned __int64 QFileAndExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }

    bool operator==(const FileID &aRhs) const { return QFileAndExt() == aRhs.QFileAndExt(); }
    bool operator!=(const FileID &aRhs) const { return !(*this == aRhs); }

protected:
    void SetFileAndExt(unsigned __int64 aulFileAndExt) {
        uiFile = static_cast<unsigned int>(aulFileAndExt);
        uiExt = static_cast<unsigned int>(aulFileAndExt >> 32);
    }

private:
    unsigned int uiFile;
    unsigned int uiExt;
#ifdef BETAVERSION
public:
    ~FileID();
#endif
};

// The name of a file with its folder.
struct ID : public FileID {
public:
    ID() : uiDir(0) {}
    ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt) : FileID(auiFile, auiExt), uiDir(auiDir) {}
    ID(const ID &aRhs) : FileID(aRhs), uiDir(aRhs.uiDir) {}
    ID(const char *__restrict aRhs);
    ID(const char *__restrict apDir, const char *__restrict apFile);
#ifdef BETAVERSION
    ~ID();
#endif

    const ID &operator=(const ID &aRhs) {
        uiDir = aRhs.uiDir;
        SetFileAndExt(aRhs.QFileAndExt());
        return *this;
    }

    bool operator==(const ID &aRhs) const { return (QFileAndExt() == aRhs.QFileAndExt()) & (uiDir == aRhs.uiDir); }
    bool operator!=(const ID &aRhs) const { return !(*this == aRhs); }

    unsigned int QDir() const { return uiDir; }
    bool QIsEmpty() const { return QFileAndExt() == 0 && uiDir == 0; }

    const ID &Set(const char *__restrict apPath) {
        GenerateFromPath(*this, apPath);
        return *this;
    }

private:
    static void GenerateFromPath(ID &aResult, const char *__restrict apPath);

    unsigned int uiDir;
};

inline bool operator<(const ID &aLhs, const ID &aRhs) {
    return (aLhs.QDir() < aRhs.QDir()) | ((aLhs.QDir() == aRhs.QDir()) & (aLhs.QFileAndExt() < aRhs.QFileAndExt()));
}

inline bool operator>(const ID &aLhs, const ID &aRhs) {
    return (aLhs.QDir() > aRhs.QDir()) | ((aLhs.QDir() == aRhs.QDir()) & (aLhs.QFileAndExt() > aRhs.QFileAndExt()));
}

inline bool operator<=(const ID &aLhs, const ID &aRhs) {
    return !(aLhs > aRhs);
}

}  // namespace BSResource
