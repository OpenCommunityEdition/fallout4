#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include <new>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>

// @f4 0x140f8c6e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f8c6f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8c6f0

// @f4 0x140f8c730
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f8c740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f8c740

// @f4 0x140f8c780
// AnimationObject::AnimationObject   animationobjects.cpp:53
namespace f4m_140f8c790 {
// src: PC_PDB_2019 0x140f8c790 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TESObjectANIO;

class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();
    virtual ~SimpleAnimationGraphManagerHolder();
    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAVObject
{
    NiPointer_NiAVObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct NiPointer_QueuedAnimationObject
{
    NiPointer_QueuedAnimationObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    AnimationObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a hRef;   // 1C BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    TESObjectANIO* pTESAnimObject;   // 20
    NiPointer_NiAVObject spLoaded3D;   // 28 NiPointer<NiAVObject>
    NiPointer_QueuedAnimationObject spQueuedAnimObj;   // 30 NiPointer<QueuedAnimationObject>
    unsigned __int64 BackupCheckOnRelease;   // 38
    bool bAttachVisible;   // 40
    bool bLoadOnFinishLoadSave;   // 41
};

AnimationObject::AnimationObject()
    : SimpleAnimationGraphManagerHolder(), hRef(), pTESAnimObject(0), spLoaded3D(), spQueuedAnimObj(), BackupCheckOnRelease(0), bAttachVisible(false), bLoadOnFinishLoadSave(false)
{
}
}   // namespace f4m_140f8c790

// @f4 0x140f8c7d0
// AnimationObject::AnimationObject   animationobjects.cpp:63
namespace f4m_140f8c7e0 {
extern const void* DAT_142d51278[];

struct AnimationGraph
{
    const void* const* vtable;  // 00
    long refCount;              // 08
};

struct AnimationGraphPointer
{
    AnimationGraph* object;

    void Attach(AnimationGraph* graph)
    {
        if (graph)
            _InterlockedIncrement(&graph->refCount);
        object = graph;
    }
    void CopyFrom(const AnimationGraphPointer& other)
    {
        object = other.object;
        Attach(other.object);
    }
};

struct AnimationSource
{
    uint8_t unk00[0x30];
    long refCount;  // 30
};

struct AnimationSourcePointer
{
    AnimationSource* object;

    void Attach(AnimationSource* source)
    {
        if (source)
            _InterlockedIncrement(&source->refCount);
        object = source;
    }
    void CopyFrom(const AnimationSourcePointer& other)
    {
        object = other.object;
        Attach(other.object);
    }
};

struct AnimationObject
{
    const void* const* vtable;  // 00
    void* unk08;                // 08
    void* unk10;                // 10
    uint32_t refCount;          // 18
    uint32_t unk1C;             // 1C
    void* unk20;                // 20
    AnimationGraphPointer graph;    // 28
    AnimationSourcePointer source;  // 30
    void* unk38;                // 38
    bool unk40;                 // 40
    bool unk41;                 // 41

    AnimationObject* AnimationObject_ctor(const AnimationObject& other);
};

void SimpleAnimationGraphManagerHolder_ctor(AnimationObject* holder);

// Copies another animation object; the reference count starts again at zero.
AnimationObject* AnimationObject::AnimationObject_ctor(const AnimationObject& other)
{
    SimpleAnimationGraphManagerHolder_ctor(this);
    refCount = 0;
    vtable = DAT_142d51278;
    unk1C = other.unk1C;
    unk20 = other.unk20;
    graph.CopyFrom(other.graph);
    source.CopyFrom(other.source);
    unk38 = other.unk38;
    unk40 = other.unk40;
    unk41 = false;
    return this;
}
}   // namespace f4m_140f8c7e0

// @f4 0x140f8c860
// AnimationObject::AnimationObject   animationobjects.cpp:74
namespace f4m_140f8c870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    unsigned short m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};


extern unsigned char DAT_142d51278[];
void SimpleAnimationGraphManagerHolder_ctor(void*, void*, void*, void*);

void* AnimationObject_ctor_2(Object* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4)
{
    SimpleAnimationGraphManagerHolder_ctor(apArg1, apArg2, apArg3, apArg4);
    apArg1->m18 = 0;
    (&apArg1->m0)[0] = DAT_142d51278;
    (&apArg1->m1c)[0] = apArg2->m0;
    apArg1->m20 = apArg3;
    apArg1->m28 = 0;
    apArg1->m30 = apArg4->m0;
    void* value3 = apArg4->m0;
    if (apArg4->m0 != 0)
    {
        void* value2 = apArg4->m0;
        _InterlockedIncrement((long*)&apArg4->m0->m30);
        value3 = value2;
    }
    apArg1->m30 = value3;
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace f4m_140f8c870

// @f4 0x140f8ca50
// AnimationObject::operator=   animationobjects.cpp:123
namespace f4m_140f8ca60 {
// src: PC_PDB_2019 0x140f8ca60 (declaration types; members are read and written at byte offsets)

uint8_t* AnimationObject_op_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint32_t*)(self + 0x1c) = *(uint32_t*)(a1 + 0x1c);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)(a1 + 0x20);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)(a1 + 0x28);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x28) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x30);
    t4 = *(uint64_t*)(a1 + 0x30);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x30));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x30) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x30));
            if ((r5 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3)))(t3, 1);
            }
        }
    }
    *(uint8_t*)(self + 0x40) = (uint8_t)*(uint8_t*)(a1 + 0x40);
    return self;
}
}   // namespace f4m_140f8ca60

