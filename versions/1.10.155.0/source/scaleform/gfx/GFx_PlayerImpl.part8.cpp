#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include <stddef.h>
#include <cstdarg>
#include <math.h>

// @f4 0x1420f4970
// Scaleform::Render::ContextImpl::Context::CreateEntry<Scaleform::Render::TreeContainer>   render_context.h:744
namespace f4m_1420f4980 {
struct Object;
class Type1_0;
struct Result0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual Result0* V10(unsigned int, unsigned int);
};

struct Result0
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};

extern char DAT_142eb44e0[];
void TreeNode_NodeData_ctor(Result0*, unsigned int);
void ContextImpl_Context_createEntryHelper(Object*, Result0*);

void ContextImpl_Context_CreateEntry(Object* apThis)
{
	Result0* r0 = apThis->p0->V10(0xa0, 0);
	if (r0)
	{
	TreeNode_NodeData_ctor(r0, 2);
	r0->p0 = DAT_142eb44e0;
	r0->u98 = 0;
	r0->u90 = 0;
	}
	ContextImpl_Context_createEntryHelper(apThis, r0);
}
}   // namespace f4m_1420f4980

// @f4 0x1420f49e0
// Scaleform::Render::ContextImpl::Context::CreateEntry<Scaleform::Render::TreeRoot>   render_context.h:744
namespace f4m_1420f49f0 {
struct MovieInstance;
struct MovieHeap;
struct MovieContext;
struct AllocationInfo;

struct MovieHeapDispatch {
    void (*heapMethods[10])();
    void* (*Allocate)(MovieHeap* heap, size_t size, const AllocationInfo* info);
};

struct MovieHeap {
    const MovieHeapDispatch* dispatch;
};

extern void TreeRoot_NodeData_ctor(MovieInstance* instance);
extern void ContextImpl_Context_createEntryHelper(MovieContext* context, MovieInstance* instance);

struct MovieContext {
    MovieHeap* heap;

    void ContextImpl_Context_CreateEntry_2();
};

void MovieContext::ContextImpl_Context_CreateEntry_2() {
    const size_t instanceSize = 0xd0;
    MovieInstance* instance = static_cast<MovieInstance*>(
        heap->dispatch->Allocate(heap, instanceSize, 0));
    if (instance) {
        TreeRoot_NodeData_ctor(instance);
    }
    return ContextImpl_Context_createEntryHelper(this, instance);
}
}   // namespace f4m_1420f49f0

// @f4 0x1420f7ed0
// Scaleform::GFx::MovieImpl::ReturnValueHolder::ReturnValueHolder   gfx_playerimpl.h:418
namespace f4m_1420f7ee0 {
extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* self, const char* name, uint32_t a, uint32_t b);
extern "C" void GFx_ASStringNode_ReleaseNode(void* self);
extern "C" char DAT_142c4bb83;

struct Cls_1420f7ee0 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct RefCounted_1420f7ee0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_1420f7ee0* MovieImpl_ReturnValueHolder_ctor(Cls_1420f7ee0* self, void* arg)
{
    self->unk00 = nullptr;
    self->unk08 = 0;
    void* rax = GFx_ASStringManager_CreateConstStringNode(arg, &DAT_142c4bb83, 0, 0);
    RefCounted_1420f7ee0* rc = static_cast<RefCounted_1420f7ee0*>(rax);
    ++rc->refCount;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = rax;
    long ecx = rc->refCount;
    rc->refCount = ecx;
    if (ecx == 0) {
        GFx_ASStringNode_ReleaseNode(rax);
    }
    self->unk30 = 0;
    return self;
}
}   // namespace f4m_1420f7ee0

// @f4 0x1420f7f40
// Scaleform::Render::ScreenToWorld::ScreenToWorld   render_screentoworld.h:39
namespace f4m_1420f7f50 {
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

uint64_t Render_ScreenToWorld_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0x7f7fffff;
    memset_f((arg1 + 16), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = 0x3f800000;
    memset_f(arg1 + 0x50, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30));
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = 0x3f800000;
    memset_f(arg1 + 0x80, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30));
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = 0x3f800000;
    memset_f(arg1 + 0xb0, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc4) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xd8) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xec) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_1420f7f50

// @f4 0x1420f82c0
// Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,2,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1420f82d0 {
void Scaleform_RefCountNTSImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountNTSImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1420f82d0

// @f4 0x1420f8cf0
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>,327,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>,327,Scaleform::ArrayDefaultPolic
namespace f4m_1420f8d00 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_1420f8d00

// @f4 0x1420f8d50
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327,Scaleform::ArrayDefaultPolicy>
namespace f4m_1420f8d60 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayLH_dtor(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            Scaleform_RefCountNTSImpl_Release(*p);
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace f4m_1420f8d60

// @f4 0x1420f9d10
// Scaleform::GFx::MovieImpl::ReturnValueHolder::~ReturnValueHolder   gfx_playerimpl.h:419
namespace f4m_1420f9d20 {
// The manager's vtable: slot 12 detaches the object.  src: reasoned name
struct ManagerVtbl {
    void* m_pad00[0x0c];
    void (*slot12)(void* self, void* pObject);   // +0x60
};

// The global manager.  src: reasoned name
struct Manager {
    ManagerVtbl* m_pVtable;   // +0x00
};

// The global manager pointer.  src: data in the executable
extern "C" Manager* Scaleform_Memory_pGlobalHeap;

// Releases the object's extra data.  src: traced callee
extern "C" void Scaleform_ArrayDataCC_dtor(void* pData);

// The object holding the payload and the extra data.  src: reasoned name
struct Self {
    void* m_pField00;      // +0x00
    uint8_t m_pad08[0x08];
    uint8_t m_kField10[1]; // +0x10
};

// Detaches the payload from the manager and releases the extra data.
// src: reasoned name
void MovieImpl_ReturnValueHolder_dtor(Self* self)
{
    void* pObject = self->m_pField00;
    if (pObject != NULL)
    {
        Manager* pManager = Scaleform_Memory_pGlobalHeap;
        pManager->m_pVtable->slot12(pManager, pObject);
    }

    Scaleform_ArrayDataCC_dtor(self->m_kField10);
}
}   // namespace f4m_1420f9d20

// @f4 0x1420fb190
// Scaleform::GFx::FocusGroupDescr::`default constructor closure'
namespace f4m_1420fb1a0 {
class Allocator_1420fb1a0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void* Query(void* self);     // 0x78
};

extern Allocator_1420fb1a0* Scaleform_Memory_pGlobalHeap;

struct OwnedPair_1420fb1a0
{
    void* f20;
    void* f28;
    void Init(void* o) { f20 = o; f28 = 0; }
};

struct Object_1420fb1a0
{
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    OwnedPair_1420fb1a0 pair;
    void* f30;
    int f38;
    void* f40;
    void* f48;
    int16_t f50;
};

void GFx_FocusGroupDescr_default_constructor_closure(Object_1420fb1a0* self)
{
    self->f00 = 0;
    void* owner = Scaleform_Memory_pGlobalHeap->Query(self);
    self->f08 = 0;
    self->f10 = 0;
    self->f18 = 0;
    self->pair.Init(owner);
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
}
}   // namespace f4m_1420fb1a0

// @f4 0x1420fb6d0
// Scaleform::GFx::MovieImpl::`scalar deleting destructor'
namespace f4m_1420fb6e0 {
extern "C" void GFx_MovieImpl_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *GFx_MovieImpl_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::GFx_MovieImpl_scalar_deleting_destructor(unsigned int flag)
{
    GFx_MovieImpl_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1420fb6e0

// @f4 0x1420fb7f0
// Scaleform::GFx::MovieImpl::ReturnValueHolder::`scalar deleting destructor'
namespace f4m_1420fb800 {
// A heap object reached through its function table; slot 12 frees a block.
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataCC_dtor(void* member);

// src: reasoned name (frees the owned block, destroys the member at +0x10, then deletes itself when bit 0 is set)
void** DestroyHeapBlockOwner(void** owner, unsigned int flags)
{
    if (owner[0]) {
        Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner[0]);
    }
    Scaleform_ArrayDataCC_dtor(owner + 2);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, owner);
    }
    return owner;
}
}   // namespace f4m_1420fb800

// @f4 0x1420fb9e0
// Scaleform::GFx::MovieImpl::AddIndirectTransformPair   gfx_playerimpl.cpp:5738
namespace f4m_1420fb9f0 {
struct ArrayEntry_1420fb9f0 {
    void* object;       // 0x00
    void* owner;        // 0x08
    void* extra;        // 0x10
    uint32_t flags;     // 0x18
    uint32_t pad1C;     // 0x1C
};

struct Array_1420fb9f0 {
    ArrayEntry_1420fb9f0* data; // 0x00
    uint64_t count;             // 0x08
    uint64_t capacity;          // 0x10
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(Array_1420fb9f0* arr, Array_1420fb9f0* arr2, uint64_t newCount);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* obj);
extern "C" void ContextImpl_Entry_destroyHelper(void* obj);

void GFx_MovieImpl_AddIndirectTransformPair(void* self, void* extra, void* object, void* owner) {
    Array_1420fb9f0* arr;
    ArrayEntry_1420fb9f0* entry;

    if (object != NULL) {
        ++*(uint64_t*)((char*)object + 8);
    }
    if (owner != NULL) {
        ++*(uint32_t*)((char*)owner + 8);
    }
    if (extra != NULL) {
        ++*(uint32_t*)((char*)extra + 8);
    }

    arr = (Array_1420fb9f0*)((char*)self + 0x3128);
    Scaleform_ArrayDataBase_ResizeNoConstruct(arr, arr, arr->count + 1);

    entry = &arr->data[arr->count - 1];
    if (entry != NULL) {
        if (object != NULL) {
            ++*(uint64_t*)((char*)object + 8);
        }
        entry->object = object;
        if (owner != NULL) {
            ++*(uint32_t*)((char*)owner + 8);
        }
        entry->owner = owner;
        if (extra != NULL) {
            ++*(uint32_t*)((char*)extra + 8);
        }
        entry->extra = extra;
        entry->flags = 0xFFFFFFFF;
    }

    if (extra != NULL) {
        Scaleform_RefCountNTSImpl_Release(extra);
    }
    if (owner != NULL) {
        Scaleform_RefCountNTSImpl_Release(owner);
    }
    if (object != NULL) {
        if (--*(uint64_t*)((char*)object + 8) == 0) {
            ContextImpl_Entry_destroyHelper(object);
        }
    }
}
}   // namespace f4m_1420fb9f0

// @f4 0x1420fbac0
// Scaleform::GFx::MovieImpl::AddIntervalTimer   gfx_playerimpl.cpp:3338
namespace f4m_1420fbad0 {
class DispatchInterface1420fbad0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);
uint64_t Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint32_t GFx_MovieImpl_AddIntervalTimer(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x2940) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x2940) + 1);
    const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2940);
    reinterpret_cast<DispatchInterface1420fbad0_27*>(arg2)->Invoke(value271);
    Scaleform_RefCountImpl_AddRef(arg2);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2930);
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(arg1 + 0x2928, arg1 + 0x2928, (value501 + 1));
    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2930);
    const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2928);
    if (!(value861 + ((value791 - 1) * 8) == 0)) {
        Scaleform_RefCountImpl_AddRef(arg2);
        *reinterpret_cast<uint64_t*>(value861 + ((value791 - 1) * 8)) = arg2;
    }
    Scaleform_RefCountImpl_Release(arg2);
    const uint32_t value1241 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2940);
    return value1241;
}
}   // namespace f4m_1420fbad0

// @f4 0x1420fbbc0
// Scaleform::GFx::MovieImpl::AddLoadQueueEntry   gfx_playerimpl.cpp:773
namespace f4m_1420fbbd0 {
struct Node_1420fbbd0 {
    char pad00[8];
    Node_1420fbbd0* next;   // 0x08
    char pad10[0x10];
    uint32_t id;            // 0x20
};

struct List_1420fbbd0 {
    char pad00[0x20];
    Node_1420fbbd0* head;   // 0x20
    uint32_t counter;       // 0x28
    void GFx_MovieImpl_AddLoadQueueEntry(Node_1420fbbd0* node);
};

void List_1420fbbd0::GFx_MovieImpl_AddLoadQueueEntry(Node_1420fbbd0* node)
{
    ++counter;
    node->id = counter;
    Node_1420fbbd0* cur = head;
    if (!cur) {
        head = node;
        return;
    }
    while (cur->next)
        cur = cur->next;
    cur->next = node;
}
}   // namespace f4m_1420fbbd0

// @f4 0x1420fbc00
// Scaleform::GFx::MovieImpl::AddLoadQueueEntryMT   gfx_playerimpl.cpp:792
namespace f4m_1420fbc10 {
// List node: next@+8, prev@+0x10, payload ptr@+0x20.
struct Node90 {
    uint64_t unk00;
    void* f08;              // next
    void* f10;              // prev
    char pad1[8];           // Q4 debt
    void* f20;              // payload
};

// Payload target: dword at +0x20.
struct Dst90 {
    char pad1[0x20];        // Q4 debt
    int f20;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1420fbc10 {
public:
    char pad1[0x28];        // Q4 debt
    volatile int f28;       // +0x28 counter (volatile: inc + separate reload)

    void GFx_MovieImpl_AddLoadQueueEntryMT(Node90* p2);
};

void Cls1420fbc10::GFx_MovieImpl_AddLoadQueueEntryMT(Node90* p2)
{
    f28++;
    ((Dst90*)p2->f20)->f20 = f28;
    Node90* cur = *(Node90**)((char*)this + 0x2f90);
    if (!cur) {
        *(Node90**)((char*)this + 0x2f90) = p2;
        return;
    }
    while (cur->f08) {
        cur = (Node90*)cur->f08;
    }
    cur->f08 = p2;
    p2->f10 = cur;
}
}   // namespace f4m_1420fbc10

// @f4 0x1420fbd80
// Scaleform::GFx::MovieImpl::AddStickyVariableNode   gfx_playerimpl.cpp:3744
namespace f4m_1420fbd90 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01(__int64);
};
struct VObject2 {
    virtual void Unk_00(int);
};

__int64 Scaleform_HashSetBase_findIndexCore_2(__int64, __int64, __int64);
void Scaleform_Hash_Set(__int64, __int64, __int64);

void GFx_MovieImpl_AddStickyVariableNode(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    ptr = obj + 10488;
    ptr2 = obj3;
    ptr3 = *(__int64*)ptr;
    if (ptr3 != 0) {
        value = Scaleform_HashSetBase_findIndexCore_2(ptr, obj2, (unsigned int)*(int*)((char*)*(__int64*)obj2 + 0x1c) & *(__int64*)((char*)ptr3 + 8));
        if (value >= 0) {
            ptr4 = ptr3 + ((value + (value << 1) + 3) << 3);
            if (ptr4 != 0) {
                ptr5 = *(__int64*)((char*)ptr4 + 8);
                if (ptr5 != 0) {
                    value2 = *(__int64*)((char*)ptr2 + 8);
                    ptr6 = ptr5;
                    again:
                    if (*(__int64*)((char*)ptr6 + 8) != value2) {
                        ptr6 = *(__int64*)((char*)ptr6 + 0x10);
                        if (ptr6 != 0) goto again;
                        *(__int64*)((char*)ptr2 + 0x10) = *(__int64*)((char*)ptr5 + 0x10);
                        *(__int64*)((char*)ptr5 + 0x10) = obj3;
                        goto done;
                    }
                    ((VObject*)ptr6)->Unk_01(ptr2);
                    if (obj3 == 0) goto done;
                    ((VObject2*)obj3)->Unk_00(1);
                    goto done;
                }
            }
        }
    }
    Scaleform_Hash_Set(ptr, obj2, (__int64)&obj3);
    done:
    return;
}
}   // namespace f4m_1420fbd90

// @f4 0x1420fe400
// Scaleform::GFx::MovieImpl::ChangeMouseCursorType   gfx_playerimpl.cpp:2790
namespace f4m_1420fe410 {
struct Sub_1420fe410 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void GFx_MovieImpl_ChangeMouseCursorType(Sub_1420fe410* self, uint32_t index, uint32_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* elem = base + (static_cast<uint64_t>(index) * 5) * 16;
    if (*reinterpret_cast<uint32_t*>(elem + 0x2214) != value) {
        void* p = *reinterpret_cast<void**>(base + 0x18);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[3])(p);
    }
    uint32_t cur = *reinterpret_cast<uint32_t*>(elem + 0x2210);
    if (cur == 0xFFFFFFFFU) {
        cur = value;
    }
    *reinterpret_cast<uint32_t*>(elem + 0x2214) = cur;
}
}   // namespace f4m_1420fe410

// @f4 0x1420fe4f0
// Scaleform::GFx::MovieImpl::CheckMouseCursorType   gfx_playerimpl.cpp:2779
namespace f4m_1420fe500 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::CheckMouseCursorType
// src: PC_PDB_2019 0x1420fe500
namespace Scaleform {
namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class InteractiveObject
{
public:
    virtual ~InteractiveObject() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual void V12() {}
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void V53() {}
    virtual void V54() {}
    virtual void V55() {}
    virtual void V56() {}
    virtual void V57() {}
    virtual void V58() {}
    virtual void V59() {}
    virtual void V60() {}
    virtual void V61() {}
    virtual void V62() {}
    virtual void V63() {}
    virtual void V64() {}
    virtual void V65() {}
    virtual void V66() {}
    virtual void V67() {}
    virtual void V68() {}
    virtual void V69() {}
    virtual void V70() {}
    virtual void V71() {}
    virtual void V72() {}
    virtual void V73() {}
    virtual void V74() {}
    virtual void V75() {}
    virtual void V76() {}
    virtual void V77() {}
    virtual void V78() {}
    virtual void V79() {}
    virtual void V80() {}
    virtual void V81() {}
    virtual void V82() {}
    virtual void V83() {}
    virtual void V84() {}
    virtual void V85() {}
    virtual void V86() {}
    virtual void V87() {}
    virtual void V88() {}
    virtual void V89() {}
    virtual void V90() {}
    virtual void V91() {}
    virtual void V92() {}
    virtual void V93() {}
    virtual void V94() {}
    virtual void V95() {}
    virtual void V96() {}
    virtual void V97() {}
    virtual void V98() {}
    virtual void V99() {}
    virtual void V100() {}
    virtual void V101() {}
    virtual void V102() {}
    virtual void V103() {}
    virtual void V104() {}
    virtual void V105() {}
    virtual void V106() {}
    virtual void V107() {}
    virtual void V108() {}
    virtual void V109() {}
    virtual void V110() {}
    virtual void V111() {}
    virtual void V112() {}
    virtual void V113() {}
    virtual void V114() {}
    virtual void V115() {}
    virtual unsigned GetCursorType() const = 0;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void SetMovie() {}
    virtual void AdvanceFrame() {}
    virtual void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) = 0;
};

class MouseState
{
public:
    bool GFx_MouseState_IsTopmostEntityChanged() const;

    unsigned GetCursorType() const { return CursorType; }
    void SetCursorType(unsigned curs)
    {
        CursorType = (mPresetCursorType == ~0u) ? curs : mPresetCursorType;
    }

private:
    char        TopmostEntity[24];
    char        MouseButtonDownEntities[24];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    float       LastPosition[2];
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    unsigned    Bits;
};

class MovieImpl
{
public:
    virtual ~MovieImpl() {}
    void CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter);
    void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType);

private:
    char                        pad0[16];
    ASMovieRootBase*            pASMovieRoot;
    char                        pad1[8656 - 24 - 8];
    MouseState                  mMouseState[1];
};

void MovieImpl::ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType)
{
    unsigned prevCursor = mMouseState[mouseIdx].GetCursorType();
    if (prevCursor != newCursorType)
        pASMovieRoot->ChangeMouseCursorType(mouseIdx, newCursorType);
    mMouseState[mouseIdx].SetCursorType(newCursorType);
}

void MovieImpl::CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter)
{
    if (mMouseState[mouseIdx].GFx_MouseState_IsTopmostEntityChanged())
    {
        unsigned newCursorType = 0;
        if (ptopMouseCharacter)
            newCursorType = ptopMouseCharacter->GetCursorType();
        ChangeMouseCursorType(mouseIdx, newCursorType);
    }
}

}
}
}   // namespace f4m_1420fe500

