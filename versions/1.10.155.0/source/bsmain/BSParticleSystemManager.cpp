#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x141cd5900
// <lambda_615dbdd53a56f09678465ff604e9a184>::<lambda_615dbdd53a56f09678465ff604e9a184>   bsmodeldb.h:365
namespace f4m_141cd5910 {
struct PointerPair141cd5910 {
    PointerPair141cd5910(void* a_first, void* a_second);
    void* first;
    void* second;
};

// src: reasoned name (two-pointer pair constructor)
PointerPair141cd5910::PointerPair141cd5910(void* a_first, void* a_second) : first(a_first), second(a_second)
{
}
}   // namespace f4m_141cd5910

// @f4 0x141cd5920
// <lambda_615dbdd53a56f09678465ff604e9a184>::operator()   bsmodeldb.h:365
namespace f4m_141cd5930 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

extern "C" bool lambda_615dbdd5_op_call(void** self, void** node)
{
    void* a = *self;
    void* fn = reinterpret_cast<void*>(&BSTSmartPointerPrivate_IfHelperDummy);
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace f4m_141cd5930

// @f4 0x141cd5ab0
// BSParticleSystemManager::~BSParticleSystemManager   bsparticlesystemmanager.cpp:44
namespace f4m_141cd5ac0 {
struct Object_141cd5ac0;
struct Object2_141cd5ac0;

struct Object_141cd5ac0
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    unsigned char m140; // +0x140
};

struct Object2_141cd5ac0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e31888[];
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2_141cd5ac0*);
void* BSTArrayHeapAllocator_dtor(Object2_141cd5ac0*);
void NiNode_dtor(Object_141cd5ac0*);
void* ClearArray_f(void*, unsigned char);

void BSParticleSystemManager_dtor(Object_141cd5ac0* apArg1)
{
    apArg1->m0 = DAT_142e31888;
    ClearArray_f(&apArg1->m140, 1);
    Object2_141cd5ac0* sub = (Object2_141cd5ac0*)&apArg1->m140;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    NiNode_dtor(apArg1);
}
}   // namespace f4m_141cd5ac0

// @f4 0x141cd5b20
// BSParticleSystemManager::AttachChild   bsparticlesystemmanager.cpp:317
namespace f4m_141cd5b30 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    virtual void* vf2();
    int m8;
    uint8_t padc[0x164];
    int m170;
};

struct Array
{
    uint8_t pad0[0x10];
    unsigned short m10;
    uint8_t pad12[0x4];
    unsigned short m16;
    void SetSize(unsigned int);
    void SetAt(unsigned int, void* const&);
    void SetAtAndGrow(unsigned int idx, void* const& val)
    {
        if (idx >= m10)
        {
            SetSize(m16 + idx);
        }
        SetAt(idx, val);
    }
};

struct Object2
{
    uint8_t pad0[0x120];
    Array arr;
};

extern unsigned char DAT_14609a038[];
extern unsigned char BSMasterParticleSystem_ms_RTTI[];
void NiTArray_SetSize(void*, unsigned int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void NiTArray_SetAt(void*, unsigned int, void*);
void NiAVObject_AttachParent(void*, void*);

static inline void SetAtAndGrow2(Array* arr, unsigned int idx, void* const& val)
{
    if (idx >= arr->m10)
    {
        NiTArray_SetSize(arr, arr->m16 + idx);
    }
    NiTArray_SetAt(arr, idx, (void*)&val);
}

void BSParticleSystemManager_AttachChild(Object2* apArg1, Object* apArg2)
{
    BSReadWriteLock_LockForWrite(DAT_14609a038);
    if (apArg2 != 0)
    {
        if (apArg2->vf2() == BSMasterParticleSystem_ms_RTTI)
        {
            unsigned int idx = apArg2->m170;
            if (idx != (unsigned int)-1)
            {
                NiAVObject_AttachParent(apArg2, apArg1);
                void* tmp = apArg2;
                _InterlockedIncrement((long*)&apArg2->m8);
                SetAtAndGrow2(&apArg1->arr, idx, tmp);
                if (_InterlockedDecrement((long*)&apArg2->m8) == 0)
                {
                    apArg2->vf1();
                }
            }
        }
    }
    BSReadWriteLock_UnlockWrite(DAT_14609a038);
}
}   // namespace f4m_141cd5b30

// @f4 0x141cd5bf0
// BSParticleSystemManager::DetachChild   bsparticlesystemmanager.cpp:353
namespace f4m_141cd5c00 {
typedef uint64_t (*MemberCallback141cd5c00_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd5c00_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSParticleSystemManager_DetachChild(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd5c00_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd5c00_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd5c00

// @f4 0x141cd5c30
// BSParticleSystemManager::DetachChild   bsparticlesystemmanager.cpp:369
namespace f4m_141cd5c40 {
class NiAVObject;
class NiNode;
class BSParticleSystemManager;
class BSReadWriteLock;

extern BSReadWriteLock DAT_14609a038;

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* object;
};

class NiAVObject : public NiRefObject
{
public:
    uint8_t pad08[0x118];
};

class NiNode : public NiAVObject
{
public:
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result);
};

class BSParticleSystemManager : public NiNode
{
public:
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
};

// src: PC_PDB_2019 0x141cd5c40
void BSParticleSystemManager::DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject)
{
    BSReadWriteLock_LockForWrite(&DAT_14609a038);

    NiPointer<NiAVObject> spChild;
    spChild.object = 0;
    NiNode::DetachChild(pkChild, spChild);

    NiAVObject* oldObject = aspAVObject.object;
    NiAVObject* newObject = spChild.object;
    if (oldObject != newObject)
    {
        NiAVObject* retained = newObject;
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        aspAVObject.object = retained;
        if (oldObject)
        {
            long count0 = _InterlockedDecrement(&oldObject->refCount);
            if (count0 == 0)
                oldObject->DeleteThis();
        }
    }

    NiAVObject* local = spChild.object;
    if (local)
    {
        if (_InterlockedDecrement(&local->refCount) == 0)
            local->DeleteThis();
    }

    BSReadWriteLock_UnlockWrite(&DAT_14609a038);
}
}   // namespace f4m_141cd5c40