// @f4 0x140f8cc00
// AnimationObjects::AnimationObjects   animationobjects.cpp:160
namespace f4m_140f8cc10 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class AnimationObjects;
// The one AnimationObjects.  src: reasoned (.data)
extern AnimationObjects* DAT_1459d75c0;

// The objects actors hold in their animations.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, &DAT_1459d75c0> {
public:
    AnimationObjects();

    uint64_t unknown00;
    BSTArray objects;
    void* current;
    uint32_t lowestIndex;
    uint32_t unknown2c;
};

// src: modding community (Buffout 4 PDB)
AnimationObjects::AnimationObjects() : current(0), lowestIndex(0x7fffffff), unknown2c(0)
{
}
}   // namespace f4m_140f8cc10

// @f4 0x140f8cc50
// AnimationObjects::~AnimationObjects   animationobjects.cpp:165
namespace f4m_140f8cc60 {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1459d75c0;
unsigned int BSInputEnableLayer_DecRef(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor(void*);

void AnimationObjects_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned int r0 = BSInputEnableLayer_DecRef(v0);
	if (!(unsigned int)r0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	}
	BSTArray_dtor(&apThis->k8);
	DAT_1459d75c0 = 0;
}
}   // namespace f4m_140f8cc60

// @f4 0x140f8d500
// AnimationObjects::GetUsingAnimationObject   animationobjects.cpp:171
namespace f4m_140f8d510 {
// src: PC_PDB_2019 0x140f8d510

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class TESObjectREFR;

// Yields for the first waits, then sleeps.
struct BSSafeSleep140f8d510 {
    BSSafeSleep140f8d510() : uiSpinCount(0) {}
    void Wait()
    {
        if (uiSpinCount < 10000) {
            ++uiSpinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    uint32_t uiSpinCount;
};

// A spin lock that is not reentrant.
class BSNonReentrantSpinLock {
public:
    void Lock()
    {
        BSSafeSleep140f8d510 kSleeper;
        if (_InterlockedCompareExchange(&lLock, 1, 0)) {
            do
                kSleeper.Wait();
            while (_InterlockedCompareExchange(&lLock, 1, 0));
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    long lLock;
};

// Holds a lock for the lifetime of the scope.
template <class T>
class BSAutoLock {
public:
    explicit BSAutoLock(T* apLock) : pLock(apLock) { pLock->Lock(); }
    ~BSAutoLock()
    {
        if (pLock)
            pLock->Unlock();
    }
    T* pLock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->iHandle = arOther.iHandle; }
    bool operator==(const BSPointerHandle& arOther) const { return this->iHandle == arOther.iHandle; }
};

class AnimationObject {
public:
    uint8_t unk00[0x1c];
    BSPointerHandle<TESObjectREFR> hUser;
};

// An array of animation objects (a BSTArray of smart pointers).
struct AnimObjectArray140f8d510 {
    AnimationObject** pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class AnimationObjects {
public:
    bool GetUsingAnimationObject(BSPointerHandle<TESObjectREFR> ahRef);

    uint8_t unk00[0x08];
    AnimObjectArray140f8d510 AnimObject;
    void* pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// True when some animation object is being used by the reference.
bool AnimationObjects::GetUsingAnimationObject(BSPointerHandle<TESObjectREFR> ahRef)
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(&ObjectALock);
    bool bFound = false;
    for (uint32_t i = 0; i < AnimObject.uiSize && !bFound; ++i) {
        AnimationObject* pObject = AnimObject.pData[i];
        if (pObject && pObject->hUser == ahRef)
            bFound = true;
    }
    return bFound;
}
}   // namespace f4m_140f8d510

// @f4 0x140f8dc60
// AnimationObjects::CheckEvent   animationobjects.cpp:312
namespace f4m_140f8dc70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long) throw();
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

class BSFixedString {
public:
  const char *data;
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};

class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &o) { this->iBits = o.iBits; }
  bool operator==(const BSPointerHandle &o) const { return this->iBits == o.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectANIO {
public:
  char pad[0x68];
  BSFixedString AnimEvent;
};

class AnimationObject {
public:
  virtual ~AnimationObject();
  char state[16];
  volatile long references;
  RefHandle hRef;
  TESObjectANIO *pTESAnimObject;
};

struct AnimationArray : BSTArrayHeapAllocator, BSTArrayBase {
  AnimationObject *operator[](unsigned i) const { return static_cast<AnimationObject **>(data)[i]; }
};
extern void BSTArray_RemoveFast(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();

class BSInputEnableLayer;
class MemoryManager;
extern unsigned int BSInputEnableLayer_DecRef(BSInputEnableLayer *self) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern RefHandle hPlayer;

class AnimationObjects {
public:
  void *manager;
  AnimationArray AnimObject;
  BSInputEnableLayer *pInputEnableLayer;
  unsigned iInputLayerID;
  BSNonReentrantSpinLock ObjectALock;
  void CheckEvent(RefHandle ahRef, const BSFixedString &arTestEvent);
};

// src: PC_PDB_2019 0x140f8dc70
void AnimationObjects::CheckEvent(RefHandle ahRef, const BSFixedString &arTestEvent) {
  MemoryContext context(101);
  QueueGuard guard(ObjectALock);
  bool bRemoved = false;
  bool bAllMatch = true;
  for (unsigned i = 0; i < AnimObject.size; ++i) {
    AnimationObject *o = AnimObject[i];
    if (o && o->hRef == ahRef) {
      if (o->pTESAnimObject->AnimEvent == arTestEvent) {
        bRemoved = true;
        BSTArray_RemoveFast(&AnimObject, i, 1);
        --i;
      } else {
        bAllMatch = false;
      }
    }
  }
  if (ahRef == hPlayer && bRemoved && bAllMatch) {
    BSInputEnableLayer *layer = pInputEnableLayer;
    if (layer) {
      pInputEnableLayer = 0;
      if (!BSInputEnableLayer_DecRef(layer)) {
        if (DAT_1438cce00 != 2)
          MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), layer, false);
      }
    }
    iInputLayerID = 0x7fffffff;
  }
}
}   // namespace f4m_140f8dc70

// @f4 0x140f8e0e0
// AnimationObjects::LoadGame   animationobjects.cpp:560
namespace f4m_140f8e0f0 {
// Loads a list of (reference, animated object, flag) records from a save stream into the owner;
// the old list block is released first, and the version decides if a leading value is read.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* initState);

static inline void FreeHeap(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

class TESForm {
public:
    virtual ~TESForm();
};

class TESObjectREFR : public TESForm {
public:
    uint8_t unk08[0x20];
    uint32_t flags;
};

class TESObjectANIO : public TESForm {
};

struct Handle_FUN_14000a8a0 {
    Handle_FUN_14000a8a0() {}
    explicit Handle_FUN_14000a8a0(uint32_t value) : id(value) {}
    Handle_FUN_14000a8a0(const Handle_FUN_14000a8a0& other) : id(other.id) {}
    uint32_t id;
};

extern Handle_FUN_14000a8a0 BSUntypedPointerHandle_hNull;

class LoadBuffer_FUN_140f8e0f0 {
public:
    virtual void Unk00();
    virtual uint8_t GetVersion();
};

int BSInputEnableLayer_DecRef(void* block);
void BGSLoadGameBuffer_LoadDataEndian(LoadBuffer_FUN_140f8e0f0* buffer, void* out, uint32_t size, uint32_t elementSize);
void BGSLoadGameBuffer_LoadFormID(LoadBuffer_FUN_140f8e0f0* buffer, Handle_FUN_14000a8a0* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BSPointerHandleManagerInterface_CreateHandle(Handle_FUN_14000a8a0* out, TESObjectREFR* ref);

class Owner_FUN_140f8e0f0 {
public:
    void Load(LoadBuffer_FUN_140f8e0f0* buffer);

    uint8_t unk00[0x20];
    void* block;
    uint32_t value;
};

void AnimationObjects_QueueAnimationObject(Owner_FUN_140f8e0f0* owner, const Handle_FUN_14000a8a0& key, TESObjectANIO* object);
void AnimationObjects_DrawAnimationObject(Owner_FUN_140f8e0f0* owner, const Handle_FUN_14000a8a0& key, TESObjectANIO* object);

void Owner_FUN_140f8e0f0::Load(LoadBuffer_FUN_140f8e0f0* buffer)
{
    void* old = block;
    if (old) {
        block = 0;
        if (!BSInputEnableLayer_DecRef(old))
            FreeHeap(old);
    }
    value = 0x7fffffff;
    if (buffer->GetVersion() >= 0x28)
        BGSLoadGameBuffer_LoadDataEndian(buffer, &value, 4, 4);
    uint32_t count;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &count, 4, 4);
    for (uint32_t i = 0; i < count; ++i) {
        uint8_t flag = 0;
        Handle_FUN_14000a8a0 formID(0);
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID.id));
        Handle_FUN_14000a8a0 handle;
        uint32_t key;
        if (ref && !(ref->flags & 0x3ff))
            key = handle.id = BSUntypedPointerHandle_hNull.id;
        else {
            BSPointerHandleManagerInterface_CreateHandle(&handle, ref);
            key = handle.id;
        }
        formID.id = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        TESForm* form = TESForm_GetFormByNumericID(formID.id);
        TESObjectANIO* object = dynamic_cast<TESObjectANIO*>(form);
        BGSLoadGameBuffer_LoadDataEndian(buffer, &flag, 1, 1);
        if (object) {
            AnimationObjects_QueueAnimationObject(this, Handle_FUN_14000a8a0(key), object);
            if (flag) {
                formID.id = key;
                AnimationObjects_DrawAnimationObject(this, formID, object);
            }
        }
    }
}
}   // namespace f4m_140f8e0f0

