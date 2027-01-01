#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <wchar.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b56b30
// BSSystemDir::NextEntry   bssystemdir_win32.cpp:45
namespace f4m_141b56b40 {
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(void* handle, void* data);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" uint32_t BSTranslateFileError(uint32_t code);

struct Cls_141b56b40 {
    uint8_t unk00[0x108];
    void* unk108;
    uint8_t unk110[0x140];
    uint8_t unk250;
    uint32_t unk254;
};

extern "C" uint32_t BSSystemDir_NextEntry(Cls_141b56b40* self, uint8_t* out)
{
    if (self->unk250 != 0) {
        self->unk250 = 0;
        *out = 0;
        return self->unk254;
    }
    void* handle = self->unk108;
    if (handle != reinterpret_cast<void*>(static_cast<intptr_t>(-1))) {
        int r = FindNextFileA(handle, &self->unk110);
        *out = (r == 0);
        uint32_t err = GetLastError();
        if (*out != 0 && err != 0x12) {
            self->unk254 = BSTranslateFileError(err);
        }
    }
    return self->unk254;
}
}   // namespace f4m_141b56b40

// @f4 0x141b56bc0
// BSSystemDir::MakeDir   bssystemdir_win32.cpp:77
namespace f4m_141b56bd0 {
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* security);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

int BSTranslateFileError(unsigned long error);

// src: Windows import (CreateDirectoryA, GetLastError); 0 on success, else the translated error. Name unknown.
int BSSystemDir_MakeDir(const char* path)
{
    if (!CreateDirectoryA(path, 0)) {
        return BSTranslateFileError(GetLastError());
    }
    return 0;
}
}   // namespace f4m_141b56bd0

// @f4 0x141b56bf0
// BSSystemDir::DoOpen   bssystemdir_win32.cpp:20
namespace f4m_141b56c00 {
extern int (*imp_strcpy_s)(char* dst, size_t size, const char* src);
extern void* (__stdcall *imp_FindFirstFileA)(const char* name, void* data);
extern unsigned long (__stdcall *imp_GetLastError)();
extern const char DAT_142c4bb83[];

extern const char DAT_142c4be78[];

struct PathBuffer_141b56c00
{
    char scratch[0x108];
    const char* str;
    int length;
};

uint32_t BSTranslateFileError(uint32_t winError);
void FilePathUtilities_Join(const char* name, const char* pattern, PathBuffer_141b56c00* out);

struct FindContext_141b56c00
{
    char path[0x104];
    char pad104[4];
    void* handle;
    char findData[0x140];
    uint8_t first;
    char pad251[3];
    volatile uint32_t error;

    uint32_t BSSystemDir_DoOpen(const char* name);
};

uint32_t FindContext_141b56c00::BSSystemDir_DoOpen(const char* name)
{
    handle = (void*)-1;
    first = 1;
    if (!name)
    {
        error = 4;
        return error;
    }
    uint32_t result = 0;
    PathBuffer_141b56c00 buf;
    buf.str = 0;
    buf.length = 0;
    FilePathUtilities_Join(name, DAT_142c4be78, &buf);
    imp_strcpy_s(path, 0x104, buf.str ? buf.str : DAT_142c4bb83);
    handle = imp_FindFirstFileA(path, findData);
    if (handle == (void*)-1)
        result = BSTranslateFileError(imp_GetLastError());
    error = result;
    return result;
}
}   // namespace f4m_141b56c00

// @f4 0x141b56cd0
// BSSystemDir::DoClose   bssystemdir_win32.cpp:68
namespace f4m_141b56ce0 {
extern "C" __declspec(dllimport) int __stdcall FindClose(void* find);

struct Finder_141b56ce0 {
    char unk000[0x108];
    void* handle;       // 108
    char unk110[0x144];
    int result;         // 254
};

// src: Windows import (FindClose); closes the search handle when valid and returns the last result. Name unknown.
int BSSystemDir_DoClose(Finder_141b56ce0* finder)
{
    if (finder->handle != (void*)-1) {
        FindClose(finder->handle);
    }
    return finder->result;
}
}   // namespace f4m_141b56ce0