// @f4 0x141cd5ce0
// BSParticleSystemManager::DetachChildAt   bsparticlesystemmanager.cpp:387
namespace f4m_141cd5cf0 {
typedef uint64_t (*MemberCallback141cd5cf0_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd5cf0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSParticleSystemManager_DetachChildAt(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd5cf0_15*>(value41 + 0x1f0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd5cf0_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd5cf0

// @f4 0x141cd5d20
// BSParticleSystemManager::DetachChildAt   bsparticlesystemmanager.cpp:401
namespace f4m_141cd5d30 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct NodeHolder {
    NiAVObject* m_pObject;
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

extern BSReadWriteLock DAT_14609a038;     // ParticleSystemManagerLock

struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class BSParticleSystemManager {
public:
    virtual ~BSParticleSystemManager();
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void DetachChild(NiAVObject* apChild, NodeHolder& aspChild);
    virtual void Unk61();
    virtual void DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>&);

    uint8_t unk08[0x118];
    const void* const* childrenVtable;      // 0x120
    NiAVObject** m_pBase;                   // 0x128
    uint16_t m_usMaxSize;                   // 0x130
    uint16_t m_usSize;                      // 0x132

};

// src: PC_PDB_2019 0x141cd5d30
void BSParticleSystemManager::DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>&)
{
    NiAVObject* child;
    {
        BSAutoReadLock lock(&DAT_14609a038);
        child = 0;
        if (auiIndex < m_usMaxSize)
            child = m_pBase[auiIndex];
    }
    if (child) {
        NodeHolder spChild;
        spChild.m_pObject = 0;
        DetachChild(child, spChild);
        NiAVObject* object = spChild.m_pObject;
        if (object)
            object->DecRefCount();
    }
}
}   // namespace f4m_141cd5d30

// @f4 0x141cd5dc0
// BSParticleSystemManager::SetAt   bsparticlesystemmanager.cpp:422
namespace f4m_141cd5dd0 {
typedef uint64_t (*MemberCallback141cd5dd0_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd5dd0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSParticleSystemManager_SetAt(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd5dd0_15*>(value41 + 0x200))(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd5dd0_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd5dd0

// @f4 0x141cd5e00
// BSParticleSystemManager::SetAt   bsparticlesystemmanager.cpp:439
namespace f4m_141cd5e10 {
class Counted_141cd5e10 {
public:
    virtual void Slot00();
    virtual void Release();
    volatile long refCount;  // 08
};

// src: reasoned; clears the pointer the fourth argument holds and drops its reference. Name unknown.
void BSParticleSystemManager_SetAt_2(void* unused0, void* unused1, void* unused2, Counted_141cd5e10** pointer)
{
    Counted_141cd5e10* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->Release();
        }
    }
}
}   // namespace f4m_141cd5e10

// @f4 0x141cd5e30
// BSParticleSystemManager::AddEmitter   bsparticlesystemmanager.cpp:64
namespace f4m_141cd5e40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long) throw();

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  void LockForRead() throw();
  void UnlockRead() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
struct BSAutoReadLock {
  BSReadWriteLock *lock;
  explicit BSAutoReadLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForRead(); }
  ~BSAutoReadLock() throw() { lock->UnlockRead(); }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() throw() {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
struct BSAutoSpinLock {
  BSNonReentrantSpinLock *lock;
  explicit BSAutoSpinLock(BSNonReentrantSpinLock &arLock) throw() : lock(&arLock) { lock->Lock(); }
  ~BSAutoSpinLock() throw() {
    if (lock)
      lock->Unlock();
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

extern BSReadWriteLock DAT_14609a038;
extern BSNonReentrantSpinLock DAT_14609a040;

class NiAVObject {
public:
  virtual ~NiAVObject();
  long refCount;
};

template <class T> struct NiPointer {
  T *ptr;
  NiPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
};

template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  NiAVObject *GetAt(unsigned i) const throw() {
    NiAVObject *pObject = 0;
    if (i < m_usMaxSize)
      pObject = m_pBase[i].ptr;
    return pObject;
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(this->data)[i]; }
  template <class U> __forceinline void Add(const U &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

class BSMasterParticleSystem {
public:
  void AddEmitterObj(NiAVObject *apEmitterObj) throw();
};

class NiNode {
public:
  virtual ~NiNode();
  char avData[0x120 - 8];
  NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
  char nodeData[0x140 - 0x138];
};

class BSParticleSystemManager : public NiNode {
public:
  struct QueuedMPS {
    BSTArray<NiPointer<NiAVObject> > EmitterA;
    char pad[0x2c - 0x18];
    unsigned uiIndex;
  };
  BSTArray<QueuedMPS *> AddQueue;
  char pad[352 - 0x158];

  void AddEmitter(unsigned auiMasterParticleSystemIndex, NiAVObject *apEmitter);
};

// src: PC_PDB_2019 0x141cd5e40
void BSParticleSystemManager::AddEmitter(unsigned auiMasterParticleSystemIndex, NiAVObject *apEmitter) {
  BSAutoWriteLock writeLock(DAT_14609a038);
  BSAutoSpinLock spinLock(DAT_14609a040);
  MemoryContextScope context(0x5c);
  BSMasterParticleSystem *pMPS;
  {
    BSAutoReadLock readLock(DAT_14609a038);
    pMPS = reinterpret_cast<BSMasterParticleSystem *>(m_kChildren.GetAt(auiMasterParticleSystemIndex));
  }
  if (pMPS) {
    pMPS->AddEmitterObj(apEmitter);
  } else {
    for (unsigned i = 0; i < AddQueue.size; ++i) {
      if (AddQueue[i]->uiIndex == auiMasterParticleSystemIndex) {
        AddQueue[i]->EmitterA.Add(apEmitter);
        break;
      }
    }
  }
}
}   // namespace f4m_141cd5e40

// @f4 0x141cd5fe0
// BSParticleSystemManager::ClearAllParticles   bsparticlesystemmanager.cpp:273
namespace f4m_141cd5ff0 {
void BSMasterParticleSystem_ClearAllParticles(void* entry);

struct EntryTable_141cd5ff0
{
    void** unk000;
    uint8_t unk008[0x120];
    void** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

void BSParticleSystemManager_ClearAllParticles(EntryTable_141cd5ff0* table)
{
    uint16_t count = table->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        void* entry = table->entries[i];
        if (entry != 0)
            BSMasterParticleSystem_ClearAllParticles(entry);
    }
}
}   // namespace f4m_141cd5ff0

// @f4 0x141cd6090
// BSParticleSystemManager::UpdateChild   bsparticlesystemmanager.cpp:100
namespace f4m_141cd60a0 {
class Item_141cd60a0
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
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void Handle(void* arg, uint32_t flag);     // 0x180

    uint32_t state;                     // 0x08
    char pad0c[0x17e - 0xc];
    uint8_t active;                     // 0x17e
};

struct Array_141cd60a0
{
    void* pad00;
    Item_141cd60a0** data;              // 0x08
};

int BSMasterParticleSystem_GetChildParticleCount(Item_141cd60a0* item);
void NiTArray_SetAt(Array_141cd60a0* array, uint32_t index, Item_141cd60a0** value);

class Owner_141cd60a0
{
public:
    void BSParticleSystemManager_UpdateChild(void* arg, uint32_t index);

    char pad00[0x120];
    Array_141cd60a0 items;              // 0x120
};

void Owner_141cd60a0::BSParticleSystemManager_UpdateChild(void* arg, uint32_t index)
{
    Item_141cd60a0** slot = &items.data[index];
    Item_141cd60a0* item = *slot;
    if (item)
    {
        if (item->active && item->state <= 2 && BSMasterParticleSystem_GetChildParticleCount(item) == 0)
        {
            Item_141cd60a0* empty = 0;
            NiTArray_SetAt(&items, index, &empty);
        }
        else
        {
            (*slot)->Handle(arg, 0);
        }
    }
}
}   // namespace f4m_141cd60a0

// @f4 0x141cd6130
// BSParticleSystemManager::UpdateAll   bsparticlesystemmanager.cpp:236
namespace f4m_141cd6140 {
struct Element_141cd6140
{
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180(void* context, int flags);

    uint32_t type;           
    uint8_t unk0c[0x172];    
    uint8_t flag;            
};

struct Owner_141cd6140
{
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210(void* context);

    uint8_t reserved08[0x118];     
    uint64_t subObject;            
    Element_141cd6140** elements;  
    uint16_t reserved130;          
    uint16_t count;                
};

extern uint8_t DAT_14609a038;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
int BSMasterParticleSystem_GetChildParticleCount(Element_141cd6140* element);
void NiTArray_SetAt(void* target, uint32_t index, uint64_t* value);

void BSParticleSystemManager_UpdateAll(Owner_141cd6140* owner, void* context)
{
    BSReadWriteLock_LockForRead(&DAT_14609a038);

    uint16_t count = owner->count;
    for (uint32_t index = 0; index < count; ++index)
    {
        Element_141cd6140* element = owner->elements[index];
        if (element == 0)
            continue;

        if (element->flag != 0 && element->type <= 2 && BSMasterParticleSystem_GetChildParticleCount(element) == 0)
        {
            uint64_t value = 0;
            NiTArray_SetAt(&owner->subObject, index, &value);
        }
        else
        {
            element->unk180(context, 0);
        }
    }

    owner->unk210(context);
    return BSReadWriteLock_UnlockRead(&DAT_14609a038);
}
}   // namespace f4m_141cd6140

// @f4 0x141cd6210
// BSParticleSystemManager::FlushAddQueue   bsparticlesystemmanager.cpp:186
namespace f4m_141cd6220 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (data name "BSNonReentrantSpinLock AddQueueLock")
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }

    long lock;
};

extern BSNonReentrantSpinLock DAT_14609a040;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
};

class NiRTTI;
extern NiRTTI BSMasterParticleSystem_ms_RTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
public:
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0A0();
    virtual void unk0A8();
    virtual void unk0B0();
    virtual void unk0B8();
    virtual void unk0C0();
    virtual void unk0C8();
    virtual void unk0D0();
    virtual void unk0D8();
    virtual void unk0E0();
    virtual void unk0E8();
    virtual void unk0F0();
    virtual void unk0F8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void AttachChild(NiAVObject* child, bool firstAvail);