// @f4 0x140f8e2e0
// AnimationObjects::FinishLoadGame   animationobjects.cpp:592
namespace f4m_140f8e2f0 {
extern "C" bool AnimationObjects_Loaded(void* self, void* a, uint8_t b);

struct Cls_140f8e2f0 {
    uint8_t unk00[8];
    void** data;
    uint8_t unk10[8];
    uint32_t count;
};

extern "C" void AnimationObjects_FinishLoadGame(Cls_140f8e2f0* self)
{
    uint32_t i = 0;
    if (self->count <= i) {
        return;
    }
    do {
        void* rdx = self->data[i];
        bool skip = true;
        if (rdx != nullptr &&
            *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0x30) != nullptr &&
            *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rdx) + 0x41) != 0) {
            *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rdx) + 0x41) = 0;
            void* rcx = self->data[i];
            void* arg = *reinterpret_cast<void**>(static_cast<uint8_t*>(rcx) + 0x30);
            skip = !AnimationObjects_Loaded(self, arg, 1);
        }
        if (skip) {
            ++i;
        }
    } while (i < self->count);
}
}   // namespace f4m_140f8e2f0

// @f4 0x140f8e740
// AnimationObjects::Update   animationobjects.cpp:678
namespace f4m_140f8e750 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern float DAT_145b5b6d0;

