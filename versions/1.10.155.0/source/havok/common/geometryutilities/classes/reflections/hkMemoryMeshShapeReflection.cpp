#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0310
// finishLoadedObjecthkMemoryMeshShapeSection   hkmemorymeshshapereflection.cpp:80
namespace f4m_141df0320 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMemoryMeshShapeSection_f() {
}
}   // namespace f4m_141df0320

// @f4 0x141df0320
// cleanupLoadedObjecthkMemoryMeshShapeSection   hkmemorymeshshapereflection.cpp:86
namespace f4m_141df0330 {
void hkMemoryMeshShape_Section_dtor();

void cleanupLoadedObjecthkMemoryMeshShapeSection_f(void)
{
    hkMemoryMeshShape_Section_dtor();
    return;
}
}   // namespace f4m_141df0330

// @f4 0x141df0330
// finishLoadedObjecthkMemoryMeshShape   hkmemorymeshshapereflection.cpp:137
namespace f4m_141df0340 {
void hkMemoryMeshShape_ctor(void* object);

void finishLoadedObjecthkMemoryMeshShape_f(void* object)
{
    if (object != 0)
        hkMemoryMeshShape_ctor(object);
}
}   // namespace f4m_141df0340

// @f4 0x141df0350
// cleanupLoadedObjecthkMemoryMeshShape   hkmemorymeshshapereflection.cpp:143
namespace f4m_141df0360 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0360

