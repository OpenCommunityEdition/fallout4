#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"

// @f4 0x141b87f90
// BSResource::GetModulePath   bsresource_win32.cpp:96
namespace f4m_141b87fa0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* fileName, unsigned long size);

// Per-thread cache of the executable's directory.
extern __declspec(thread) char DAT_146a8c9e0[0x104];

struct PathPart
{
    char buffer[0x108];
    const char* data;
    uint16_t length;
    uint16_t unk112;

    PathPart() : data(0), length(0), unk112(0) {}

    uint32_t GetLength() const
    {
        if (length == 0xffff)
            return static_cast<uint32_t>(strlen(data));
        return length;
    }
};

void FilePathUtilities_SplitPath(const char* path, PathPart& directory, PathPart& fileName);

void BSResource_GetModulePath(char* buffer, uint32_t size)
{
    if (DAT_146a8c9e0[0] == 0)
    {
        PathPart directory;
        PathPart fileName;
        GetModuleFileNameA(0, DAT_146a8c9e0, 0x104);
        FilePathUtilities_SplitPath(DAT_146a8c9e0, directory, fileName);
        DAT_146a8c9e0[static_cast<size_t>(directory.GetLength()) + 1] = 0;
    }
    strcpy_s(buffer, size, DAT_146a8c9e0);
}
}   // namespace f4m_141b87fa0

// @f4 0x141b88080
// BSResource::QPathSeparator   bsresource_win32.cpp:86
namespace f4m_141b88090 {
// Returns the fixed value 0x5c; what the value means is not known yet.
int BSResource_QPathSeparator()
{
    return 0x5c;
}
}   // namespace f4m_141b88090

// @f4 0x141b88090
// BSResource::GetCacheDrive   bsresource_win32.cpp:82
namespace f4m_141b880a0 {
// src: reasoned; the global at 0x145c08c40 keeps a pointer at +0x20
struct Manager_145c08c40 {
    char unk00[0x20];
    void* current;  // 20
};

extern Manager_145c08c40* DAT_145c08c40;

// src: reasoned; copies the global manager current pointer into *result. Name unknown.
void BSResource_GetCacheDrive(void** result)
{
    *result = DAT_145c08c40->current;
}
}   // namespace f4m_141b880a0

// @f4 0x141b880b0
// BSResource::Private::RegisterDefaultLocations   bsresource_win32.cpp:69
namespace f4m_141b880c0 {
namespace BSResource
{
class Location;
void RegisterLocation(Location* location, uint32_t priority);
}

struct Holder_141b880c0
{
    char pad00[0x10];
    BSResource::Location* first;    // 0x10
    BSResource::Location* second;   // 0x18
};

extern Holder_141b880c0* DAT_145c08c40;
extern char DAT_145c08c50;

Holder_141b880c0* BSResource_DefaultLocationData_ctor(void* arg);

void BSResource_Private_RegisterDefaultLocations()
{
    Holder_141b880c0* holder = DAT_145c08c40;
    if (!holder)
    {
        holder = BSResource_DefaultLocationData_ctor(&DAT_145c08c50);
        DAT_145c08c40 = holder;
    }
    BSResource::RegisterLocation(holder->first, 0x100);
    BSResource::RegisterLocation(DAT_145c08c40->second, 0x100);
}
}   // namespace f4m_141b880c0

// @f4 0x141b88100
// BSResource::Private::UnregisterDefaultLocations   bsresource_win32.cpp:75
namespace f4m_141b88110 {
extern "C" void BSResource_UnregisterLocation(void* self);
extern "C" void* DAT_145c08c40;

extern "C" void BSResource_Private_UnregisterDefaultLocations()
{
    void* obj = DAT_145c08c40;
    BSResource_UnregisterLocation(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18));
    obj = DAT_145c08c40;
    BSResource_UnregisterLocation(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10));
    obj = DAT_145c08c40;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0])(obj, nullptr);
        DAT_145c08c40 = nullptr;
    }
}
}   // namespace f4m_141b88110

// @f4 0x141b881c0
// BSResource::`anonymous namespace'::DefaultLocationData::DefaultLocationData   bsresource_win32.cpp:28
namespace f4m_141b881d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c08c40;
extern const void* const DAT_142e13ca0[];
extern const void* const DAT_142c5bbd8[];

