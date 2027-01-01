#pragma once
#include "bssystem/bssystemenums.h"

class BSDirectoryEntry;
class BSFileEntry;
class BSHash;

class BSHash {
public:
    enum HASHFILEEXTENSION {
        EXTENSION_UNKNOWN,
        EXTENSION_NIF,
        EXTENSION_KF,
        EXTENSION_DDS,
        EXTENSION_WAV,
        EXTENSION_ADP,
        EXTENSION_COUNT,
    };
    enum HASHPROCESS {
        HASH_FILENAME,
        HASH_DIRECTORY,
        HASH_NORMAL,
    };
    BSHash() {}
    BSHash(unsigned char, unsigned char, unsigned char, unsigned char, unsigned int);
    BSHash(const char *apString, HASHPROCESS aeProcess);
    void GetAll(unsigned char &, unsigned char &, unsigned char &, unsigned char &, unsigned int &);
    unsigned char Length() { return cLength; }
    unsigned char First() { return cFirst & 0x7F; }
    unsigned char Last();
    unsigned char Last2();
    unsigned int CRC() { return iCRC; }
    const unsigned __int64 &Hash() { return *reinterpret_cast<const unsigned __int64 *>(this); }
    // The extension of a file is in the highest bits of the characters, as one of HASHFILEEXTENSION.
    unsigned char ExtensionIndex() { return ((cFirst >> 5) & 4) + ((cLast >> 6) & 2) + (cLast2 >> 7); }
    int Compare(BSHash *arHash);
    int Compare(BSHash &arHash) { return Hash() < arHash.Hash() ? -1 : Hash() > arHash.Hash(); }
    int WildCardCompare(BSHash *arHash);
    int WildCardCompare(BSHash &arHash) {
        if (First() == '*')
            return ExtensionIndex() != arHash.ExtensionIndex();
        if (CRC() < arHash.CRC())
            return -1;
        if (CRC() > arHash.CRC())
            return 1;
        if (Length() != arHash.Length())
            return 1;
        return ExtensionIndex() != arHash.ExtensionIndex();
    }
    int operator==(BSHash &);
    static void Create(const char *apString, const char *apExtension, BSHash &arHash);
    static void MakeDirAndFile(const char *apString, BSHash &arDirHash, BSHash &arFileHash);
    void MakeHashString(char *apString);
protected:
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

enum ARCHIVE_TYPE_INDEX {
    ARCHIVE_TYPE_INDEX_MESHES,
    ARCHIVE_TYPE_INDEX_TEXTURES,
    ARCHIVE_TYPE_INDEX_MENUS,
    ARCHIVE_TYPE_INDEX_SOUNDS,
    ARCHIVE_TYPE_INDEX_VOICES,
    ARCHIVE_TYPE_INDEX_SHADERS,
    ARCHIVE_TYPE_INDEX_TREES,
    ARCHIVE_TYPE_INDEX_FONTS,
    ARCHIVE_TYPE_INDEX_MISC,
    ARCHIVE_TYPE_INDEX_COUNT,
};

class BSArchiveHeader {
public:
    class ArchiveFlag {
    public:
        ArchiveFlag() : uiFlag(0) {}

        unsigned int CheckFlag(unsigned int aiFlag) const { return uiFlag & aiFlag; }
        void SetFlag(unsigned int aiFlag, bool abTF) {
            if (abTF)
                uiFlag |= aiFlag;
            else
                uiFlag &= ~aiFlag;
        }

    protected:
        unsigned int uiFlag;
    };
    BSArchiveHeader();
    static unsigned int CurrentVersion() { return 104; }
    bool CheckTag(unsigned int aTag) const { return uiTag == aTag; }
    bool CheckVersion() const { return uiVersion <= 104; }
    unsigned int CheckFlag(unsigned int aiFlag) const { return oFlags.CheckFlag(aiFlag); }
    void SetFlag(unsigned int aiFlag, bool abTF) { oFlags.SetFlag(aiFlag, abTF); }
    unsigned int Version() const { return uiVersion; }
    unsigned int QHeaderSize() const;
    unsigned int QDirectoryCount() const { return uiDirectories; }
    unsigned int QFileCount() const;
    unsigned int Tag() const;
    unsigned int QDirectoryNamesLength() const { return uiDirectoryNamesLength; }
    unsigned int QFileNamesLength() const { return uiFileNamesLength; }
    void IncrementDirectoryNamesLength(unsigned int);
    void IncrementFileNamesLength(unsigned int);
    void DecrementDirectoryNamesLength(unsigned int);
    void DecrementFileNamesLength(unsigned int);
    unsigned short CheckArchiveType(ARCHIVE_TYPE aeType) const { return usArchiveType & aeType; }
    void SetArchiveType(unsigned short ausArchiveType) { usArchiveType = ausArchiveType; }
protected:
    unsigned int uiTag;
    unsigned int uiVersion;
    unsigned int uiHeaderSize;
    ArchiveFlag oFlags;
    unsigned int uiDirectories;
    unsigned int uiFiles;
    unsigned int uiDirectoryNamesLength;
    unsigned int uiFileNamesLength;
    unsigned short usArchiveType;
};

class BSFileEntry : public BSHash {
public:
    enum {
        FILE_ENTRY_SIZE_MASK = 0x3FFFFFFF,
        FILE_ENTRY_SIZE_COMPRESSION_MASK = 0x40000000,
        FILE_ENTRY_SIZE_CHECKED_FILE_MASK = 0x80000000,
        FILE_ENTRY_OFFSET_MASK = 0x7FFFFFFF,
        FILE_ENTRY_OFFSET_SECONDARY_ARCHIVE_MASK = 0x80000000,
    };