// @f4 0x1420fe830
// Scaleform::GFx::MovieImpl::IndirectTransPair::Clear   gfx_playerimpl.h:566
namespace f4m_1420fe840 {
// src: PC_PDB_2019 0x1420fe840

void Scaleform_RefCountNTSImpl_Release(void *obj);
void ContextImpl_Entry_destroyHelper(void *obj);

namespace Scaleform {
namespace GFx {
namespace MovieImpl {

struct NodeRefHeader {
    void *vtbl;
    long long refs;
};

static inline void ReleaseNodeSlot(void *&slot) {
    NodeRefHeader *node = static_cast<NodeRefHeader *>(slot);
    if (node != nullptr && --node->refs == 0)
        ContextImpl_Entry_destroyHelper(node);
    slot = nullptr;
}

static inline void ReleaseRefSlot(void *&slot) {
    if (slot != nullptr)
        Scaleform_RefCountNTSImpl_Release(slot);
    slot = nullptr;
}

struct IndirectTransPair {
    void *TransformParent;
    void *Obj;
    void *OriginalParent;
    int OrigParentDepth;

    void Clear();
};

void IndirectTransPair::Clear() {
    ReleaseNodeSlot(TransformParent);
    ReleaseRefSlot(Obj);
    ReleaseRefSlot(OriginalParent);
    OrigParentDepth = 0;
}

}  // namespace MovieImpl
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420fe840

// @f4 0x1420fe920
// Scaleform::GFx::MovieImpl::ClearIndirectTransformPairs   gfx_playerimpl.cpp:5761
namespace f4m_1420fe930 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    int RefCount;
};

namespace Render { namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}}

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T>
struct Ptr
{
    T* p;
    void Reset() { if (p) p->Release(); p = 0; }
};

namespace GFx {

class MovieImpl
{
public:
    struct IndirectTransPair
    {
        Ptr<Render::ContextImpl::Entry> pEntry;     // 0x00
        Ptr<RefCountNTSImpl> pB;                    // 0x08
        Ptr<RefCountNTSImpl> pC;                    // 0x10
        uint32_t flags;                             // 0x18
    };

    void ClearIndirectTransformPairs();

    char pad00[0x3128];
    ArrayDataBase<IndirectTransPair, AllocatorLH<IndirectTransPair, 2>, ArrayDefaultPolicy> IndirectTransformPairs;   // 0x3128
};

// src: PC_PDB_2019 0x1420fe930
void MovieImpl::ClearIndirectTransformPairs()
{
    uint64_t count = IndirectTransformPairs.Size;
    for (uint64_t i = 0; i < count; ++i)
    {
        IndirectTransPair& pair = IndirectTransformPairs.Data[i];
        pair.pEntry.Reset();
        pair.pB.Reset();
        pair.pC.Reset();
        pair.flags = 0;
    }
    IndirectTransformPairs.ResizeNoConstruct(&IndirectTransformPairs, 0);
}

}
}
}   // namespace f4m_1420fe930

// @f4 0x1420fea60
// Scaleform::GFx::MovieImpl::ClearPlayList   gfx_playerimpl.cpp:723
namespace f4m_1420fea70 {
// Node of the object's singly linked list. The first 0x90 bytes are unknown;
// this function clears the next pointer and the three qwords after it.
struct ListNode {
    uint8_t unk00[0x90];
    ListNode* next;
    void* unk98;
    void* unkA0;
    void* unkA8;
};

// The object owning the list. The 0x2f68 bytes before the head pointer are
// unknown and untouched by this function.
struct ListNodeHolder {
    uint8_t unk00[0x2f68];
    ListNode* head;   // +0x2f68
    ListNode* tail;   // +0x2f70
};

void GFx_MovieImpl_ClearPlayList(ListNodeHolder* self) {
    ListNode* node = self->head;
    while (node) {
        ListNode* next = node->next;
        node->unkA8 = 0;
        node->unkA0 = 0;
        node->unk98 = 0;
        node->next = 0;
        node = next;
    }
    self->tail = 0;
    self->head = 0;
}
}   // namespace f4m_1420fea70

// @f4 0x1420feab0
// Scaleform::GFx::MovieImpl::ClearStickyVariables   gfx_playerimpl.cpp:3785
namespace f4m_1420feac0 {
struct ListNode
{
    virtual void Destroy(uint32_t flags);
    uint64_t unk08;
    ListNode* next;
};

struct SharedData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void GFx_ASStringNode_ReleaseNode(SharedData* data);

struct Entry
{
    int64_t key;
    SharedData* data;
    ListNode* head;
};

struct Table
{
    uint64_t unk00;
    int64_t lastIndex;

    Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
};

struct TableAllocator
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern TableAllocator* Scaleform_Memory_pGlobalHeap;

struct MapIterator;

struct Map
{
    Table* table;

    MapIterator Begin();

    void Clear()
    {
        if (table != 0)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t i = 0; i <= last; ++i)
            {
                Table* t = table;
                if (t->Entries()[i].key != -2)
                {
                    SharedData* data = t->Entries()[i].data;
                    if (--data->refCount == 0)
                        GFx_ASStringNode_ReleaseNode(data);
                    t->Entries()[i].key = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(table);
            table = 0;
        }
    }
};

struct MapIterator
{
    Map* map;
    int64_t index;

    MapIterator(Map* owner, int64_t start) : map(owner), index(start) {}

    bool Valid() const
    {
        return map != 0 && map->table != 0 && index <= map->table->lastIndex;
    }

    Entry& Get() const { return map->table->Entries()[index]; }

    void Next()
    {
        Table* t = map->table;
        uint64_t last = t->lastIndex;
        uint64_t i = index;
        if ((int64_t)i <= (int64_t)last)
        {
            ++i;
            while (i <= last && t->Entries()[i].key == -2)
                ++i;
        }
        index = i;
    }
};

inline MapIterator Map::Begin()
{
    if (table == 0)
        return MapIterator(0, 0);
    uint64_t i = 0;
    while (i <= (uint64_t)table->lastIndex && table->Entries()[i].key == -2)
        ++i;
    return MapIterator(this, i);
}

struct Owner
{
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    uint64_t unk2350;
    uint64_t unk2358;
    uint64_t unk2360;
    uint64_t unk2368;
    uint64_t unk2370;
    uint64_t unk2378;
    uint64_t unk2380;
    uint64_t unk2388;
    uint64_t unk2390;
    uint64_t unk2398;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint64_t unk23B0;
    uint64_t unk23B8;
    uint64_t unk23C0;
    uint64_t unk23C8;
    uint64_t unk23D0;
    uint64_t unk23D8;
    uint64_t unk23E0;
    uint64_t unk23E8;
    uint64_t unk23F0;
    uint64_t unk23F8;
    uint64_t unk2400;
    uint64_t unk2408;
    uint64_t unk2410;
    uint64_t unk2418;
    uint64_t unk2420;
    uint64_t unk2428;
    uint64_t unk2430;
    uint64_t unk2438;
    uint64_t unk2440;
    uint64_t unk2448;
    uint64_t unk2450;
    uint64_t unk2458;
    uint64_t unk2460;
    uint64_t unk2468;
    uint64_t unk2470;
    uint64_t unk2478;
    uint64_t unk2480;
    uint64_t unk2488;
    uint64_t unk2490;
    uint64_t unk2498;
    uint64_t unk24A0;
    uint64_t unk24A8;
    uint64_t unk24B0;
    uint64_t unk24B8;
    uint64_t unk24C0;
    uint64_t unk24C8;
    uint64_t unk24D0;
    uint64_t unk24D8;
    uint64_t unk24E0;
    uint64_t unk24E8;
    uint64_t unk24F0;
    uint64_t unk24F8;
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    uint64_t unk2540;
    uint64_t unk2548;
    uint64_t unk2550;
    uint64_t unk2558;
    uint64_t unk2560;
    uint64_t unk2568;
    uint64_t unk2570;
    uint64_t unk2578;
    uint64_t unk2580;
    uint64_t unk2588;
    uint64_t unk2590;
    uint64_t unk2598;
    uint64_t unk25A0;
    uint64_t unk25A8;
    uint64_t unk25B0;
    uint64_t unk25B8;
    uint64_t unk25C0;
    uint64_t unk25C8;
    uint64_t unk25D0;
    uint64_t unk25D8;
    uint64_t unk25E0;
    uint64_t unk25E8;
    uint64_t unk25F0;
    uint64_t unk25F8;
    uint64_t unk2600;
    uint64_t unk2608;
    uint64_t unk2610;
    uint64_t unk2618;
    uint64_t unk2620;
    uint64_t unk2628;
    uint64_t unk2630;
    uint64_t unk2638;
    uint64_t unk2640;
    uint64_t unk2648;
    uint64_t unk2650;
    uint64_t unk2658;
    uint64_t unk2660;
    uint64_t unk2668;
    uint64_t unk2670;
    uint64_t unk2678;
    uint64_t unk2680;
    uint64_t unk2688;
    uint64_t unk2690;
    uint64_t unk2698;
    uint64_t unk26A0;
    uint64_t unk26A8;
    uint64_t unk26B0;
    uint64_t unk26B8;
    uint64_t unk26C0;
    uint64_t unk26C8;
    uint64_t unk26D0;
    uint64_t unk26D8;
    uint64_t unk26E0;
    uint64_t unk26E8;
    uint64_t unk26F0;
    uint64_t unk26F8;
    uint64_t unk2700;
    uint64_t unk2708;
    uint64_t unk2710;
    uint64_t unk2718;
    uint64_t unk2720;
    uint64_t unk2728;
    uint64_t unk2730;
    uint64_t unk2738;
    uint64_t unk2740;
    uint64_t unk2748;
    uint64_t unk2750;
    uint64_t unk2758;
    uint64_t unk2760;
    uint64_t unk2768;
    uint64_t unk2770;
    uint64_t unk2778;
    uint64_t unk2780;
    uint64_t unk2788;
    uint64_t unk2790;
    uint64_t unk2798;
    uint64_t unk27A0;
    uint64_t unk27A8;
    uint64_t unk27B0;
    uint64_t unk27B8;
    uint64_t unk27C0;
    uint64_t unk27C8;
    uint64_t unk27D0;
    uint64_t unk27D8;
    uint64_t unk27E0;
    uint64_t unk27E8;
    uint64_t unk27F0;
    uint64_t unk27F8;
    uint64_t unk2800;
    uint64_t unk2808;
    uint64_t unk2810;
    uint64_t unk2818;
    uint64_t unk2820;
    uint64_t unk2828;
    uint64_t unk2830;
    uint64_t unk2838;
    uint64_t unk2840;
    uint64_t unk2848;
    uint64_t unk2850;
    uint64_t unk2858;
    uint64_t unk2860;
    uint64_t unk2868;
    uint64_t unk2870;
    uint64_t unk2878;
    uint64_t unk2880;
    uint64_t unk2888;
    uint64_t unk2890;
    uint64_t unk2898;
    uint64_t unk28A0;
    uint64_t unk28A8;
    uint64_t unk28B0;
    uint64_t unk28B8;
    uint64_t unk28C0;
    uint64_t unk28C8;
    uint64_t unk28D0;
    uint64_t unk28D8;
    uint64_t unk28E0;
    uint64_t unk28E8;
    uint64_t unk28F0;
    Map map;
};

void GFx_MovieImpl_ClearStickyVariables(Owner* owner)
{
    for (MapIterator it = owner->map.Begin(); it.Valid(); it.Next())
    {
        ListNode* node = it.Get().head;
        while (node != 0)
        {
            ListNode* current = node;
            node = node->next;
            current->Destroy(1);
        }
    }
    owner->map.Clear();
}
}   // namespace f4m_1420feac0

// @f4 0x1420ffc40
// Scaleform::GFx::MovieImpl::FillTabableArray   gfx_playerimpl.cpp:3862
namespace f4m_1420ffc50 {
namespace Scaleform {
class MemoryHeap;
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++refCount; }
    void Release() const;

private:
    mutable int refCount;
};

template <class T> class Ptr {
public:
    Ptr(T* object) : pointer(object) { if (pointer) pointer->AddRef(); }
    ~Ptr() { if (pointer) pointer->Release(); }
    operator T*() const { return pointer; }

private:
    T* pointer;
};

struct ArrayDefaultPolicy { size_t capacity; };
template <class T, int Stat> struct AllocatorDH {};
template <class T, class Allocator, class Policy> class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heap, size_t size);
    T* data;
    size_t size;
    Policy policy;
};
template <class T, int Stat, class Policy> class ArrayDH {
public:
    void Clear() { array.ResizeNoConstruct(heap, 0); }
    size_t GetSize() const { return array.size; }

private:
    ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> array;
    MemoryHeap* heap;
};
namespace Alg {
template <class ArrayType, class Less>
void QuickSortSliced(ArrayType&, size_t, size_t, Less);
}

namespace GFx {
class MovieImpl;
class Sprite;
class TabIndexSortFunctor {};
class AutoTabSortFunctor {};
extern TabIndexSortFunctor sf_f;
extern AutoTabSortFunctor sf_2;
class InteractiveObject : public RefCountNTSImpl {
public:
    struct FillTabableParams;
    bool IsDisplayObjContainer() const { return (flags & 0x200) != 0; }

private:
    char objectData[0x5a];
    uint16_t flags;
};
class DisplayObject : public InteractiveObject {};
class DisplayObjContainer : public DisplayObject {
public:
    void FillTabableArray(InteractiveObject::FillTabableParams*);
};
class Sprite : public DisplayObjContainer {};
class CharacterHandle {
public:
    DisplayObject* ResolveCharacter(MovieImpl*) const;
};
typedef ArrayDH<Ptr<InteractiveObject>, 0x147, ArrayDefaultPolicy> TabableArray;
struct InteractiveObject::FillTabableParams {
    FillTabableParams(TabableArray& tabable, bool include)
        : array(&tabable), indexed(false), filterFlag(false) {
        includeFocusEnabled = include;
    }

    TabableArray* array;
    bool indexed;
    bool includeFocusEnabled;
    bool filterFlag;
    char remainingFields[16];
};
struct FocusGroupDescr {
    enum TabableFlags {
        TabableInitialized = 1,
        TabableIncludesFocusEnabled = 2
    };

    Sprite* GetModalClip(MovieImpl* movie);

    char focusPrefix[8];
    TabableArray tabable;
    char lastFocused[8];
    CharacterHandle* modalClip;
    char focusState[0x19];
    uint8_t tabableFlags;
};

inline Sprite* FocusGroupDescr::GetModalClip(MovieImpl* movie) {
    if (modalClip)
        return Ptr<Sprite>(static_cast<Sprite*>(modalClip->ResolveCharacter(movie)));
    return nullptr;
}
struct ProcessFocusKeyInfo {
    FocusGroupDescr* focusGroup;
    char keyData[0x33];
    bool includeFocusEnabled;
};

class MovieImpl {
protected:
    void FillTabableArray(const ProcessFocusKeyInfo* key);

private:
    struct LevelInfo {
        int level;
        DisplayObjContainer* sprite;
    };
    DisplayObjContainer* const& GetLevelSpriteSlot(size_t levelOffset) const {
        const char* data = reinterpret_cast<const char*>(levels);
        const char* slot = data + levelOffset + offsetof(LevelInfo, sprite);
        return *reinterpret_cast<DisplayObjContainer* const*>(slot);
    }

    char movieData[0x58];
    LevelInfo* levels;
    int levelCount;
};

// src: PC_PDB_2019 0x1420ffc50
void MovieImpl::FillTabableArray(const ProcessFocusKeyInfo* key) {
    FocusGroupDescr* group = key->focusGroup;
    if (key->includeFocusEnabled &&
        (group->tabableFlags & FocusGroupDescr::TabableInitialized) &&
        !(group->tabableFlags & FocusGroupDescr::TabableIncludesFocusEnabled)) {
        group->tabable.Clear();
        group->tabableFlags = 0;
    }
    if (!(group->tabableFlags & FocusGroupDescr::TabableInitialized)) {
        InteractiveObject::FillTabableParams params(group->tabable, key->includeFocusEnabled);
        Sprite* modal = group->GetModalClip(this);
        if (modal) {
            modal->FillTabableArray(&params);
        } else {
            int64_t count = levelCount;
            if (count > 0) {
                size_t levelOffset = sizeof(LevelInfo) * static_cast<size_t>(count) - sizeof(LevelInfo);
                do {
                    DisplayObjContainer* const& sprite = GetLevelSpriteSlot(levelOffset);
                    if (sprite->IsDisplayObjContainer())
                        sprite->FillTabableArray(&params);
                    --count;
                    levelOffset -= sizeof(LevelInfo);
                } while (count > 0);
            }
        }
        TabableArray& tabable = group->tabable;
        if (params.indexed)
            Alg::QuickSortSliced(tabable, 0, tabable.GetSize(), sf_f);
        else
            Alg::QuickSortSliced(tabable, 0, tabable.GetSize(), sf_2);
        group->tabableFlags = FocusGroupDescr::TabableInitialized;
        if (key->includeFocusEnabled)
            group->tabableFlags |= FocusGroupDescr::TabableIncludesFocusEnabled;
    }
}
}
}
}   // namespace f4m_1420ffc50

// @f4 0x1420ffef0
// Scaleform::GFx::MovieImpl::FindExportedResource   gfx_playerimpl.cpp:5405
namespace f4m_1420fff00 {
struct Query_1420fff00;
struct Object_1420fff00;

bool GFx_MovieDefImpl_GetExportedResource(Object_1420fff00* object, void* a, void* b, int flag) throw();
bool GFx_MovieDefImpl_DoesDirectlyImport(Object_1420fff00* object, Object_1420fff00* other) throw();

struct Link_1420fff00;

struct LinkBase_1420fff00
{
    void* unknown;                  // +0x00
    Link_1420fff00* next;           // +0x08
};

struct Link_1420fff00 : LinkBase_1420fff00
{
    virtual void Slot0();
    void* pad18;
    Object_1420fff00* object;       // 0x20
};

class Owner_1420fff00
{
public:
    bool GFx_MovieImpl_FindExportedResource(Object_1420fff00* start, void* a, void* b);

    char pad00[0x70];
    LinkBase_1420fff00 list;        // 0x70
};


static Link_1420fff00* SentinelOf(LinkBase_1420fff00* base) throw()
{
    return static_cast<Link_1420fff00*>(base);
}

bool Owner_1420fff00::GFx_MovieImpl_FindExportedResource(Object_1420fff00* start, void* a, void* b)
{
    if (GFx_MovieDefImpl_GetExportedResource(start, a, b, 0))
        return true;
    Object_1420fff00* best = start;
    for (Link_1420fff00* link = list.next; link != SentinelOf(&list); link = link->next)
    {
        if (link->object != start && GFx_MovieDefImpl_DoesDirectlyImport(link->object, best))
        {
            if (GFx_MovieDefImpl_GetExportedResource(link->object, a, b, 0))
                return true;
            best = link->object;
        }
    }
    return false;
}
}   // namespace f4m_1420fff00

// @f4 0x1420fffb0
// Scaleform::GFx::MovieImpl::FindFontManager   gfx_playerimpl.cpp:5284
namespace f4m_1420fffc0 {
template <class T>
struct ListLink
{
    T* prev;
    T* next;
};

struct Binding : ListLink<Binding>
{
    virtual ~Binding();

    uint64_t unk18;
    const void* key;
    uint64_t unk28;
    uint64_t unk30;
    void* value;
};

struct BindingList
{
    ListLink<Binding> root;

    Binding* GetFirst() const { return root.next; }
    bool IsEnd(const Binding* entry) const { return entry == static_cast<const Binding*>(&root); }
};

struct BindingOwner
{
    uint8_t unk00[0x70];
    BindingList bindings;

    void* GFx_MovieImpl_FindFontManager(const void* key);
};

// Returns the value of the first binding for key that has one.
void* BindingOwner::GFx_MovieImpl_FindFontManager(const void* key)
{
    for (Binding* entry = bindings.GetFirst(); !bindings.IsEnd(entry); entry = entry->next) {
        if (entry->key == key && entry->value)
            return entry->value;
    }
    return 0;
}
}   // namespace f4m_1420fffc0

