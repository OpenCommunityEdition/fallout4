#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1418e2380
// finishLoadedObjecthkbProjectStringData   hkbprojectstringdatareflection.cpp:78
namespace f4m_1418e2390 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbProjectStringData_ctor(void* apThis);

void finishLoadedObjecthkbProjectStringData_f(void* apThis)
{
	if (apThis)
		hkbProjectStringData_ctor(apThis);
}
}   // namespace f4m_1418e2390

// @f4 0x1418e23a0
// cleanupLoadedObjecthkbProjectStringData   hkbprojectstringdatareflection.cpp:84
namespace f4m_1418e23b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbProjectStringData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e23b0

// @f4 0x1418e23b0
// getVtablehkbProjectStringData   hkbprojectstringdatareflection.cpp:88
namespace f4m_1418e23c0 {
// src: REASONED 0x1418e23c0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaultProjectStringDataName()
{
    hkbProjectStringData data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_1418e23c0

// @f4 0x1418e23f0
// hkbProjectStringData::hkbProjectStringData   hkbprojectstringdata.h:75
namespace f4m_1418e2400 {
// src: PC_PDB_2019 0x1418e2400 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

extern char DAT_142dd31a8[];

void* hkStringPtr_ctor(void* self);
void* hkStringPtr_ctor_2(void* self, hkFinishLoadedObjectFlag);

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag);

    void* vtable00;
    uint8_t pad08[0x8];
    uint8_t m_animationFilenames[0x10];   // 10 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_behaviorFilenames[0x10];   // 20 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_characterFilenames[0x10];   // 30 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_eventNames[0x10];   // 40 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_animationPath[0x8];   // 50 hkStringPtr
    uint8_t m_behaviorPath[0x8];   // 58 hkStringPtr
    uint8_t m_characterPath[0x8];   // 60 hkStringPtr
    uint8_t m_scriptsPath[0x8];   // 68 hkStringPtr
    uint8_t m_fullPathToSource[0x8];   // 70 hkStringPtr
    uint8_t m_rootPath[0x8];   // 78 hkStringPtr
};

hkbProjectStringData::hkbProjectStringData(hkFinishLoadedObjectFlag flag)
{
    ((void**)this)[0] = (void*)DAT_142dd31a8;
    hkStringPtr_ctor_2(&m_animationPath, flag);
    hkStringPtr_ctor_2(&m_behaviorPath, flag);
    hkStringPtr_ctor_2(&m_characterPath, flag);
    hkStringPtr_ctor_2(&m_scriptsPath, flag);
    hkStringPtr_ctor_2(&m_fullPathToSource, flag);
    hkStringPtr_ctor(&m_rootPath);
}
}   // namespace f4m_1418e2400

// @f4 0x1418e2660
// hkbProjectStringData::operator delete   hkbprojectstringdata.h:22
namespace f4m_1418e2670 {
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

void hkbProjectStringData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e2670

// @f4 0x1418e26b0
// hkbProjectStringData::`scalar deleting destructor'
namespace f4m_1418e26c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void f0();
    virtual void f1();
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkbProjectStringData {
public:
    virtual ~hkbProjectStringData();
    uint16_t m_propertyBag;
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

// src: PC_PDB_2019 0x1418e26c0
void* hkbProjectStringData_scalar_deleting_destructor(hkbProjectStringData* self, unsigned int flags) {
    self->hkbProjectStringData::~hkbProjectStringData();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x80 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_1418e26c0

// @f4 0x142ae2e90
// `dynamic initializer for 'hkbProjectStringDataClass''   hkbprojectstringdatareflection.cpp:68
namespace f4m_142ae2ea0 {
extern unsigned char hkbProjectStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbProjectStringDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbProjectStringDataClass()
{
    hkClass_ctor(hkbProjectStringDataClass_f, "hkbProjectStringData", hkReferencedObjectClass_f, 128, 0, 0, 0, 0, hkbProjectStringDataClass_Members, 10, 0, 0, 0, 2);
}
}   // namespace f4m_142ae2ea0

// @f4 0x142ae2f00
// `dynamic initializer for 'hkbProjectStringDataTypeInfo''   hkbprojectstringdatareflection.cpp:110
namespace f4m_142ae2f10 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbProjectStringData_f();
void finishLoadedObjecthkbProjectStringData_f();
void cleanupLoadedObjecthkbProjectStringData_f();

extern const char* hkbProjectStringDataTypeInfo_f;
extern const char* DAT_145b07ae8;
extern void (*DAT_145b07af0)();
extern void (*DAT_145b07af8)();
extern void* DAT_145b07b00;
extern uint64_t DAT_145b07b08;

void init_hkbProjectStringDataTypeInfo()
{
    void* parent = getVtablehkbProjectStringData_f();
    DAT_145b07b08 = 0x80;
    hkbProjectStringDataTypeInfo_f = "hkbProjectStringData";
    DAT_145b07ae8 = "!hkbProjectStringData";
    DAT_145b07af0 = finishLoadedObjecthkbProjectStringData_f;
    DAT_145b07af8 = cleanupLoadedObjecthkbProjectStringData_f;
    DAT_145b07b00 = parent;
}
}   // namespace f4m_142ae2f10