    char padAV[0x130];
};

class BSMasterParticleSystem : public NiAVObject
{
public:
    void AddEmitterObj(NiAVObject* emitter);

    char pad140[0x30];
    uint32_t unk170;
    char pad174[8];
    uint16_t unk17C;
    bool unk17E;
};

class BSValueNode
{
public:
    void ReserveAssociatedObject(NiObject* object);
};

struct ModelEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;
    void* unk10;
    void* unk18;
    NiAVObject* root;
};

namespace
{
    struct CullChildMarkersFunctor
    {
        bool cull;
    };
}

namespace BSVisit
{
    template <class F> void TraverseScenegraphAVObjects(NiAVObject* root, F& functor);
}
void BSVisit_TraverseScenegraphAVObjects(NiAVObject* root, CullChildMarkersFunctor& functor);

class BSParticleSystemManager : public NiAVObject
{
public:
    struct QueuedMPS
    {
        ~QueuedMPS();

        BSTArray<NiAVObject*> emitters;
        ModelEntry* model;
        BSValueNode* valueNode;
        uint16_t unk28;
        uint32_t unk2C;
        bool unk30;
    };

    void FlushAddQueue();

    BSTArray<QueuedMPS*> AddQueue;
};

// src: PC_PDB_2019 0x141cd6220
void BSParticleSystemManager::FlushAddQueue()
{
    DAT_14609a040.Lock();
    for (int i = AddQueue.size - 1; i >= 0; --i)
    {
        QueuedMPS* queued = AddQueue[i];
        if (queued && queued->model)
        {
            uint32_t state = queued->model->flags & 0x70000000;
            if (state == 0x30000000 || state == 0x40000000)
            {
                NiAVObject* root = queued->model->root;
                if (root)
                    root->IncRefCount();
                if (root)
                {
                    CullChildMarkersFunctor functor;
                    functor.cull = true;
                    BSVisit_TraverseScenegraphAVObjects(root, functor);
                    if (root->GetRTTI() == &BSMasterParticleSystem_ms_RTTI)
                    {
                        BSMasterParticleSystem* system = static_cast<BSMasterParticleSystem*>(root);
                        system->unk17E = !queued->unk30;
                        system->unk170 = queued->unk2C;
                        system->unk17C = queued->unk28;
                        AttachChild(system, true);
                        if (queued->valueNode)
                            queued->valueNode->ReserveAssociatedObject(system);
                        for (uint32_t j = 0; j < queued->emitters.size; ++j)
                            system->AddEmitterObj(queued->emitters[j]);
                    }
                }
                queued->~QueuedMPS();
                MemoryManager::Instance().Deallocate(queued, false);
                AddQueue.RemoveFast(i);
                if (root)
                    root->DecRefCount();
            }
        }
    }
    DAT_14609a040.Unlock();
}
}   // namespace f4m_141cd6220