// @f4 0x1420ffff0
// Scaleform::GFx::MovieImpl::FindRegisteredFont   gfx_playerimpl.cpp:5831
namespace f4m_142100000 {
// Definition record behind an entry. Its flags say what the entry may be used for,
// and the second vtable slot returns the name the entry is looked up under.
struct EntryDefinition
{
    virtual void* slot0();
    virtual const char* getName();
    char pad_08[0x14];
    uint32_t flags;
};

// Record an entry hands back to the caller; the definition it searches is behind +0x18.
struct EntryRecord
{
    char pad_00[0x18];
    EntryDefinition* definition;
};

// One slot of the table's array: the value handed to the caller's out pointer, and
// the record returned when the slot matches.
struct Entry
{
    void* handle;
    EntryRecord* record;
};

// Owner of the searched array.
struct EntryTable
{
    char pad_0000[0x2f98];
    Entry* entries;
    uint64_t count;
};

// Case-insensitive comparison of two names.
int Scaleform_String_CompareNoCase(const char* left, const char* right);

// Walks the table's entries and returns the record of the first one whose definition
// both passes the mode filter and answers to the given name. The handle of that entry
// is written through out.
EntryRecord* GFx_MovieImpl_FindRegisteredFont(EntryTable* table, const char* name, uint32_t mode, void** out)
{
    uint64_t count = table->count;

    for (uint64_t i = 0; i < count; ++i)
    {
        EntryDefinition* definition = table->entries[i].record->definition;
        if ((definition->flags & (((mode & 0x300) ? 0x300 : 0) | (mode & 0x10) | 3)) == (mode & 0x313) &&
            Scaleform_String_CompareNoCase(definition->getName(), name) == 0)
        {
            *out = table->entries[i].handle;
            return table->entries[i].record;
        }
    }

    return 0;
}
}   // namespace f4m_142100000

// @f4 0x142100340
// Scaleform::GFx::StateBag::GetAccelerometerInterface   gfx_player.h:1681
namespace f4m_142100350 {
class DispatchInterface142100350_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetAccelerometerInterface(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100350_11*>(arg1)->Invoke(10);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100350

// @f4 0x142100490
// Scaleform::GFx::MovieImpl::GetControllerMaskByFocusGroup   gfx_playerimpl.cpp:4383
namespace f4m_1421004a0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad0000[0x2f54];
    unsigned char FocusGroupIndexes[16];    // 0x2f54

    unsigned long GetControllerMaskByFocusGroup(unsigned int focusGroupIndex);
};

// src: PC_PDB_2019 0x1421004a0
unsigned long MovieImpl::GetControllerMaskByFocusGroup(unsigned int focusGroupIndex)
{
    unsigned long mask = 0;
    unsigned long bit = 1;
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (FocusGroupIndexes[i] == focusGroupIndex)
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}

} }
}   // namespace f4m_1421004a0

// @f4 0x142100540
// Scaleform::GFx::MovieImpl::GetDirtyFlag   gfx_playerimpl.cpp:4856
namespace f4m_142100550 {
// Reports the dirty flag and optionally clears it.
// src: PC_PDB_2019 0x142100550

struct DirtyFlagImpl {
    char reserved[0x2f80];        // 0x0000
    unsigned int Flags;           // 0x2f80
    char reserved2[0x5c];         // 0x2f84
    unsigned int RenderContext;   // 0x2fe0
};

extern "C" bool ContextImpl_Context_HasChanges(void* context);

bool GFx_MovieImpl_GetDirtyFlag(DirtyFlagImpl* self, bool doReset)
{
    bool dirtyBit = (self->Flags >> 10) & 1u;
    bool dirty = dirtyBit || ContextImpl_Context_HasChanges(&self->RenderContext);
    if (doReset)
        self->Flags &= ~0x400u;
    return dirty;
}
}   // namespace f4m_142100550

// @f4 0x1421005a0
// Scaleform::GFx::MovieImpl::GetDragState   gfx_playerimpl.cpp:2217
namespace f4m_1421005b0 {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
	Point& operator=(const Point& pt)
	{
		SetPoint(pt.x, pt.y);
		return *this;
	}

	void SetPoint(T _x, T _y)
	{
		x = _x;
		y = _y;
	}

	T x;
	T y;
};

}

namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
	class DragState
	{
	public:
		InteractiveObject* pCharacter;
		InteractiveObject* pTopmostEntity;
		bool LockCenter;
		bool Bound;
		Render::Point<float> BoundLT;
		Render::Point<float> BoundRB;
		Render::Point<float> CenterDelta;
		unsigned MouseIndex;
	};

	void GetDragState(unsigned mouseIndex, DragState* st);

	char Pad0[0x28c8];
	DragState CurrentDragStates[6];
};

// src: PC_PDB_2019 0x1421005b0
void MovieImpl::GetDragState(unsigned mouseIndex, DragState* st)
{
	*st = CurrentDragStates[mouseIndex];
}

}
}
}   // namespace f4m_1421005b0

// @f4 0x142100660
// Scaleform::GFx::MovieImpl::GetDrawableImageContext   gfx_playerimpl.cpp:5429
namespace f4m_142100670 {
struct Allocator_142100670 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator_142100670* Scaleform_Memory_pGlobalHeap;

struct Owner_142100670 {
    uint8_t unk00[0x2fe0];
    uint8_t unk2fe0[0x118];
    void* unk30f8;
    void* unk3100;
};

void* Render_DrawableImageContext_ctor(void* block, void* source, void* arg, void* out);
void Scaleform_RefCountImpl_Release(void* ptr);

void* GFx_MovieImpl_GetDrawableImageContext(Owner_142100670* owner)
{
    void* cached = owner->unk30f8;
    if (cached != 0)
        return cached;

    Allocator_142100670* allocator = Scaleform_Memory_pGlobalHeap;
    void* block = allocator->Allocate(0x1c0, 0);
    if (block != 0)
    {
        void* out[4] = { 0, 0, 0, 0 };
        cached = Render_DrawableImageContext_ctor(block, &owner->unk2fe0, owner->unk3100, out);
    }
    else
    {
        cached = 0;
    }

    if (owner->unk30f8 != 0)
        Scaleform_RefCountImpl_Release(owner->unk30f8);

    owner->unk30f8 = cached;
    return cached;
}
}   // namespace f4m_142100670

// @f4 0x1421007c0
// Scaleform::GFx::MovieDefImpl::GetFrameRectInTwips   gfx_moviedef.h:1482
namespace f4m_1421007d0 {
uint64_t GFx_MovieDefImpl_GetFrameRectInTwips(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x40);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x60);
    *reinterpret_cast<uint32_t*>(arg2) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3 + 0x64);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value3 + 0x68);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value3 + 0x6c);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value10;
    return arg2;
}
}   // namespace f4m_1421007d0

// @f4 0x142100810
// Scaleform::GFx::StateBag::GetGeolocationInterface   gfx_player.h:1707
namespace f4m_142100820 {
class DispatchInterface142100820_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetGeolocationInterface(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100820_11*>(arg1)->Invoke(11);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100820

// @f4 0x142100850
// Scaleform::GFx::MovieImpl::GetIMECandidateListStyle   gfx_playerimpl.cpp:4844
namespace f4m_142100860 {
struct ShadowSettings {
    ShadowSettings() : flags(0) {}

    uint32_t values[10];
    uint16_t flags;
    uint16_t unk2a;
};

struct ShadowState {
    void GFx_MovieImpl_GetIMECandidateListStyle(ShadowSettings* out);

    uint8_t unk0000[0x2f88];
    ShadowSettings* settings;
};

// Copies the active shadow settings (or the defaults).
void ShadowState::GFx_MovieImpl_GetIMECandidateListStyle(ShadowSettings* out) {
    if (!settings) {
        *out = ShadowSettings();
    } else {
        *out = *settings;
    }
}
}   // namespace f4m_142100860

// @f4 0x142100910
// Scaleform::GFx::StateBag::GetIMEManager   gfx_imemanager.h:470
namespace f4m_142100920 {
class DispatchInterface142100920_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetIMEManager(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100920_11*>(arg1)->Invoke(0x1b);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100920

// @f4 0x142100930
// Scaleform::GFx::StateBag::GetImageFileHandlerRegistry   gfx_imagecreator.h:205
namespace f4m_142100940 {
class DispatchInterface142100940_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetImageFileHandlerRegistry(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100940_11*>(arg1)->Invoke(15);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100940

// @f4 0x142100c60
// Scaleform::Render::Matrix3x4<float>::GetInverse   render_matrix3x4.h:852
namespace f4m_142100c70 {
// src: PC_PDB_2019 0x142100c70 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            Matrix3x4() { SetIdentity(); }
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }
            Matrix3x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
            }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix3x4 GetInverse() const;
        };

        // The inverse by cofactors of the 3 x 4 matrix taken as a 4 x 4 one whose last row is 0 0 0 1: the 2x2
        // determinants of the lower rows give the first column's cofactors and the determinant; those of other row
        // pairs give the rest. A matrix that cannot be inverted gives the identity with the translation negated.
        template <>
        Matrix3x4<float> Matrix3x4<float>::GetInverse() const
        {
            float a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            float a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            float a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            float a30 = 0, a31 = 0, a32 = 0, a33 = 1;

            float pair0 = a20 * a31 - a21 * a30;
            float pair1 = a20 * a32 - a22 * a30;
            float pair2 = a20 * a33 - a23 * a30;
            float pair3 = a21 * a32 - a22 * a31;
            float pair4 = a21 * a33 - a23 * a31;
            float pair5 = a22 * a33 - a23 * a32;

            float c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            float c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            float c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            float c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            float determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix3x4<float> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            float scale = 1 / determinant;

            float r00 = c00 * scale;
            float r10 = c10 * scale;
            float r20 = c20 * scale;

            float r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            float r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            float r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            return Matrix3x4<float>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23);
        }
    }
}
}   // namespace f4m_142100c70

// @f4 0x1421012d0
// Scaleform::GFx::FocusGroupDescr::GetModalClip   gfx_playerimpl.cpp:5297
namespace f4m_1421012e0 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x30];
    void* unknown030;
};

struct Entry
{
    uint8_t unknown000[0x8];
    int unknown008;
};

void Scaleform_RefCountNTSImpl_Release(Entry*);  // Scaleform::RefCountNTSImpl::Release (src: PDB 1.10.155)
Entry* GFx_CharacterHandle_ResolveCharacter(void*, void*);  // Scaleform::GFx::CharacterHandle::ResolveCharacter (src: PDB 1.10.155)

Entry* GFx_FocusGroupDescr_GetModalClip(Object* object, void* entry)
{
    Entry* entry2;

    if (object->unknown030 != NULL)
    {
        entry2 = GFx_CharacterHandle_ResolveCharacter(object->unknown030, entry);
        if (entry2 != NULL)
        {
            entry2->unknown008 = entry2->unknown008 + 1;
            Scaleform_RefCountNTSImpl_Release(entry2);
            return entry2;
        }
    }
    return NULL;
}
}   // namespace f4m_1421012e0

// @f4 0x142101310
// Scaleform::GFx::MovieImpl::GetModalClip   gfx_playerimpl.cpp:4377
namespace f4m_142101320 {
uint64_t GFx_CharacterHandle_ResolveCharacter(uint64_t, uint64_t);
void Scaleform_RefCountNTSImpl_Release(uint64_t);

int64_t GFx_MovieImpl_GetModalClip(int64_t argument1,uint64_t argument2)

{
  int64_t value1;
  
  value1 = *(int64_t *)
           ((uint64_t)*(uint8_t *)((argument2 & 0xffffffff) + 0x2f54 + argument1) * 0x60 + 0x2980 +
           argument1);
  if (value1 != 0) {
    value1 = GFx_CharacterHandle_ResolveCharacter((uint64_t)(value1),(uint64_t)(argument1));
    if (value1 != 0) {
      *(int *)(value1 + 8) = *(int *)(value1 + 8) + 1;
      Scaleform_RefCountNTSImpl_Release((uint64_t)(value1));
      return value1;
    }
  }
  return 0;
}
}   // namespace f4m_142101320

// @f4 0x142101390
// Scaleform::GFx::MovieImpl::GetMouseState   gfx_playerimpl.cpp:3247
namespace f4m_1421013a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::GetMouseState
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h, MouseState::GetLastPosition / GetButtonsState
// src: Scaleform GFx 4.3.28, Src/Render/Render_Twips.h, TwipsToPixels(float)
// src: PC_PDB_2019 0x1421013a0

namespace Scaleform { namespace GFx {

template<class T>
class Point
{
public:
    T x;
    T y;
    inline Point() { }
    inline Point(T x2, T y2) { x = x2; y = y2; }
    inline Point(const Point<T>& pt) { x = pt.x; y = pt.y; }
};
typedef Point<float> PointF;

class MouseState
{
public:
    char pad0[0x30];
    unsigned CurButtonsState;
    char pad1[4];
    PointF LastPosition;
    char pad2[80 - 0x40];

    PointF GetLastPosition() const
    {
        return LastPosition;
    }
    unsigned GetButtonsState() const { return CurButtonsState; }
};

namespace Render {
template <class T> T TwipsToPixels(T x);
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }
}

class MovieImpl
{
public:
    char p0[0xd8];
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
    char p1[0x21d0 - 0xe8];
    MouseState mMouseState[1];
    unsigned MouseCursorCount;

    void GetMouseState(unsigned mouseIndex, float* x, float* y, unsigned* buttons);
};

void MovieImpl::GetMouseState(unsigned mouseIndex, float* x, float* y, unsigned* buttons)
{
    if (mouseIndex < MouseCursorCount)
    {
        PointF p = mMouseState[mouseIndex].GetLastPosition();
        p.x = (Render::TwipsToPixels(p.x) - ViewOffsetX) / ViewScaleX;
        p.y = (Render::TwipsToPixels(p.y) - ViewOffsetY) / ViewScaleY;

        if (x)
            *x = p.x;
        if (y)
            *y = p.y;
        if (buttons)
            *buttons = mMouseState[mouseIndex].GetButtonsState();
    }
}

} } // Scaleform::GFx
}   // namespace f4m_1421013a0

// @f4 0x142101430
// Scaleform::GFx::StateBag::GetMultitouchInterface   gfx_player.h:1655
namespace f4m_142101440 {
class DispatchInterface142101440_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetMultitouchInterface(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142101440_11*>(arg1)->Invoke(7);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142101440

// @f4 0x142101450
// Scaleform::GFx::MovieImpl::GetPlayState   gfx_playerimpl.cpp:3729
namespace f4m_142101460 {
class FUN_142101460_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();    virtual int32_t GetCount(); // 0x398
};

// Reasoned: the count of the object at 0x50, or 1 without one.
struct FUN_142101460_Owner
{
    int32_t GFx_MovieImpl_GetPlayState();

    uint8_t                unk00[0x50];
    FUN_142101460_Object* object; // 0x50
};

int32_t FUN_142101460_Owner::GFx_MovieImpl_GetPlayState()
{
    if (!object)
        return 1;
    return object->GetCount();
}
}   // namespace f4m_142101460

// @f4 0x142101470
// Scaleform::GFx::InputEventsQueueEntry::MouseEntry::GetPosition   gfx_input.h:78
namespace f4m_142101480 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_142101480

// @f4 0x142101570
// Scaleform::GFx::MovieImpl::GetRetValHolder   gfx_playerimpl.cpp:5717
namespace f4m_142101580 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    uint8_t pad20[0x20]; // +0x20
    Object2* m40; // +0x40
    uint8_t pad48[0x2870]; // +0x48
    void* __restrict m28b8; // +0x28b8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(uint32_t, int32_t);
};

struct Object3
{
    virtual void vf2();
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10() throw();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf17();
    virtual void vf16();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf27();
    virtual void vf25();
    virtual void vf26() throw();
    virtual void vf28();
    virtual void vf30();
    virtual void vf29();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf35();
    virtual void vf34();
    virtual void vf37() throw();
    virtual void vf38();
    virtual void vf36();
    virtual void vf39() throw();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf44();
    virtual void vf43() throw();
    virtual void vf45();
    virtual void vf46() throw();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf54();
    virtual void vf53();
    virtual void vf55();
    virtual void vf56();
    virtual void vf58();
    virtual void vf57();
    virtual void vf59();
    virtual void* vf60();
};

extern "C" void* MovieImpl_ReturnValueHolder_ctor(void*, void*);

void* GFx_MovieImpl_GetRetValHolder(Object* __restrict apArg1)
{
    if ((&apArg1->m28b8)[0] == 0)
    {
        void* result;
        result = (&apArg1->m40)[0]->vf10(0x38, 0);
        void* holder = result ? MovieImpl_ReturnValueHolder_ctor(result, (&apArg1->m18)[0]->vf60()) : result;
        (&apArg1->m28b8)[0] = holder;
    }
    return (((&apArg1->m28b8)[0]));
}
}   // namespace f4m_142101580

// @f4 0x142101940
// Scaleform::GFx::MovieImpl::GetSupportedGesturesMask   gfx_playerimpl.cpp:5609
namespace f4m_142101950 {
struct QueryResource {
    virtual ~QueryResource();
    virtual void Reset();
    virtual uint32_t GetValue() const;
};

struct ResourceProvider {
    virtual ~ResourceProvider();
    virtual void Attach();
    virtual void Detach();
    virtual QueryResource* Acquire(uint32_t kind);
};

struct ResourceOwner {
    const void* dispatch;
    uintptr_t referenceState;
    ResourceProvider provider;

    uint32_t GFx_MovieImpl_GetSupportedGesturesMask();
};

void Scaleform_RefCountImpl_Release(QueryResource* resource);

struct AcquiredResource {
    QueryResource* object;

    explicit AcquiredResource(QueryResource* resource) : object(resource) {}

    uint32_t GetValue() const { return object->GetValue(); }
    void Release() const { Scaleform_RefCountImpl_Release(object); }
};

uint32_t ResourceOwner::GFx_MovieImpl_GetSupportedGesturesMask()
{
    AcquiredResource resource(provider.Acquire(7));
    if (resource.object)
    {
        const uint32_t value = resource.GetValue();
        resource.Release();
        return value;
    }
    return 0;
}
}   // namespace f4m_142101950

