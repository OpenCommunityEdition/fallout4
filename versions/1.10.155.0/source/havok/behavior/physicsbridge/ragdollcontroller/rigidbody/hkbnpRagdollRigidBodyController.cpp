#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x1419c1220
// hkbnpRagdollRigidBodyController::hkbnpRagdollRigidBodyController   hkbnpragdollrigidbodycontroller.cpp:35
namespace f4m_1419c1230 {
typedef uint64_t code_t(...);
typedef void * __restrict LPVOID;

extern int hkMemoryRouter_s_memoryRouter;
extern int64_t PTR_FUN_142de9d30;
extern uint64_t PTR_FUN_142de9d60;
extern uint64_t PTR_PTR_14382a4d0;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
void hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, int, uint32_t) throw();
int64_t hkbnpRagdollInterface_getPhysicsInterface(int64_t a1);
void hknpRagdollKeyFrameHierarchyUtility_initialize(int64_t * __restrict a1, uint64_t) throw();
uint64_t *
hknpRagdollKeyFrameHierarchyController_ctor(uint64_t * __restrict a1,uint64_t a2,uint64_t a3,uint8_t a4);

uint64_t * hkbnpRagdollRigidBodyController_ctor(uint64_t *a1,int64_t a2)
{
  uint64_t l2;
  uint32_t i4;
  uint64_t u3;
  int i1;
  int i5;
  int64_t l7;
  uint64_t *pu9;
  uint32_t u6;
  LPVOID pv8;
  uint8_t h8 [8];
  
  *a1 = (uint64_t)(&PTR_FUN_142de9d30);
  *(uint32_t *)(1 + a1) = 0xffff0001;
  l2 = *(int64_t *)(0x18 + a2);
  l7 = hkbnpRagdollInterface_getPhysicsInterface(a2);
  u3 = *(uint64_t *)(0x18 + l7);
  pv8 = (LPVOID)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
  pu9 = (uint64_t *) (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv8) + 8)) (*(uint64_t **)(0x58 + (int64_t)pv8),0xe0u);
  if (!((uint64_t *)0x0 == pu9)) {
    hknpRagdollKeyFrameHierarchyController_ctor(pu9,l2,u3,0);
    *pu9 = (uint64_t)(&PTR_FUN_142de9d60);
  } else {
    pu9 = (uint64_t *)0x0;
  }
  a1[2] = (int64_t)(pu9);
  i1 = *(int *)(*(int64_t *)(l2 + 0x40) + 0x30);
  u6 = *(uint32_t *)(0xcc + (int64_t)pu9) & 0x3fffffff;
  if ((int)u6 < i1) {
    i5 = u6 * 2;
    i4 = i1;
    if (i1 < i5) {
      i4 = i5;
    }
    hkArrayUtil_reserve((uint64_t)(h8),(uint64_t)(&PTR_PTR_14382a4d0),(int64_t)(0x18 + pu9),i4,0x40);
  }
  *(int32_t *)(pu9 + 25) = i1;
  auto t1 = *(2 + a1);
  *(uint64_t *)(0xb8 + (t1)) = *(pu9 + 0x18);
  hknpRagdollKeyFrameHierarchyUtility_initialize((int64_t *)(0x50 + a1[2]),pu9[0x18]);
  return a1;
}
}   // namespace f4m_1419c1230

// @f4 0x1419c1330
// hkbnpRagdollRigidBodyController::~hkbnpRagdollRigidBodyController   hkbnpragdollrigidbodycontroller.cpp:69
namespace f4m_1419c1340 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de9d30[];

void* hkbnpRagdollRigidBodyController_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142de9d30;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c1340

// @f4 0x1419c17c0
// `anonymous namespace'::RagdollKeyFrameHierarchyController::RagdollKeyFrameHierarchyController   hkbnpragdollrigidbodycontroller.cpp:30
namespace f4m_1419c17d0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142de9d60[];
void hknpRagdollKeyFrameHierarchyController_ctor(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* RagdollKeyFrameHierarchyController_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	hknpRagdollKeyFrameHierarchyController_ctor(apThis, auiArg1, auiArg2, 0);
	apThis->pVtable = DAT_142de9d60;
	return apThis;
}
}   // namespace f4m_1419c17d0

// @f4 0x1419c17f0
// hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData,hkContainerHeapAllocator>::~hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419c1800 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419c1800

// @f4 0x1419c1850
// hkArray<hknpRagdollKeyFrameHierarchyUtility::Output,hkContainerHeapAllocator>::~hkArray<hknpRagdollKeyFrameHierarchyUtility::Output,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419c1860 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_2(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419c1860

// @f4 0x1419c18b0
// hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem,hkContainerHeapAllocator>::~hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419c18c0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1419c18c0