// @f4 0x141cd64f0
// BSParticleSystemManager::IsValidMasterParticleSystem   bsparticlesystemmanager.cpp:634
namespace f4m_141cd6500 {
// The type descriptor.  src: reasoned name
extern "C" char BSMasterParticleSystem_ms_RTTI[];

// Runs the typed operation.  src: reasoned name
extern "C" bool BSParticleSystemManager_CheckEmitterRecurse(void* aObj, void* aObj2);

// The object's virtual table.  src: reasoned name
struct ObjVtbl
{
    char pad000[0x10];
    void* (*m_pfn10)(void* aSelf);  // 0x10
};

// The object.  src: reasoned name
struct Obj
{
    ObjVtbl* m_pVtbl;  // 0x00
};

// Runs the typed operation when the object has the expected type.
// src: reasoned name
bool BSParticleSystemManager_IsValidMasterParticleSystem(Obj* obj)
{
    if (obj != NULL)
    {
        void* type = obj->m_pVtbl->m_pfn10(obj);
        if (type == BSMasterParticleSystem_ms_RTTI)
            return BSParticleSystemManager_CheckEmitterRecurse(obj, obj);
    }
    return false;
}
}   // namespace f4m_141cd6500

// @f4 0x141cd66b0
// BSParticleSystemManager::RemoveMasterParticleSystem   bsparticlesystemmanager.cpp:293
namespace f4m_141cd66c0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef void (*Callback)(__int64, __int64, __int64);

extern unsigned char DAT_14609a038[];
void BSReadWriteLock_LockForRead(__int64);
void BSReadWriteLock_UnlockRead(__int64);

void BSParticleSystemManager_RemoveMasterParticleSystem(__int64 obj, int value)
{
    __int64 ptr;
    __int64 value4;
    __int64 ptr2;
    __int64 value5;
    __int64 ptr3;
    int value6;
    BSReadWriteLock_LockForRead((__int64)DAT_14609a038);
    unsigned int value2 = *(unsigned short*)((char*)obj + 0x130);
    __int64 value3 = 0;
    if ((unsigned int)(__int64)(unsigned int)value < value2) {
        value3 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x128) + (__int64)(unsigned int)value * 8);
    }
    BSReadWriteLock_UnlockRead((__int64)DAT_14609a038);
    if (value3 != 0) {
        ptr = *(__int64*)obj;
        value4 = (__int64)&ptr2;
        value5 = value3;
        ptr2 = 0;
        ((Callback)*(__int64*)((char*)ptr + 0x1e0))(obj, value5, value4);
        ptr3 = ptr2;
        if (ptr3 != 0) {
            value6 = _InterlockedDecrement((long*)((char*)ptr3 + 8));
            if (value6 == 0) {
                ((VObject*)ptr3)->Unk_01();
            }
        }
    }
}
}   // namespace f4m_141cd66c0

// @f4 0x141cd6750
// BSParticleSystemManager::GetMasterParticleSystem   bsparticlesystemmanager.cpp:485
namespace f4m_141cd6760 {
struct ReadWriteLock
{
    uint64_t lockData;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

// The lock that guards scene-graph child lists.
extern ReadWriteLock DAT_14609a038;

struct SceneObject;

// Scene node (NiNode): its children array and its capacity.
struct SceneNode
{
    uint8_t headerData[0x128];
    SceneObject** children;  // 0x128
    uint16_t capacity;       // 0x130

