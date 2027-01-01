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
    BSHash();
    BSHash(unsigned char, unsigned char, unsigned char, unsigned char, unsigned int);
    BSHash(const char * apString, BSHash::HASHPROCESS aeProcess);
    void GetAll(unsigned char &, unsigned char &, unsigned char &, unsigned char &, unsigned int &);
    unsigned char Length();
    unsigned char First();
    unsigned char Last();
    unsigned char Last2();
    unsigned int CRC();
    const unsigned __int64 & Hash();
    unsigned char ExtensionIndex();
    int Compare(BSHash * arHash);
    int Compare(BSHash & arHash);
    int WildCardCompare(BSHash * arHash);
    int WildCardCompare(BSHash & arHash);
    int operator==(BSHash &);
    static void Create(const char * apString, const char * apExtension, BSHash & arHash);
    static void MakeDirAndFile(const char * apString, BSHash & arDirHash, BSHash & arFileHash);
    void MakeHashString(char * apString);
protected:
    unsigned char cLast;  // 0x0
    unsigned char cLast2;  // 0x1
    unsigned char cLength;  // 0x2
    unsigned char cFirst;  // 0x3
    unsigned int iCRC;  // 0x4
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
        ArchiveFlag();
        unsigned int CheckFlag(unsigned int aiFlag) const;
        void SetFlag(unsigned int aiFlag, bool abTF);
    protected:
        unsigned int uiFlag;  // 0x0
    };
    BSArchiveHeader();
    static unsigned int CurrentVersion();
    bool CheckTag(unsigned int aTag) const;
    bool CheckVersion() const;
    unsigned int CheckFlag(unsigned int aiFlag) const;
    void SetFlag(unsigned int aiFlag, bool abTF);
    unsigned int Version() const;
    unsigned int QHeaderSize() const;
    unsigned int QDirectoryCount() const;
    unsigned int QFileCount() const;
    unsigned int Tag() const;
    unsigned int QDirectoryNamesLength() const;
    unsigned int QFileNamesLength() const;
    void IncrementDirectoryNamesLength(unsigned int);
    void IncrementFileNamesLength(unsigned int);
    void DecrementDirectoryNamesLength(unsigned int);
    void DecrementFileNamesLength(unsigned int);
    unsigned short CheckArchiveType(ARCHIVE_TYPE aeType) const;
    void SetArchiveType(unsigned short ausArchiveType);
protected:
    unsigned int uiTag;  // 0x0
    unsigned int uiVersion;  // 0x4
    unsigned int uiHeaderSize;  // 0x8
    BSArchiveHeader::ArchiveFlag oFlags;  // 0xc
    unsigned int uiDirectories;  // 0x10
    unsigned int uiFiles;  // 0x14
    unsigned int uiDirectoryNamesLength;  // 0x18
    unsigned int uiFileNamesLength;  // 0x1c
    unsigned short usArchiveType;  // 0x20
};

class BSFileEntry : public BSHash {
public:
    BSFileEntry();
    BSFileEntry(const char *, BSHash::HASHPROCESS);
    unsigned int Size() const;
    unsigned int Offset() const;
    void SetOffset(unsigned int aiOffset);
    void SetSize(unsigned int);
    bool GetSecondaryArchiveFlag() const;
    bool GetCheckedFileFlag() const;
    bool GetCompressionFlag() const;
    void SetSecondaryArchiveFlag(bool);
    void SetCheckedFileFlag(bool abVal);
    void SetCompressionFlag(bool);
protected:
    void SetFileDataOffset(unsigned int);
    unsigned int iSize;  // 0x8
    unsigned int iOffset;  // 0xc
};

class BSDirectoryEntry : public BSHash {
public:
    BSDirectoryEntry();
    BSDirectoryEntry(const char *, BSHash::HASHPROCESS);
    unsigned int QFileCount() const;
    BSFileEntry * QFileArray();
    unsigned __int64 Offset() const;
    void SetFileArrayPointer(BSFileEntry * apFiles);
    BSFileEntry * GetAt(unsigned __int64 auiIndex) const;
    bool IsFileEntryInDirectory(BSFileEntry * apFileEntry) const;
protected:
    void SetFileArrayOffset(__int64);
    unsigned int uiFiles;  // 0x8
    BSFileEntry * pFiles;  // 0x10
};

class BSStringEntry {
public:
    unsigned int Length();
    const unsigned char * String();
    unsigned char cLength;  // 0x0
    unsigned char pString[1];  // 0x1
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
    BSArchive();
    bool QDirStrings() const;
    bool QFileStrings() const;
    bool QCompressed() const;
    bool QRetainDirectoryNames() const;
    bool QRetainFileNames() const;
    bool QRetainFileNameOffsets() const;
    bool QXBoxArchive() const;
    bool QRetainStringsDuringStartup() const;
    bool QEmbeddedFileNames() const;
    bool QXBoxCompressedArchive() const;
    bool IsFileEntryInArchive(BSFileEntry * apFileEntry) const;
protected:
    BSDirectoryEntry * pDirectories;  // 0x28
};