struct QuerySettings
{
    float distance;
    const void* filter;
    const void* context;
    uint32_t flags;
    bool includeStatic;
    bool includeDynamic;

    QuerySettings()
        : distance(DAT_145b5b6d0), filter(0), context(0), flags(0x1000000),
          includeStatic(true), includeDynamic(true)
    {}
};

struct PhysicsResource
{
    virtual ~PhysicsResource();
    volatile long references;
};

void BSAnimationGraphManager_Update(PhysicsResource* resource, const QuerySettings* settings);

struct ResourceSource
{
    virtual ~ResourceSource();
    virtual void Reset();
    virtual void Activate();
    virtual void Deactivate();
    virtual bool GetResource(PhysicsResource** resource);
};

struct ResourceReference
{
    PhysicsResource* resource;

    ResourceReference() : resource(0) {}

    bool Get(ResourceSource* source)
    {
        if (source)
            return source->GetResource(&resource);
        return false;
    }

    void Release()
    {
        PhysicsResource* current = resource;
        if (current && !_InterlockedDecrement(&current->references))
            delete current;
    }
};

struct ResourceLock
{
    volatile long state;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0))
        {
            if (attempts < 10000)
            {
                ++attempts;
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
        _InterlockedExchange(&state, 0);
    }
};

struct ResourceList
{
    void* dispatch;
    ResourceSource** sources;
    uint32_t capacity;
    uint32_t generation;
    uint32_t count;
    void* owner;
    uint32_t flags;
    ResourceLock lock;

    void AnimationObjects_Update();
};

void ResourceList::AnimationObjects_Update()
{
    ResourceLock* heldLock = &lock;
    heldLock->Lock();
    uint32_t index = 0;
    QuerySettings settings;
    if (count > index)
    {
        do
        {
            ResourceReference reference;
            ResourceSource* source = sources[index];
            if (reference.Get(source) && reference.resource)
                BSAnimationGraphManager_Update(reference.resource, &settings);
            reference.Release();
            ++index;
        } while (index < count);
    }
    if (heldLock)
        heldLock->Unlock();
}
}   // namespace f4m_140f8e750

// @f4 0x140f8e860
// <lambda_1c70347b64926bd21ea416f72410ead2>::operator()   animationobjects.cpp:95
namespace f4m_140f8e870 {
extern "C" void ShadowSceneNode_RemoveLight(void* a, void* b);

struct Cls_140f8e870 {
    void* unk00;
};

struct Cls_140f8e870_arg {
    void* unk00;
};

extern "C" void* lambda_1c70347b_op_call(Cls_140f8e870* self, Cls_140f8e870_arg* obj)
{
    Cls_140f8e870_arg* rbx = obj;
    Cls_140f8e870_arg* rcx = obj;
    void* result = reinterpret_cast<void*(__fastcall*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rcx)) + 0xa0))(rcx);
    if (result != nullptr) {
        void* result2 = reinterpret_cast<void*(__fastcall*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rbx)) + 0xa0))(rbx);
        void* p = *reinterpret_cast<void**>(self->unk00);
        ShadowSceneNode_RemoveLight(p, result2);
    }
    return nullptr;
}
}   // namespace f4m_140f8e870