// @f4 0x142101990
// Scaleform::GFx::StateBag::GetTestStream   gfx_loader.h:1320
namespace f4m_1421019a0 {
class DispatchInterface1421019a0_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t GFx_StateBag_GetTestStream(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1421019a0_11*>(arg1)->Invoke(0x22);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_1421019a0

// @f4 0x142101ef0
// Scaleform::GFx::MovieImpl::GetVisible   gfx_playerimpl.cpp:3739
namespace f4m_142101f00 {
namespace Scaleform
{
namespace GFx
{

class InteractiveObject
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual bool IsVisible();
};

class MovieImpl
{
public:
    bool GetVisible() const;

private:
    char m_kUnused08[0x50];
    InteractiveObject* pMainMovie;  // +0x50
};

// src: PC_PDB_2019 0x142101f00
bool MovieImpl::GetVisible() const
{
    return pMainMovie != 0 ? (bool)pMainMovie->IsVisible() : 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142101f00

// @f4 0x142102000
// Scaleform::GFx::MovieImpl::GotoLabeledFrame   gfx_playerimpl.cpp:3675
namespace f4m_142102010 {
struct Object2_142102010;
struct ResolverObject_142102010;
struct ErrorContext_142102010;

struct MovieVtable_142102010 {
    void (*unk00)();                                           
    void (*unk08)();                                           
    void (*unk10)();                                           
    void (*unk18)();                                           
    void (*unk20)(Object2_142102010* self, int frameNumber);     
};

struct ResolverVtable_142102010 {
    void (*unk00)();                                           
    void (*unk08)();                                           
    void (*unk10)();                                           
    void (*unk18)();                                           
    void (*unk20)();                                           
    void (*unk28)();                                           
    void (*unk30)();                                           
    void (*unk38)();                                           
    void (*unk40)();                                           
    void (*unk48)();                                           
    void (*unk50)();                                           
    void (*unk58)();                                           
    void (*unk60)();                                           
    bool (*unk68)(ResolverObject_142102010* self, const char* label, int* frameNumber, int flags);  
};

struct ResolverObject_142102010 {
    ResolverVtable_142102010* unk00;           
};

struct ResolverHolder_142102010 {
    uint8_t unk00[0x18];                       
    ResolverObject_142102010* unk18;           
};

struct MovieData_142102010 {
    uint8_t unk00[0x38];                       
    ResolverHolder_142102010* unk38;           
};

struct ErrorContext_142102010 {
    uint8_t unk00[0x18];                       
    void* unk18;                               
};

struct Object2_142102010 {
    MovieVtable_142102010* unk00;              
    uint8_t unk08[8];                          
    uint8_t unk10[0x38];                       
    MovieData_142102010* unk48;                
    void* unk50;                               
};

extern "C" const char DAT_142eb4b48[];

extern "C" void GFx_StateBag_GetLogState(void* labelMap, ErrorContext_142102010** result);
extern "C" void GFx_LogBase_LogScriptError(void* logger, const char* format, const char* label);
extern "C" void Scaleform_RefCountImpl_Release(ErrorContext_142102010* context);

bool GFx_MovieImpl_GotoLabeledFrame(Object2_142102010* movie, const char* label, int frameOffset)
{
    if (!movie->unk50)
        return false;

    MovieData_142102010* data = movie->unk48;
    int frameNumber = -1;
    ResolverHolder_142102010* holder = data->unk38;
    ResolverObject_142102010* resolver = holder->unk18;

    if (resolver->unk00->unk68(resolver, label, &frameNumber, 0)) {
        movie->unk00->unk20(movie, frameNumber + frameOffset);
        return true;
    }

    ErrorContext_142102010* context;
    GFx_StateBag_GetLogState(movie->unk10, &context);
    if (context) {
        GFx_LogBase_LogScriptError(&context->unk18, DAT_142eb4b48, label);
        if (context)
            Scaleform_RefCountImpl_Release(context);
    }
    return false;
}
}   // namespace f4m_142102010

// @f4 0x1421028b0
// Scaleform::GFx::MovieImpl::HasLooped   gfx_playerimpl.cpp:3401
namespace f4m_1421028c0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421028c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
class   ASString;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    virtual bool                IsUsedAsMask() const ;
    virtual void SetStateChangeFlags(UInt8 flags) ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
};
class DisplayObject : public DisplayObjectBase
{
protected:
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
    virtual void            DoDisplayCallback() ;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
    virtual void            CloneInternalData(const InteractiveObject* src);
    virtual void            SetPause(bool pause)    ;
    virtual bool            OnKeyEvent(const EventId& id, int* pkeyMask);
    virtual bool            OnCharEvent(UInt32 wcharCode, unsigned controllerIdx);
    virtual bool            OnMouseWheelEvent(int mwDelta);
    virtual void            PropagateMouseEvent(const EventId& id);
    virtual bool            OnMouseEvent(const EventId& id)     ;
    virtual void            PropagateKeyEvent(const EventId& id, int* pkeyMask);
    virtual void            SetDisplayCallback(void (__cdecl * callback)(void*), void* userPtr);
    virtual int             CheckAdvanceStatus(bool playingNow) ;
    virtual void            PropagateNoAdvanceGlobalFlag() ;
    virtual void            PropagateNoAdvanceLocalFlag() ;
    virtual void            PropagateFocusGroupMask(unsigned mask);
    virtual unsigned        GetCurrentFrame() const;
    virtual bool            GetLabeledFrame(const char* plabel, unsigned* frameNumber, bool translateNumbers = 1);
    virtual const String*   GetFrameLabel(unsigned, unsigned* = 0) ;
    virtual void            GotoFrame(unsigned targetFrameNumber);
    virtual unsigned        GetLoadingFrame() const ;
    virtual void            ExecuteFrame0Events() ;
    virtual bool            HasLooped() const ;
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    virtual bool        HasLooped() const;
    Ptr<AmpStats> AdvanceStats;
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
bool    MovieImpl::HasLooped() const
{
    return pMainMovie ? pMainMovie->HasLooped() : 0;
}
}}
}   // namespace f4m_1421028c0

// @f4 0x1421028e0
// Scaleform::GFx::MovieImpl::HideFocusRect   gfx_playerimpl.cpp:4485
namespace f4m_1421028f0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    void Release() const;
};

struct InteractiveObj_1421028f0 : RefCountNTSImpl {
    char pad10[0x28];
    void* pParent; // +0x38

    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298();
    virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8();
    virtual bool OnFocusEvent(void* p0, unsigned int controllerIdx, int fmt); // +0x2e0
};

struct WeakPtrProxy {
    unsigned int RefCount;          // +0x00
    unsigned int pad04;
    InteractiveObj_1421028f0* pObject; // +0x08

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    InteractiveObj_1421028f0* GetObjectAddRef() {
        InteractiveObj_1421028f0* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr_1421028f0 {
    WeakPtrProxy* pProxy;

    __forceinline InteractiveObj_1421028f0* GetPtr() {
        InteractiveObj_1421028f0* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup_1421028f0 {
    WeakPtr_1421028f0 LastFocused; // +0x00
    char pad08[0x20];
    bool FocusRectShown;           // +0x28 (+0x29a0)
    char pad29[0x37];
}; // size 0x60

struct MovieImpl_1421028f0 {
    char pad00[0x2978];
    FocusGroup_1421028f0 FocusGroups[15]; // +0x2978
    char pad2F18[0x3C];
    unsigned char ControllerToGroup[16];  // +0x2F54
    bool Flag2F64;                        // +0x2F64

    void HideFocusRect_1421028f0(unsigned int controllerIdx);
};

void MovieImpl_1421028f0::HideFocusRect_1421028f0(unsigned int controllerIdx) {
    FocusGroup_1421028f0& fg = FocusGroups[ControllerToGroup[controllerIdx]];
    if (fg.FocusRectShown) {
        InteractiveObj_1421028f0* p = fg.LastFocused.GetPtr();
        if (p) {
            if (p->pParent && !p->OnFocusEvent(0, controllerIdx, 2)) {
                p->Release();
                return;
            }
            p->Release();
        }
    }
    fg.FocusRectShown = false;
    Flag2F64 = true;
}

}
}   // namespace f4m_1421028f0

// @f4 0x142103230
// Scaleform::Render::Matrix3x4<float>::Invert   render_matrix3x4.h:288
namespace f4m_142103240 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Rows_142103240 {
    NiPoint3 row0;
    NiPoint3 row1;
    NiPoint3 row2;
    NiPoint3 row3;
};

Rows_142103240* Render_Matrix3x4_GetInverse(Rows_142103240* self, Rows_142103240* out);

void Render_Matrix3x4_Invert(Rows_142103240* self)
{
    Rows_142103240 tmp;
    *self = *Render_Matrix3x4_GetInverse(self, &tmp);
}
}   // namespace f4m_142103240

// @f4 0x1421032a0
// Scaleform::GFx::Movie::Invoke   gfx_playerimpl.cpp:261
namespace f4m_1421032b0 {
// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x18];
    Object* m_pObject;  // 0x18
};

// src: reasoned name
typedef void (*VFunc)(void* self, void* a, void* b, void* c, va_list ap);

// src: reasoned name — forwards the fixed arguments and the variadic list.
void GFx_Movie_Invoke(Self* self, void* a, void* b, void* c, ...)
{
    va_list ap;
    va_start(ap, c);
    ((VFunc*)*(void***)self->m_pObject)[58](self->m_pObject, a, b, c, ap);
    va_end(ap);
}
}   // namespace f4m_1421032b0

// @f4 0x142103300
// Scaleform::GFx::MovieImpl::IsAccelerometerMuted   gfx_playerimpl.cpp:5639
namespace f4m_142103310 {
struct State;                   // src: PDB 1.10.155
struct StateBag;                // src: PDB 1.10.155

struct StateVTable              // src: PDB 1.10.155
{
    char reserved[0x18];
    bool (*isMuted)(State* state);
};

struct State                    // src: PDB 1.10.155
{
    StateVTable* vtable;
};

struct StateBagVTable           // src: PDB 1.10.155
{
    char reserved[0x18];
    State* (*getStateAddRef)(StateBag* self, int stateId);
};

struct StateBag                 // src: PDB 1.10.155
{
    StateBagVTable* vtable;
};

struct MovieImpl                // src: PDB 1.10.155
{
    char reserved[0x10];
    StateBag stateBag;
};

void Scaleform_RefCountImpl_Release(State* state);   // src: PDB 1.10.155 (Scaleform::RefCountImpl::Release)

struct StateHolder              // local wrapper for the acquired state
{
    State* p;
};

// Scaleform::GFx::MovieImpl::IsAccelerometerMuted  // src: PDB 1.10.155
bool GFx_MovieImpl_IsAccelerometerMuted(MovieImpl* self)
{
    StateHolder holder;
    holder.p = self->stateBag.vtable->getStateAddRef(&self->stateBag, 10);
    if (holder.p != nullptr)
    {
        bool muted = holder.p->vtable->isMuted(holder.p);
        Scaleform_RefCountImpl_Release(holder.p);
        return muted;
    }
    return false;
}
}   // namespace f4m_142103310

// @f4 0x142103490
// Scaleform::GFx::MovieImpl::IsDragging   gfx_playerimpl.cpp:2260
namespace f4m_1421034a0 {
struct FUN_1421034a0_Entry
{
    void*   object;
    uint8_t unk08[0x28];
};

// Reasoned: whether entry i (48-byte entries at 0x28c8) holds an object.
struct FUN_1421034a0_Table
{
    bool GFx_MovieImpl_IsDragging(uint32_t index) const;

    uint8_t             unk0000[0x28c8];
    FUN_1421034a0_Entry entries[1]; // 0x28c8
};

bool FUN_1421034a0_Table::GFx_MovieImpl_IsDragging(uint32_t index) const
{
    return entries[index].object != NULL;
}
}   // namespace f4m_1421034a0

// @f4 0x1421034b0
// Scaleform::GFx::MovieImpl::IsDraggingMouseIndex   gfx_playerimpl.cpp:2266
namespace f4m_1421034c0 {
struct FUN_1421034c0_Entry
{
    uint32_t index;
    uint8_t  unk04[0x2c];
};

// Reasoned: whether entry i (48-byte entries at 0x28f4) is in use (records its own index).
struct FUN_1421034c0_Table
{
    bool GFx_MovieImpl_IsDraggingMouseIndex(uint32_t index) const;

    uint8_t             unk0000[0x28f4];
    FUN_1421034c0_Entry entries[1]; // 0x28f4
};

bool FUN_1421034c0_Table::GFx_MovieImpl_IsDraggingMouseIndex(uint32_t index) const
{
    return entries[index].index == index;
}
}   // namespace f4m_1421034c0

// @f4 0x142103600
// Scaleform::GFx::MovieImpl::IsFocused   gfx_playerimpl.cpp:4718
namespace f4m_142103610 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    bool AddRef_NotZero() {
        int rc = RefCount;
        if (rc != 0) {
            RefCount = rc + 1;
            return true;
        }
        return false;
    }
    void Release() const;
};

struct WeakPtrProxy {
    unsigned int RefCount;     // +0x00
    unsigned int pad04;
    RefCountNTSImpl* pObject;  // +0x08

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    RefCountNTSImpl* GetObjectAddRef() {
        RefCountNTSImpl* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr_142103610 {
    WeakPtrProxy* pProxy;

    __forceinline RefCountNTSImpl* GetPtr() {
        RefCountNTSImpl* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup_142103610 {
    WeakPtr_142103610 LastFocused; // +0x00
    char pad08[0x58];
}; // size 0x60

struct MovieImpl_142103610 {
    char pad00[0x2978];
    FocusGroup_142103610 FocusGroups[15]; // +0x2978
    char pad2F18[0x38];
    unsigned int FocusGroupCount;         // +0x2F50

    bool IsFocused_142103610(RefCountNTSImpl* pchar);
};

bool MovieImpl_142103610::IsFocused_142103610(RefCountNTSImpl* pchar) {
    for (unsigned int i = 0; i < FocusGroupCount; ++i) {
        RefCountNTSImpl* p = FocusGroups[i].LastFocused.GetPtr();
        bool eq = (p == pchar);
        if (p) {
            p->Release();
        }
        if (eq) {
            return true;
        }
    }
    return false;
}

}
}   // namespace f4m_142103610

// @f4 0x142103740
// Scaleform::GFx::MovieImpl::IsGeolocationSupported   gfx_playerimpl.cpp:5698
namespace f4m_142103750 {
struct GeolocationState_142103750
{
    virtual void unk00() const;
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual bool IsSupported() const;
};

struct StateHolder_142103750
{
    GeolocationState_142103750* value;
};

struct StateBag_142103750
{
    virtual void unk00() const;
    virtual void unk01() const;
    virtual void unk02() const;
    virtual GeolocationState_142103750* GetStateAddRef(int kind) const;
};

namespace Scaleform {
namespace GFx {

class MovieImpl
{
public:
    char reserved[0x10];
    StateBag_142103750 stateBag;

    bool IsGeolocationSupported() const;
};

} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_RefCountImpl_Release(GeolocationState_142103750* object);

// src: PC_PDB_2019 0x142103750
bool Scaleform::GFx::MovieImpl::IsGeolocationSupported() const
{
    StateHolder_142103750 holder;
    holder.value = stateBag.GetStateAddRef(11);
    if (holder.value)
    {
        bool supported = holder.value->IsSupported();
        Scaleform_RefCountImpl_Release(holder.value);
        return supported;
    }
    return false;
}
}   // namespace f4m_142103750

// @f4 0x142103ab0
// Scaleform::Alg::ByteUtil::LEToSystem   sf_alg.h:955
namespace f4m_142103ac0 {
unsigned int Alg_ByteUtil_LEToSystem(unsigned short value)
{
    return value;
}
}   // namespace f4m_142103ac0

// @f4 0x142103ac0
// Scaleform::GFx::MovieImpl::LoadRegisteredFonts   gfx_playerimpl.cpp:5848
namespace f4m_142103ad0 {
void Scaleform_HashSetBase_Set(uint64_t, uint64_t, uint64_t);

void GFx_MovieImpl_LoadRegisteredFonts(int64_t argument1,uint64_t argument2)



{

  int64_t value1;

  int64_t value2;

  uint64_t uStackX_8;

  

  value2 = *(int64_t *)(argument1 + 0x2fa0);

  if (value2 != 0) {

    value1 = 0;

    do {

      uStackX_8 = *(uint64_t *)(*(int64_t *)(value1 + 8 + *(int64_t *)(argument1 + 0x2f98)) + 0x18)

      ;

      Scaleform_HashSetBase_Set((uint64_t)(argument2),(uint64_t)(argument2),(uint64_t)(&uStackX_8));

      value1 = value1 + 0x10;

      value2 = value2 + -1;

    } while (value2 != 0);

  }

  return;

}
}   // namespace f4m_142103ad0

// @f4 0x142104150
// Scaleform::GFx::MovieImpl::MakeViewAndPersp3D   gfx_playerimpl.cpp:1202
namespace f4m_142104160 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142104160
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
public:
    T   x;
    T   y;
    T   z;
    inline Point3(T x2, T y2, T z2)               { SetPoint(x2,y2, z2); }
    inline void SetPoint(T x2, T y2, T z2)         { x=x2; y=y2; z=z2;}
    inline T Magnitude() const                     { return sqrt(x*x+y*y+z*z); }
    inline void Normalize()
    {
        T length = Magnitude();
        x = x/length;
        y = y/length;
        z = z/length;
    }
    inline const Point3<T>   operator - (const Point3<T> &pt) const  { return Point3<T>(x-pt.x, y-pt.y, z-pt.z); }
};
typedef Point3<float> Point3F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
         void ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec);
         void ViewLH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec);
         void View  (const Point3<T>& eyePt, const Point3<T>& viewVector, const Point3<T>& upVec);
    };
    template<typename T>
    inline void Matrix3x4<T>::ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (eyePt - lookAtPt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }
    template<typename T>
    inline void Matrix3x4<T>::ViewLH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (lookAtPt - eyePt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
     void PerspectiveOffCenterLH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void PerspectiveOffCenterRH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void OrthoOffCenterRH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void OrthoOffCenterLH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    static void MakeViewAndPersp3D(Matrix3F *matView, Matrix4F *matPersp,
        const RectF &vfr,
        const PointF &projCenter,
        float fieldOfView=55.0f,
        float focalLength=0,
        bool bInvertY=false);
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::MakeViewAndPersp3D(Matrix3F *matView, Matrix4F *matPersp,
                                   const RectF &frameRect,
                                   const PointF &projCenter,
                                   float fieldOfView,
                                   float focalLength,
                                   bool bInvertY)
{
    float displayWidth = fabs(frameRect.Width());
    const float nearZ = focalLength ? focalLength / 100.0f : 1.0f;
    const float farZ  = focalLength ? focalLength * 100.0f : Alg::Max(displayWidth, 100000.0f);
    float r = frameRect.x2 - projCenter.x;
    float l = -(projCenter.x - frameRect.x1);
    float b = -(frameRect.y2 - projCenter.y);
    float t = projCenter.y - frameRect.y1;
    float fovYAngle = (float)(double(fieldOfView)*((double(3.14159265358979323846)))/(double(180.0)));
    float pixelPerUnitRatio = displayWidth*.5f;
    float eyeZ;
    if (focalLength)
        eyeZ = focalLength;
    else
        eyeZ = (fieldOfView <= 0) ? pixelPerUnitRatio : (pixelPerUnitRatio/tanf(fovYAngle/2.f));
    if (matView)
    {
        Point3F vEyePt( projCenter.x, projCenter.y, (-eyeZ < -farZ) ? -farZ : -eyeZ);
        Point3F vLookatPt(projCenter.x, projCenter.y, 0);
        Point3F vUpVec( 0, bInvertY ? 1.f : -1.f, 0 );
        if (bInvertY)
            matView->ViewLH(vEyePt, vLookatPt, vUpVec );
        else
            matView->ViewRH(vEyePt, vLookatPt, vUpVec );
    }
    if (matPersp)
    {
        if (fieldOfView <= 0)
        {
            if (bInvertY)
                matPersp->OrthoOffCenterLH(l, r, b, t, nearZ, farZ);
            else
                matPersp->OrthoOffCenterRH(l, r, b, t, nearZ, farZ);
        }
        else
        {
            if (bInvertY)
                matPersp->PerspectiveOffCenterLH(eyeZ, l, r, b, t, nearZ, farZ);
            else
                matPersp->PerspectiveOffCenterRH(eyeZ, l, r, b, t, nearZ, farZ);
        }
    }
}
}}
}   // namespace f4m_142104160

// @f4 0x142104620
// Scaleform::GFx::MovieImpl::NotifyMouseState   gfx_playerimpl.cpp:3222
namespace f4m_142104630 {
namespace Scaleform
{
	namespace Render
	{
		template <class T>
		class Point  // src: Scaleform SDK
		{
		public:
			Point() {}
			Point(T a_x, T a_y) : x(a_x), y(a_y) {}

			T x, y;
		};

		template <class T>
		class Matrix2x4  // src: Scaleform SDK
		{
		public:
			void TransformByInverse(Point<T>* a_result, const Point<T>& a_point) const;

			T m[2][4];
		};
	}

	namespace GFx
	{
		class InputEventsQueue  // src: Scaleform SDK
		{
		public:
			void AddMouseMove(unsigned a_mouseIndex, const Render::Point<float>& a_pos);
			void AddMouseButtonEvent(unsigned a_mouseIndex, const Render::Point<float>& a_pos, unsigned a_buttonsSt, unsigned a_flags);
		};

		struct MouseState
		{
			uint8_t  unk00[0x30];
			uint32_t buttonsState;  // 30
			uint8_t  unk34[0x1C];
		};

		class MovieImpl  // src: Scaleform SDK
		{
		public:
			void GFx_MovieImpl_NotifyMouseState(float a_x, float a_y, unsigned a_buttons, unsigned a_mouseIndex);