// @f4 0x1419c1950
// hknpRagdollKeyFrameHierarchyController::~hknpRagdollKeyFrameHierarchyController
namespace f4m_1419c1960 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct ArrayOwner{unsigned char base[0x40];ArrayStorage first;unsigned char middle[0x70];ArrayStorage second,third;void hknpRagdollController_dtor();void hknpRagdollKeyFrameHierarchyController_dtor();};
void ArrayOwner::hknpRagdollKeyFrameHierarchyController_dtor(){third.release(4);second.release(64);first.release(48);hknpRagdollController_dtor();}
}   // namespace f4m_1419c1960

// @f4 0x1419c1a40
// hknpRagdollKeyFrameHierarchyController::operator new   hknpragdollkeyframehierarchycontroller.h:24
namespace f4m_1419c1a50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Handler_1419c1a50
{
    virtual void Unknown00();
    virtual void Handle(uint32_t value);   // 0x08
};

struct ThreadData_1419c1a50
{
    char pad00[0x58];
    Handler_1419c1a50* handler;   // 0x58
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Passes the value to the handler held in this thread's data slot.
void hknpRagdollKeyFrameHierarchyController_op_new(uint64_t value)
{
    ThreadData_1419c1a50* data = (ThreadData_1419c1a50*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->handler->Handle((uint32_t)value);
}
}   // namespace f4m_1419c1a50

// @f4 0x1419c1a70
// hkbnpRagdollRigidBodyController::operator delete   hkbnpragdollrigidbodycontroller.h:23
namespace f4m_1419c1a80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbnpRagdollRigidBodyController_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1419c1a80

// @f4 0x1419c1ac0
// hknpRagdollKeyFrameHierarchyController::operator delete   hknpragdollkeyframehierarchycontroller.h:24
namespace f4m_1419c1ad0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpRagdollKeyFrameHierarchyController_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1419c1ad0

// @f4 0x1419c1b20
// `anonymous namespace'::RagdollKeyFrameHierarchyController::`scalar deleting destructor'
namespace f4m_1419c1b30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* memory, uint32_t size);
};

// Per-thread state; the allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* allocator;  // 0x58
};

// keyframe hierarchy controller whose allocation size is recorded at 0x0a (0xffff means the default 0xe0 bytes).
struct KeyFrameController
{
    void* vtable;
    uint16_t unknown08;
    uint16_t allocSize;  // 0x0a

    KeyFrameController* RagdollKeyFrameHierarchyController_scalar_deleting_destructor(uint32_t flags);
};

void hknpRagdollKeyFrameHierarchyController_dtor(KeyFrameController* controller);

// Deleting destructor: destroys the controller and returns it to the thread's allocator.
KeyFrameController* KeyFrameController::RagdollKeyFrameHierarchyController_scalar_deleting_destructor(uint32_t flags)
{
    hknpRagdollKeyFrameHierarchyController_dtor(this);
    if (flags & 1)
    {
        uint32_t size = allocSize == 0xFFFF ? 0xe0 : allocSize;
        ThreadState* state = static_cast<ThreadState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        state->allocator->Free(this, size);
    }
    return this;
}
}   // namespace f4m_1419c1b30

// @f4 0x1419c1b80
// hkbnpRagdollRigidBodyController::`scalar deleting destructor'
namespace f4m_1419c1b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollRigidBodyController_dtor(void* self);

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

hkObj* target_1419c1b90(hkObj* self, uint32_t flags) {
    hkbnpRagdollRigidBodyController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419c1b90

// @f4 0x1419c1be0
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419c1bf0 {
// src: PC_PDB_2019 0x1419c1bf0

struct hkMemoryAllocator_1419c1bf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1419c1bf0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1419c1bf0(hkArrayBase_1419c1bf0* self, hkMemoryAllocator_1419c1bf0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1419c1bf0

// @f4 0x1419c1c30
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419c1c40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c1c40)

struct hkMemoryAllocator_1419c1c40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419c1c40 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1419c1c40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419c1c40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419c1c40<Elem_1419c1c40>;
}   // namespace f4m_1419c1c40

// @f4 0x1419c1c90
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419c1ca0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c1ca0)

struct hkMemoryAllocator_1419c1ca0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419c1ca0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_1419c1ca0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419c1ca0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419c1ca0<Elem_1419c1ca0>;
}   // namespace f4m_1419c1ca0

