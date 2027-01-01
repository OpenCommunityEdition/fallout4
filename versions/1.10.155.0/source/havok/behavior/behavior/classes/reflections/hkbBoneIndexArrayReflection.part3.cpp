#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0780
// finishLoadedObjecthkbBoneIndexArray   hkbboneindexarrayreflection.cpp:79
namespace f4m_141de0790 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142e49748[];

void finishLoadedObjecthkbBoneIndexArray_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e49748);
  }
  return;
}
}   // namespace f4m_141de0790

// @f4 0x141de07b0
// cleanupLoadedObjecthkbBoneIndexArray   hkbboneindexarrayreflection.cpp:85
namespace f4m_141de07c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBoneIndexArray_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de07c0

// @f4 0x141de07c0
// getVtablehkbBoneIndexArray   hkbboneindexarrayreflection.cpp:89
namespace f4m_141de07d0 {
extern unsigned char DAT_142e49748[];

void* getVtablehkbBoneIndexArray_f()
{
    return DAT_142e49748;
}
}   // namespace f4m_141de07d0

// @f4 0x141de07d0
// hkbBoneIndexArray::hkbBoneIndexArray   hkbboneindexarray.h:42
namespace f4m_141de07e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e49748[];

Object* hkbBoneIndexArray_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e49748;
    return apArg1;
}
}   // namespace f4m_141de07e0

// @f4 0x141de07f0
// hkbBoneIndexArray::~hkbBoneIndexArray
namespace f4m_141de0800 {
class Object_141de0800 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;

void hkbBindable_dtor(void* object);

struct Object2_141de0800 {
    uint8_t field00[0x30];
    void* data;
    uint32_t unk38;
    int32_t count;
};

void hkbBoneIndexArray_dtor(Object2_141de0800* object)
{
    int32_t count = object->count;
    object->unk38 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Object_141de0800* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    return hkbBindable_dtor(object);
}
}   // namespace f4m_141de0800

// @f4 0x141de0860
// hkbBoneIndexArray::operator delete   hkbboneindexarray.h:23
namespace f4m_141de0870 {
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

void hkbBoneIndexArray_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de0870

// @f4 0x142afa040
// `dynamic initializer for 'hkbBoneIndexArrayClass''   hkbboneindexarrayreflection.cpp:69
namespace f4m_142afa050 {
extern unsigned char hkbBoneIndexArrayClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbBoneIndexArrayClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBoneIndexArrayClass()
{
    hkClass_ctor(hkbBoneIndexArrayClass_f, "hkbBoneIndexArray", hkbBindableClass, 64, 0, 0, 0, 0, hkbBoneIndexArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afa050

// @f4 0x142afa0b0
// `dynamic initializer for 'hkbBoneIndexArrayTypeInfo''   hkbboneindexarrayreflection.cpp:111
namespace f4m_142afa0c0 {
extern const char* hkbBoneIndexArrayTypeInfo_f;
extern const char* DAT_146565e38;
extern void* DAT_146565e40;
extern void* DAT_146565e48;
extern void* DAT_146565e50;
extern unsigned __int64 DAT_146565e58;
void* getVtablehkbBoneIndexArray_f();
void finishLoadedObjecthkbBoneIndexArray_f(void* apObject);
void cleanupLoadedObjecthkbBoneIndexArray_f(void* apObject);

void init_hkbBoneIndexArrayTypeInfo()
{
	void* pType = getVtablehkbBoneIndexArray_f();
	hkbBoneIndexArrayTypeInfo_f = "hkbBoneIndexArray";
	DAT_146565e38 = "!hkbBoneIndexArray";
	DAT_146565e40 = finishLoadedObjecthkbBoneIndexArray_f;
	DAT_146565e48 = cleanupLoadedObjecthkbBoneIndexArray_f;
	DAT_146565e50 = pType;
	DAT_146565e58 = 0x40;
}
}   // namespace f4m_142afa0c0