			uint8_t                   unk0000[0x110];
			Render::Matrix2x4<float>  viewportMatrix;  // 0110
			uint8_t                   unk0130[0x138];
			InputEventsQueue          inputEvents;     // 0268
			uint8_t                   unk0269[0x1F67];
			MouseState                mouseState[1];   // 21D0 (GFX_MAX_MICE_SUPPORTED = 1)
			uint32_t                  mouseCount;      // 2220
		};
	}
}

using namespace Scaleform;
using namespace Scaleform::GFx;

void MovieImpl::GFx_MovieImpl_NotifyMouseState(float a_x, float a_y, unsigned a_buttons, unsigned a_mouseIndex)
{
	Render::Point<float> point;
	viewportMatrix.TransformByInverse(&point, Render::Point<float>(a_x, a_y));
	if (a_mouseIndex >= mouseCount)
		return;
	inputEvents.AddMouseMove(a_mouseIndex, point);
	unsigned prevButtons = mouseState[a_mouseIndex].buttonsState;
	unsigned mask = 1;
	for (unsigned i = 0; i < 16; ++i, mask <<= 1) {
		unsigned curButton = a_buttons & mask;
		if (curButton && !(prevButtons & mask))
			inputEvents.AddMouseButtonEvent(a_mouseIndex, point, curButton, 0);
		else if ((prevButtons & mask) && !curButton)
			inputEvents.AddMouseButtonEvent(a_mouseIndex, point, mask & prevButtons, 0x80);
	}
}
}   // namespace f4m_142104630

// @f4 0x1421048b0
// Scaleform::Render::Matrix4x4<float>::OrthoOffCenterRH   render_matrix4x4.h:1203
namespace f4m_1421048c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h, Matrix4x4<T>::OrthoOffCenterRH (float)
// src: PC_PDB_2019 0x1421048c0
typedef unsigned long long size_t;
extern "C" void* memset(void* dest, int value, size_t count);

namespace Scaleform { namespace Render {

template<typename T> class Matrix4x4
{
public:
    T M[4][4];

    void Clear() { memset(M, 0, sizeof(M)); }
    void OrthoOffCenterRH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};

template<>
void Matrix4x4<float>::OrthoOffCenterRH(float viewMinX, float viewMaxX, float viewMinY, float viewMaxY, float fNearZ, float fFarZ)
{
    Clear();

    float dz = fNearZ - fFarZ;
    M[0][0] = 2.f / (viewMaxX-viewMinX);
    M[1][1] = 2.f / (viewMaxY-viewMinY);
    M[2][2] = 1.f / dz;
    M[2][3] = fNearZ / dz;
    M[3][3] = 1;
    M[0][3] = (viewMinX+viewMaxX) / (viewMinX-viewMaxX);
    M[1][3] = (viewMinY+viewMaxY) / (viewMinY-viewMaxY);
}

}}
}   // namespace f4m_1421048c0

// @f4 0x1421049a0
// Scaleform::Render::Matrix4x4<float>::PerspectiveOffCenterLH   render_matrix4x4.h:1160
namespace f4m_1421049b0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // Left-handed perspective projection of the view window [l, r] x [b, t] at focal distance f, with depth range [zn, zf].
    // src: PC_PDB_2019 0x1421049b0
    void PerspectiveOffCenterLH(T f, T l, T r, T b, T t, T zn, T zf)
    {
        Clear();
        M[0][0] = 2.0f * f / (r - l);
        M[1][1] = 2.0f * f / (t - b);
        M[2][2] = zf / (zf - zn);
        M[3][2] = 1.0f;
        M[2][3] = zn * zf / (zn - zf);
        M[0][2] = (l + r) / (l - r);
        M[1][2] = (b + t) / (b - t);
    }

    T M[4][4];
};

template void Matrix4x4<float>::PerspectiveOffCenterLH(float f, float l, float r, float b, float t, float zn, float zf);

}
}
}   // namespace f4m_1421049b0

// @f4 0x142104a90
// Scaleform::Render::Matrix4x4<float>::PerspectiveOffCenterRH   render_matrix4x4.h:1144
namespace f4m_142104aa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h (Matrix4x4<T>::PerspectiveOffCenterRH, Clear)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h (Matrix4x4Data<float> with SF_SIMD_ALIGN)
// src: PC_PDB_2019 0x142104aa0

namespace Scaleform {
namespace Render {

template<typename T> class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T M[Rows][4];
};

template<> class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];   // SF_SIMD_ALIGN (SF_SIMD_SSE.h:27)
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    void Clear() { memset(M, 0, sizeof(M)); }

    void PerspectiveOffCenterRH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};

template<>
void Matrix4x4<float>::PerspectiveOffCenterRH(float focalLength, float viewMinX, float viewMaxX,
                                              float viewMinY, float viewMaxY, float fNearZ, float fFarZ)
{
    Clear();

    float dz = fNearZ - fFarZ;
    M[0][0] = 2.f * focalLength / (viewMaxX-viewMinX);
    M[1][1] = 2.f * focalLength / (viewMaxY-viewMinY);
    M[2][2] = fFarZ / dz;
    M[3][2] = -1;
    M[2][3] = fNearZ * fFarZ / dz;
    M[0][2] = (viewMinX+viewMaxX) / (viewMaxX-viewMinX);
    M[1][2] = (viewMinY+viewMaxY) / (viewMaxY-viewMinY);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142104aa0

// @f4 0x142104c70
// Scaleform::GFx::MovieImpl::PrintObjectsReport   gfx_playerimpl.cpp:4977
namespace f4m_142104c80 {
void Scaleform_RefCountImpl_Release(void* p);

class Backend_142104c80
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* Slot33(void* a, void* b, void* c);
    virtual void v34();
    virtual void* Slot35(void* a);
};

struct Owner_142104c80
{
    char pad[0x18];
    Backend_142104c80* backend;   // 0x18

    void GFx_MovieImpl_PrintObjectsReport(void* a, void* b, void* c, void** out, void* arg);
};

void Owner_142104c80::GFx_MovieImpl_PrintObjectsReport(void* a, void* b, void* c, void** out, void* arg)
{
    backend->Slot33(a, b, c);
    if (out)
    {
        void* result = backend->Slot35(arg);
        if (*out)
            Scaleform_RefCountImpl_Release(*out);
        *out = result;
    }
}
}   // namespace f4m_142104c80

// @f4 0x142104cd0
// Scaleform::GFx::MovieImpl::ProcessAccelerometer   gfx_playerimpl.cpp:2012
namespace f4m_142104ce0 {
namespace Scaleform
{
class MemoryHeap;

namespace Render
{
template <class T>
class Point;
}

namespace GFx
{
class ASString;
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefImpl;
class MovieDefRootNode;
class MovieImpl;
class MouseState;
struct ProcessFocusKeyInfo;
enum FocusMovedType : int;

typedef Render::Point<float> PointF;

class InputEventsQueueEntry
{
public:
    enum QueueEntryType : int;

    struct AccelerometerEntry
    {
        int IdAcc;
        double Timestamp;
        double AccelerationX;
        double AccelerationY;
        double AccelerationZ;
    };

    struct GeolocationEntry
    {
        int IdGeo;
        double Latitude;
        double Longitude;
        double Altitude;
        double HAccuracy;
        double VAccuracy;
        double Speed;
        double Heading;
        double Timestamp;
    };

    union Entry
    {
        AccelerometerEntry accelerometerEntry;
        GeolocationEntry geolocationEntry;
    };

    QueueEntryType t;
    Entry u;
};

class EventId
{
public:
    enum IdCode
    {
        Event_AccelerometerUpdate = 0x1000024
    };

    explicit EventId(IdCode id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), KeysState(0),
          MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }

    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    union
    {
        uint8_t AsciiCode;
        uint8_t ButtonId;
        unsigned TouchID;
    };
    uint8_t RollOverCnt;
    int8_t ControllerIndex;
    uint8_t KeysState;
    int8_t MouseWheelDelta;
};

class AccelerometerEventId : public EventId
{
public:
    AccelerometerEventId(int idAcc, double timestamp, double x, double y, double z)
        : EventId(Event_AccelerometerUpdate), IdAcc(idAcc), Timestamp(timestamp),
          AccelerationX(x), AccelerationY(y), AccelerationZ(z)
    {
    }

    int IdAcc;
    double Timestamp;
    double AccelerationX;
    double AccelerationY;
    double AccelerationZ;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl* movie);
    virtual void AdvanceFrame(bool nextFrame);
    virtual void ChangeMouseCursorType(unsigned mouseIndex, unsigned cursorType);
    virtual bool CheckAvm();
    virtual void ClearDisplayList();
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* heap, MovieDefImpl* definition,
                                                     bool imported);
    virtual void DoActions();
    virtual InteractiveObject* FindTarget(const ASString& path) const;
    virtual void ForceCollect(unsigned gcFlags);
    virtual void ForceEmergencyCollect();
    virtual void SuspendGC(bool suspend);
    virtual void ScheduleGC(unsigned gcFlags);
    virtual void GenerateMouseEvents(unsigned mouseIndex);
    virtual void GenerateTouchEvents(unsigned mouseIndex);
    virtual void GenerateGestureEvents(InteractiveObject* topmost, unsigned phase, const PointF& position,
                                       const PointF& offset, const PointF& scale, float rotation,
                                       unsigned gestureMask);
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* object) const;
    virtual bool Init(MovieDefImpl* definition);
    virtual void NotifyMouseEvent(const InputEventsQueueEntry* entry, const MouseState& mouse, int index);
    virtual void NotifyOnResize();
    virtual void NotifyQueueSetFocus(InteractiveObject* character, unsigned controller, FocusMovedType type);
    virtual void NotifyTransferFocus(InteractiveObject* current, InteractiveObject* next, unsigned controller);
    virtual bool NotifyOnFocusChange(InteractiveObject* current, InteractiveObject* next, unsigned controller,
                                     FocusMovedType type, ProcessFocusKeyInfo* info);
    virtual void NotifyGamePadAnalogEvent(const EventId* event);
    virtual void NotifyStatusEvent(const EventId* event);
    virtual void NotifyAccelerometerEvent(const EventId* event, int eventId);
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

class StateBag
{
public:
    virtual ~StateBag();
};

class Movie : public RefCountImplCore, public StateBag
{
public:
    ASMovieRootBase* pASMovieRoot;
};

class MovieImpl : public Movie
{
public:
    void ProcessAccelerometer(const InputEventsQueueEntry* qe);
};

// src: PC_PDB_2019 0x142104ce0
void MovieImpl::ProcessAccelerometer(const InputEventsQueueEntry* qe)
{
    const InputEventsQueueEntry::AccelerometerEntry& entry = qe->u.accelerometerEntry;
    AccelerometerEventId eventId(entry.IdAcc, entry.Timestamp, entry.AccelerationX,
                                 entry.AccelerationY, entry.AccelerationZ);
    pASMovieRoot->NotifyAccelerometerEvent(&eventId, entry.IdAcc);
}
}
}
}   // namespace f4m_142104ce0

// @f4 0x142105b40
// Scaleform::GFx::MovieImpl::ProcessGamePadAnalog   gfx_playerimpl.cpp:1988
namespace f4m_142105b50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    unsigned char m14; // +0x14
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

struct StackObj20
{
    __int64 m0; // +0x0
    int m8; // +0x8
    unsigned char mc; // +0xc
    uint8_t padd[0x3];
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    uint8_t m12;
    uint8_t m12_hi; // +0x12
    float m14; // +0x14
    float m18; // +0x18
};


void GFx_MovieImpl_ProcessGamePadAnalog(Object2* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    float value = apArg2->mc;
    float value2 = apArg2->m10;
    Object3* value3 = apArg1->m18;
    tmp.m8 = apArg2->m8;
    int value4 = apArg2->m14;
    tmp.m14 = value;
    tmp.m18 = value2;
    tmp.m11 = value4;
    tmp.m0 = 0x1000023;
    tmp.mc = 0;
    tmp.m10 = 0;
    tmp.m12 = 0x0; tmp.m12_hi = 0x0;
    value3->vf23(&tmp);
}
}   // namespace f4m_142105b50

// @f4 0x142105ba0
// Scaleform::GFx::MovieImpl::ProcessGeolocation   gfx_playerimpl.cpp:2024
namespace f4m_142105bb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142105bb0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class Key
{
public:
    enum Code
    {
        None            = 0,
        A               = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0            = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        KP_0            = 96,
        KP_1,
        KP_2,
        KP_3,
        KP_4,
        KP_5,
        KP_6,
        KP_7,
        KP_8,
        KP_9,
        KP_Multiply,
        KP_Add,
        KP_Enter,
        KP_Subtract,
        KP_Decimal,
        KP_Divide,
        F1              = 112,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,
        Backspace       = 8,
        Tab,
        Clear           = 12,
        Return,
        Shift           = 16,
        Control,
        Alt,
        Pause,
        CapsLock        = 20,
        Escape          = 27,
        Space           = 32,
        PageUp,
        PageDown,
        End             = 35,
        Home,
        Left,
        Up,
        Right,
        Down,
        PrintScreen     = 44,
        Insert          = 45,
        Delete,
        Help,
        NumLock         = 144,
        ScrollLock      = 145,
        LeftShift       = 160,
        RightShift,
        LeftControl,
        RightControl,
        LeftAlt,
        RightAlt,
        Semicolon       = 186,
        Equal           = 187,
        Comma           = 188,
        Minus           = 189,
        Period          = 190,
        Slash           = 191,
        Bar             = 192,
        BracketLeft     = 219,
        Backslash       = 220,
        BracketRight    = 221,
        Quote           = 222,
        OEM_AX          = 0xE1,
        OEM_102         = 0xE2,
        ICO_HELP        = 0xE3,
        ICO_00          = 0xE4,
        KeyCount
    };
};
class KeyModifiers
{
public:
    UInt8   States;
    KeyModifiers() : States(0) { }
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class   ASString;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform {
namespace GFx {
class InputEventsQueueEntry;
class MouseState;
class ASMovieRootBase;
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObject;
class DisplayObjContainer;
struct ProcessFocusKeyInfo;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
public:
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            FocusMovedType fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
	virtual void        NotifyStatusEvent(const EventId* id) ;
	virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv) ;
	virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv) ;
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
    };
    struct KeyEntry
    {
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
    };
	struct GeolocationEntry
    {
		int IdGeo;
		double Latitude, Longitude, Altitude;
		double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
    const GeolocationEntry& GetGeolocationEntry() const { return u.geolocationEntry; }
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
};
class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_Load              = 0x000001,
        Event_EnterFrame        = 0x000002,
        Event_Unload            = 0x000004,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020,
        Event_KeyDown           = 0x000040,
        Event_KeyUp             = 0x000080,
        Event_Data              = 0x000100,
        Event_Initialize        = 0x000200,
        Event_Press             = 0x000400,
        Event_Release           = 0x000800,
        Event_ReleaseOutside    = 0x001000,
        Event_RollOver          = 0x002000,
        Event_RollOut           = 0x004000,
        Event_DragOver          = 0x008000,
        Event_DragOut           = 0x010000,
        Event_KeyPress          = 0x020000,
        Event_Construct         = 0x040000,
        Event_PressAux          = 0x080000,
        Event_ReleaseAux        = 0x100000,
        Event_ReleaseOutsideAux = 0x200000,
        Event_DragOverAux       = 0x400000,
        Event_DragOutAux        = 0x800000,
        Event_AuxEventMask      = 0xF80000,
        Event_ButtonEventsMask  = 0xFBFC00,
        Event_LastCombined      = Event_DragOutAux,
        Event_NextAfterCombined = (Event_LastCombined << 1),
        Event_LoadStart         = Event_NextAfterCombined,
        Event_LoadError,
        Event_LoadProgress,
        Event_LoadInit,
        Event_SockClose,
        Event_SockConnect,
        Event_SockData,
        Event_SockXML,
        Event_XMLLoad,
        Event_XMLData,
        Event_MouseOver,
        Event_MouseOut,
        Event_Click,
        Event_DoubleClick,
        Event_MouseWheel,
        Event_Added,
        Event_Removed,
        Event_Activate,
        Event_Deactivate,
        Event_Render,
		Event_Resize,
        Event_FrameConstructed,
        Event_ExitFrame,
        Event_TouchBegin,
        Event_TouchEnd,
        Event_TouchMove,
        Event_TouchTap,
        Event_TouchOver,
        Event_TouchOut,
        Event_TouchRollOver,
        Event_TouchRollOut,
        Event_GestureBegin,
        Event_GestureEnd,
        Event_GestureUpdate,
        Event_GestureAll,
        Event_GamePadAnalogChange,
		Event_AccelerometerUpdate,
		Event_GeolocationUpdate,
		Event_Status,
        Event_End,
        Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5
    };
    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    KeyModifiers        KeysState;
    SInt8               MouseWheelDelta;
    EventId(UInt32 id)
        : Id(id), WcharCode(0), KeyCode(Key::None), AsciiCode(0),
        RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }
};
class GeolocationEventId : public EventId
{
public:
	int IdGeo;
	double Latitude, Longitude, Altitude;
	double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    GeolocationEventId(int idGeo, double latitude, double longitude, double altitude, double hAccuracy, double vAccuracy, double speed, double heading, double timestamp)
        : EventId(EventId::Event_GeolocationUpdate), IdGeo(idGeo), Latitude(latitude), Longitude(longitude), Altitude(altitude), HAccuracy(hAccuracy), VAccuracy(vAccuracy),
		Speed(speed), Heading(heading), Timestamp(timestamp)
    {
    }
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                ProcessGeolocation(const InputEventsQueue::QueueEntry* qe);
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ProcessGeolocation(const InputEventsQueue::QueueEntry* qe)
{;
    const InputEventsQueue::QueueEntry::GeolocationEntry& gEntry = qe->GetGeolocationEntry();
	GeolocationEventId eventId(gEntry.IdGeo, gEntry.Latitude, gEntry.Longitude, gEntry.Altitude, gEntry.HAccuracy, gEntry.VAccuracy, gEntry.Speed, gEntry.Heading, gEntry.Timestamp);
    pASMovieRoot->NotifyGeolocationEvent(&eventId, gEntry.IdGeo);
}
}}
}   // namespace f4m_142105bb0

// @f4 0x1421065d0
// Scaleform::GFx::MovieImpl::ProcessMovieDefToKillList   gfx_playerimpl.cpp:5502
namespace f4m_1421065e0 {
extern "C" void* memmove_f(void* destination, const void* source, size_t size);

namespace Scaleform {
namespace GFx {

class Resource {
public:
    void Release();
};

class MovieImpl {
public:
    struct MDKillListEntry {
        uint64_t frame;
        Resource* movieDef;
    };

    struct KillList {
        MDKillListEntry* entries;
        size_t size;
        size_t capacity;

        void RemoveAt(size_t index);
    };

    uint64_t movieState[0x2fc0 / sizeof(uint64_t)];
    KillList MovieDefKillList;
    void* savedMovieRoot;
    struct RenderContextState {
        uint64_t captureState[33];
        uint64_t captureFrame;
    } RenderContext;

    void ProcessMovieDefToKillList();
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_4(MovieImpl::KillList* list, const void* heapAddress, size_t size);

inline void MovieImpl::KillList::RemoveAt(size_t index)
{
    if (size == 1) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_4(this, this, 0);
    } else {
        Resource* movieDef = entries[index].movieDef;
        if (movieDef)
            movieDef->Release();

        MDKillListEntry* entry = entries + index;
        memmove_f(entry, entry + 1, (size - index - 1) * sizeof(*entry));
        --size;
    }
}

// src: PC_PDB_2019 0x1421065e0
void MovieImpl::ProcessMovieDefToKillList()
{
    if (MovieDefKillList.size) {
        size_t index = 0;
        const uint64_t captureFrame = RenderContext.captureFrame;
        while (index < MovieDefKillList.size) {
            if (captureFrame > MovieDefKillList.entries[index].frame)
                MovieDefKillList.RemoveAt(index);
            else
                ++index;
        }
    }
}

}
}
}   // namespace f4m_1421065e0