    SceneObject* BSParticleSystemManager_GetMasterParticleSystem(uint32_t index);
};

// Returns the child in slot index (null when out of range), under the child-list lock.
SceneObject* SceneNode::BSParticleSystemManager_GetMasterParticleSystem(uint32_t index)
{
    ReadLocker locker(&DAT_14609a038);
    SceneObject* child = 0;
    if (index < capacity)
        child = children[index];
    return child;
}
}   // namespace f4m_141cd6760

// @f4 0x141cd67b0
// BSParticleSystemManager::FindChildIndex   bsparticlesystemmanager.cpp:457
namespace f4m_141cd67c0 {
extern "C" unsigned char DAT_14609a038[];
extern "C" void BSReadWriteLock_LockForRead(void*);
extern "C" void BSReadWriteLock_UnlockRead(void*);

struct Object
{
    uint8_t pad0[0x128];
    void** m128;
    uint8_t pad130[0x2];
    unsigned short m132;
};

unsigned int BSParticleSystemManager_FindChildIndex(Object* apManager, void* apChild)
{
    unsigned int index;
    unsigned int count;
    void** child;

    BSReadWriteLock_LockForRead(DAT_14609a038);

    index = 0;
    count = apManager->m132;
    if (count != 0)
    {
        child = apManager->m128;
        do
        {
            if (*child == apChild)
            {
                goto found;
            }
            ++index;
            child = (void**)((uint8_t*)child + 8);
        } while (index < count);
    }
    index = 0xffffffff;

found:
    BSReadWriteLock_UnlockRead(DAT_14609a038);
    return index;
}
}   // namespace f4m_141cd67c0

// @f4 0x141cd6820
// BSParticleSystemManager::ReplaceEmitterRecurse   bsparticlesystemmanager.cpp:669
namespace f4m_141cd6830 {
// Reference: saved confirmed F03 FUN_00aae800 traversal; target omits logging/world checks and instead marks system and assigns modifier context.
extern const unsigned char NiParticleSystem_ms_RTTI[],BSPSysMultiTargetEmitterCtlr_ms_RTTI[];
struct Modifier {virtual void slot0();virtual void slot1();virtual const void* GetRTTI();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
Modifier* next;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* context;};
struct Object {virtual void slot0();virtual void slot1();virtual const void* GetRTTI();virtual void slot3();virtual Object* AsNode();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void* Category();void* field8;void* field10;Modifier* modifiers;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Object** children;unsigned short capacity,count,field134,field136;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
unsigned field198;unsigned short field19c;bool marked;};
bool BSParticleSystemManager_ReplaceEmitterRecurse(Object* object,void* context){if(!object)return false;if(object->Category()){if(object->GetRTTI()==NiParticleSystem_ms_RTTI){object->marked=true;Modifier* modifier=object->modifiers;while(modifier){if(modifier->GetRTTI()==BSPSysMultiTargetEmitterCtlr_ms_RTTI){modifier->context=context;return true;}modifier=modifier->next;}}return false;}else{Object* node=object?object->AsNode():0;if(node){unsigned count=node->count;for(unsigned i=0;i<count;++i){Object* child=node->children[i];if(child && !BSParticleSystemManager_ReplaceEmitterRecurse(child,context))return false;}}}return true;}
}   // namespace f4m_141cd6830

// @f4 0x141cd6940
// BSParticleSystemManager::CheckEmitterRecurse   bsparticlesystemmanager.cpp:514
namespace f4m_141cd6950 {
// src: modding community and the named scene graph and particle layouts.
struct NiRTTI
{
    const char* m_pcName;         // 0x00
    const NiRTTI* m_pkBaseRTTI;   // 0x08
};

template <typename T>
struct NiPointer
{
    T* m_pObject;                 // 0x00
};

class NiAVObject;
class NiCollisionObject;
class NiNode;
class NiParticles;
class NiParticleSystem;
class NiPSysModifier;
class NiExtraDataContainer;
class NiInterpolator;
class NiFloatInterpolator;
class NiBoolInterpolator;
class NiParticlesData;
class NiSkinInstance;
class BSShaderProperty;
class NiAlphaProperty;
class BSMasterParticleSystem;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // 02
    virtual const NiNode* IsNodeConst() const;   // 03, the const form of the node cast
    virtual NiNode* IsNode();                // 04
    virtual void* IsSwitchNode();            // 05
    virtual void* IsFadeNode();              // 06
    virtual void* IsMultiBoundNode();        // 07
    virtual void* IsGeometry();              // 08
    virtual void* IsTriStrips();             // 09
    virtual void* IsTriShape();              // 0A
    virtual void* IsDynamicTriShape();       // 0B
    virtual void* IsSegmentedTriShape();     // 0C
    virtual void* IsSubIndexTriShape();      // 0D
    virtual void* IsNiGeometry();            // 0E
    virtual void* IsNiTriBasedGeom();        // 0F
    virtual void* IsNiTriShape();            // 10
    virtual NiParticles* IsParticlesGeom();  // 11
};

class NiTimeController;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;   // 0x18
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3
{
    float m_pEntry[3][4];         // 0x00
};

struct NiTransform
{
    NiMatrix3 m_kRotate;          // 0x00
    NiPoint3 m_kTranslate;        // 0x30
    float m_fScale;               // 0x3c
};

struct NiBound
{
    NiPoint3 m_kCenter;           // 0x00
    float m_fRadius;              // 0x0c
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                          // 0x28
    NiTransform m_kLocal;                        // 0x30
    NiTransform m_kWorld;                        // 0x70
    NiBound m_kWorldBound;                       // 0xb0
    NiTransform m_kPreviousWorld;                // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    unsigned __int64 m_uFlags;                   // 0x108
    unsigned __int64 uiUserData;                 // 0x110
    float fFadeAmount;                           // 0x118
    unsigned char eMultType;                     // 0x11c
    unsigned char cMeshLODFadingLevel;           // 0x11d
    unsigned char ucCurrentMeshLODLevel;         // 0x11e
    unsigned char ucPreviousMeshLODLevel;        // 0x11f
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                         // 0x120
    NiPointer<BSShaderProperty> spShaderProperty;
    NiPointer<NiAlphaProperty> spAlphaProperty;
    NiPointer<NiSkinInstance> spSkinInstance;
    void* pRendererData;                         // 0x148
    unsigned __int64 uiVertexDesc;               // 0x150
    unsigned char ucType;                        // 0x158
    bool Registered;                             // 0x159
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;                // 0x168
    unsigned short sFarFadeEnd;                  // 0x16a
    unsigned short sNearFadeBegin;               // 0x16c
    unsigned short sNearFadeEnd;                 // 0x16e
};

template <typename T>
class NiTPointerList
{
public:
    struct Node;
    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;                      // 0x10
};

class NiParticleSystem : public NiParticles
{
public:
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 0x170
    float fLODEmitScale;                         // 0x188
    float fLODLastEmitScale;                     // 0x18c
    float fLODSizeScale;                         // 0x190
    float fEmitScale;                            // 0x194
    float m_fLastTime;                           // 0x198
    bool m_bResetSystem;                         // 0x19c
    bool m_bDynamicBounds;                       // 0x19d
    bool m_bWorldSpace;                          // 0x19e
};

template <typename T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;                                  // 0x08
    unsigned short m_usMaxSize;                  // 0x10
    unsigned short m_usSize;                     // 0x12
    unsigned short m_usESize;                    // 0x14
    unsigned short m_usGrowBy;                   // 0x16
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;                     // 0x138
    float fMeshLODFadeAmount;                    // 0x13c
};

