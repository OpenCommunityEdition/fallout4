#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4810
// hkbJigglerGroup::staticClass   hkbjigglergroupreflection.cpp:208
namespace f4m_141de4820 {
extern unsigned char hkbJigglerGroupClass_f[];

void* hkbJigglerGroup_staticClass()
{
    return hkbJigglerGroupClass_f;
}
}   // namespace f4m_141de4820

// @f4 0x141de4820
// finishLoadedObjecthkbJigglerGroup   hkbjigglergroupreflection.cpp:215
namespace f4m_141de4830 {
extern uint8_t DAT_142e56388[];

void finishLoadedObjecthkbJigglerGroup_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e56388);
  }
  return;
}
}   // namespace f4m_141de4830

// @f4 0x141de4850
// cleanupLoadedObjecthkbJigglerGroup   hkbjigglergroupreflection.cpp:221
namespace f4m_141de4860 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbJigglerGroup_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4860

// @f4 0x141de4860
// getVtablehkbJigglerGroup   hkbjigglergroupreflection.cpp:225
namespace f4m_141de4870 {
extern unsigned char DAT_142e56388[];

void* getVtablehkbJigglerGroup_f()
{
    return DAT_142e56388;
}
}   // namespace f4m_141de4870

// @f4 0x141de4870
// hkRefPtr<hkbBoneIndexArray>::hkRefPtr<hkbBoneIndexArray>   hkrefptr.inl:15
namespace f4m_141de4880 {
struct Obj_141de4880
{
    void* hkRefPtr_ctor();
};

void* Obj_141de4880::hkRefPtr_ctor()
{
    return this;
}
}   // namespace f4m_141de4880

// @f4 0x141de4880
// hkbJigglerGroup::hkbJigglerGroup   hkbjigglergroup.h:82
namespace f4m_141de4890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e56388[];

Object* hkbJigglerGroup_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e56388;
    return apArg1;
}
}   // namespace f4m_141de4890

// @f4 0x141de48a0
// hkRefPtr<hkbBoneIndexArray>::~hkRefPtr<hkbBoneIndexArray>   hkrefptr.inl:61
namespace f4m_141de48b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141de48b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141de48b0();
};

hkRefPtr_141de48b0::~hkRefPtr_141de48b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141de48b0

// @f4 0x141de4910
// hkbJigglerGroup::operator delete   hkbjigglergroup.h:24
namespace f4m_141de4920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbJigglerGroup_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4920

// @f4 0x141de4960
// hkbJigglerGroup::`scalar deleting destructor'
namespace f4m_141de4970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbJigglerGroup_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de4970(hkObj* self, uint32_t flags) {
    hkbJigglerGroup_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de4970

// @f4 0x142afd160
// `dynamic initializer for 'hkbJigglerGroupClass''   hkbjigglergroupreflection.cpp:205
namespace f4m_142afd170 {
extern unsigned char hkbJigglerGroupClass_Members[];
extern unsigned char hkbJigglerGroup_Default[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbJigglerGroupClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerGroupClass()
{
    hkClass_ctor(hkbJigglerGroupClass_f, "hkbJigglerGroup", hkbBindableClass, 88, 0, 0, 0, 0, hkbJigglerGroupClass_Members, 10, hkbJigglerGroup_Default, 0, 0, 1);
}
}   // namespace f4m_142afd170

// @f4 0x142afd1d0
// `dynamic initializer for 'hkbJigglerGroupTypeInfo''   hkbjigglergroupreflection.cpp:247
namespace f4m_142afd1e0 {
extern const void* hkbJigglerGroupTypeInfo_f;
extern const void* DAT_146567c48;
extern void (*DAT_146567c50)();
extern void (*DAT_146567c58)();
extern void* DAT_146567c60;
extern unsigned __int64 DAT_146567c68;
extern char DAT_142e563c0[];
extern char DAT_142e563d0[];
void* getVtablehkbJigglerGroup_f();
void finishLoadedObjecthkbJigglerGroup_f();
void cleanupLoadedObjecthkbJigglerGroup_f();

void init_hkbJigglerGroupTypeInfo()
{
	void* pResult = getVtablehkbJigglerGroup_f();
	hkbJigglerGroupTypeInfo_f = DAT_142e563c0;
	DAT_146567c48 = DAT_142e563d0;
	DAT_146567c50 = finishLoadedObjecthkbJigglerGroup_f;
	DAT_146567c58 = cleanupLoadedObjecthkbJigglerGroup_f;
	DAT_146567c60 = pResult;
	DAT_146567c68 = 0x58;
}
}   // namespace f4m_142afd1e0