    BSFileEntry() : iSize(0), iOffset(0) {}
    BSFileEntry(const char *, BSHash::HASHPROCESS);
    unsigned int Size() const { return iSize & FILE_ENTRY_SIZE_MASK; }
    unsigned int Offset() const { return iOffset & FILE_ENTRY_OFFSET_MASK; }
    void SetOffset(unsigned int aiOffset) {
        iOffset &= ~FILE_ENTRY_OFFSET_MASK;
        iOffset |= aiOffset & FILE_ENTRY_OFFSET_MASK;
    }
    void SetSize(unsigned int);
    bool GetSecondaryArchiveFlag() const { return (iOffset & FILE_ENTRY_OFFSET_SECONDARY_ARCHIVE_MASK) ? true : false; }
    bool GetCheckedFileFlag() const { return (iSize & FILE_ENTRY_SIZE_CHECKED_FILE_MASK) ? true : false; }
    bool GetCompressionFlag() const { return (iSize & FILE_ENTRY_SIZE_COMPRESSION_MASK) ? true : false; }
    void SetSecondaryArchiveFlag(bool);
    void SetCheckedFileFlag(bool abVal) {
        if (abVal)
            iSize |= FILE_ENTRY_SIZE_CHECKED_FILE_MASK;
        else
            iSize &= ~FILE_ENTRY_SIZE_CHECKED_FILE_MASK;
    }
    void SetCompressionFlag(bool);
protected:
    void SetFileDataOffset(unsigned int);
    unsigned int iSize;
    unsigned int iOffset;
};

class BSDirectoryEntry : public BSHash {
public:
    BSDirectoryEntry() : uiFiles(0), pFiles(nullptr) {}
    BSDirectoryEntry(const char *, BSHash::HASHPROCESS);
    unsigned int QFileCount() const { return uiFiles; }
    BSFileEntry *QFileArray() { return pFiles; }
    unsigned __int64 Offset() const;
    void SetFileArrayPointer(BSFileEntry *apFiles) { pFiles = apFiles; }
    BSFileEntry *GetAt(unsigned __int64 auiIndex) const { return &pFiles[auiIndex]; }
    bool IsFileEntryInDirectory(BSFileEntry *apFileEntry) const;
protected:
    void SetFileArrayOffset(__int64);
    unsigned int uiFiles;
    BSFileEntry *pFiles;
};

class BSStringEntry {
public:
    unsigned int Length();
    const unsigned char *String();
    unsigned char cLength;
    unsigned char pString[1];
};

class BSArchive : public BSArchiveHeader {
public:
    enum ARCHIVE_FLAGS {
        ARCHIVE_DIRSTRINGS = 1,
        ARCHIVE_FILESTRINGS,
        ARCHIVE_COMPRESSED = 4,
        ARCHIVE_RETAIN_DIRECTORY_NAMES = 8,
        ARCHIVE_RETAIN_FILE_NAMES = 16,
        ARCHIVE_RETAIN_FILE_NAME_OFFSETS = 32,
        ARCHIVE_XBOX_ARCHIVE = 64,
        ARCHIVE_RETAIN_STRINGS_DURING_STARTUP = 128,
        ARCHIVE_EMBEDDED_FILE_NAMES = 256,
        ARCHIVE_XBOX_COMPRESSED = 512,
        ARCHIVE_NEXT_FLAG = 0x400,
    };
    BSArchive() : pDirectories(nullptr) {}

    bool QDirStrings() const { return CheckFlag(ARCHIVE_DIRSTRINGS) != 0; }
    bool QFileStrings() const { return CheckFlag(ARCHIVE_FILESTRINGS) != 0; }
    bool QCompressed() const { return CheckFlag(ARCHIVE_COMPRESSED) != 0; }
    bool QRetainDirectoryNames() const { return CheckFlag(ARCHIVE_RETAIN_DIRECTORY_NAMES) != 0; }
    bool QRetainFileNames() const { return CheckFlag(ARCHIVE_RETAIN_FILE_NAMES) != 0; }
    bool QRetainFileNameOffsets() const { return CheckFlag(ARCHIVE_RETAIN_FILE_NAME_OFFSETS) != 0; }
    bool QXBoxArchive() const;
    bool QRetainStringsDuringStartup() const { return CheckFlag(ARCHIVE_RETAIN_STRINGS_DURING_STARTUP) != 0; }
    bool QEmbeddedFileNames() const { return CheckFlag(ARCHIVE_EMBEDDED_FILE_NAMES) != 0; }
    bool QXBoxCompressedArchive() const;
    bool IsFileEntryInArchive(BSFileEntry *apFileEntry) const;
protected:
    BSDirectoryEntry *pDirectories;
};
