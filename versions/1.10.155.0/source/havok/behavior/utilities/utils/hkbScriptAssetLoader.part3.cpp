#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141a5dae0
// hkbScriptAssetLoader::~hkbScriptAssetLoader   hkbscriptassetloader.cpp:29
namespace f4m_141a5daf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dfcd28[];
void hkCachedHashMap_dtor(void*);
void hkbScriptAssetLoader_clearEntries(Object*);
void hkStorageStringMap_clear(void*);

void* hkbScriptAssetLoader_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dfcd28;
    hkbScriptAssetLoader_clearEntries(apArg1);
    hkStorageStringMap_clear(&apArg1->m18);
    hkCachedHashMap_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a5daf0

// @f4 0x141a5de30
// hkbScriptAssetLoader::clearEntries   hkbscriptassetloader.cpp:72
namespace f4m_141a5de40 {
class hkbScriptAssetLoader;
class hkbScriptAssetLoader {
public:
    virtual void clearEntries();
};

extern uint8_t * hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(uint8_t *);
void hkString_strFree(char *, uint8_t *);
void hkCachedHashMap_clear(uint8_t *);
uint8_t * hkCachedHashMap_getIterator(uint8_t *);
uint64_t hkCachedHashMap_getKey(uint8_t *, uint8_t *);
uint8_t * hkCachedHashMap_getNext(uint8_t *, uint8_t *);
uint64_t hkCachedHashMap_getValue(uint8_t *, uint8_t *);
uint8_t * hkCachedHashMap_isValid(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x141a5de40
void hkbScriptAssetLoader::clearEntries()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t *v1;
    uint64_t _Var2;
    uint8_t * v3;
    char *v4;

    this_00 = (uint8_t *)(self + 0x18);
    {
    uint8_t home_8;
    v1 = hkCachedHashMap_getIterator(this_00);
    hkCachedHashMap_isValid(this_00,&home_8,v1);
    while (home_8 != (uint8_t)0x0) {
        _Var2 = hkCachedHashMap_getValue(this_00,v1);
        *(uint32_t *)(_Var2 + 0x10) = 0;
        if ((int)*(uint32_t *)(_Var2 + 0x14) >= 0) {
            (*(void (**)(uint8_t * *, uint64_t, uint32_t))(hkContainerHeapAllocator_s_alloc + 0x20))(&hkContainerHeapAllocator_s_alloc,*(uint64_t *)(_Var2 + 8), *(uint32_t *)(_Var2 + 0x14) & 0x3fffffff);
        }
        *(uint64_t *)(_Var2 + 8) = 0;
        *(uint32_t *)(_Var2 + 0x14) = 0x80000000;
        hkStringPtr_dtor((uint8_t *)(_Var2 + 0x18));
        *(uint32_t *)(_Var2 + 0x10) = 0;
        if ((int)*(uint32_t *)(_Var2 + 0x14) >= 0) {
            (*(void (**)(uint8_t * *, uint64_t, uint32_t))(hkContainerHeapAllocator_s_alloc + 0x20))(&hkContainerHeapAllocator_s_alloc,*(uint64_t *)(_Var2 + 8), *(uint32_t *)(_Var2 + 0x14) & 0x3fffffff);
        }
        *(uint64_t *)(_Var2 + 8) = 0;
        *(uint32_t *)(_Var2 + 0x14) = 0x80000000;
        v3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        (*(void (**)(int64_t *, uint64_t, uint64_t))(**(int64_t **)((int64_t)v3 + 0x58) + 0x10))(*(int64_t **)((int64_t)v3 + 0x58),_Var2,0x20);
        v1 = hkCachedHashMap_getNext(this_00,v1);
        hkCachedHashMap_isValid(this_00,&home_8,v1);
    }
    }
    {
    uint8_t home_8;
    v1 = hkCachedHashMap_getIterator(this_00);
    hkCachedHashMap_isValid(this_00,&home_8,v1);
    while (home_8 != (uint8_t)0x0) {
        v4 = (char *)hkCachedHashMap_getKey(this_00,v1);
        hkString_strFree(v4,(uint8_t *)&hkContainerHeapAllocator_s_alloc);
        v1 = hkCachedHashMap_getNext(this_00,v1);
        hkCachedHashMap_isValid(this_00,&home_8,v1);
    }
    }
    hkCachedHashMap_clear(this_00);
    return;
}
}   // namespace f4m_141a5de40

// @f4 0x141a5dfc0
// hkbScriptAssetLoader::accessScriptEntries   hkbscriptassetloader.cpp:67
namespace f4m_141a5dfd0 {
struct Obj_141a5dfd0
{
    char pad[24];
    char f;
    void* hkbScriptAssetLoader_accessScriptEntries();
};

void* Obj_141a5dfd0::hkbScriptAssetLoader_accessScriptEntries()
{
    return &f;
}
}   // namespace f4m_141a5dfd0

// @f4 0x141a5e040
// hkbScriptAssetLoader::ScriptEntry::~ScriptEntry
namespace f4m_141a5e050 {
class Allocator_141a5e050 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* obj);

struct Object_141a5e050 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
    uint32_t unk18;
    uint32_t unk1c;
};

void hkbScriptAssetLoader_ScriptEntry_dtor(Object_141a5e050* buffer)
{
    hkStringPtr_dtor(&buffer->unk18);

    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        reinterpret_cast<Allocator_141a5e050&>(hkContainerHeapAllocator_s_alloc).unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5e050

// @f4 0x141a5e0a0
// hkbScriptAssetLoader::ScriptEntry::operator new   hkbscriptassetloader.h:26
namespace f4m_141a5e0b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbScriptAssetLoader_ScriptEntry_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141a5e0b0

// @f4 0x141a5e0d0
// hkbScriptAssetLoader::ScriptEntry::operator delete   hkbscriptassetloader.h:26
namespace f4m_141a5e0e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbScriptAssetLoader_ScriptEntry_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141a5e0e0

// @f4 0x141a5e160
// hkbScriptAssetLoader::ScriptEntry::`scalar deleting destructor'
namespace f4m_141a5e170 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkStringPtr
{
public:
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

class hkContainerCharArray
{
public:
    ~hkContainerCharArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbScriptAssetLoader
{
public:
    // src: PC_PDB_2019 0x141a5e170
    struct ScriptEntry
    {
        static void operator delete(void* p, size_t nbytes)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
        }

        void* hkbScriptAssetLoader_ScriptEntry_scalar_deleting_destructor(uint32_t flags);

        bool m_precompiled;                 // 0x00
        hkContainerCharArray m_content;     // 0x08
        hkStringPtr m_filePath;             // 0x18
    };
};

void* hkbScriptAssetLoader::ScriptEntry::hkbScriptAssetLoader_ScriptEntry_scalar_deleting_destructor(uint32_t flags)
{
    this->ScriptEntry::~ScriptEntry();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141a5e170
