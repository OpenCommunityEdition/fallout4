#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67c70
// FileFinder::SearchCWD   filefinder_win32.cpp:90
namespace f4m_141b67c80 {
// src: reasoned; true when bit 1 of the flags is clear. Name unknown.
bool FileFinder_SearchCWD(void* unused, unsigned int flags)
{
    return !((flags >> 1) & 1);
}
}   // namespace f4m_141b67c80

// @f4 0x141b67c90
// FileFinder::SearchAlternateSubdirectories   filefinder_win32.cpp:95
namespace f4m_141b67ca0 {
// src: reasoned; true when bit 2 of the flags is clear. Name unknown.
bool FileFinder_SearchAlternateSubdirectories(void* unused, unsigned int flags)
{
    return !((flags >> 2) & 1);
}
}   // namespace f4m_141b67ca0

// @f4 0x141b67e90
// FileFinder::PlatformFindSingleFile   filefinder_win32.cpp:59
namespace f4m_141b67ea0 {
extern "C" {
__declspec(dllimport) void* FindFirstFileA(const char* fileName, void* findData);
__declspec(dllimport) int FindClose(void* findHandle);
}

// Tests whether a path matches an existing file by opening a find handle.
bool FileFinder_PlatformFindSingleFile(const char* fileName)
{
    char findData[320];
    void* findHandle = FindFirstFileA(fileName, findData);
    if (findHandle != (void*)(uintptr_t)-1) {
        FindClose(findHandle);
        return true;
    }
    return false;
}
}   // namespace f4m_141b67ea0

// @f4 0x141b67ed0
// FileFinder::PlatformGetFileTime   filefinder_win32.cpp:77
namespace f4m_141b67ee0 {
struct FileTime_141b67ee0
{
    uint32_t low;
    uint32_t high;
};

struct FindData_141b67ee0
{
    uint32_t attributes;            // 0x00
    FileTime_141b67ee0 creation;    // 0x04
    FileTime_141b67ee0 access;      // 0x0C
    FileTime_141b67ee0 write;       // 0x14
    char rest[0x140 - 0x1C];
};

extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* fileName, FindData_141b67ee0* findData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* find);

bool FileFinder_PlatformGetFileTime(const char* path, FileTime_141b67ee0* lastWriteTime)
{
    FindData_141b67ee0 data;
    void* find = FindFirstFileA(path, &data);
    if (find != (void*)-1)
    {
        *lastWriteTime = data.write;
        FindClose(find);
        return true;
    }
    return false;
}
}   // namespace f4m_141b67ee0