// @f4 0x140f8e8b0
// <lambda_29f7c1480e19b36bf7bb4c49045b7fe6>::operator()   animationobjects.cpp:428
namespace f4m_140f8e8c0 {
// src: PC_PDB_2019 0x140f8e8c0
// <lambda>::operator() (Game/AI/Animation/AnimationObjects.cpp): a scenegraph visitor. For a node (RTTI BSValueNode_ms_RTTI)
// that has a controller of the RTTI NiVisController_ms_RTTI kind, it walks that node's subtree with a second visitor (the
// GraphVisitor of the shared symbol map). Always continues.

// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // +00
    const NiRTTI* m_pkBaseRTTI;    // +08
};

extern const NiRTTI BSValueNode_ms_RTTI;   // node RTTI
extern const NiRTTI NiVisController_ms_RTTI;   // controller RTTI

class NiTimeController;

// src: PC_PDB_2019 (NiObjectNET / NiAVObject, reduced)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkCurrent = GetRTTI(); pkCurrent; pkCurrent = pkCurrent->GetBaseRTTI()) {
            if (pkCurrent == pkRTTI) {
                return true;
            }
        }
        return false;
    }

    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (BSVisitControl)
enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

// The inner visitor (the compiler-named lambda; the shared symbol map calls it GraphVisitor). Its closure is one
// byte, value-initialised where it is created.
class GraphVisitor
{
public:
    bool bState;
};

namespace BSVisit
{
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, const Visitor* apVisitor);
}

// Stand-in for the compiler-named lambda closure (it captures nothing).
struct NodeControllerVisitor
{
    BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisitControl NodeControllerVisitor::operator()(NiAVObject* apObject) const
{
    if (apObject && apObject->IsKindOf(&BSValueNode_ms_RTTI) && apObject->GetController(&NiVisController_ms_RTTI)) {
        GraphVisitor kVisitor = GraphVisitor();
        BSVisit::TraverseScenegraphAVObjects(apObject, &kVisitor);
    }
    return BSVISIT_CONTINUE;
}
}   // namespace f4m_140f8e8c0

// @f4 0x140f8e920
// <lambda_29f7c1480e19b36bf7bb4c49045b7fe6>::<helper_func_cdecl>   animationobjects.cpp:441
namespace f4m_140f8e930 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

extern const NiRTTI BSValueNode_ms_RTTI;
extern BSFixedString NiVisController_ms_RTTI;

class NiObject {
public:
    virtual void v00();
    virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
};

void* NiObjectNET_GetController(NiObject* object, const BSFixedString& name);
struct UpdateFlags {
    bool flag;
};
void BSVisit_TraverseScenegraphAVObjects(NiObject* object, UpdateFlags& flags);

__forceinline bool IsKindOf(const NiRTTI* rtti, const NiRTTI* target) {
    while (rtti) {
        if (rtti == target) {
            return true;
        }
        rtti = rtti->baseRTTI;
    }
    return false;
}

// Applies the update to nodes that carry the extra data.
uint32_t lambda_29f7c148(NiObject* object) {
    if (object && IsKindOf(object->GetRTTI(), &BSValueNode_ms_RTTI)) {
        if (NiObjectNET_GetController(object, NiVisController_ms_RTTI)) {
            UpdateFlags flags = {};
            BSVisit_TraverseScenegraphAVObjects(object, flags);
        }
    }
    return 0;
}
}   // namespace f4m_140f8e930

// @f4 0x140f8e9a0
// <lambda_9220d0f50b4ea73abf206c61a7de9c54>::operator()   animationobjects.cpp:432
namespace f4m_140f8e9b0 {
class TESObjectREFR {
public:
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void* Get3D();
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
    virtual void Update3D(bool force);
};

// Visitor: refreshes each reference that has 3D; always continues.
uint32_t lambda_9220d0f5_op_call(void* unused, TESObjectREFR* ref) {
    if (ref && ref->Get3D()) {
        ref->Update3D(true);
    }
    return 0;
}
}   // namespace f4m_140f8e9b0

// @f4 0x140f8e9e0
// <lambda_9220d0f50b4ea73abf206c61a7de9c54>::<helper_func_cdecl>   animationobjects.cpp:432
namespace f4m_140f8e9f0 {
class Object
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
    virtual void* unknown0a0();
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
    virtual void unknown168(uint8_t flag);
};

int lambda_9220d0f5(Object* object)
{
    if (object)
    {
        if (object->unknown0a0())
            object->unknown168(1);
    }
    return 0;
}
}   // namespace f4m_140f8e9f0

// @f4 0x140f8ea50
// <lambda_19b3bd4fe9489aa9684c00e286fc3828>::operator()   animationobjects.cpp:614
namespace f4m_140f8ea60 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;
class IAnimationStreamWrite
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38(uint8_t* flag);
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_kHandle(other.m_kHandle) {}

    Handle m_kHandle;
};

class BGSSaveGameBuffer
{
public:
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> aHandle, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
};

struct ExtraAnimData_140f8ea60
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t uiFormID;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSave) const;
};

class BSAnimObject : public IAnimationGraphManagerHolder
{
public:
    void* unk08;
    void* unk10;
    uint32_t unk18;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHandle;
    ExtraAnimData_140f8ea60* pExtra;
};

