#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x141b69570
// BSHash::BSHash   bsarchive.cpp:92
namespace f4m_141b69580 {
class BSHash
{
public:
	// src: reasoned names (0 = file name and extension, 1 = directory, 2 = string as is)
	enum HASHPROCESS
	{
		HASH_FILE = 0,
		HASH_DIRECTORY = 1,
		HASH_NONE = 2
	};

	BSHash(const char* apString, HASHPROCESS aeProcess);

	// src: PC_PDB_2019 0x141b696a0
	static void Create(const char* apString, const char* apExtension, BSHash& arHash);

	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
};

// src: PC_PDB_2019 0x141b69580
BSHash::BSHash(const char* apString, HASHPROCESS aeProcess)
{
	const char* pExtension = 0;
	char drive[16];
	char dir[260];
	char path[260];
	char ext[16];
	if (aeProcess != HASH_NONE)
	{
		drive[0] = 0;
		dir[0] = 0;
		path[0] = 0;
		ext[0] = 0;
		_splitpath_s(apString, drive, 16, dir, 260, path, 260, ext, 16);
		if (aeProcess == HASH_FILE)
		{
			pExtension = ext;
		}
		else
		{
			strcpy_s(path, 260, drive);
			strcat_s(path, 260, dir);
			if (path[0] == 0)
			{
				path[0] = '.';
				path[1] = 0;
			}
			size_t len = strlen(path);
			if (path[len - 1] == '\\')
			{
				path[len - 1] = 0;
			}
		}
		apString = path;
	}
	Create(apString, pExtension, *this);
}
}   // namespace f4m_141b69580

// @f4 0x141b69690
// BSHash::Create   bsarchive.cpp:161
namespace f4m_141b696a0 {
struct FileNameHash { unsigned char unk00,unk01,unk02,unk03; unsigned int unk04; };
extern "C" __declspec(dllimport) int __cdecl tolower(int);
extern char HashFileExtensionStrings[6][10];
void __cdecl BSHash_Create(const unsigned char* name, const unsigned char* extension, FileNameHash* out)
{
    const unsigned char* p;
    unsigned int hash4;
    int c3;
    out->unk03 = (unsigned char)tolower(name[0]);
    out->unk04 = 0;
    hash4 = 0;
    if (!out->unk03)
    {
        out->unk02 = 0;
        out->unk01 = 0;
        out->unk00 = 0;
        return;
    }
    p = name + 1;
    if (p[0] && p[1])
    {
        unsigned int count4 = 3;
        const unsigned char* aEnd2 = p + 2;
        while (*aEnd2)
        {
            c3 = tolower(*p);
            hash4 = c3 + (hash4 << 6) + (hash4 << 16) - hash4;
            ++count4;
            ++p;
            ++aEnd2;
        }
        out->unk02 = (unsigned char)count4;
        out->unk04 = hash4;
        out->unk01 = (unsigned char)tolower(p[0]);
        out->unk00 = (unsigned char)tolower(p[1]);
    }
    else
    {
        if (p[0])
        {
            out->unk00 = (unsigned char)tolower(p[0]);
            out->unk02 = 2;
        }
        else
        {
            out->unk02 = 1;
            out->unk00 = out->unk03;
        }
        out->unk01 = 0;
    }
    if (extension)
    {
        char ext[16];
        char* dest6 = ext;
        p = extension;
        hash4 = 0;
        while (*p)
        {
            c3 = tolower(*p);
            *dest6 = (char)c3;
            ++dest6;
            hash4 = c3 + (hash4 << 6) + (hash4 << 16) - hash4;
            ++p;
        }
        *dest6 = 0;
        out->unk04 += hash4;
        unsigned int code7 = *(unsigned int*)ext;
        for (unsigned int i4 = 0; i4 < 6; ++i4)
        {
            unsigned int test3 = *(unsigned int*)HashFileExtensionStrings[i4];
            if (test3 == code7)
            {
                out->unk03 = out->unk03 + (unsigned char)((i4 << 5) & 0x80);
                out->unk00 = out->unk00 + (unsigned char)((i4 << 6) & 0x80);
                out->unk01 = out->unk01 + (unsigned char)((i4 << 7) & 0x80);
                break;
            }
        }
    }
}
}   // namespace f4m_141b696a0

// @f4 0x141b697f0
// BSHash::MakeDirAndFile   bsarchive.cpp:53
namespace f4m_141b69800 {
class BSHash {
public:
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;

