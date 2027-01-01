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

// @f4 0x141b407a0
// NiFile::operator bool   nifile.cpp:73
namespace f4m_141b407b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

unsigned int NiFile_op_convert(UnkObject* self) {
    return self->unk4C;
}
}   // namespace f4m_141b407b0

// @f4 0x141b407b0
// NiFile::Seek   nifile.cpp:78
namespace f4m_141b407c0 {
extern unsigned int NiFile_ms_iSeekCur;

class Target_141b407c0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void* Slot07(void* value, unsigned int flags);
};

// src: reasoned; vtable slot 7 with the value and the global default flags. Name unknown.
void* NiFile_Seek(Target_141b407c0* target, void* value)
{
    return target->Slot07(value, NiFile_ms_iSeekCur);
}
}   // namespace f4m_141b407c0

// @f4 0x141b407d0
// NiFile::GetBuffer   nifile.cpp:202
namespace f4m_141b407e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* NiFile_GetBuffer(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_141b407e0

// @f4 0x141b407e0
// NiFile::GetBufferInfo   nifile.cpp:207
namespace f4m_141b407f0 {
struct Cls_141b407f0 {
    void** vtable;
    uint8_t unk08[0x8];
    void* f10;
    void* f18;
    void* f20;
    uint8_t unk28[0x8];
    void* f30;
};

struct Out_141b407f0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
};

extern "C" void NiFile_GetBufferInfo(Cls_141b407f0* self, Out_141b407f0* out)
{
    out->f00 = self->f30;
    void* result = reinterpret_cast<void*(*)(Cls_141b407f0*)>(self->vtable[8])(self);
    out->f08 = result;
    out->f10 = self->f10;
    out->f18 = self->f18;
    out->f20 = self->f20;
    out->f28 = reinterpret_cast<void*(*)(Cls_141b407f0*)>(self->vtable[3])(self);
}
}   // namespace f4m_141b407f0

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

// @f4 0x141b408d0
// NiFile::DefaultFileAccessFunc   nifile.cpp:60
namespace f4m_141b408e0 {
void NiFile_ctor(void* file, const char* path, unsigned int mode, void* extra);
void NiFile_dtor(void* file);

// src: reasoned (NiFile: the open flag at +0x4c)
struct File_141b408e0 {
    char data[0x4c];
    bool open;          // 4c
    char rest[3];
};

// src: reasoned; true when the path opens with the mode (constructs and destroys a NiFile). Name unknown.
bool NiFile_DefaultFileAccessFunc(const char* path, unsigned int mode)
{
    File_141b408e0 file;
    NiFile_ctor(&file, path, mode, 0);
    bool open = file.open;
    NiFile_dtor(&file);
    return open;
}
}   // namespace f4m_141b408e0