// @f4 0x142106690
// Scaleform::GFx::MovieImpl::ProcessStatus   gfx_playerimpl.cpp:2000
namespace f4m_1421066a0 {
struct Cls_1421066a0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct Param_1421066a0 {
    uint8_t unk00[0x8];
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

extern "C" void GFx_MovieImpl_ProcessStatus(Cls_1421066a0* self, Param_1421066a0* param)
{
    void* obj = self->ptr18;
    struct {
        uint32_t f00;
        uint32_t f04;
        uint32_t f08;
        uint8_t f0c;
        uint8_t unk_field_1[3];
        uint32_t f10;
        uint8_t unk_field_2[4];
        uint64_t f18;
        uint64_t f20;
        uint64_t f28;
        uint64_t f30;
    } local;
    local.f00 = 0x1000026;
    local.f04 = 0;
    local.f08 = 0;
    local.f0c = 0;
    local.f10 = 0xff00;
    local.f18 = param->f08;
    local.f20 = param->f10;
    local.f28 = param->f18;
    local.f30 = param->f20;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0x18]);
    fn(obj, &local);
}
}   // namespace f4m_1421066a0

// @f4 0x142106d90
// Scaleform::GFx::MovieImpl::ReadBinaryData   gfx_playerimpl.cpp:5186
namespace f4m_142106da0 {
struct Source_142106da0
{
    void** vtable;
};

struct Target_142106da0
{
    void* unk00;
};

int Scaleform_ArrayData_Resize(void* target, int64_t index);

bool GFx_MovieImpl_ReadBinaryData(Target_142106da0* target, Source_142106da0* source, int* result)
{
    int initial = reinterpret_cast<int (*)(Source_142106da0*)>(source->vtable[6])(source);
    *result = initial;
    if (initial == 0)
        return false;

    Scaleform_ArrayData_Resize(target, initial);

    int updated = *result;
    void* targetObject = target->unk00;
    int checked = reinterpret_cast<int (*)(Source_142106da0*, void*, int)>(source->vtable[10])(source, targetObject, updated);
    return checked == *result;
}
}   // namespace f4m_142106da0

// @f4 0x142107200
// Scaleform::GFx::Movie::Release   gfx_playerimpl.cpp:310
namespace f4m_142107210 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual __int64 s59();
};

void Scaleform_RefCountImpl_AddRef(__int64);
void Scaleform_RefCountImpl_Release(__int64);

void GFx_Movie_Release(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    __int64 v1050;
    __int64 t1;
    __int64 t3;
    t1 = (__int64)((__int64)&*(int*)((char*)((__int64)(a0)) + 8));
    t3 = (__int64)_InterlockedDecrement((long*)(t1));
    v1003 = (__int64)((__int64)(a0));
    if (t3 == (__int64)0) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
        v1005 = (__int64)(*(__int64*)((char*)(v1004)));
        v1010 = (__int64)((vc0*)(v1004))->s59();
        v1019 = (__int64)(v1010);
        if (v1010 != (__int64)0) {
            v1020 = (__int64)(v1010);
            Scaleform_RefCountImpl_AddRef((__int64)(v1020));
        }
        v1034 = (__int64)(*(__int64*)((char*)(v1003)));
        v1035 = (unsigned int)((int)1);
        v1036 = (__int64)(v1003);
        ((void (*)(__int64, int))(*(__int64*)((char*)(v1034))))((__int64)(v1036), (int)((int)(v1035)));
        if (v1019 != (__int64)0) {
            v1050 = (__int64)(v1019);
            Scaleform_RefCountImpl_Release((__int64)(v1050));
        }
    }
    return;
}
}   // namespace f4m_142107210

// @f4 0x142107900
// Scaleform::GFx::MovieImpl::RemoveTopmostLevelCharacter   gfx_playerimpl.cpp:4816
namespace f4m_142107910 {
void Scaleform_ArrayDataBase_ResizeNoConstruct_7(__int64, __int64, int);
void Scaleform_RefCountNTSImpl_Release(__int64);
void Render_TreeContainer_Remove(__int64, __int64, int);
void GFx_DisplayObjectBase_RemoveIndirectTransform(__int64);
void memmove_f(__int64, __int64, __int64);

void GFx_MovieImpl_RemoveTopmostLevelCharacter(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 index;
    __int64 ptr;
    __int64 cursor;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value2 = *(__int64*)((char*)obj + 0x2908);
    index = 0;
    if (value2 != 0) {
        ptr = obj + 10496;
        cursor = *(__int64*)ptr;
        again:
        if (*(__int64*)cursor != value) {
            ++index;
            cursor += 8;
            if ((unsigned __int64)index < (unsigned __int64)value2) goto again;
            return;
        }
        Render_TreeContainer_Remove(*(__int64*)((char*)obj + 0x98), index, 1);
        GFx_DisplayObjectBase_RemoveIndirectTransform(value);
        if (*(__int64*)((char*)ptr + 8) == 1) {
            Scaleform_ArrayDataBase_ResizeNoConstruct_7(ptr, ptr, 0);
            return;
        }
        value3 = *(__int64*)((char*)*(__int64*)ptr + index * 8);
        if (value3 != 0) {
            Scaleform_RefCountNTSImpl_Release(value3);
        }
        value4 = *(__int64*)ptr;
        value5 = *(__int64*)((char*)ptr + 8);
        value6 = value4 + (index << 3);
        memmove_f(value6, value6 + 8, ((value5 - index) << 3) + -8);
        *(__int64*)((char*)ptr + 8) -= (__int64)1;
    }
}
}   // namespace f4m_142107910

// @f4 0x142107ea0
// Scaleform::GFx::MovieImpl::ResetFocusForChar   gfx_playerimpl.cpp:4698
namespace f4m_142107eb0 {
namespace Scaleform { struct AtomicInt { volatile int Value; void operator++(int) { Value++; } }; struct RefCountImplCore { void* vtbl; AtomicInt RefCount; }; }
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual unsigned int s46(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
bool GFx_MovieImpl_IsShutdowning(__int64);
__declspec(noalias) void GFx_MovieImpl_SetFocusTo(__int64, int, int, int);
void Scaleform_RefCountNTSImpl_Release(__int64);

void GFx_MovieImpl_ResetFocusForChar(__int64 a0, __int64 a1)
{
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1036;
    ;
    unsigned char v1008; unsigned int v1008s;
    __int64 v1051;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    unsigned int v1068;
    unsigned int v1069;
    __int64 v1070;
    __int64 v1084;
    unsigned char v1089;
    unsigned int v1098;
    __int64 v1099;
    struct { unsigned int rz_v; } v1100;
    __int64 v1101;
    unsigned int v1102;
    unsigned int v1103;
    struct { unsigned int rz_v; } v1104;
    unsigned int v1105;
    struct { unsigned int rz_v; } v1106;
    unsigned int v1107;
    struct { unsigned int rz_v; } v1108;
    __int64 v1109;
    __int64 v1110;
    __int64 v1115;
    unsigned int v1124;
    unsigned int v1125;
    unsigned int v1126;
    unsigned int v1127;
    __int64 v1128;
    __int64 v1142;
    __int64 v1143;
    __int64 v1157;
    __int64 v1158;
    __int64 v1159;
    __int64 v1173;
    __int64 t2;
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a1));
    v1012 = (__int64)((__int64)(a0));
    if ((unsigned int)*(int*)((char*)((__int64)(a0)) + 12112) > (unsigned int)(v1010)) {
        do {
            v1013 = (__int64)(v1010) * 3;
            v1014 = (__int64)(v1012 + (__int64)10616);
            t2 = (__int64)(v1010 << (int)1);
            v1015 = (unsigned int)((unsigned int)0);
            v1016 = (__int64)(v1013 << (unsigned char)5);
            v1017 = (__int64)(v1014 + v1016);
            v1018 = (__int64)(*(__int64*)((char*)(v1017)));
            if (v1018 != (__int64)0) {
                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                if (v1019 != (__int64)0) {
                    v1015 = (__int64)(((__int64)(*(__int64*)((char*)(v1018) + 8))));
                    v1020 = (unsigned int)(*(int*)((char*)(v1019) + 8));
                    if (v1020 == (unsigned int)0) {
                        v1015 = (unsigned int)((unsigned int)0);
                        goto L142107f4b;
                    }
                    v1021 = (unsigned int)(v1020 + (unsigned int)1);
                    v1022 = (__int64)(v1015);
                    *(int*)((char*)(v1015) + 8) = (int)(v1021);
                    ((Scaleform::RefCountImplCore*)(v1015))->RefCount++;
                    Scaleform_RefCountNTSImpl_Release((__int64)(v1022));
                    goto L142107f4b;
                }
                *(int*)((char*)(v1018)) -= (int)1;
                if ((int)*(int*)((char*)(v1018)) == (int)0) {
                    v1036 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    ;
                    ((vc0*)(v1036))->s12((__int64)(v1018));
                }
                *(__int64*)((char*)(v1017)) = (__int64)(v1015);
            }
            L142107f4b:;
            v1008 = (unsigned char)(v1015 == v1011);
            if (v1015 != (__int64)0) {
                v1051 = (__int64)(v1015);
                Scaleform_RefCountNTSImpl_Release((__int64)(v1051));
            }
            if ((unsigned char)(v1008) != (unsigned char)0) {
                v1065 = (__int64)(*(__int64*)((char*)(v1017)));
                v1066 = (unsigned int)((unsigned int)0);
                if (v1065 != (__int64)0) {
                    v1067 = (__int64)(*(__int64*)((char*)(v1065) + 8));
                    if (v1067 != (__int64)0) {
                        v1066 = (__int64)(((__int64)(*(__int64*)((char*)(v1065) + 8))));
                        v1068 = (unsigned int)(*(int*)((char*)(v1067) + 8));
                        if (v1068 == (unsigned int)0) {
                            v1066 = (unsigned int)((unsigned int)0);
                            goto L142108054;
                        }
                        v1069 = (unsigned int)(v1068 + (unsigned int)1);
                        v1070 = (__int64)(v1066);
                        *(int*)((char*)(v1066) + 8) = (int)(v1069);
                        ((Scaleform::RefCountImplCore*)(v1066))->RefCount++;
                        Scaleform_RefCountNTSImpl_Release((__int64)(v1070));
                        v1084 = (__int64)(v1012);
                        v1089 = (unsigned char)GFx_MovieImpl_IsShutdowning((__int64)(v1084));
                        if (v1089 != (unsigned char)0) goto L142108054;
                        v1098 = (unsigned int)((unsigned int)0);
                        v1099 = (__int64)(v1012 + (__int64)12117);
                        v1100.rz_v = (unsigned int)(v1098 + (unsigned int)1);
                        v1101 = (unsigned int)(v1098 + (unsigned int)4);
                        do {
                            v1102 = (unsigned int)(*(unsigned char*)((char*)(v1099) - 1));
                            if (v1102 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1100.rz_v);
                            }
                            v1103 = (unsigned int)(*(unsigned char*)((char*)(v1099)));
                            v1104.rz_v = (unsigned int)(v1100.rz_v + v1100.rz_v);
                            if (v1103 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1104.rz_v);
                            }
                            v1105 = (unsigned int)(*(unsigned char*)((char*)(v1099) + 1));
                            v1106.rz_v = (unsigned int)(v1104.rz_v + v1104.rz_v);
                            if (v1105 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1106.rz_v);
                            }
                            v1107 = (unsigned int)(*(unsigned char*)((char*)(v1099) + 2));
                            v1108.rz_v = (unsigned int)(v1106.rz_v + v1106.rz_v);
                            if (v1107 == (unsigned int)(v1010)) {
                                v1098 = (unsigned int)(v1098 | v1108.rz_v);
                            }
                            v1100.rz_v = (unsigned int)(v1108.rz_v + v1108.rz_v);
                            v1099 = (__int64)(v1099 + (__int64)4);
                            v1101 = (__int64)(v1101 - (__int64)1);
                        } while (v1101 != (__int64)0);
                        v1109 = (__int64)(*(__int64*)((char*)(v1012)));
                        v1110 = (__int64)(v1012);
                        v1115 = (__int64)((vc1*)(v1110))->s46((__int64)(v1099), (__int64)(v1101));
                        v1124 = (unsigned int)((unsigned int)(v1115));
                        v1008s = (unsigned int)((unsigned int)0);
                        if (v1098 == (unsigned int)0) goto L142108054;
                        do {
                            if (v1008s >= v1124) goto L142108054;
                            v1125 = (unsigned int)((int)2);
                            v1126 = (unsigned int)(v1008s);
                            v1127 = (unsigned int)((unsigned int)0);
                            v1128 = (__int64)(v1012);
                            GFx_MovieImpl_SetFocusTo((__int64)(v1128), (int)((int)(v1127)), (int)((int)(v1126)), (int)((int)(v1125)));
                            v1008s = (unsigned int)(v1008s + (unsigned int)1);
                            v1098 = (unsigned int)(v1098 >> (int)1);
                        } while (v1098 != (unsigned int)0);
                        goto L142108054;
                    }
                    *(int*)((char*)(v1065)) -= (int)1;
                    if ((int)*(int*)((char*)(v1065)) == (int)0) {
                        v1142 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                        v1143 = (__int64)(*(__int64*)((char*)(v1142)));
                        ((vc2*)(v1142))->s12((__int64)(v1065));
                    }
                    *(__int64*)((char*)(v1017)) = (__int64)(v1066);
                }
                L142108054:;
                v1157 = (__int64)(*(__int64*)((char*)(v1017)));
                if (v1157 != (__int64)0) {
                    *(int*)((char*)(v1157)) -= (int)1;
                    if ((int)*(int*)((char*)(v1157)) == (int)0) {
                        v1158 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                        v1159 = (__int64)(*(__int64*)((char*)(v1158)));
                        ((vc3*)(v1158))->s12((__int64)(v1157));
                    }
                }
                *(__int64*)((char*)(v1017)) = (__int64)((__int64)0);
                if (v1066 != (__int64)0) {
                    v1173 = (__int64)(v1066);
                    Scaleform_RefCountNTSImpl_Release((__int64)(v1173));
                }
            }
            v1010++;
        } while ((unsigned int)(v1010) < (unsigned int)*(int*)((char*)(v1012) + 12112));
    }
    return;
}
}   // namespace f4m_142107eb0

// @f4 0x1421080b0
// Scaleform::GFx::MovieImpl::ResetFocusStates   gfx_playerimpl.cpp:3834
namespace f4m_1421080c0 {
struct MemoryManager_142107e60;

struct ManagerVtbl_1421080c0;

struct Manager_1421080c0
{
    ManagerVtbl_1421080c0* vtbl;
};

struct ManagerVtbl_1421080c0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Manager_1421080c0* self, void* block);
};

extern MemoryManager_142107e60* Scaleform_Memory_pGlobalHeap;

// A counted block released through the manager.
struct Block_1421080c0
{
    int refCount;
};

struct Slot_1421080c0
{
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint64_t unk20;
    Block_1421080c0* block;   // 28
    uint32_t unk30;
    uint8_t unk34[0x15];
    uint8_t active;           // 49
    uint8_t unk4a[0x16];
};

struct Owner_1421080c0
{
    uint8_t unk00[0x2958];
    Slot_1421080c0 slots[15];  // 2958
    uint8_t unk2ef8[0x58];
    uint32_t slotCount;        // 2f50
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_8(void* slot, uint64_t value, int flag);
void GFx_CharacterHandle_dtor(void* block);

static inline void Release_1421080c0(Block_1421080c0** reference)
{
    Block_1421080c0* block = *reference;
    if (block != 0)
    {
        if (--block->refCount <= 0)
        {
            GFx_CharacterHandle_dtor(block);
            Manager_1421080c0* manager = (Manager_1421080c0*)Scaleform_Memory_pGlobalHeap;
            manager->vtbl->unk60(manager, block);
        }
    }
    *reference = 0;
}

// Drops every slot's block and clears its state.
void GFx_MovieImpl_ResetFocusStates(Owner_1421080c0* owner)
{
    for (uint32_t i = 0; i < owner->slotCount; ++i)
    {
        Release_1421080c0(&owner->slots[i].block);
        if (owner->slots[i].active & 1)
        {
            Slot_1421080c0* slot = &owner->slots[i];
            Scaleform_ArrayDataBase_ResizeNoConstruct_8(slot, slot->unk18, 0);
            owner->slots[i].active = 0;
        }
        owner->slots[i].unk30 = 0;
    }
}
}   // namespace f4m_1421080c0

// @f4 0x142108190
// Scaleform::GFx::MovieImpl::ResetKeyboardState   gfx_playerimpl.cpp:3650
namespace f4m_1421081a0 {
namespace Scaleform
{
    namespace GFx
    {
        class KeyboardState
        {
        public:
            void ResetState();
        };

        class MovieImpl
        {
        public:
            char m_pad[0x2230];
            KeyboardState m_keyboardState;

            void ResetKeyboardState();
        };

        // src: reasoned name (sits between MovieImpl::ResetFocusStates at 0x1421080c0 and FocusGroupDescr::ResetTabableArray at 0x1421081d0; tail-calls KeyboardState::ResetState on the member at +0x2230)
        void MovieImpl::ResetKeyboardState()
        {
            m_keyboardState.ResetState();
        }
    }
}
}   // namespace f4m_1421081a0

// @f4 0x1421081a0
// Scaleform::GFx::MovieImpl::ResetMouseState   gfx_playerimpl.cpp:3642
namespace f4m_1421081b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x21d0];
    unsigned char m21d0; // +0x21d0
};

void GFx_MouseState_ResetState(void*);

void GFx_MovieImpl_ResetMouseState(Object* apArg1)
{
    GFx_MouseState_ResetState(&apArg1->m21d0);
}
}   // namespace f4m_1421081b0

// @f4 0x1421081f0
// Scaleform::GFx::MovieImpl::ResetTabableArrays   gfx_playerimpl.cpp:3826
namespace f4m_142108200 {
// Scaleform::GFx::MovieImpl::ResetTabableArrays  // src: PDB 1.10.155

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_8(void* arData, void* pHeap, unsigned __int64 newSize);

// Scaleform array data block: data pointer, size, capacity and the heap it was
// allocated from.
struct ArrayDataBase
{
	void* pData;
	unsigned __int64 Size;
	unsigned __int64 Capacity;
	void* pHeap;

	void ResizeNoConstruct(unsigned __int64 newSize)
	{
		Scaleform_ArrayDataBase_ResizeNoConstruct_8(this, pHeap, newSize);
	}
};

// One focus group's tabable-object array and the flag that says the array is
// stale and has to be rebuilt.
struct FocusGroupDescr
{
	ArrayDataBase TabableArrayData;
	char pad[0x29];
	unsigned char TabableArrayStatus;
	char pad2[0x16];
};

struct MovieImpl
{
	char pad[0x2958];
	FocusGroupDescr FocusGroups[15];
	char pad2[0x58];
	unsigned int FocusGroupsCnt;
};

void GFx_MovieImpl_ResetTabableArrays(MovieImpl* self)
{
	for (unsigned int i = 0; i < self->FocusGroupsCnt; ++i)
	{
		if ((self->FocusGroups[i].TabableArrayStatus & 1) != 0)
		{
			self->FocusGroups[i].TabableArrayData.ResizeNoConstruct(0);
			self->FocusGroups[i].TabableArrayStatus = 0;
		}
	}
}
}   // namespace f4m_142108200

// @f4 0x142108260
// Scaleform::GFx::MovieImpl::ResetViewportMatrix   gfx_playerimpl.cpp:1184
namespace f4m_142108270 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142108270
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline static Matrix2x4        Translation(T dx, T dy);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::Translation(T dx, T dy)
{
    return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                        0.0, 1.0, 0.0, dy);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
    void                ResetViewportMatrix();
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ResetViewportMatrix()
{
    ViewportMatrix = Render::Matrix2F::Translation(-VisibleFrameRect.x1, -VisibleFrameRect.y1);
    ViewportMatrix.AppendScaling(mViewport.Width / VisibleFrameRect.Width(),
                                 mViewport.Height / VisibleFrameRect.Height());
}
}}
}   // namespace f4m_142108270

// @f4 0x142108f20
// Scaleform::GFx::MovieImpl::SetASMovieRoot   gfx_playerimpl.cpp:734
namespace f4m_142108f30 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x2fb8];
	unsigned __int64 u2fd8;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

void GFx_MovieImpl_SetASMovieRoot(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	Scaleform_RefCountImpl_AddRef(auiArg1);
	}
	unsigned __int64 v0 = apThis->u2fd8;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	apThis->u2fd8 = auiArg1;
	if (auiArg1)
	{
	Scaleform_RefCountImpl_AddRef(auiArg1);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	unsigned __int64 v2 = apThis->u2fd8;
	apThis->u18 = v2;
}
}   // namespace f4m_142108f30