    static void Create(char const* apString, char const* apExt, BSHash& arHash);
    static void MakeDirAndFile(char const* apString, BSHash& arDirHash, BSHash& arFileHash);
};

// src: PC_PDB_2019 0x141b69800
void BSHash::MakeDirAndFile(char const* apString, BSHash& arDirHash, BSHash& arFileHash)
{
    char pdrive[0x10];
    char pdir[0x104];
    char pfile[0x104];
    char pext[0x10];

    pdrive[0] = 0;
    pdir[0] = 0;
    pfile[0] = 0;
    pext[0] = 0;

    _splitpath_s(apString, pdrive, 0x10, pdir, 0x104, pfile, 0x104, pext, 0x10);

    Create(pfile, pext, arFileHash);

    strcpy_s(pfile, 0x104, pdrive);
    strcat_s(pfile, 0x104, pdir);

    if (pfile[0] == 0)
    {
        pfile[0] = '.';
        pfile[1] = 0;
    }

    size_t len = strlen(pfile);
    if (pfile[len - 1] == '\\')
    {
        pfile[len - 1] = 0;
    }

    unsigned char first = (unsigned char)tolower((unsigned char)pfile[0]);
    arDirHash.cFirst = first;
    arDirHash.iCRC = 0;

    if (first == 0)
    {
        arDirHash.cLength = 0;
        arDirHash.cLast2 = 0;
        arDirHash.cLast = 0;
        return;
    }

    char* q = pfile + 1;
    unsigned char c1 = (unsigned char)q[0];
    unsigned char last = first;
    unsigned int crc;

    if (c1 != 0)
    {
        if ((unsigned char)q[1] != 0)
        {
            unsigned int length = 3;
            crc = 0;
            if ((unsigned char)q[2] != 0)
            {
                do
                {
                    crc = crc * 0x1003f + (unsigned int)tolower((unsigned char)q[0]);
                    ++q;
                    ++length;
                } while ((unsigned char)q[2] != 0);
            }
            arDirHash.cLength = (unsigned char)length;
            arDirHash.iCRC = crc;
            arDirHash.cLast2 = (unsigned char)tolower((unsigned char)q[0]);
            last = (unsigned char)tolower((unsigned char)q[1]);
            goto common;
        }
        else
        {
            last = (unsigned char)tolower(c1);
            arDirHash.cLength = 2;
        }
    }
    else
    {
        arDirHash.cLength = 1;
    }

    arDirHash.cLast2 = 0;

common:
    arDirHash.cLast = last;
}
}   // namespace f4m_141b69800

// @f4 0x141b699c0
// BSHash::MakeHashString   bsarchive.cpp:297
namespace f4m_141b699d0 {
uint64_t BSsprintf(uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142e12860[];

void BSHash_MakeHashString(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1);
        const uint32_t value141 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        const uint8_t value171 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        const uint8_t value221 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2);
        const uint8_t value271 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3);
        BSsprintf(arg2, 0x20, reinterpret_cast<uintptr_t>(DAT_142e12860), static_cast<uint32_t>(value271), static_cast<uint32_t>(value221), static_cast<uint32_t>(value171), static_cast<uint32_t>(value101), value141);
    }
}
}   // namespace f4m_141b699d0

// @f4 0x141b69a20
// BSArchiveHeader::BSArchiveHeader   bsarchive.cpp:313
namespace f4m_141b69a30 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned short u20;
};


Object* BSArchiveHeader_ctor(Object* apThis)
{
	apThis->u8 = 0x24;
	apThis->u0 = 0x415342;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u4 = 0x68;
	return apThis;
}
}   // namespace f4m_141b69a30

// @f4 0x141b69a50
// BSDirectoryEntry::IsFileEntryInDirectory   bsarchive.cpp:378
namespace f4m_141b69a60 {
// src: reasoned; a 16-byte entry
struct Entry_141b69a60 {
    void* unk[2];
};

struct Table_141b69a60 {
    void* unk00;                // 00
    unsigned int count;         // 08
    unsigned int unk0c;         // 0c
    Entry_141b69a60* entries;   // 10
};

// src: reasoned; true when the entry pointer lies inside the table. Name unknown.
bool BSDirectoryEntry_IsFileEntryInDirectory(const Table_141b69a60* table, const Entry_141b69a60* entry)
{
    return entry >= table->entries && entry < table->entries + table->count;
}
}   // namespace f4m_141b69a60

// @f4 0x141b69a80
// BSArchive::IsFileEntryInArchive   bsarchive.cpp:390
namespace f4m_141b69a90 {
class BSFileEntry { public: uint64_t hash; unsigned iSize, iOffset; };
struct BSDirectoryEntry { uint64_t hash; unsigned fileCount; BSFileEntry* files; };
class BSArchive {
public:
    uint64_t archiveHeader[2];
    unsigned directoryCount;
    unsigned archiveCounts[5];
    BSDirectoryEntry* pDirectories;
    bool IsFileEntryInArchive(BSFileEntry*) const;
};
// src: PC_PDB_2019 0x141b69a90
bool BSArchive::IsFileEntryInArchive(BSFileEntry* file) const {
    for (unsigned i = 0; i < directoryCount; ++i) {
        const BSDirectoryEntry& dir = pDirectories[i];
        unsigned count = dir.fileCount;
        BSFileEntry* first = dir.files;
        if (file >= first && file < first + count)
            return true;
    }
    return false;
}
}   // namespace f4m_141b69a90

// @f4 0x141b69ac0
// BSArchiveHeader::ArchiveFlag::ArchiveFlag   bsarchive.h:269
namespace f4m_141b69ad0 {
struct Integer {
    int value;
};

Integer* BSArchiveHeader_ArchiveFlag_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_141b69ad0