struct SaveAnimObjectFunctor_140f8ea60
{
    IAnimationStreamWrite* pStream;
    BGSSaveGameBuffer** ppBuffer;

    // src: PC_PDB_2019 0x140f8ea60
    BSContainer::ForEachResult lambda_19b3bd4f_op_call(BSAnimObject* const& aspAnimObject) const;
};

// src: PC_PDB_2019 0x140f8ea60
BSContainer::ForEachResult SaveAnimObjectFunctor_140f8ea60::lambda_19b3bd4f_op_call(BSAnimObject* const& aspAnimObject) const
{
    if (aspAnimObject != 0 && aspAnimObject->pExtra != 0)
    {
        BGSSaveGameBuffer* buffer = *ppBuffer;
        buffer->SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(aspAnimObject->hHandle, 0);
        (*ppBuffer)->SaveFormID(aspAnimObject->pExtra->uiFormID, 0);
        aspAnimObject->SaveAnimationGraphManager(*pStream, true);
    }
    else
    {
        (*ppBuffer)->SaveFormID(0, 0);
        (*ppBuffer)->SaveFormID(0, 0);
        uint8_t flag = 0;
        pStream->vf38(&flag);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f8ea60

// @f4 0x140f8eb40
// <lambda_c40ca313263a302c733f5732ddc62540>::operator()   animationobjects.cpp:655
namespace f4m_140f8eb50 {
// A queued work item with a type code and an optional payload.
struct WorkItem {
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18;
    int typeCode;
    void* payload;
};

// The object that owns the item list and a completion flag.
struct WorkQueue {
    void* owner;
    bool* completed;
    int wantedType;
};

struct WorkBatch {
    WorkItem* item;
};

void IAnimationGraphManagerHolder_LoadAnimationGraphManager(WorkItem* item, void* owner);

// lambda_c40ca313_op_call: dispatch a matching queued item, then report whether the
// queue has not yet been completed.
bool lambda_c40ca313_op_call(WorkQueue* queue, WorkBatch* batch)
{
    WorkItem* item = batch->item;
    if (item != nullptr && item->typeCode == queue->wantedType && item->payload != nullptr) {
        IAnimationGraphManagerHolder_LoadAnimationGraphManager(item, queue->owner);
        *queue->completed = true;
    }
    return *queue->completed == false;
}
}   // namespace f4m_140f8eb50

// @f4 0x140f8eba0
// <lambda_9a5fccf987a8fe6d5c0066c9597b4b2c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f8ebb0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9a5fccf9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8ebb0

// @f4 0x140f8ec20
// <lambda_a47ad428b6fb6d7ed4468685dd7d94e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f8ec30 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a47ad428_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8ec30

// @f4 0x140f8ecb0
// <lambda_9c1a1c02e42c90c268f6c15543e338c8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f8ecc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9c1a1c02_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f8ecc0

// @f4 0x140f8ed00
// <lambda_9c1a1c02e42c90c268f6c15543e338c8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f8ed10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9c1a1c02(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f8ed10

// @f4 0x140f8ed80
// <lambda_5ac8c4ef7feac4551ad0d872213906b7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f8ed90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5ac8c4ef_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f8ed90

// @f4 0x140f8eda0
// <lambda_5ac8c4ef7feac4551ad0d872213906b7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f8edb0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_5ac8c4ef(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f8edb0

// @f4 0x140f8edd0
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<AnimationObject *>   bstarray.inl:629
namespace f4m_140f8ede0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_140f8ede0 {
    void* dispatch;
    uint64_t unk08[2];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_140f8ede0 {
    ReferencedObject_140f8ede0* object;

    explicit ObjectPointer_140f8ede0(ReferencedObject_140f8ede0* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_140f8ede0 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add(ObjectPointerArray_140f8ede0* array, ReferencedObject_140f8ede0* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_140f8ede0));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_140f8ede0*>(array->data) + index) ObjectPointer_140f8ede0(object);
    return index;
}
}   // namespace f4m_140f8ede0

// @f4 0x140f8ee70
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_19b3bd4fe9489aa9684c00e286fc3828> >   bstarray.h:700
namespace f4m_140f8ee80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_19b3bd4f_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_19b3bd4f_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f8ee80

// @f4 0x140f8eee0
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_c40ca313263a302c733f5732ddc62540> >   bstarray.h:700
namespace f4m_140f8eef0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BSFixedString;

class IAnimationGraphManagerHolder {
public:
    bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(const BSFixedString& projectName);
};

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    uint8_t pad00[0x1c];
    uint32_t objectID;
    void* graphSource;
};

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// The functor of the load pass: loads the graph of every object with the given ID that has a source.
struct LoadMatchingGraphs {
    const BSFixedString& projectName;
    bool& loaded;
    uint32_t objectID;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<AnimationObject>& object) const
    {
        AnimationObject* animObject = object.get();
        if (animObject && animObject->objectID == objectID && animObject->graphSource) {
            animObject->IAnimationGraphManagerHolder_LoadAnimationGraphManager(projectName);
            loaded = true;
        }
        return loaded ? BSContainer::kStop : BSContainer::kContinue;
    }
};

class AnimationObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTSmartPointer<AnimationObject> value_type;

    value_type* begin() const { return !size ? 0 : static_cast<value_type*>(data); }
    value_type* end() const { return !size ? 0 : static_cast<value_type*>(data) + size; }

    BSContainer::ForEachResult BSTArray_ForEach_2(const LoadMatchingGraphs& functor) const;
};

// src: PC_PDB_2019 0x140f8eef0
BSContainer::ForEachResult AnimationObjectArray::BSTArray_ForEach_2(const LoadMatchingGraphs& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (value_type* it = begin(), *last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140f8eef0

// @f4 0x140f8ef80
// BGSLoadGameBuffer::LoadFormID<TESObjectANIO>   bgsloadgamebuffer.h:123
namespace f4m_140f8ef90 {
// src: RTTI
class TESObjectANIO : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESObjectANIO; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, TESObjectANIO** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESObjectANIO*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140f8ef90

// @f4 0x140f8eff0
// BSVisit::TraverseScenegraphAVObjects<<lambda_1c70347b64926bd21ea416f72410ead2> >   bsnodevisitation.h:431
namespace f4m_140f8f000 {
struct Node_140f8f000;

class Object_140f8f000 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140f8f000* unk20();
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
    virtual void* unka0();
};

struct Node_140f8f000 {
    uint8_t unk00[0x128];
    Object_140f8f000** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

void ShadowSceneNode_RemoveLight(void* target, void* value);

int BSVisit_TraverseScenegraphAVObjects_2(Object_140f8f000* object, void** visitor)
{
    int result = 0;
    if (object) {
        if (void* target = object->unka0()) {
            void* value = object->unka0();
            void* inner = *visitor;
            void* first = *(void**)inner;
            ShadowSceneNode_RemoveLight(first, value);
        }

        if (Node_140f8f000* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140f8f000* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140f8f000

// @f4 0x140f8f0b0
// BSVisit::TraverseScenegraphAVObjects<<lambda_29f7c1480e19b36bf7bb4c49045b7fe6> >   bsnodevisitation.h:431
namespace f4m_140f8f0c0 {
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

int lambda_29f7c148_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_3(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_29f7c148_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f8f0c0

// @f4 0x140f8f180
// BSVisit::TraverseScenegraphAVObjects<<lambda_9220d0f50b4ea73abf206c61a7de9c54> >   bsnodevisitation.h:431
namespace f4m_140f8f190 {
// Tells the walker whether to keep visiting the scene graph.  src: reasoned
enum BSVisitControl
{
    BSVC_CONTINUE = 0,
    BSVC_STOP = 1
};

class NiAVObject;
class NiNode;
class GraphVisitor;

// The virtual slots of a scene graph object that the walk uses.  src: PDB 1.10.155
struct NiAVObjectVtbl
{
    void* m_pSlotsUpToNode[4];                                            // 000-01F
    NiNode* ( *IsNode_2 )( NiAVObject* apAVObject );                      // 020, the non-const IsNode
    void* m_pSlotsUpToLight[15];                                          // 028-09F
    NiAVObject* ( *IsLight )( NiAVObject* apAVObject );                   // 0A0
    void* m_pSlotsUpToAppCulled[24];                                      // 0A8-167
    void ( *SetAppCulled )( NiAVObject* apAVObject, bool abAppCulled );   // 168
};

// A scene graph object.  src: PDB 1.10.155
class NiAVObject
{
public:
    NiAVObjectVtbl* m_pVtbl;  // 000
};

// The child array of a node, NiTArray<NiAVObject*> without the members the walk skips.  src: F4SE
struct NiChildArray
{
    void* m_pVtbl;               // 00
    NiAVObject** m_ppObjects;    // 08
    uint16_t m_usCapacity;       // 10
    uint16_t m_usEmptyRunStart;  // 12
    uint16_t m_usSize;           // 14
    uint16_t m_usGrowSize;       // 16
};

// A node of the scene graph; only its child array is read here.  src: PDB 1.10.155
class NiNode
{
public:
    uint8_t m_ucPadding[0x120];
    NiChildArray m_kChildren;  // 120
};

// The visitor callbacks the walk runs on every scene graph object.  src: reasoned
class GraphVisitor
{
};

namespace BSVisit
{
// Walks the subtree of apAVObject depth first.  src: PDB 1.10.155
template <class TVisitor>
BSVisitControl TraverseScenegraphAVObjects( NiAVObject* apAVObject, const TVisitor* visitor )
{
    BSVisitControl result = BSVC_CONTINUE;
    if ( apAVObject != nullptr )
    {
        if ( apAVObject->m_pVtbl->IsLight( apAVObject ) != nullptr )
            apAVObject->m_pVtbl->SetAppCulled( apAVObject, true );
        NiNode* node = apAVObject->m_pVtbl->IsNode_2( apAVObject );
        if ( node != nullptr )
        {
            unsigned int count = node->m_kChildren.m_usEmptyRunStart;
            unsigned int index = 0;
            if ( count != 0 )
            {
                size_t offset = 0;
                do
                {
                    if ( result == BSVC_STOP )
                        break;
                    NiAVObject* child = *(NiAVObject**)( (char*)node->m_kChildren.m_ppObjects + offset );
                    result = TraverseScenegraphAVObjects( child, visitor );
                    ++index;
                    offset += sizeof( NiAVObject* );
                } while ( index < count );
            }
        }
    }
    return result;
}

// The instance the animation object loader calls.  src: PDB 1.10.155
template BSVisitControl TraverseScenegraphAVObjects<GraphVisitor>( NiAVObject* apAVObject, const GraphVisitor* visitor );
}  // namespace BSVisit
}   // namespace f4m_140f8f190

// @f4 0x140f8f260
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f8f270 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f8f270

// @f4 0x140f8f320
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f8f330 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class AnimationObject
{
public:
    virtual ~AnimationObject();

    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140f8f330
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_140f8f330

// @f4 0x140f8f430
// NiPointer<QueuedAnimationObject>::operator=   nismartpointer.h:143
namespace f4m_140f8f440 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f8f440

// @f4 0x140f8f470
// NiPointer<QueuedAnimationObject>::operator=   nismartpointer.h:155
namespace f4m_140f8f480 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f8f480

// @f4 0x140f8f560
// BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140f8f570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 24)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f8f570

// @f4 0x140f8f5d0
// AnimationObject::`scalar deleting destructor'
namespace f4m_140f8f5e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AnimationObject;

void AnimationObject_dtor(AnimationObject* object);  // AnimationObject's destructor

// src: RTTI (slot 0 of AnimationObject's vtable, .?AVAnimationObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimationObject* object, unsigned int flags)
{
    AnimationObject_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f8f5e0

// @f4 0x140f8f650
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f8f660 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140f8f660

// @f4 0x140f8f690
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f8f6a0 {
struct RefCounted_140f8f6a0
{
    virtual void Release(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Array_140f8f6a0
{
    RefCounted_140f8f6a0** data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

void BSTArray_Clear(Array_140f8f6a0* array, uint8_t freeMemory)
{
    RefCounted_140f8f6a0** items = array->data;
    if (items != 0)
    {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefCounted_140f8f6a0* item = items[i];
            if (item != 0 && _InterlockedDecrement(&item->refCount) == 0)
                item->Release(1);
        }

        if (freeMemory)
            ((BSTArrayHeapAllocator*)array)->Deallocate();

        array->size = 0;
    }
}
}   // namespace f4m_140f8f6a0

// @f4 0x140f8f710
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f8f720 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct RefArray_140f8f720
{
    RefCountedObject** items;
};

void BSTArray_DestructItems(RefArray_140f8f720* array, uint32_t startIndex, uint32_t count)
{
    RefCountedObject** slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = *slot;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_140f8f720

// @f4 0x140f8f770
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f8f780 {
struct BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f8f780

// @f4 0x140f8f7f0
// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f8f800 {
struct _140f8f800_Ref {
    void* vtbl;
    uint8_t pad08[16];
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _140f8f800_Ptr {
    _140f8f800_Ref* p;
    ~_140f8f800_Ptr() {
        _140f8f800_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _140f8f800_Arr {
    _140f8f800_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _140f8f800_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _140f8f800_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_140f8f800_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_140f8f800

// @f4 0x142ab3740
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab3750 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab3750

// @f4 0x142ab3770
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab3780 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab3780

// @f4 0x142ab3780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab3790 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab3790

// @f4 0x142ab3790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab37a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab37a0

// @f4 0x142ab37a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab37b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab37b0

// @f4 0x142ab37b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab37c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab37c0

// @f4 0x142ab37d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab37e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab37e0

// @f4 0x142ab37f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab3800 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab3800

// @f4 0x142ab3800
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab3810 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab3810

// @f4 0x142ab3820
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab3830 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab3830

// @f4 0x142ab3840
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab3850 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab3850

// @f4 0x142ab3860
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab3870 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab3870

// @f4 0x142ab3880
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab3890 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6764;
extern float DAT_145ad6768;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6764 = fBS2HkScaleSC_f;
    DAT_145ad6768 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab3890

// @f4 0x142ab38b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab38c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6754;
extern float DAT_145ad6758;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6754 = fHk2BSScaleSC;
    DAT_145ad6758 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab38c0

// @f4 0x142be7d90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be7da0 {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    long references;
};

struct ReferenceSlot
{
    RefObject* object;
    uint64_t state;
};

extern ReferenceSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        RefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142be7da0

// @f4 0x142be7df0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be7e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be7e00

// @f4 0x142be7e00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be7e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be7e10

// @f4 0x142be7e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be7e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be7e20