class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;                     // 0x10
    float m_fFrequency;                          // 0x14
    float m_fPhase;                              // 0x18
    float m_fLoKeyTime;                          // 0x1c
    float m_fHiKeyTime;                          // 0x20
    float m_fStartTime;                          // 0x24
    float m_fLastTime;                           // 0x28
    float m_fWeightedLastTime;                   // 0x2c
    float m_fScaledTime;                         // 0x30
    NiObjectNET* m_pkTarget;                     // 0x38
    NiPointer<NiTimeController> m_spNext;        // 0x40
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
public:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;                // 0x58
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    NiPointer<NiBoolInterpolator> m_spEmitterActiveInterpolator;
    NiFloatInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;                     // 0x70
    float fFracParticle;                         // 0x74
    bool m_bLastActive;                          // 0x78
};

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    BSMasterParticleSystem* pMasterParticleSystem;   // 0x80
    unsigned short usMaxFullEmitters;                // 0x88
};

class NiPSysModifier : public NiObject
{
};

class BSMasterParticleSystem : public NiNode
{
};

// RTTI records the traversal compares against.
extern const NiRTTI NiParticleSystem_ms_RTTI;   // NiParticleSystem
extern const NiRTTI NiPSysVolumeEmitter_ms_RTTI;   // NiPSysVolumeEmitter
extern const NiRTTI BSPSysMultiTargetEmitterCtlr_ms_RTTI;   // BSPSysMultiTargetEmitterCtlr

class BSParticleSystemManager
{
protected:
    // src: PC_PDB_2019 0x141cd6950
    static bool CheckEmitterRecurse(NiAVObject* apObject, BSMasterParticleSystem* apMasterSystem);
};

// src: PC_PDB_2019 0x141cd6950
bool BSParticleSystemManager::CheckEmitterRecurse(NiAVObject* apObject, BSMasterParticleSystem* apMasterSystem)
{
    // Q14: The traversal and its early exits preserve the original branch layout.
    if (apObject == nullptr)
        return false;

    if (apObject->IsParticlesGeom() != nullptr)
    {
        if (apObject->GetRTTI() != &NiParticleSystem_ms_RTTI)
            return false;

        NiParticleSystem* pParticleSystem = static_cast<NiParticleSystem*>(apObject);
        if (!pParticleSystem->m_bWorldSpace)
            return false;

        NiTimeController* pController = pParticleSystem->m_spControllers.m_pObject;
        if (!pController)
            return false;

        while (pController ? pController->GetRTTI() != &BSPSysMultiTargetEmitterCtlr_ms_RTTI : false)
        {
            NiTimeController* nextController = pController->m_spNext.m_pObject;
            if (!nextController)
                return false;
            pController = nextController;
        }
        if (!pController)
            return false;

        BSPSysMultiTargetEmitterCtlr* pEmitterCtlr = static_cast<BSPSysMultiTargetEmitterCtlr*>(pController);
        NiPSysModifier* pModifier = pEmitterCtlr->m_pkModifier;

        if (apMasterSystem != nullptr && pEmitterCtlr->pMasterParticleSystem != apMasterSystem)
            return false;
        if (pModifier == nullptr)
            return false;

        const NiRTTI* pRTTI = pModifier->GetRTTI();
        while (pRTTI != nullptr)
        {
            if (pRTTI == &NiPSysVolumeEmitter_ms_RTTI)
                return true;
            pRTTI = pRTTI->m_pkBaseRTTI;
        }
        return false;
    }
    else
    {
        NiNode* pNode = apObject->IsNode();
        if (pNode != nullptr)
        {
            unsigned int uiChildren = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiChildren; ++i)
            {
                NiAVObject* pChild = pNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild != nullptr && !CheckEmitterRecurse(pChild, apMasterSystem))
                    return false;
            }
        }
        return true;
    }
}
}   // namespace f4m_141cd6950

// @f4 0x141cd6aa0
// `anonymous namespace'::CullChildMarkersOn3D   bsparticlesystemmanager.cpp:173
namespace f4m_141cd6ab0 {
void* BSVisit_TraverseScenegraphAVObjects(void* object, const bool* flag);

// src: reasoned; BSVisit_TraverseScenegraphAVObjects with the address of a copy of the flag. Name unknown.
void* CullChildMarkersOn3D_f(void* object, bool flag)
{
    bool local = flag;
    return BSVisit_TraverseScenegraphAVObjects(object, &local);
}
}   // namespace f4m_141cd6ab0