extern "C" void MemoryManager_UpdateInitState(void*, int*);
extern "C" void* MemoryManager_Allocate(void*, size_t, uint32_t, bool);
extern "C" void BSResource_GetModulePath(char*, uint32_t);
extern "C" void BSAddTrailingSlash(char*, uint32_t);
extern "C" void BSFixedString_ctor(void*, const char*);
extern "C" void* BSResource_CacheDrive_ctor(void*, uint32_t, bool, bool);

struct BSFixedString_141b881d0
{
    uint64_t value;
};

struct LooseFileLocation_141b881d0
{
    const void* vtable;
    uint8_t flag08;
    uint8_t pad09[7];
    BSFixedString_141b881d0 path;
    uint32_t flags;
    uint8_t flag1c;
    uint8_t pad1d[3];
};

struct CacheDrive_141b881d0
{
    uint64_t data[6];
};

namespace BSResource
{
namespace A0x88e34fa2
{
class DefaultLocationData
{
public:
    const void* vtable;
    uint8_t pad08[8];
    LooseFileLocation_141b881d0* modulePath;
    LooseFileLocation_141b881d0* currentDir;
    CacheDrive_141b881d0* cacheDrive;

    DefaultLocationData();
};
}
}

// src: PC_PDB_2019 0x141b881d0
BSResource::A0x88e34fa2::DefaultLocationData::DefaultLocationData()
{
    uint8_t zero = 0;
    char ptempPathA[0x104];

    void* base = (uint8_t*)this + 8;
    if (base)
    {
        base = (uint8_t*)base - 8;
        DAT_145c08c40 = base;
    }
    else
    {
        DAT_145c08c40 = 0;
    }

    modulePath = 0;
    currentDir = 0;
    cacheDrive = 0;
    vtable = DAT_142e13ca0;

    BSResource_GetModulePath(ptempPathA, 0x104);
    BSAddTrailingSlash(ptempPathA, 0x104);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    LooseFileLocation_141b881d0* module = (LooseFileLocation_141b881d0*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    const void* const* looseVtable = DAT_142c5bbd8;
    LooseFileLocation_141b881d0* moduleResult;
    if (module)
    {
        module->flag08 = zero;
        module->vtable = looseVtable;
        BSFixedString_ctor(&module->path, ptempPathA);
        module->flags = 0x200;
        module->flag1c = 1;
        moduleResult = module;
    }
    else
    {
        moduleResult = 0;
    }
    modulePath = moduleResult;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    CacheDrive_141b881d0* cache = (CacheDrive_141b881d0*)MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, false);
    CacheDrive_141b881d0* cacheResult;
    if (cache)
    {
        cacheResult = (CacheDrive_141b881d0*)BSResource_CacheDrive_ctor(cache, 0x200, false, true);
    }
    else
    {
        cacheResult = 0;
    }
    cacheDrive = cacheResult;

    GetCurrentDirectoryA(0x103, ptempPathA);
    BSAddTrailingSlash(ptempPathA, 0x104);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    LooseFileLocation_141b881d0* current = (LooseFileLocation_141b881d0*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (current)
    {
        current->flag08 = zero;
        current->vtable = looseVtable;
        BSFixedString_ctor(&current->path, ptempPathA);
        current->flags = 0x200;
        current->flag1c = 1;
        currentDir = current;
    }
    else
    {
        currentDir = 0;
    }
}
}   // namespace f4m_141b881d0

// @f4 0x141b88390
// BSResource::LooseFileLocation::LooseFileLocation   bsresourceloosefiles.h:45
namespace f4m_141b883a0 {
extern "C" void* DAT_142c5bbd8;
extern "C" void BSFixedString_ctor(void* self);

struct LooseFileLocation_141b883a0 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[7];
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" LooseFileLocation_141b883a0* BSResource_LooseFileLocation_ctor(LooseFileLocation_141b883a0* self, uint32_t a2, uint32_t a3, uint8_t a4)
{
    self->unk08 = 0;
    self->vtable = &DAT_142c5bbd8;
    BSFixedString_ctor(&self->unk10);
    self->unk18 = a3;
    self->unk1c = a4;
    return self;
}
}   // namespace f4m_141b883a0