// @f4 0x1419c1cf0
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_expandBy   hkarray.inl:351
namespace f4m_1419c1d00 {
class hkMemoryAllocator;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hknpRagdollKeyFrameHierarchyUtility
{
public:
    // src: reasoned name
    struct ControlData
    {
        ControlData()
            : m_hierarchyGain(0.17f),
              m_velocityDamping(0.0f),
              m_accelerationGain(1.0f),
              m_velocityGain(0.6f),
              m_positionGain(0.05f),
              m_positionMaxLinearVelocity(1.4f),
              m_positionMaxAngularVelocity(1.8f),
              m_snapGain(0.1f),
              m_snapMaxLinearVelocity(0.3f),
              m_snapMaxAngularVelocity(0.3f),
              m_snapMaxLinearDistance(0.03f),
              m_snapMaxAngularDistance(0.1f)
        {
        }

        float m_hierarchyGain;              // src: reasoned name
        float m_velocityDamping;            // src: reasoned name
        float m_accelerationGain;           // src: reasoned name
        float m_velocityGain;               // src: reasoned name
        float m_positionGain;               // src: reasoned name
        float m_positionMaxLinearVelocity;  // src: reasoned name
        float m_positionMaxAngularVelocity; // src: reasoned name
        float m_snapGain;                   // src: reasoned name
        float m_snapMaxLinearVelocity;      // src: reasoned name
        float m_snapMaxAngularVelocity;     // src: reasoned name
        float m_snapMaxLinearDistance;      // src: reasoned name
        float m_snapMaxAngularDistance;     // src: reasoned name
    };
};
// src: PC_PDB_2019 0x1419c1d00
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}
template hknpRagdollKeyFrameHierarchyUtility::ControlData* hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419c1d00

// @f4 0x1419c1de0
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_reserve   hkarray.inl:76
namespace f4m_1419c1df0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419c1df0 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1df0
template <>
hkResult hkArrayBase<Elem_1419c1df0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419c1df0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419c1df0

// @f4 0x1419c1e30
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::_reserve   hkarray.inl:76
namespace f4m_1419c1e40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419c1e40 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1e40
template <>
hkResult hkArrayBase<Elem_1419c1e40>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419c1e40)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419c1e40

// @f4 0x1419c1e80
// hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::_setSize   hkarray.inl:310
namespace f4m_1419c1e90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419c1e90 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1e90
template <>
void hkArrayBase<Elem_1419c1e90>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419c1e90)));
    }
    m_size = n;
}
}   // namespace f4m_1419c1e90

// @f4 0x1419c1f20
// hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419c1f30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419c1f30)

struct hkMemoryAllocator_1419c1f30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419c1f30 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1419c1f30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419c1f30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c1f30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c1f30<Elem_1419c1f30>;
}   // namespace f4m_1419c1f30

// @f4 0x1419c1f80
// hkArray<hknpRagdollKeyFrameHierarchyUtility::Output,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419c1f90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c1f90)

struct hkMemoryAllocator_1419c1f90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419c1f90 {
    uint32_t f;
};

template <typename T>
struct hkArray_1419c1f90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c1f90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c1f90<Elem_1419c1f90>;
}   // namespace f4m_1419c1f90

// @f4 0x1419c1fe0
// hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419c1ff0 {
class hknpRagdollKeyFrameHierarchyUtility
{
public:
	struct WorkElem
	{
		uint8_t raw[0x40];
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c1ff0
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_1419c1ff0

// @f4 0x1419c2040
// hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1419c2050 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }

    // hkContainerTempAllocator::s_alloc
    static Allocator hkContainerTempAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

class hknpRagdollKeyFrameHierarchyUtility
{
public:
    struct ControlData
    {
        ControlData()
            : m_hierarchyGain(0.17f), m_velocityDamping(0.0f), m_accelerationGain(1.0f), m_velocityGain(0.6f), m_positionGain(0.05f),
              m_positionMaxLinearVelocity(1.4f), m_positionMaxAngularVelocity(1.8f), m_snapGain(0.1f), m_snapMaxLinearVelocity(0.3f),
              m_snapMaxAngularVelocity(0.3f), m_snapMaxLinearDistance(0.03f), m_snapMaxAngularDistance(0.1f)
        {
        }

        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void releaseMemory()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Appends n default-constructed elements; returns the first of them.
    // src: PC_PDB_2019 0x1419c2050
    T* expandBy(int n)
    {
        const int oldsize = this->m_size;
        this->_reserve(Allocator::get(this), oldsize + n);
        hkArrayBase<T>::construct(this->m_data + this->m_size, n);
        this->m_size += n;
        return this->m_data + oldsize;
    }
};

template hknpRagdollKeyFrameHierarchyUtility::ControlData* hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_1419c2050

// @f4 0x1419c2160
// hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1419c2170 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1419c2170 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1419c2170 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419c2170
template <>
void hkArray<Elem_1419c2170, Alloc_1419c2170>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419c2170::get(), this, newCap, static_cast<int>(sizeof(Elem_1419c2170)));
    }
    m_size = n;
}
}   // namespace f4m_1419c2170