// @f4 0x141cd6ad0
// <lambda_0434e04d234a1efabd4a68030a0e92ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141cd6ae0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_0434e04d_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141cd6ae0

// @f4 0x141cd6b60
// <lambda_30d21a7c2ff2c8aee975f3d69ce424d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141cd6b70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141cd6b70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141cd6b70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141cd6b70* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141cd6b70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_30d21a7c_op_call(void* context, Entry141cd6b70** item)
{
    EntryManager141cd6b70* manager = DAT_1458cd0a0;
    Entry141cd6b70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141cd6b70

// @f4 0x141cd6bb0
// <lambda_30d21a7c2ff2c8aee975f3d69ce424d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141cd6bc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_30d21a7c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141cd6bc0

// @f4 0x141cd6c10
// ClearArray<BSParticleSystemManager::QueuedMPS,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_141cd6c20 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSParticleSystemManager_QueuedMPS_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_f(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            BSParticleSystemManager_QueuedMPS_dtor(element);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_141cd6c20

// @f4 0x141cd6d10
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSParticleSystemManager::QueuedMPS> >   bstarray.h:676
namespace f4m_141cd6d20 {
// BSTArray_ForEach: destroys every item an array points to with BSParticleSystemManager_QueuedMPS_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void BSParticleSystemManager_QueuedMPS_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BSParticleSystemManager_QueuedMPS_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_141cd6d20

// @f4 0x141cd6da0
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::CullChildMarkersFunctor>   bsnodevisitation.h:394
namespace f4m_141cd6db0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int CullChildMarkersFunctor_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = CullChildMarkersFunctor_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cd6db0

// @f4 0x141cd6e80
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141cd6e90 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141cd6e90

// @f4 0x141cd6f00
// BSParticleSystemManager::QueuedMPS::QueuedMPS   bsparticlesystemmanager.h:108
namespace f4m_141cd6f10 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long m_uiRefCount;  // 08
};

class NiAVObject;
class NiNode;

class BSValueNode : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
        }
    }

    T* m_pObject;
};

namespace BSModelDB {
struct DBTraits;
}

namespace BSResource {

template <class Traits>
class EntryDB;

template <class Traits, class DB>
class EntryDBTraits {
public:
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class EntryType, class DB>
class RHandleType {
public:
    RHandleType(RHandleType& other)
    {
        EntryType* entry = other.pEntry;
        other.pEntry = 0;
        pEntry = entry;
    }

    EntryType* pEntry;
};

}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> with an initial reserve.
struct EmitterArray {
    EmitterArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(NiAVObject*));
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class BSParticleSystemManager {
public:
    struct QueuedMPS {
        QueuedMPS(ModelHandle& aHandle, BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded);

        EmitterArray pEmitters;              // 00
        ModelHandle Handle;                  // 18
        NiPointer<BSValueNode> spValueNode;  // 20
        unsigned int uiParticleCap;          // 28
        unsigned int uiIndex;                // 2C
        bool bAlwaysLoaded;                  // 30
    };
};

// src: PC_PDB_2019 0x141cd6f10
BSParticleSystemManager::QueuedMPS::QueuedMPS(ModelHandle& aHandle, BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded)
    : pEmitters(16), Handle(aHandle), spValueNode(apValueNode), uiParticleCap(auiParticleCap), uiIndex(auiIndex), bAlwaysLoaded(abAlwaysLoaded)
{
}
}   // namespace f4m_141cd6f10

// @f4 0x141cd6fb0
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::~BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141cd6fc0 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSParticleSystemManager_QueuedMPSPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141cd6fc0

// @f4 0x141cd7140
// BSContainer::ArrayElementDeleter<BSParticleSystemManager::QueuedMPS>::operator()   bstarrayalg.h:114
namespace f4m_141cd7150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParticleSystemManager_QueuedMPS_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        BSParticleSystemManager_QueuedMPS_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_141cd7150

// @f4 0x141cd7190
// `anonymous namespace'::CullChildMarkersFunctor::operator()   bsparticlesystemmanager.cpp:146
namespace f4m_141cd71a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;

    const char* BSFixedString_QString() const;  // c_str
};

const char* BSstristr(const char* text, const char* pattern);

// Scene-graph object: name at 0x10, visibility setter in slot 45.
class SceneObject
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
    virtual void SetMarkerState(bool state);  // slot 45

    void* unk08;
    FixedString name;  // 0x10
};

// Visitor that applies one state to every marker object.
struct MarkerVisitor
{
    bool state;

    uint32_t CullChildMarkersFunctor_op_call(SceneObject* object);
};

// Applies the state when the object's name marks it as an editor, LRT, interaction or furniture marker.
uint32_t MarkerVisitor::CullChildMarkersFunctor_op_call(SceneObject* object)
{
    if (object) {
        const char* name = object->name.BSFixedString_QString();
        if (name && *name &&
            (BSstristr(name, "EditorMarker") || BSstristr(name, "LRTMarker") ||
             BSstristr(name, "AnimInteractionMarker") || BSstristr(name, "FurnitureMarker")))
            object->SetMarkerState(state);
    }
    return 0;
}
}   // namespace f4m_141cd71a0

// @f4 0x141cd7250
// BSParticleSystemManager::`scalar deleting destructor'
namespace f4m_141cd7260 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    unsigned char m140; // +0x140
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e31888[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* NiNode_dtor(Object*);
void* ClearArray_f(void*, unsigned char);

Object* BSParticleSystemManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e31888;
    ClearArray_f(&apArg1->m140, 1);
    Object2* sub = (Object2*)&apArg1->m140;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    NiNode_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cd7260

// @f4 0x141cd7300
// BSParticleSystemManager::QueuedMPS::`scalar deleting destructor'
namespace f4m_141cd7310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParticleSystemManager_QueuedMPS_dtor(void*, int);

void* BSParticleSystemManager_QueuedMPS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSParticleSystemManager_QueuedMPS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cd7310

// @f4 0x141cd7370
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141cd7380 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141cd7380

// @f4 0x141cd73e0
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cd73f0 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleSystemManager_QueuedMPSPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSParticleSystemManager_QueuedMPS*));
}
}   // namespace f4m_141cd73f0