// @f4 0x142109020
// Scaleform::GFx::MovieImpl::SetBackgroundAlpha   gfx_playerimpl.cpp:1024
namespace f4m_142109030 {
void Render_TreeRoot_SetBackgroundColor(void* object, void* field);

struct Owner_142109030
{
    void GFx_MovieImpl_SetBackgroundAlpha(float value);

    char pad000[0x88];
    void* target;               // 0x88
    char pad090[0x21c8 - 0x90];
    uint8_t field21c8[3];       // 0x21c8
    uint8_t alpha;              // 0x21cb
};

static inline uint8_t Min_(uint8_t a, uint8_t b) { return a < b ? a : b; }
void Owner_142109030::GFx_MovieImpl_SetBackgroundAlpha(float value)
{
    uint8_t scaled = (uint8_t)(uint32_t)(value * 255.0f);
    alpha = Min_(scaled, (uint8_t)0xff);
    Render_TreeRoot_SetBackgroundColor(target, field21c8);
}
}   // namespace f4m_142109030

// @f4 0x142109060
// Scaleform::GFx::MovieImpl::SetBackgroundColor   gfx_playerimpl.cpp:1018
namespace f4m_142109070 {
void Render_TreeRoot_SetBackgroundColor(void* target, const uint32_t* value);

// Reasoned: stores the setting (0x21c8) and passes it to the target at 0x88.
struct FUN_142109070_Object
{
    void GFx_MovieImpl_SetBackgroundColor(const uint32_t* value);

    uint8_t  unk0000[0x88];
    void*    target;  // 0x88
    uint8_t  unk0090[0x2138];
    uint32_t setting; // 0x21c8
};

void FUN_142109070_Object::GFx_MovieImpl_SetBackgroundColor(const uint32_t* value)
{
    uint32_t& s = setting;
    s = *value;
    Render_TreeRoot_SetBackgroundColor(target, &s);
}
}   // namespace f4m_142109070

// @f4 0x142109210
// Scaleform::GFx::MovieImpl::SetDragState   gfx_playerimpl.cpp:2211
namespace f4m_142109220 {
namespace Scaleform {
namespace Render {
template<class T>
class Point {
public:
    T x;
    T y;
    inline Point() {}
    inline Point(const Point<T>& pt) { SetPoint(pt); }
    inline void SetPoint(T x2, T y2) { x = x2; y = y2; }
    inline void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;
}
namespace GFx {
class InteractiveObject;

class MovieImpl {
public:
    struct DragState {
        InteractiveObject* pCharacter;
        InteractiveObject* pTopmostEntity;
        bool LockCenter;
        bool Bound;
        Render::PointF BoundLT;
        Render::PointF BoundRB;
        Render::PointF CenterDelta;
        unsigned MouseIndex;
    };

    char pad00[0x28c8];
    DragState CurrentDragStates[1];

    void SetDragState(const DragState& st);
};

// src: PC_PDB_2019 0x142109220
void MovieImpl::SetDragState(const DragState& st)
{
    CurrentDragStates[st.MouseIndex] = st;
}
}
}
}   // namespace f4m_142109220

// @f4 0x1421092b0
// Scaleform::GFx::MovieImpl::SetDragStateTopmostEntity   gfx_playerimpl.cpp:2223
namespace f4m_1421092c0 {
struct FUN_1421092c0_Entry
{
    void*   object;
    uint8_t unk08[0x28];
};

// Reasoned: sets the object of entry i (48-byte entries at 0x28d0).
struct FUN_1421092c0_Table
{
    void GFx_MovieImpl_SetDragStateTopmostEntity(uint32_t index, void* object);

    uint8_t             unk0000[0x28d0];
    FUN_1421092c0_Entry entries[1]; // 0x28d0
};

void FUN_1421092c0_Table::GFx_MovieImpl_SetDragStateTopmostEntity(uint32_t index, void* object)
{
    entries[index].object = object;
}
}   // namespace f4m_1421092c0

// @f4 0x142109410
// Scaleform::GFx::MovieImpl::SetGeolocationInterval   gfx_playerimpl.cpp:5708
namespace f4m_142109420 {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class MovieImpl;
}
}
namespace Scaleform {
namespace GFx {
class MovieImpl {
public:
    void SetGeolocationInterval(int geolocationId, int interval);
};
}
}

uint8_t Scaleform_RefCountImpl_Release(int64_t *);

// src: PC_PDB_2019 0x142109420
void Scaleform::GFx::MovieImpl::SetGeolocationInterval(int geolocationId, int interval)
{
    uint8_t *self = (uint8_t *)this;
    struct { int64_t *v; } w_v1;

    w_v1.v = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x10) + 0x18)))(self + 0x10,0xb);
    if (w_v1.v != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*w_v1.v + 0x28)))(w_v1.v,geolocationId,interval);
        Scaleform_RefCountImpl_Release(w_v1.v);
    }
    return;
}
}   // namespace f4m_142109420

// @f4 0x142109490
// Scaleform::GFx::MovieImpl::SetIMECandidateListStyle   gfx_playerimpl.cpp:4831
namespace f4m_1421094a0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48();
    virtual void* Alloc(unsigned __int64 size, const void* info); // +0x50
};

struct Viewport_1421094a0 {
    int f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24, f28; // 0x2c bytes

    static void* operator new(unsigned __int64 sz, MemoryHeap* h) {
        return h->Alloc(sz, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}
};

struct MovieImpl_1421094a0 {
    char pad00[0x40];
    MemoryHeap* pHeap;              // +0x40
    char pad48[0x2F40];
    Viewport_1421094a0* pViewport;  // +0x2F88

    void SetViewport_1421094a0(const Viewport_1421094a0& vp);
};

void MovieImpl_1421094a0::SetViewport_1421094a0(const Viewport_1421094a0& vp) {
    if (!pViewport) {
        pViewport = new (pHeap) Viewport_1421094a0(vp);
    } else {
        *pViewport = vp;
    }
}
}
}   // namespace f4m_1421094a0

// @f4 0x142109780
// Scaleform::GFx::MovieImpl::SetKeyboardListener   gfx_playerimpl.cpp:3661
namespace f4m_142109790 {
struct Object;

struct Object
{
    uint8_t pad0[0x2230];
    unsigned char m2230; // +0x2230
};

void GFx_KeyboardState_SetListener(void*);

void GFx_MovieImpl_SetKeyboardListener(Object* apArg1)
{
    GFx_KeyboardState_SetListener(&apArg1->m2230);
}
}   // namespace f4m_142109790

// @f4 0x142109ab0
// Scaleform::GFx::MovieImpl::SetModalClip   gfx_playerimpl.cpp:4367
namespace f4m_142109ac0 {
struct MemoryManager_142107e60;

struct ManagerVtbl_142109ac0;

struct Manager_142109ac0
{
    ManagerVtbl_142109ac0* vtbl;
};

struct ManagerVtbl_142109ac0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Manager_142109ac0* self, void* block);
};

extern MemoryManager_142107e60* Scaleform_Memory_pGlobalHeap;

struct Block_142109ac0
{
    int refCount;
};

struct Source_142109ac0
{
    uint8_t unk00[0x70];
    Block_142109ac0* block;   // 70
};

struct Slot_142109ac0
{
    uint8_t unk00[0x28];
    Block_142109ac0* block;   // 28
    uint8_t unk30[0x30];
};

struct Owner_142109ac0
{
    uint8_t unk00[0x2958];
    Slot_142109ac0 slots[15];  // 2958
    uint8_t unk2ef8[0x5c];
    uint8_t slotIndex[16];     // 2f54
};

void GFx_CharacterHandle_dtor(void* block);
Block_142109ac0* GFx_DisplayObject_CreateCharacterHandle(Source_142109ac0* source);

static inline void Release_142109ac0(Block_142109ac0* block)
{
    if (block != 0)
    {
        if (--block->refCount <= 0)
        {
            GFx_CharacterHandle_dtor(block);
            Manager_142109ac0* manager = (Manager_142109ac0*)Scaleform_Memory_pGlobalHeap;
            manager->vtbl->unk60(manager, block);
        }
    }
}

void GFx_MovieImpl_SetModalClip(Owner_142109ac0* owner, Source_142109ac0* source, uint32_t index)
{
    Slot_142109ac0* slot = &owner->slots[owner->slotIndex[index]];
    if (source == 0)
    {
        Release_142109ac0(slot->block);
        slot->block = 0;
        return;
    }
    Block_142109ac0* block = source->block;
    if (block == 0)
    {
        block = GFx_DisplayObject_CreateCharacterHandle(source);
    }
    if (block != 0)
    {
        ++block->refCount;
    }
    Release_142109ac0(slot->block);
    slot->block = block;
}
}   // namespace f4m_142109ac0

// @f4 0x142109be0
// Scaleform::GFx::MovieImpl::SetMultitouchInputMode   gfx_playerimpl.cpp:5588
namespace f4m_142109bf0 {
// src: PC_PDB_2019 0x142109bf0
// Scaleform::GFx::MovieImpl::SetMultitouchInputMode

// Scaleform::RefCountVImpl::Release, bound to 0x14210ec90 by the shared symbol map.
extern "C" void Scaleform_RefCountImpl_Release(void* object);

class MmtInterface {
public:
    virtual ~MmtInterface();
    virtual void AddRef();
    virtual void GetRefCount();
    virtual bool SetMultitouchInputMode(int mode);
};

class MmtGetter {
public:
    virtual ~MmtGetter();
    virtual void AddRef();
    virtual void GetRefCount();
    virtual MmtInterface* GetInterface(int id);
};

struct MmtCtx {
    MmtInterface* interface;
};

namespace Scaleform { namespace GFx {

class MovieImpl {
public:
    enum MultitouchInputMode {
        MIM_NoMultitouch,
        MIM_OneFinger,
        MIM_MultipleFinger
    };

    void SetMultitouchInputMode(MultitouchInputMode mode);

private:
    char _movieBase[0x10];
    MmtGetter _objectInterface;
    char _fields[0x3110 - 0x10 - sizeof(MmtGetter)];
    MultitouchInputMode MultitouchMode;
};

// src: PC_PDB_2019 0x142109bf0
void MovieImpl::SetMultitouchInputMode(MultitouchInputMode mode)
{
    MmtCtx ctx;
    ctx.interface = _objectInterface.GetInterface(7);
    if (ctx.interface) {
        if (ctx.interface->SetMultitouchInputMode(mode))
            MultitouchMode = mode;
        Scaleform_RefCountImpl_Release(ctx.interface);
    }
}

} }
}   // namespace f4m_142109bf0

// @f4 0x142109d40
// Scaleform::GFx::MovieImpl::SetPause   gfx_playerimpl.cpp:3695
namespace f4m_142109d50 {
// src: PC_PDB_2019 0x142109d50 (function name, parameter name)
// src: PDB 1.10.155 (class, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class Timer, GetTicks)
    class Timer
    {
    public:
        static unsigned __int64 GetTicks();
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members pPlayNext, SetPause as a virtual)
        class InteractiveObject
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void SetPause(bool pause);

            unsigned char unknown300[0x90 - 0x8];
            InteractiveObject* pPlayNext;
        };

        // src: PDB 1.10.155 (flag test and set helpers of the library)
        template <unsigned flagBit, class T>
        inline bool G_IsFlagSet(T flags)
        {
            return (flags & flagBit) != 0;
        }

        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (class, members StartTickMs, PauseTickMs, pPlayListHead, Flags; SetPause)
        class MovieImpl
        {
        public:
            enum
            {
                Flag_Paused = 0x100000
            };

            virtual void SetPause(bool pause);

            unsigned char unknown008[0x2918 - 0x8];
            unsigned __int64 StartTickMs;
            unsigned __int64 PauseTickMs;
            unsigned char unknown2928[0x2f68 - 0x2928];
            InteractiveObject* pPlayListHead;
            unsigned char unknown2f70[0x2f80 - 0x2f70];
            unsigned long Flags;
        };

        void MovieImpl::SetPause(bool pause)
        {
            if ((G_IsFlagSet<Flag_Paused>(Flags) && pause) || (!G_IsFlagSet<Flag_Paused>(Flags) && !pause))
                return;
            G_SetFlag<Flag_Paused>(Flags, pause);
            if (pause)
                PauseTickMs = Timer::GetTicks() / 1000;
            else
                StartTickMs += (Timer::GetTicks() / 1000 - PauseTickMs);

            InteractiveObject* pnextCh = 0;
            for (InteractiveObject* pcurCh = pPlayListHead; pcurCh; pcurCh = pnextCh)
            {
                pnextCh = pcurCh->pPlayNext;
                pcurCh->SetPause(pause);
            }
        }
    }
}
}   // namespace f4m_142109d50

// @f4 0x14210a270
// Scaleform::GFx::MovieImpl::SetViewAlignment   gfx_playerimpl.cpp:1321
namespace f4m_14210a280 {
// The state a snapshot hands to the handler.  src: reasoned name
struct Snapshot {
    int32_t p00;
    int32_t p04;
    int32_t p08;
    int32_t p0C;
    int32_t p10;
    int32_t p14;
    int32_t p18;
    int32_t p1C;
    int32_t p20;
    int32_t p24;
    int32_t serial;
    float p2C;
    float p30;

    Snapshot() {}

    Snapshot& operator=(const Snapshot& other)
    {
        p00 = other.p00;
        p04 = other.p04;
        p08 = other.p08;
        p0C = other.p0C;
        p10 = other.p10;
        p14 = other.p14;
        serial = other.serial;
        p18 = other.p18;
        p1C = other.p1C;
        p20 = other.p20;
        p24 = other.p24;
        p2C = other.p2C;
        p30 = other.p30;
        return *this;
    }
};

class SnapshotSource {
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void takeSnapshot(const Snapshot& snapshot);
    void update(uint32_t value);

    uint8_t padding[0x98];
    Snapshot snapshot;
    uint8_t padding2[0x18];
    uint32_t pEC;
};

// Records the new value, snapshots the state and hands it to the handler.  src: reasoned name
void SnapshotSource::update(uint32_t value)
{
    this->pEC = value;
    Snapshot copy;
    copy = snapshot;
    ++snapshot.serial;
    takeSnapshot(copy);
}
}   // namespace f4m_14210a280

// @f4 0x14210a360
// Scaleform::GFx::MovieImpl::SetViewScaleMode   gfx_playerimpl.cpp:1309
namespace f4m_14210a370 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetViewScaleMode (line 1308)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Viewport.h (Viewport), Src/GFx/GFx_Event.h (Event, ClippingEvent)
// src: PC_PDB_2019 0x14210a370
namespace Scaleform {
namespace GFx {

namespace Movie {
enum ScaleModeType
{
    SM_NoScale = 0,
    SM_ShowAll = 1
};
}
using Movie::ScaleModeType;
using Movie::SM_NoScale;

struct Viewport
{
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft, ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    float    Scale[2];

    Viewport() {}
    Viewport(const Viewport& o)
    {
        BufferWidth = o.BufferWidth; BufferHeight = o.BufferHeight;
        Left = o.Left; Top = o.Top;
        Width = o.Width; Height = o.Height;
        Flags = o.Flags;
        ScissorLeft = o.ScissorLeft; ScissorTop = o.ScissorTop;
        ScissorWidth = o.ScissorWidth;
        Scale[0] = o.Scale[0]; Scale[1] = o.Scale[1];
        ScissorHeight = o.ScissorHeight;
    }
};

class Event
{
public:
    enum EventType
    {
        EnableClipping = 0x18,
        DisableClipping = 0x19
    };
    Event(EventType t) : Type(t), Flag(0) {}
    EventType     Type;
    unsigned char Flag;
};

class ClippingEvent : public Event
{
public:
    ClippingEvent(EventType eventType) : Event(eventType) {}
};

class MovieImpl;

class UserEventHandler
{
public:
    virtual void vf0();
    virtual void HandleEvent(MovieImpl* pmovie, const Event& event);
};

class MovieImpl
{
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void SetViewport(const Viewport& vp);
    void SetViewScaleMode(ScaleModeType scaleMode);

    unsigned char     pad00[0xa0 - 8];
    Viewport          mViewport;
    unsigned char     pad01[0xe8 - 0xa0 - sizeof(Viewport)];
    ScaleModeType     ViewScaleMode;
    unsigned char     pad02[0x228 - 0xec];
    UserEventHandler* pUserEventHandler;
};


void MovieImpl::SetViewScaleMode(ScaleModeType scaleMode)
{
    if (pUserEventHandler)
    {
        pUserEventHandler->HandleEvent(this, ClippingEvent(scaleMode == SM_NoScale ? Event::DisableClipping : Event::EnableClipping));
    }
    ViewScaleMode = scaleMode;
    Viewport v(mViewport);
    ++mViewport.Flags;
    SetViewport(v);
}

}
}
}   // namespace f4m_14210a370

// @f4 0x14210a450
// Scaleform::GFx::MovieImpl::SetViewport   gfx_playerimpl.cpp:966
namespace f4m_14210a460 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetViewport
// src: PC_PDB_2019 0x14210a460

extern "C" int memcmp(const void*, const void*, size_t);

namespace Scaleform { namespace Render {

struct Viewport
{
    int   BufferWidth, BufferHeight;
    int   Left, Top, Width, Height;
    int   ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
    unsigned Flags;
};

template<typename T>
struct Rect
{
    T x1, y1, x2, y2;
    Rect() {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    bool operator == (const Rect& r) const
    {
        return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2;
    }
    bool operator != (const Rect& r) const { return !(*this == r); }
};
typedef Rect<float> RectF;

struct Matrix2x4F { float M[2][4]; };
struct Color { unsigned Raw; };

class TreeNode
{
public:
    void Render_TreeNode_SetMatrix(const Matrix2x4F& m);
    void SetMatrix(const Matrix2x4F& m) { Render_TreeNode_SetMatrix(m); }
};

class TreeRoot : public TreeNode
{
public:
    void Render_TreeRoot_SetViewport(const Viewport& vp);
    void Render_TreeRoot_SetBackgroundColor(const Color& c);
    void SetViewport(const Viewport& vp) { Render_TreeRoot_SetViewport(vp); }
    void SetBackgroundColor(const Color& c) { Render_TreeRoot_SetBackgroundColor(c); }
};

}}

namespace Scaleform { namespace GFx {

struct Viewport : public Render::Viewport
{
    float Scale, AspectRatio;
};

class ASMovieRootBase
{
public:
    virtual void FUN_s0();
    virtual void FUN_s1();
    virtual void FUN_s2();
    virtual void FUN_s3();
    virtual void FUN_s4();
    virtual void FUN_s5();
    virtual void FUN_s6();
    virtual void FUN_s7();
    virtual void FUN_s8();
    virtual void FUN_s9();
    virtual void FUN_s10();
    virtual void FUN_s11();
    virtual void FUN_s12();
    virtual void FUN_s13();
    virtual void FUN_s14();
    virtual void FUN_s15();
    virtual void FUN_s16();
    virtual void FUN_s17();
    virtual void FUN_s18();
    virtual void NotifyOnResize();
};

template<unsigned mask> inline void G_SetFlag(unsigned& flags, bool value)
{
    if(value)
        flags |= mask;
    else
        flags &= ~mask;
}

class MovieImpl
{
public:
    enum { SM_NoScale = 0, SM_ShowAll = 1, SM_ExactFit = 2, SM_NoBorder = 3 };
    virtual void SetViewport(const Viewport& viewDesc);
    void GFx_MovieImpl_UpdateViewport();
    void UpdateViewport() { GFx_MovieImpl_UpdateViewport(); }