// @f4 0x141b88410
// BSResource::`anonymous namespace'::DefaultLocationData::~DefaultLocationData   bsresource_win32.cpp:49
namespace f4m_141b88420 {
extern "C" void* DAT_142e13ca0;
extern "C" void* DAT_145c08c40;

struct Cls_141b88420 {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
    void* ptr18;
    void* ptr20;
};

extern "C" void BSResource_DefaultLocationData_dtor(Cls_141b88420* self)
{
    self->vtable = &DAT_142e13ca0;
    if (self->ptr10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr10);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr10, 1);
    }
    if (self->ptr18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr18);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr18, 1);
    }
    if (self->ptr20 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr20);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr20, 1);
    }
    DAT_145c08c40 = nullptr;
}
}   // namespace f4m_141b88420

// @f4 0x141b88470
// BSResource::`anonymous namespace'::DefaultLocationData::`scalar deleting destructor'
namespace f4m_141b88480 {
// Reference: saved FNV niobbroot.cpp owned-polymorphic-child deleting destructor. Target adds three owned children and singleton reset.
struct Child {virtual ~Child();};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern void* DAT_145c08c40;
extern const unsigned char DAT_142e13ca0[];
namespace BSResource {
// src: RTTI DefaultLocationData in anonymous namespace under BSResource. Explicit ABI view avoids assigning a new anonymous-namespace hash.
struct DefaultLocationData {const void* vtable;void* field8;Child* first;Child* second;Child* third;DefaultLocationData* BSResource_DefaultLocationData_scalar_deleting_destructor(unsigned);};
DefaultLocationData* DefaultLocationData::BSResource_DefaultLocationData_scalar_deleting_destructor(unsigned flags){vtable=DAT_142e13ca0;delete first;delete second;delete third;DAT_145c08c40=0;if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}
}   // namespace f4m_141b88480

// @f4 0x141b88540
// BSTSingletonSDM<BSResource::`anonymous namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b88550 {
extern unsigned char DAT_145c08c50[];
extern void* DAT_145c08c40;
void* BSResource_DefaultLocationData_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145c08c40 == 0)
    {
        DAT_145c08c40 = BSResource_DefaultLocationData_ctor(DAT_145c08c50);
    }
}
}   // namespace f4m_141b88550

// @f4 0x141b88570
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DefaultLocationData> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b88580 {
extern unsigned char DAT_145c08c50[];
extern void* DAT_145c08c40;
void* BSResource_DefaultLocationData_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145c08c40 == 0)
    {
        DAT_145c08c40 = BSResource_DefaultLocationData_ctor(DAT_145c08c50);
    }
}
}   // namespace f4m_141b88580

// @f4 0x141b885a0
// BSTSingletonSDM<BSResource::`anonymous namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b885b0 {
// BSResource::`anonymous_namespace'::DefaultLocationData: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DefaultLocationData {
public:
    virtual ~BSResource_Anonymous_namespace_DefaultLocationData();
};

extern BSResource_Anonymous_namespace_DefaultLocationData* g_145c08c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_DefaultLocationDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DefaultLocationDataSDM::KillSDM()
{
    if (g_145c08c40) {
        g_145c08c40->~BSResource_Anonymous_namespace_DefaultLocationData();
        g_145c08c40 = nullptr;
    }
}
}   // namespace f4m_141b885b0

// @f4 0x141b885d0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous namespace'::DefaultLocationData> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b885e0 {
// BSResource::`anonymous_namespace'::DefaultLocationData: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DefaultLocationData {
public:
    virtual ~BSResource_Anonymous_namespace_DefaultLocationData();
};

extern BSResource_Anonymous_namespace_DefaultLocationData* g_145c08c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::DefaultLocationData>>>
struct BSResource_Anonymous_namespace_DefaultLocationDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DefaultLocationDataSDMBase::KillSDM()
{
    if (g_145c08c40) {
        g_145c08c40->~BSResource_Anonymous_namespace_DefaultLocationData();
        g_145c08c40 = nullptr;
    }
}
}   // namespace f4m_141b885e0