// @f4 0x141df0360
// getVtablehkMemoryMeshShape   hkmemorymeshshapereflection.cpp:147
namespace f4m_141df0370 {
// src: PC_PDB_2019 0x141df0370
// getVtablehkMemoryMeshShape
// Returns the vtable pointer a freshly constructed memory mesh shape carries in its
// first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hkMemoryMeshShape
{
public:
    hkMemoryMeshShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehkMemoryMeshShape()
{
    hkMemoryMeshShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141df0370

// @f4 0x141df03b0
// hkRefPtr<hkMeshMaterial>::~hkRefPtr<hkMeshMaterial>   hkrefptr.inl:61
namespace f4m_141df03c0 {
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

struct hkRefPtr_141df03c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141df03c0();
};

hkRefPtr_141df03c0::~hkRefPtr_141df03c0() {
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
}   // namespace f4m_141df03c0

// @f4 0x141df0410
// hkRefPtr<hkMeshVertexBuffer>::~hkRefPtr<hkMeshVertexBuffer>   hkrefptr.inl:61
namespace f4m_141df0420 {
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

struct hkRefPtr_141df0420 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141df0420();
};

hkRefPtr_141df0420::~hkRefPtr_141df0420() {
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
}   // namespace f4m_141df0420

// @f4 0x141df0470
// hkMemoryMeshShape::Section::~Section
namespace f4m_141df0480 {
class Allocator;

struct RefObject_141df0480
{
    virtual void unk00_141df0480();
    virtual void unk08_141df0480();
    virtual void unk10_141df0480();
    virtual void release_141df0480();

    union
    {
        uint32_t packed;            
        struct
        {
            uint16_t refCount;      
            uint16_t latch;         
        } halves;
    };
};

struct TaskVTable_141df0480
{
    void (*unk00_141df0480)();
    void (*unk08_141df0480)();
    void (*unk10_141df0480)();
    void (*unk18_141df0480)();
    void (*unk20_141df0480)(void* self, void* ptr, uint32_t count);
};

struct TaskManager_141df0480
{
    TaskVTable_141df0480* vtable;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Handle_141df0480
{
    RefObject_141df0480* first;     
    RefObject_141df0480* second;    
    void* context;                  
    uint32_t count;                 
    uint32_t flags;                 
};

static inline void ReleaseRef_141df0480(RefObject_141df0480* object)
{
    if (object == 0)
        return;
    if (object->halves.latch == 0)
        return;

    uint32_t oldCount;
    uint32_t newCount;
    do
    {
        oldCount = object->packed;
        newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
    } while (_InterlockedCompareExchange((long*)&object->packed, (long)newCount, (long)oldCount) != (long)oldCount);

    if ((newCount & 0xffffu) == 0)
        object->release_141df0480();
}

void hkMemoryMeshShape_Section_dtor(Handle_141df0480* handle)
{
    uint32_t flags = handle->flags;
    handle->count = 0;

    if ((flags & 0x80000000u) == 0)
        (*reinterpret_cast<TaskManager_141df0480*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20_141df0480(reinterpret_cast<TaskManager_141df0480*>(&hkContainerHeapAllocator_s_alloc), handle->context, (flags & 0x3fffffffu) * 2u);

    handle->context = 0;
    (&handle->flags)[0] = 0x80000000u;

    ReleaseRef_141df0480(handle->second);
    (&handle->second)[0] = 0;

    ReleaseRef_141df0480(handle->first);
    handle->first = 0;
}
}   // namespace f4m_141df0480

// @f4 0x141df0570
// hkMemoryMeshShape::Section::operator delete   hkmemorymeshshape.h:31
namespace f4m_141df0580 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemoryMeshShape_Section_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace f4m_141df0580

// @f4 0x141df05b0
// hkMemoryMeshShape::Section::`scalar deleting destructor'
namespace f4m_141df05c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshShape_Section_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141df05c0(void* self, uint32_t flags) {
    hkMemoryMeshShape_Section_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace f4m_141df05c0

// @f4 0x142b05ef0
// `dynamic initializer for 'hkMemoryMeshShapeClass''   hkmemorymeshshapereflection.cpp:127
namespace f4m_142b05f00 {
extern unsigned char hkMemoryMeshShape_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkMemoryMeshShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshShapeClass()
{
    hkClass_ctor(hkMemoryMeshShapeClass_f, "hkMemoryMeshShape", hkMeshShapeClass, 72, 0, 0, 0, 0, hkMemoryMeshShape_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b05f00

// @f4 0x142b05f60
// `dynamic initializer for 'hkMemoryMeshShapeSectionClass''   hkmemorymeshshapereflection.cpp:70
namespace f4m_142b05f70 {
extern unsigned char hkMemoryMeshShape_SectionClass_Members_f[];
extern unsigned char hkMemoryMeshShapeSectionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshShapeSectionClass()
{
    hkClass_ctor(hkMemoryMeshShapeSectionClass_f, "hkMemoryMeshShapeSection", 0, 56, 0, 0, 0, 0, hkMemoryMeshShape_SectionClass_Members_f, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b05f70

// @f4 0x142b05fc0
// `dynamic initializer for 'hkMemoryMeshShapeTypeInfo''   hkmemorymeshshapereflection.cpp:169
namespace f4m_142b05fd0 {
extern const void* hkMemoryMeshShapeTypeInfo_f;
extern const void* DAT_14656d8f8;
extern void (*DAT_14656d900)();
extern void (*DAT_14656d908)();
extern void* DAT_14656d910;
extern unsigned __int64 DAT_14656d918;
extern char DAT_142e71e88[];
extern char DAT_142e71ea0[];
void* getVtablehkMemoryMeshShape_f();
void finishLoadedObjecthkMemoryMeshShape_f();
void cleanupLoadedObjecthkMemoryMeshShape_f();

void init_hkMemoryMeshShapeTypeInfo()
{
	void* pResult = getVtablehkMemoryMeshShape_f();
	hkMemoryMeshShapeTypeInfo_f = DAT_142e71e88;
	DAT_14656d8f8 = DAT_142e71ea0;
	DAT_14656d900 = finishLoadedObjecthkMemoryMeshShape_f;
	DAT_14656d908 = cleanupLoadedObjecthkMemoryMeshShape_f;
	DAT_14656d910 = pResult;
	DAT_14656d918 = 0x48;
}
}   // namespace f4m_142b05fd0

// @f4 0x142b06020
// `dynamic initializer for 'hkMemoryMeshShape_SectionClass_Members''   hkmemorymeshshapereflection.cpp:49
namespace f4m_142b06030 {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t DAT_14385cc58;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t DAT_14385cca8;

// src: REASONED; Copies two static values in order.
void init_hkMemoryMeshShape_SectionClass_Members() {
    DAT_14385cc58 = hkMeshSectionPrimitiveTypeEnum;
    DAT_14385cca8 = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace f4m_142b06030
