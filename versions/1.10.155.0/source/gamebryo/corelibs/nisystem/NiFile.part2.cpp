#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40590
// NiFile::GetFile   nifile.cpp:35
namespace f4m_141b405a0 {
extern void (*NiFile_ms_pfnFileCreateFunc)(void);

void NiFile_GetFile(void)
{
    NiFile_ms_pfnFileCreateFunc();
    return;
}
}   // namespace f4m_141b405a0

// @f4 0x141b405a0
// NiFile::SetFileCreateFunc   nifile.cpp:48
namespace f4m_141b405b0 {
void NiFile_DefaultFileCreateFunc();

extern void (*NiFile_ms_pfnFileCreateFunc)();

// src: reasoned; installs the callback, or NiFile_DefaultFileCreateFunc when none is given. Name unknown.
void NiFile_SetFileCreateFunc(void (*callback)())
{
    if (!callback) {
        callback = NiFile_DefaultFileCreateFunc;
    }
    NiFile_ms_pfnFileCreateFunc = callback;
}
}   // namespace f4m_141b405b0

// @f4 0x141b405c0
// NiFile::Access   nifile.cpp:54
namespace f4m_141b405d0 {
extern void (*NiFile_ms_pfnFileAccessFunc)(void);

void NiFile_Access(void)
{
    NiFile_ms_pfnFileAccessFunc();
    return;
}
}   // namespace f4m_141b405d0

// @f4 0x141b405d0
// NiFile::SetFileAccessFunc   nifile.cpp:67
namespace f4m_141b405e0 {
void NiFile_DefaultFileAccessFunc(); // the default handler
extern void (*NiFile_ms_pfnFileAccessFunc)(); // the installed handler

// Reasoned: installs a handler (the default one for NULL).
void NiFile_SetFileAccessFunc(void (*handler)())
{
    if (!handler)
        handler = NiFile_DefaultFileAccessFunc;
    NiFile_ms_pfnFileAccessFunc = handler;
}
}   // namespace f4m_141b405e0

// @f4 0x141b405f0
// NiFile::CreateDirectoryA   nifile.cpp:83
namespace f4m_141b40600 {
extern void (*NiFile_ms_pfnCreateDirFunc)(void);

void NiFile_CreateDirectoryA(void)
{
    NiFile_ms_pfnCreateDirFunc();
    return;
}
}   // namespace f4m_141b40600

// @f4 0x141b40600
// NiFile::DirectoryExists   nifile.cpp:94
namespace f4m_141b40610 {
extern void (*NiFile_ms_pfnDirExistsFunc)(void);

void NiFile_DirectoryExists(void)
{
    NiFile_ms_pfnDirExistsFunc();
    return;
}
}   // namespace f4m_141b40610

// @f4 0x141b40610
// NiFile::SetCreateDirectoryFunc   nifile.cpp:88
namespace f4m_141b40620 {
extern "C" {
    extern void* NiFile_ms_pfnCreateDirFunc;
    extern void NiFile_DefaultCreateDirectoryFunc();
}

void NiFile_SetCreateDirectoryFunc(void* obj)
{
    void* result = obj;

    if (obj == nullptr)
    {
        result = (void*)NiFile_DefaultCreateDirectoryFunc;
    }

    NiFile_ms_pfnCreateDirFunc = result;
}
}   // namespace f4m_141b40620

// @f4 0x141b40630
// NiFile::SetDirectoryExistsFunc   nifile.cpp:99
namespace f4m_141b40640 {
extern "C" {
    extern void* NiFile_ms_pfnDirExistsFunc;
    extern void NiFile_DefaultDirectoryExistsFunc();
}

void NiFile_SetDirectoryExistsFunc(void* obj)
{
    void* result = obj;

    if (obj == nullptr)
    {
        result = (void*)NiFile_DefaultDirectoryExistsFunc;
    }

    NiFile_ms_pfnDirExistsFunc = result;
}
}   // namespace f4m_141b40640

// @f4 0x141b40650
// NiFile::CreateDirectoryRecursive   nifile.cpp:105
namespace f4m_141b40660 {
extern bool (*NiFile_ms_pfnDirExistsFunc)(const char*);
extern bool (*NiFile_ms_pfnCreateDirFunc)(const char*);
void NiPath_Standardize(char* path);
bool NiFile_CreateDirectoryRecursive(const char* path)
{
    if(NiFile_ms_pfnDirExistsFunc(path))return true;
    if(strlen(path)>0x104)return false;
    char buffer[0x104];
    strcpy_s(buffer,0x104,path);
    NiPath_Standardize(buffer);
    unsigned int start=0;
    if(buffer[1]==':')start=2;
    while(start<0x104 && (buffer[start]=='\\' || buffer[start]=='/'))++start;
    for(unsigned int i=start;i<0x104;++i)
    {
        char separator=buffer[i];
        if(separator=='/' || separator=='\\')
        {
            buffer[i]=0;
            if(!NiFile_ms_pfnDirExistsFunc(buffer))
                if(!NiFile_ms_pfnCreateDirFunc(buffer))return false;
            buffer[i]=separator;
        }
    }
    if(NiFile_ms_pfnDirExistsFunc(buffer) || NiFile_ms_pfnCreateDirFunc(buffer))return true;
    return false;
}
}   // namespace f4m_141b40660

// @f4 0x141b40840
// NiFile::DefaultFileCreateFunc   nifile.cpp:42
namespace f4m_141b40850 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* NiFile_ctor(void* mem, void* src, uint32_t a, uint64_t b);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* NiFile_DefaultFileCreateFunc(void* src, uint32_t a, uint32_t b)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    if (mem != nullptr) {
        return NiFile_ctor(mem, src, a, b);
    }
    return nullptr;
}
}   // namespace f4m_141b40850