// @f4 0x141cd7420
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cd7430 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSParticleSystemManager_QueuedMPSPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cd7430

// @f4 0x141cd7460
// NiParticles::GetActiveVertexCount   niparticles.h:39
namespace f4m_141cd7470 {
class Inner_141cd7470 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual unsigned short Slot41();
};

struct Object_141cd7470 {
    char unk000[0x160];
    Inner_141cd7470* inner;  // 160
};

// src: reasoned; the inner object slot 41 value, widened. Name unknown.
unsigned int NiParticles_GetActiveVertexCount(const Object_141cd7470* object)
{
    return object->inner->Slot41();
}
}   // namespace f4m_141cd7470

// @f4 0x141cd7490
// BSMasterParticleSystem::GetChildParticleCount   bsmasterparticlesystem.h:96
namespace f4m_141cd74a0 {
class Inner_141cd74a0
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual uint16_t GetCount();
};

struct Element_141cd74a0
{
    char pad00[0x160];
    Inner_141cd74a0* inner;     // 0x160
};

struct Owner_141cd74a0
{
    char pad00[0x158];
    Element_141cd74a0** elements;   // 0x158
    uint32_t capacity;              // 0x160
    uint32_t pad164;
    uint32_t count;                 // 0x168

    uint32_t BSMasterParticleSystem_GetChildParticleCount();
};

uint32_t Owner_141cd74a0::BSMasterParticleSystem_GetChildParticleCount()
{
    uint32_t total = 0;
    for (uint32_t i = 0; i < count; ++i)
        total += elements[i]->inner->GetCount();
    return total;
}
}   // namespace f4m_141cd74a0

// @f4 0x141cd7510
// BSParticleSystemManager::GetRTTI   bsparticlesystemmanager.h:44
namespace f4m_141cd7520 {
struct NiRTTI;
extern const NiRTTI BSParticleSystemManager_ms_RTTI;

class BSParticleSystemManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSParticleSystemManager::GetRTTI() const
{
    return &BSParticleSystemManager_ms_RTTI;
}
}   // namespace f4m_141cd7520

// @f4 0x141cd7520
// NiParticleSystem::GetWorldSpace   niparticlesystem.inl:80
namespace f4m_141cd7530 {
// movzx eax, byte ptr [rcx + 0x19e]. // src: reasoned name

unsigned char NiParticleSystem_GetWorldSpace(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x19e);
}
}   // namespace f4m_141cd7530

// @f4 0x141cd7530
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141cd7540 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSParticleSystemManager_QueuedMPSPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSParticleSystemManager_QueuedMPS*));
}
}   // namespace f4m_141cd7540

// @f4 0x141cd7590
// BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141cd75a0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141cd75a0

// @f4 0x141cd75f0
// BSParticleSystemManager::RemoveMasterParticleSystem   bsparticlesystemmanager.h:81
namespace f4m_141cd7600 {
typedef uint64_t (*MemberCallback141cd7600_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd7600_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSParticleSystemManager_RemoveMasterParticleSystem_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd7600_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd7600_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd7600

// @f4 0x142af4d10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142af4d20 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af4d20

// @f4 0x142af4d20
// `dynamic initializer for 'BSParticleSystemManager::ms_RTTI''   bsparticlesystemmanager.cpp:17
namespace f4m_142af4d30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSParticleSystemManager_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParticleSystemManager type by name.  src: STRING "BSParticleSystemManager"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSParticleSystemManager_ms_RTTI, "BSParticleSystemManager", &NiNode_ms_RTTI);
}
}   // namespace f4m_142af4d30

// @f4 0x142af4d40
// `dynamic initializer for 'BSParticleSystemManager::spInstance''   bsparticlesystemmanager.cpp:19
namespace f4m_142af4d50 {
void destroy_spInstance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInstance()
{
    atexit_f(destroy_spInstance);
}
}   // namespace f4m_142af4d50

// @f4 0x142af4d50
// `anonymous namespace'::`dynamic initializer for 'AddQueueLock''   bsparticlesystemmanager.cpp:50
namespace f4m_142af4d60 {
void destroy_AddQueueLock();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AddQueueLock()
{
    atexit_f(destroy_AddQueueLock);
}
}   // namespace f4m_142af4d60

// @f4 0x142af4d60
// `anonymous namespace'::`dynamic initializer for 'ParticleSystemManagerLock''   bsparticlesystemmanager.cpp:23
namespace f4m_142af4d70 {
extern char DAT_14609a038;
void BSReadWriteLock_ctor(void *object);

void init_ParticleSystemManagerLock() { BSReadWriteLock_ctor(&DAT_14609a038); }
}   // namespace f4m_142af4d70

// @f4 0x142bfe6e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bfe6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfe6f0

// @f4 0x142bfe6f0
// `dynamic atexit destructor for 'BSParticleSystemManager::spInstance''
namespace f4m_142bfe700 {
struct RefObject_142bfe700
{
    virtual ~RefObject_142bfe700();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe700* BSParticleSystemManager_spInstance;

void destroy_spInstance()
{
    RefObject_142bfe700* object = BSParticleSystemManager_spInstance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe700

// @f4 0x142bfe710
// `anonymous namespace'::`dynamic atexit destructor for 'AddQueueLock''
namespace f4m_142bfe720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_AddQueueLock()
{
}
}   // namespace f4m_142bfe720