    char                  pad0[0x10];
    ASMovieRootBase*      pASMovieRoot;
    char                  pad1[0x68];
    Render::TreeRoot*     pRenderRoot;
    char                  pad2[0x10];
    Viewport              mViewport;
    float                 PixelScale;
    float                 ViewScaleX, ViewScaleY, ViewOffsetX, ViewOffsetY;
    int                   ViewScaleMode;
    int                   ViewAlignment;
    Render::RectF         VisibleFrameRect;
    char                  pad3[0x10];
    Render::Matrix2x4F    ViewportMatrix;
    char                  pad4[0x2098];
    Render::Color         BackgroundColor;
    char                  pad5[0xdb4];
    unsigned              Flags;
};

void MovieImpl::SetViewport(const Viewport& viewDesc)
{
    if(memcmp(&viewDesc, &mViewport, sizeof(mViewport)) == 0)
        return;

    int   prevLeft = mViewport.Left;
    int   prevTop = mViewport.Top;
    int   prevWidth = mViewport.Width;
    int   prevHeight = mViewport.Height;
    float prevScale = mViewport.Scale;
    float prevRatio = mViewport.AspectRatio;

    G_SetFlag<1>(Flags, true);
    mViewport = viewDesc;

    Render::RectF prevVisRect = VisibleFrameRect;
    UpdateViewport();

    if(prevVisRect != VisibleFrameRect ||
        (ViewScaleMode == SM_NoScale &&
            (prevWidth != mViewport.Width || prevHeight != mViewport.Height ||
             prevLeft != mViewport.Left || prevTop != mViewport.Top ||
             prevScale != mViewport.Scale || prevRatio != mViewport.AspectRatio)) ||
        (ViewScaleMode != SM_ExactFit &&
            (prevWidth != mViewport.Width ||
             prevHeight != mViewport.Height || prevRatio != mViewport.AspectRatio)))
    {
        pASMovieRoot->NotifyOnResize();
    }
    pRenderRoot->SetViewport(mViewport);
    pRenderRoot->SetBackgroundColor(BackgroundColor);
    pRenderRoot->SetMatrix(ViewportMatrix);
}

}}
}   // namespace f4m_14210a460

// @f4 0x14210a6e0
// Scaleform::GFx::MovieImpl::ShutdownTimers   gfx_playerimpl.cpp:3359
namespace f4m_14210a6f0 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
};

struct Object
{
    uint8_t unknown000[0x2928];
    Element** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Element*** array, Element*** begin, uint32_t flags);

void GFx_MovieImpl_ShutdownTimers(Object* object)
{
    uint64_t count = object->count;
    for (uint64_t index = 0; index < count; ++index)
        object->elements[index]->unknown020();
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(&object->elements, &object->elements, 0);
}
}   // namespace f4m_14210a6f0

// @f4 0x14210a7f0
// Scaleform::GFx::MovieImpl::StopDrag   gfx_playerimpl.cpp:2229
namespace f4m_14210a800 {
uint32_t GFx_MovieImpl_StopDrag(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2)) * 8) + 0x28c8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2)) * 8) + 0x28d0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2)) * 8) + 0x28f4) = 0xffffffffu;
    return 0;
}
}   // namespace f4m_14210a800

// @f4 0x14210a860
// Scaleform::Alg::ByteUtil::SwapOrder   sf_alg.h:911
namespace f4m_14210a870 {
// Swap the two bytes of a 16-bit value (endian conversion).
uint32_t Alg_ByteUtil_SwapOrder(uint16_t value) {
    return (uint16_t)((value << 8) | (value >> 8));
}
}   // namespace f4m_14210a870

// @f4 0x14210aaf0
// Scaleform::GFx::Value::ToStringW   gfx_playerimpl.cpp:5385
namespace f4m_14210ab00 {
struct StringNode_14210ab00 {
    uint64_t header;
    volatile long refCount;
    char text[4];
};

struct StringRef_14210ab00 {
    uintptr_t tagged;
    StringNode_14210ab00* Node() const { return (StringNode_14210ab00*)(tagged & ~(uintptr_t)3); }
};

struct Allocator_14210ab00 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void Free(void* block);
};

extern Allocator_14210ab00* Scaleform_Memory_pGlobalHeap;

struct String_14210ab00 {
    uintptr_t tagged;
};

struct Value_14210ab00 {
    uint64_t pad00;
    uint32_t flags;
    uint32_t pad0c;
    void* object;
};

StringRef_14210ab00* GFx_Value_ToString(Value_14210ab00* value, StringRef_14210ab00* out, void* context);
void Scaleform_UTF8Util_DecodeString(String_14210ab00* out, const char* text, intptr_t length);
void Scaleform_SFwcscpy(String_14210ab00* out, void* context, void* object);

// src: reasoned
String_14210ab00* GFx_Value_ToStringW(Value_14210ab00* self, String_14210ab00* result, void* context) {
    if ((self->flags & 0x8f) != 7) {
        StringRef_14210ab00 temp;
        Scaleform_UTF8Util_DecodeString(result, GFx_Value_ToString(self, &temp, context)->Node()->text, -1);
        StringNode_14210ab00* node = temp.Node();
        long previous = _InterlockedExchangeAdd(&node->refCount, -1);
        uint32_t newCount = (uint32_t)(previous - 1);
        if (newCount == 0) Scaleform_Memory_pGlobalHeap->Free(node);
    } else {
        Scaleform_SFwcscpy(result, context, self->object);
    }
    return result;
}
}   // namespace f4m_14210ab00

// @f4 0x14210b7f0
// Scaleform::GFx::MovieImpl::UnregisterFonts   gfx_playerimpl.cpp:5807
namespace f4m_14210b800 {
// One 0x10-byte entry of the keyed table.  src: reasoned name
struct Entry {
    void* key;        // +0x00
    char pad08[8];
};

// The keyed table: data and a 64-bit count.  src: reasoned name
struct EntryTable {
    Entry* data;      // +0x00
    uint64_t count;   // +0x08
};

// One node of the intrusive list; next lives at +0x10 and the payload at +0x38.
// src: reasoned name
struct Node {
    char pad00[8];
    void* link;       // +0x08
    Node* next;       // +0x10
    char pad18[0x20];
    void* payload;    // +0x38
};

// The container holding the table, the list head node and the dirty flags.
// src: reasoned name
struct Container {
    char pad00[0x68];
    Node head;                 // +0x68
    char padA8[0x2f84 - 0xa8];
    uint32_t flags;            // +0x2f84
    char pad2f88[0x2f98 - 0x2f88];
    EntryTable table;          // +0x2f98
};

extern "C" void Scaleform_ArrayBase_RemoveAt_6(EntryTable* table, uint64_t index);
extern "C" void GFx_FontManager_CleanCacheFor(void* payload, void* key);

// Recovers the containing node from its embedded link.  src: reasoned name
static __forceinline Node* NodeFromLink(void* link)
{
    return link != NULL ? (Node*)((char*)link - 8) : NULL;
}

// Removes every table entry with the key, then notifies the list.
// src: reasoned name
void GFx_MovieImpl_UnregisterFonts(Container* self, void* key)
{
    uint64_t index = 0;
    while (index < self->table.count) {
        if (self->table.data[index].key == key) {
            Scaleform_ArrayBase_RemoveAt_6(&self->table, index);
            continue;
        }
        ++index;
    }

    for (Node* node = self->head.next; node != NodeFromLink(&self->head.link); node = node->next)
        GFx_FontManager_CleanCacheFor(node->payload, key);

    self->flags |= 2;
}
}   // namespace f4m_14210b800

// @f4 0x14210b8a0
// Scaleform::GFx::MovieImpl::UnregisterGeolocation   gfx_playerimpl.cpp:5678
namespace f4m_14210b8b0 {
class State
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual bool Apply(uint32_t value);

    void Scaleform_RefCountImpl_Release();
};

class StateBag
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual State* GetStateAddRef(uint32_t type);
};

struct StateRef
{
    State* object;
};

struct StateOwner
{
    uint8_t unk00[0x10];
    StateBag states;

    bool GFx_MovieImpl_UnregisterGeolocation(uint32_t value);
};

bool StateOwner::GFx_MovieImpl_UnregisterGeolocation(uint32_t value)
{
    StateRef state = {states.GetStateAddRef(0xb)};
    if (state.object)
    {
        bool result = state.object->Apply(value);
        state.object->Scaleform_RefCountImpl_Release();
        return result;
    }
    return false;
}
}   // namespace f4m_14210b8b0

// @f4 0x14210b900
// Scaleform::GFx::MovieImpl::UpdateAllDrawingContexts   gfx_playerimpl.cpp:5458
namespace f4m_14210b910 {
extern "C" void GFx_DrawingContext_UpdateRenderNode(void* self);

struct Cls_14210b910 {
    uint8_t unk00[0x2fb0];
    uint64_t unk2fb0;
    uint64_t unk2fb8;
};

struct Node_14210b910 {
    uint8_t unk00[0x18];
    Node_14210b910* next;
    uint8_t unk20[0xac];
    uint8_t flagsCC;
};

extern "C" void GFx_MovieImpl_UpdateAllDrawingContexts(Cls_14210b910* self)
{
    Node_14210b910* node = reinterpret_cast<Node_14210b910*>(self->unk2fb8);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x2fb0;
    while (true) {
        uint8_t* base = (p != nullptr) ? (p - 0x10) : nullptr;
        if (node == reinterpret_cast<Node_14210b910*>(base)) {
            break;
        }
        if (node->flagsCC & 0x80) {
            GFx_DrawingContext_UpdateRenderNode(node);
        }
        node = node->next;
    }
}
}   // namespace f4m_14210b910

// @f4 0x14210b950
// Scaleform::GFx::MovieImpl::UpdateAllRenderNodes   gfx_playerimpl.cpp:5450
namespace f4m_14210b960 {
struct ListLink {
    struct SceneNode* prev;
    struct SceneNode* next;
};

struct SceneNodeBase {
    uint64_t unk00;
    uint64_t unk08;
};

struct SceneNode : public SceneNodeBase, public ListLink {
    uint8_t unk20[0xac];
    uint8_t flags;
};

void GFx_DrawingContext_UpdateRenderNode(SceneNode* node);
struct SceneWorld;
void GFx_MovieImpl_UpdateFocusRectRenderNodes(SceneWorld* world);

struct SceneWorld {
    void GFx_MovieImpl_UpdateAllRenderNodes();

    uint8_t unk00[0x2f64];
    bool dirty;
    uint8_t unk2f65[0x4b];
    ListLink nodes;
};

// Updates every flagged node, then the world when dirty.
void SceneWorld::GFx_MovieImpl_UpdateAllRenderNodes() {
    ListLink* sentinel = &nodes;
    for (SceneNode* node = nodes.next; node != static_cast<SceneNode*>(sentinel); node = node->next) {
        if (node->flags & 0x80) {
            GFx_DrawingContext_UpdateRenderNode(node);
        }
    }
    if (dirty) {
        GFx_MovieImpl_UpdateFocusRectRenderNodes(this);
    }
}
}   // namespace f4m_14210b960

// @f4 0x14210c0a0
// Scaleform::GFx::MovieImpl::UpdateTransformParent   gfx_playerimpl.cpp:5771
namespace f4m_14210c0b0 {
struct Object_14210c0b0 {
    void* object;              
    void* key;                 
    uint64_t unk10;            
    uint32_t index;            
    uint32_t unk1c;            
};

struct RefCounted_14210c0b0 {
    uint64_t unk00;            
    uint64_t refCount;         
};

struct Owner_14210c0b0 {
    uint8_t unk0000[0x3128];   
    Object_14210c0b0* entries;  
    uint64_t count;            
};

void* GFx_DisplayObjectBase_GetRenderNode(void* source);
void ContextImpl_Entry_destroyHelper(void* object);

void GFx_MovieImpl_UpdateTransformParent(Owner_14210c0b0* owner, void* key, void* source)
{
    uint64_t count = owner->count;
    void* newObject = 0;
    uint64_t index = 0;
    if (count != 0) {
        Object_14210c0b0* entries = owner->entries;
        do {
            if (entries[index].key == key) {
                Object_14210c0b0* entry = &entries[index];
                if (source != 0) {
                    newObject = GFx_DisplayObjectBase_GetRenderNode(source);
                    if (newObject != 0)
                        ((RefCounted_14210c0b0*)newObject)->refCount++;
                }
                void* oldObject = entry->object;
                if (oldObject != 0) {
                    if (--((RefCounted_14210c0b0*)oldObject)->refCount == 0)
                        ContextImpl_Entry_destroyHelper(oldObject);
                }
                entry->object = newObject;
                entry->index = -1;
                break;
            }
        } while (++index < count);
    }
}
}   // namespace f4m_14210c0b0

// @f4 0x14210c130
// Scaleform::GFx::MovieImpl::UpdateViewAndPerspective   gfx_playerimpl.cpp:1259
namespace f4m_14210c140 {
class Child {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void Refresh();
};

struct ChildEntry {
    uint64_t key;
    Child* child;
};

struct Panel {
    uint8_t pad0[0x58];
    ChildEntry* entries;
    uint64_t count;
    uint8_t pad1[0xf0 - 0x68];
    float currentX;
    float currentY;
    float targetX;
    float targetY;
};

void GFx_MovieImpl_UpdateViewAndPerspective(Panel* panel)
{
    if (panel->targetX == panel->currentX && panel->targetY == panel->currentY)
        return;
    for (uint32_t i = 0; i < panel->count; ++i) {
        Child* child = panel->entries[i].child;
        if (child)
            child->Refresh();
    }
}
}   // namespace f4m_14210c140

// @f4 0x14210c1a0
// Scaleform::GFx::MovieImpl::UpdateViewport   gfx_playerimpl.cpp:1030
namespace f4m_14210c1b0 {
// src: Scaleform GFx 4.3.28, GFx/GFx_PlayerImpl.cpp, MovieImpl::UpdateViewport
// src: PC_PDB_2019 0x14210c1b0
namespace Scaleform {

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T xx1, T yy1, T xx2, T yy2) : x1(xx1), y1(yy1), x2(xx2), y2(yy2) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
    void SetWidth(T w)  { x2 = x1 + w; }
    void SetHeight(T h) { y2 = y1 + h; }
    bool operator != (const Rect& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};
typedef Rect<float> RectF;

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

} // Render

namespace Alg {
template<class T> inline T Max(const T& a, const T& b) { return (b < a) ? a : b; }
}

namespace GFx {

using Render::RectF;
using Render::TwipsToPixels;
using Render::PixelsToTwips;

struct MovieDataHeaderHolder
{
    char pad[0x60];
    RectF FrameRect;
};
struct MovieDataDef
{
    char pad[0x40];
    MovieDataHeaderHolder* pData;
};
struct MovieBindData
{
    char pad[0x18];
    MovieDataDef* pDataDef;
};
struct MovieDefImpl
{
    char pad[0x38];
    MovieBindData* pBindData;
    const RectF& GetFrameRectInTwips() const { return pBindData->pDataDef->pData->FrameRect; }
};

class Viewport
{
public:
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
    float Scale;
    float AspectRatio;
};

class MovieImpl
{
public:
    enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder };
    enum AlignType
    {
        Align_Center, Align_TopCenter, Align_BottomCenter, Align_CenterLeft, Align_CenterRight,
        Align_TopLeft, Align_TopRight, Align_BottomLeft, Align_BottomRight
    };

    char pad0[0x48];
    MovieDefImpl* pMainMovieDef;
    char pad1[0xa0 - 0x50];
    Viewport mViewport;
    float PixelScale;
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
    ScaleModeType ViewScaleMode;
    AlignType ViewAlignment;
    RectF VisibleFrameRect;

    void GFx_MovieImpl_ResetViewportMatrix();   // ResetViewportMatrix
    void GFx_MovieImpl_UpdateViewAndPerspective();   // UpdateViewAndPerspective
    void UpdateViewport();
};

void MovieImpl::UpdateViewport()
{
    RectF prevVisibleFrameRect = VisibleFrameRect;
    float prevViewOffsetX       = ViewOffsetX;
    float prevViewOffsetY       = ViewOffsetY;
    float prevViewScaleX        = ViewScaleX;
    float prevViewScaleY        = ViewScaleY;
    float prevPixelScale        = PixelScale;

    if (pMainMovieDef)
    {
        RectF viewportRect(PixelsToTwips(float(mViewport.Left)),
            PixelsToTwips(float(mViewport.Top)),
            PixelsToTwips(float(mViewport.Left + mViewport.Width)),
            PixelsToTwips(float(mViewport.Top + mViewport.Height)));
        const float viewWidth = viewportRect.Width();
        const float viewHeight = viewportRect.Height();
        const float frameWidth = pMainMovieDef->GetFrameRectInTwips().Width();
        const float frameHeight = pMainMovieDef->GetFrameRectInTwips().Height();
        switch(ViewScaleMode)
        {
        case SM_NoScale:
            {
                const float scaledViewWidth  = viewWidth * mViewport.AspectRatio * mViewport.Scale;
                const float scaledViewHieght = viewHeight * mViewport.Scale;

                switch(ViewAlignment)
                {
                case Align_Center:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                case Align_TopLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_TopCenter:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_TopRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_BottomLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_BottomCenter:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_BottomRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_CenterLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                case Align_CenterRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                }
                VisibleFrameRect.SetWidth(scaledViewWidth);
                VisibleFrameRect.SetHeight(scaledViewHieght);
                ViewOffsetX = TwipsToPixels(VisibleFrameRect.x1);
                ViewOffsetY = TwipsToPixels(VisibleFrameRect.y1);
                ViewScaleX = mViewport.AspectRatio * mViewport.Scale;
                ViewScaleY = mViewport.Scale;
                break;
            }
        case SM_ShowAll:
        case SM_NoBorder:
            {
                const float viewWidthWithRatio = viewWidth * mViewport.AspectRatio;
                if ((ViewScaleMode == SM_ShowAll && viewWidthWithRatio/frameWidth < viewHeight/frameHeight) ||
                    (ViewScaleMode == SM_NoBorder && viewWidthWithRatio/frameWidth > viewHeight/frameHeight))
                {
                    float visibleHeight = frameWidth * viewHeight / viewWidthWithRatio;
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1 = frameHeight/2 - visibleHeight/2;
                    VisibleFrameRect.SetWidth(frameWidth);
                    VisibleFrameRect.SetHeight(visibleHeight);

                    ViewOffsetX = 0;
                    ViewOffsetY = TwipsToPixels(VisibleFrameRect.y1);
                    ViewScaleX = viewWidth ? (frameWidth / viewWidth) : 0.0f;
                    ViewScaleY = ViewScaleX / mViewport.AspectRatio;
                }
                else
                {
                    float visibleWidth = frameHeight * viewWidthWithRatio / viewHeight;
                    VisibleFrameRect.x1 = frameWidth/2 - visibleWidth/2;
                    VisibleFrameRect.y1 = 0;
                    VisibleFrameRect.SetWidth(visibleWidth);
                    VisibleFrameRect.SetHeight(frameHeight);

                    ViewOffsetX = TwipsToPixels(VisibleFrameRect.x1);
                    ViewOffsetY = 0;
                    ViewScaleY = viewHeight ? (frameHeight / viewHeight) : 0.0f;
                    ViewScaleX = ViewScaleY * mViewport.AspectRatio;
                }
            }
            break;
        case SM_ExactFit:
            VisibleFrameRect.x1 = VisibleFrameRect.y1 = 0;
            VisibleFrameRect.SetWidth(frameWidth);
            VisibleFrameRect.SetHeight(frameHeight);
            ViewOffsetX = ViewOffsetY = 0;
            ViewScaleX = viewWidth  ? (VisibleFrameRect.Width() / viewWidth) : 0.0f;
            ViewScaleY = viewHeight ? (VisibleFrameRect.Height() / viewHeight) : 0.0f;
            break;
        }
        PixelScale = Alg::Max((ViewScaleX == 0) ? 0.005f : 1.0f/ViewScaleX,
                           (ViewScaleY == 0) ? 0.005f : 1.0f/ViewScaleY);
    }
    else
    {
        ViewOffsetX = ViewOffsetY = 0;
        ViewScaleX = ViewScaleY = 1.0f;
        PixelScale = TwipsToPixels(float(20.0f));
    }

    GFx_MovieImpl_ResetViewportMatrix();

    if (prevVisibleFrameRect != VisibleFrameRect || prevViewOffsetX != ViewOffsetX ||
        prevViewOffsetY      != ViewOffsetY      || prevViewScaleX  != ViewScaleX  ||
        prevViewScaleY       != ViewScaleY       || prevPixelScale  != PixelScale)
    {
        GFx_MovieImpl_UpdateViewAndPerspective();
    }
}

}}
}   // namespace f4m_14210c1b0

// @f4 0x142b152b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b152c0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b152c0
