#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x141b69ad0
// ArchiveManager::TrimFileName   archive_win32.cpp:18
namespace f4m_141b69ae0 {
const char* ArchiveManager_TrimFileName(const char* path)
{
    if (*path == '\\')
        ++path;

    return strncmp(path, "Data\\", 5) == 0 || strncmp(path, "data\\", 5) == 0
        ? path + 5
        : path;
}
}   // namespace f4m_141b69ae0

// @f4 0x141b69b30
// Archive::InvalidateOlderFilesByPath   archive_win32.cpp:52
namespace f4m_141b69b40 {
extern char DAT_142e12870;
extern char DAT_142c4bc50;

struct Object_141b69b40;
struct Hash_141b69b40;

void BSHash_ctor(Hash_141b69b40* hash, const char* text, uint32_t process);
bool Archive_FindDirectory(Object_141b69b40* archive, Hash_141b69b40& hash, uint64_t& directory, const char* name);
bool Archive_InvalidateFile(Object_141b69b40* archive, uint64_t directory, Hash_141b69b40& hash, const char* name);

struct Hash_141b69b40 {
    Hash_141b69b40(const char* text, uint32_t process) { BSHash_ctor(this, text, process); }
    uint64_t unk00;              
};

unsigned int Archive_InvalidateOlderFilesByPath(Object_141b69b40* archive, const char* rootPath, const char* subPath, FILETIME* cutoff)
{
    unsigned int invalidated = 0;

    char path[260];
    strcpy_s(path, 260, rootPath);
    strcat_s(path, 260, subPath);
    strcat_s(path, 260, &DAT_142e12870);

    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA(path, &findData);
    if (findHandle == INVALID_HANDLE_VALUE)
        return 0;

    char directoryPath[260];
    strcpy_s(directoryPath, 260, subPath);
    uint8_t length = static_cast<uint8_t>(strlen(directoryPath));
    if (length > 1)
        directoryPath[length - 1] = '\0';

    Hash_141b69b40 directoryHash(directoryPath, 2);
    uint64_t directoryHandle;
    bool hasDirectory = false;
    if (Archive_FindDirectory(archive, directoryHash, directoryHandle, 0))
        hasDirectory = true;

    do {
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && findData.cFileName[0] != '.')
        {
            strcpy_s(path, 260, subPath);
            strcat_s(path, 260, findData.cFileName);
            strcat_s(path, 260, &DAT_142c4bc50);
            invalidated += Archive_InvalidateOlderFilesByPath(archive, rootPath, path, cutoff);
        }
        else if (hasDirectory && CompareFileTime(&findData.ftLastWriteTime, cutoff) > 0)
        {
            Hash_141b69b40 fileHash(findData.cFileName, 0);
            if (Archive_InvalidateFile(archive, directoryHandle, fileHash, 0))
                ++invalidated;
        }
    } while (FindNextFileA(findHandle, &findData));

    FindClose(findHandle);
    return invalidated;
}
}   // namespace f4m_141b69b40

// @f4 0x141b69d30
// Archive::PlatformGetLastWriteTime   archive_win32.cpp:29
namespace f4m_141b69d40 {
extern "C" void* imp_FindFirstFileA;
extern "C" void* imp_FindClose;

extern "C" bool Archive_PlatformGetLastWriteTime(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t data[0x138];
    void* handle = reinterpret_cast<void*(__stdcall*)(const char*, void*)>(imp_FindFirstFileA)(reinterpret_cast<const char*>(p + 0x6C), data);
    if (handle == reinterpret_cast<void*>(-1)) {
        return false;
    }
    reinterpret_cast<int(__stdcall*)(void*)>(imp_FindClose)(handle);
    return true;
}
}   // namespace f4m_141b69d40

// @f4 0x141b69d70
// ArchiveFile::ReadFromBuffer   archive_win32.cpp:105
namespace f4m_141b69d80 {
// src: PC_PDB_2019 (BSFile, reduced to the read buffer fields; names reasoned from Gamebryo NiFile)
class BSFile
{
public:
    virtual ~BSFile();

    unsigned __int64 uiAbsoluteCurrentPos;  // 08 (NiBinaryStream, not used here)
    unsigned __int64 uiBufferAllocSize; // 10
    unsigned __int64 uiBufferReadSize;  // 18
    unsigned __int64 uiBufferOffset;    // 20
    unsigned __int64 uiSwapBufferSize;  // 28
    char* pBuffer;                      // 30
};

// src: PC_PDB_2019 (ArchiveFile)
class ArchiveFile : public BSFile
{
public:
    unsigned __int64 ReadFromBuffer(void* apReadBuffer, unsigned __int64 auiByteCount);
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset);
};

// src: PC_PDB_2019 0x141b69d80 (BSSystem/Win32/Archive_Win32.cpp)
// Reads from the file's buffer, refilling it from the archive (or reading straight into the caller's buffer when the
// request is larger than the buffer); returns the number of bytes read.
unsigned __int64 ArchiveFile::ReadFromBuffer(void* apReadBuffer, unsigned __int64 auiByteCount)
{
    unsigned __int64 uiAvailable = uiBufferReadSize - uiBufferOffset;
    unsigned __int64 uiCopied = 0;
    if (auiByteCount > uiAvailable)
    {
        if (uiAvailable)
        {
            memcpy_s(apReadBuffer, uiAvailable, pBuffer + uiBufferOffset, uiAvailable);
            apReadBuffer = (char*)apReadBuffer + uiAvailable;
            auiByteCount -= uiAvailable;
            uiCopied = uiAvailable;
        }
        uiBufferReadSize = 0;
        uiBufferOffset = 0;
        if (auiByteCount > uiBufferAllocSize)
            return ReadFromArchive(apReadBuffer, auiByteCount, uiCopied) + uiCopied;
        uiBufferReadSize = ReadFromArchive(pBuffer, uiBufferAllocSize, uiCopied);
        if (uiBufferReadSize < auiByteCount)
            auiByteCount = uiBufferReadSize;
    }
    memcpy_s(apReadBuffer, auiByteCount, pBuffer + uiBufferOffset, auiByteCount);
    uiBufferOffset += auiByteCount;
    return uiCopied + auiByteCount;
}
}   // namespace f4m_141b69d80
