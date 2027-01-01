#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <utility>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x1424ec590
// MovementControllerAI::UpdateSmallDelta   movementcontrollerai.cpp:281
namespace f4m_1424ec5a0 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A& operator=(const NiPoint3A& other)
    {
        _mm_store_ps(lanes, _mm_load_ps(other.lanes));
        return *this;
    }

private:
    float lanes[4];
};

struct MovementHandlerOutputDataSmallDelta {
    NiPoint3A movementAngles;
    NiPoint3A angularVelocity;
    __declspec(align(16)) float speed;
    __declspec(align(16)) float deltaTime;

    MovementHandlerOutputDataSmallDelta& operator=(const MovementHandlerOutputDataSmallDelta& other)
    {
        movementAngles = other.movementAngles;
        angularVelocity = other.angularVelocity;
        speed = other.speed;
        deltaTime = other.deltaTime;
        return *this;
    }
};

struct MovementTweenerOutputData {
    NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

namespace VelocityObstacle {
class ObstacleMovingSphere;
class ObstaclePolygon;
}

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned Capacity>
class BSTObjectArena {
public:
    ~BSTObjectArena();

private:
    char arenaStorage[0x40];
};

struct MovementUpdateDataSmallDelta {
    explicit MovementUpdateDataSmallDelta(float deltaTime);

    char updateHeader[0x10];
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> movingObstacles;
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> polygonObstacles;
    char handlerData[0x60];
    MovementHandlerOutputDataSmallDelta handlerOutput;
    MovementTweenerOutputData tweenerOutput;
};

class BSFixedString;
struct IMovementControllerRegisterInterface;
struct IMovementInterface;
struct MovementHandlerOutputDataLargeDelta;

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;
    virtual const BSFixedString& GetArbiterName() const;
    virtual uint8_t GetSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& controller);
    virtual void UnregisterFromController(IMovementControllerRegisterInterface& controller);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
};

class MovementPostUpdateArbiter {
public:
    virtual ~MovementPostUpdateArbiter();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return usesLocalStorage ? local : heap; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, unsigned N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<sizeof(T) * N>, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(GetData())[index]; }
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void Reset();
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void RegisterInterface();
    virtual void UnregisterInterface(const BSFixedString&);
    virtual void GetMovementState();
    virtual void Update();
    virtual void UpdateSmallDelta(float deltaTime, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);
    virtual void UpdateLargeDelta(float deltaTime, MovementHandlerOutputDataLargeDelta& output);
    virtual void BeginUpdate();
    virtual void EndUpdate();

private:
    class ActiveArbiterSmartPtr {
    public:
        MovementArbiter* Get() const { return reinterpret_cast<MovementArbiter*>(pointerAndActive & ~uintptr_t(1)); }
        bool IsActive() const { return (pointerAndActive & 1) != 0; }

    private:
        uintptr_t pointerAndActive;
    };

    uint32_t refCount;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> arbiters;
    char controllerData[0xe8];
    MovementPostUpdateArbiter* postUpdateArbiter;
};

// src: PC_PDB_2019 0x1424ec5a0
void MovementControllerAI::UpdateSmallDelta(float deltaTime, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                            MovementTweenerOutputData& tweenerOutput)
{
    BeginUpdate();
    MovementUpdateDataSmallDelta update(deltaTime);
    for (uint32_t index = 0; index < arbiters.GetSize(); ++index) {
        MovementArbiter* arbiter = arbiters[index].Get();
        if (arbiters[index].IsActive())
            arbiter->UpdateSmallDelta(update);
    }
    if (postUpdateArbiter)
        postUpdateArbiter->UpdateSmallDelta(update);

    handlerOutput = update.handlerOutput;
    tweenerOutput = update.tweenerOutput;
    EndUpdate();
}
}   // namespace f4m_1424ec5a0

// @f4 0x1424ec710
// MovementControllerAI::UpdateLargeDelta   movementcontrollerai.cpp:321
namespace f4m_1424ec720 {
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* text;
};

// The shared bases do not yet declare their constructors or destructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void Swap(BSTArray& other)
    {
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
    }

private:
    void DestructItems(uint32_t index, uint32_t count)
    {
        if (count) {
            T* item = static_cast<T*>(data) + index;
            size_t remaining = count;
            do {
                item->~T();
                ++item;
            } while (--remaining);
        }
    }
};

struct MovementVector4 {
    explicit MovementVector4(float delta) : time(delta), x(0.0f), y(0.0f), z(0.0f) {}

    float time;
    float x, y, z;
};

struct MovementHandlerOutputDataLargeDelta {
    BSTArray<BSFixedString> events;
};

struct MovementUpdateDataLargeDelta {
    explicit MovementUpdateDataLargeDelta(float delta)
        : deltaTime(delta), stepCount(1), stepDeltaTime(delta), movement(delta)
    {
    }

    float deltaTime;
    uint32_t stepCount;
    float stepDeltaTime;
    MovementVector4 movement;
    MovementHandlerOutputDataLargeDelta output;
};

struct MovementUpdateDataSmallDelta;
struct IMovementControllerRegisterInterface;
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;
    virtual const BSFixedString& GetArbiterName() const;
    virtual uint8_t GetSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& controller);
    virtual void UnregisterFromController(IMovementControllerRegisterInterface& controller);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta& update);
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return usesLocalStorage ? local : heap; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, unsigned N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<sizeof(T) * N>, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(GetData())[index]; }
};

class MovementControllerAI {
public:
    virtual void UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& output);

private:
    class ActiveArbiterSmartPtr {
    public:
        bool IsActive() const { return (pointerAndActive & 1) != 0; }
        MovementArbiter* operator->() const
        {
            return reinterpret_cast<MovementArbiter*>(pointerAndActive & ~uintptr_t(1));
        }

    private:
        uintptr_t pointerAndActive;
    };

    uint32_t refCount;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> arbiters;
};

// src: PC_PDB_2019 0x1424ec720
void MovementControllerAI::UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& output)
{
    MovementUpdateDataLargeDelta update(delta);
    for (uint32_t index = 0; index < arbiters.GetSize(); ++index) {
        if (arbiters[index].IsActive())
            arbiters[index]->UpdateLargeDelta(update);
    }
    update.output.events.Swap(output.events);
}
}   // namespace f4m_1424ec720

// @f4 0x1424ec850
// MovementControllerAI::RegisterInterface   movementcontrollerai.cpp:200
namespace f4m_1424ec860 {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
bool BSTArray_Add(void* table, void* key, void* value);

struct LockGuard_1424ec860 {
    LockGuard_1424ec860(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~LockGuard_1424ec860()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Node_1424ec860 {
    char unk000[0x48];
    char table[0xc0];
    char unk108[0x08];
};

bool MovementControllerAI_RegisterInterface(Node_1424ec860* self, void* key, void* value)
{
    LockGuard_1424ec860 guard(&self->unk108);
    BSTArray_Add(&self->table, key, value);
    return true;
}
}   // namespace f4m_1424ec860

// @f4 0x1424eca40
// MovementControllerAI::UnregisterInterface   movementcontrollerai.cpp:245
namespace f4m_1424eca50 {
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

// A pooled string handle: equal strings share one entry.
struct Object_1424eca50 {
    void* pData;
};

// One registered interface: its type name and the interface.
struct InterfaceEntry_1424eca50 {
    Object_1424eca50 type;
    void* pInterface;
};

// The interface list: a small array whose high capacity bit marks the inline buffer in use.
struct InterfaceArray_1424eca50 {
    uint32_t capacity;
    uint32_t pad04;
    union {
        InterfaceEntry_1424eca50* heap;
        InterfaceEntry_1424eca50 local[11];
    };
    uint32_t size;
};

void BSTArray_Remove(InterfaceArray_1424eca50* array, uint32_t index, uint32_t count);

// Holds a read-write lock for writing while in scope.
struct WriteLockGuard_1424eca50 {
    explicit WriteLockGuard_1424eca50(void* lock) : pLock(lock) { BSReadWriteLock_LockForWrite(pLock); }
    ~WriteLockGuard_1424eca50() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
    void* pLock;
};

// The movement controller's interface registry.
struct MovementController_1424eca50 {
    void MovementControllerAI_UnregisterInterface(const Object_1424eca50& arInterfaceType);

    uint8_t pad00[0x48];
    InterfaceArray_1424eca50 Interfaces;
    uint8_t InterfacesLock[8];
};

// src: PC_PDB_2019 0x1424eca50
// Removes the interface registered under the given type name.
void MovementController_1424eca50::MovementControllerAI_UnregisterInterface(const Object_1424eca50& arInterfaceType)
{
    WriteLockGuard_1424eca50 guard(InterfacesLock);
    InterfaceArray_1424eca50& interfaces = Interfaces;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < interfaces.size && index == 0xFFFFFFFF; ++i) {
        InterfaceEntry_1424eca50* items = (interfaces.capacity & 0x80000000) ? interfaces.local : interfaces.heap;
        if (arInterfaceType.pData == items[i].type.pData) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        BSTArray_Remove(&interfaces, index, 1);
    }
}
}   // namespace f4m_1424eca50

// @f4 0x1424ef450
// BSTArray<MovementControllerAI::ActiveAgentSmartPtr,BSTSmallArrayHeapAllocator<8> >::Add<BSTSmartPointer<MovementAgent,BSTSmartPointerIntrusiveRefCount>,bool>   bstarray.inl:641
namespace f4m_1424ef460 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown1424ef460Object {
public:
    virtual ~Unknown1424ef460Object();

    uint32_t refCount;
};

// Holds a reference to an Unknown1424ef460Object.
class Unknown1424ef460Ref {
public:
    Unknown1424ef460Ref(const Unknown1424ef460Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown1424ef460Ref()
    {
        Unknown1424ef460Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }

    Unknown1424ef460Object* object;
};

// An item of the array: a held object whose pointer carries a flag in its lowest bit.
struct Unknown1424ef460Item {
    Unknown1424ef460Item(const Unknown1424ef460Ref& ref, bool flag) : ref(ref)
    {
        Bits() &= ~static_cast<uintptr_t>(1);
        Bits() |= static_cast<uintptr_t>(flag);
    }

    uintptr_t& Bits() { return *reinterpret_cast<uintptr_t*>(&ref.object); }

    Unknown1424ef460Ref ref;
};

// The allocator of a BSTSmallArray with room for one item in place: the top bit of the capacity word says the item
// is in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown1424ef460Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData;
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>, its vtable set by hand.
struct Unknown1424ef460Functor {
    const void* const* vtable;
    Unknown1424ef460Allocator* allocator;
};

inline void Unknown1424ef460Construct(Unknown1424ef460Item* item, Unknown1424ef460Ref ref, bool flag)
{
    new (item) Unknown1424ef460Item(ref, flag);
}

// A BSTSmallArray of flagged references.
class Unknown1424ef460 {
public:
    Unknown1424ef460Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown1424ef460Item*>(items);
    }
    Unknown1424ef460Item& operator[](uint32_t index) { return Data()[index]; }

    uint32_t BSTArray_Add_2(Unknown1424ef460Ref ref, bool flag);

    Unknown1424ef460Allocator allocator;
    BSTArrayBase base;
};

// Adds a flagged reference at the end; returns its index.
uint32_t Unknown1424ef460::BSTArray_Add_2(Unknown1424ef460Ref ref, bool flag)
{
    Unknown1424ef460Functor functor;
    functor.vtable = DAT_142c4b9d0;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 8);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        Unknown1424ef460Construct(&(*this)[index], ref, flag);
    }
    return index;
}
}   // namespace f4m_1424ef460

// @f4 0x1424ef540
// BSTArray<MovementControllerAI::ActiveArbiterSmartPtr,BSTSmallArrayHeapAllocator<16> >::Add<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>,bool>   bstarray.inl:641
namespace f4m_1424ef550 {
// src: PC_PDB_2019 0x1424ef550

class MovementArbiter;
struct BSTSmartPointerIntrusiveRefCount {};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
    public:
        unsigned __int64 m_value;
    };
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : pPtr(o.pPtr) {
        if (pPtr) _InterlockedIncrement(&((RefCountedBase*)pPtr)->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

template <unsigned int NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };
    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

extern "C" { extern char DAT_142c496c8[]; }

// src: PC_PDB_2019 0x1424ef550
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(
        (BSTSmallArrayHeapAllocator<16>*)this);
    uint32_t index = ((BSTArrayBase*)((char*)this + 24))->AddUninitialized(
        functor, ((BSTSmallArrayHeapAllocator<16>*)this)->capacity & 0x7fffffffu, 8);
    *(void**)&functor = (void*)DAT_142c496c8;
    if (index != (uint32_t)-1) {
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> value(aP0);
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>* pv = &value;
        MovementControllerAI::ActiveArbiterSmartPtr* item =
            (MovementControllerAI::ActiveArbiterSmartPtr*)((BSTSmallArrayHeapAllocator<16>*)this)->Data() + index;
        if (item) {
            item->m_value = (unsigned __int64)pv->pPtr;
            if (pv->pPtr) _InterlockedIncrement(&((RefCountedBase*)pv->pPtr)->refCount);
            item->m_value &= ~1ull;
            item->m_value |= (unsigned char)aP1;
        }
    }
    return index;
}

template uint32_t BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> >::Add<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool);
}   // namespace f4m_1424ef550

// @f4 0x1424f1850
// MovementControllerAI::KillAgentFunctor::operator()   movementcontrollerai.cpp:746
namespace f4m_1424f1860 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T *GetData() const { return static_cast<const T *>(data); }
  const T &operator[](unsigned int aiIndex) const { return GetData()[aiIndex]; }
};

class MovementArbiter {
public:
  virtual ~MovementArbiter();
  virtual void *GetArbiterType();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void DetachAgent(class BSTSmartPointerMovementAgent &arAgent);
  long refCount;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void *CanDetach(void *apArbiterType);
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void Kill0();
  virtual void Kill1();
  virtual void Kill2();
  long refCount;
};

class BSTSmartPointerMovementAgent {
public:
  MovementAgent *pObject;
  explicit BSTSmartPointerMovementAgent(MovementAgent *apObject) : pObject(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  ~BSTSmartPointerMovementAgent() {
    MovementAgent *pagent = pObject;
    if (pagent && _InterlockedDecrement(&pagent->refCount) == 0)
      delete pagent;
  }
  operator MovementAgent *() const { return pObject; }
  MovementAgent *operator->() const { return pObject; }
};

// @f4-second-body 0x1424f3200
unsigned int TupleFirstIndexMapping(const BSTTuple<unsigned int, unsigned int> &arTuple) {
  return arTuple.first;
}

class MovementControllerAI {
public:
  class ActiveAgentSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementAgent *Get() const { return reinterpret_cast<MovementAgent *>(taggedPointer & ~uintptr_t(1)); }
    MovementAgent *operator->() const { return Get(); }
    void ClearFlag() { taggedPointer &= ~uintptr_t(1); }
  };
  class ActiveArbiterSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementArbiter *Get() const { return reinterpret_cast<MovementArbiter *>(taggedPointer & ~uintptr_t(1)); }
  };

  struct SmallArbiterArray {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
      void *heap;
      ActiveArbiterSmartPtr local[2];
    };
    unsigned int size;
    const ActiveArbiterSmartPtr &operator[](unsigned int aiIndex) const {
      const ActiveArbiterSmartPtr *pitems = uiUsingInternalBuffer ? local : static_cast<const ActiveArbiterSmartPtr *>(heap);
      return pitems[aiIndex];
    }
  };

  struct KillAgentFunctor {
    struct DetachAgentFromArbiter {
      BSTSmartPointerMovementAgent spAgent;
      explicit DetachAgentFromArbiter(MovementAgent *apAgent) : spAgent(apAgent) {}
      BSContainer::ForEachResult operator()(MovementArbiter *apArbiter) {
        if (spAgent->CanDetach(apArbiter->GetArbiterType()))
          apArbiter->DetachAgent(spAgent);
        return BSContainer::kContinue;
      }
    };
    MovementControllerAI &rMovementController;
    const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &rArbitersActiveInDescription;
    BSContainer::ForEachResult operator()(ActiveAgentSmartPtr &arAgent);
  };

  // src: PC_PDB_2019 0x1424f0130
  template <class MappingFunctorT, class ModifyFunctorT, class MappingElemT>
  bool ForEachArbiterMapping(
      MappingFunctorT &arMappingFunctor,
      ModifyFunctorT &arModifyFunctor,
      const BSScrapArray<MappingElemT> &arMappingArray) {
    for (unsigned int i = 0; i < arMappingArray.size; ++i) {
      unsigned int uiIndex = arMappingFunctor(arMappingArray.GetData()[i]);
      if (arModifyFunctor(spArbitersA[uiIndex].Get()) == BSContainer::kStop)
        return false;
    }
    return true;
  }

  void *vtbl;
  char pad8[0x10 - 8];
  SmallArbiterArray spArbitersA;
};

// src: PC_PDB_2019 0x1424f1860
BSContainer::ForEachResult MovementControllerAI::KillAgentFunctor::operator()(ActiveAgentSmartPtr &arAgent) {
  DetachAgentFromArbiter detachAgent(arAgent.Get());
  rMovementController.ForEachArbiterMapping(TupleFirstIndexMapping, detachAgent, rArbitersActiveInDescription);
  arAgent.ClearFlag();
  arAgent->Kill0();
  arAgent->Kill1();
  arAgent->Kill2();
  return BSContainer::kContinue;
}
}   // namespace f4m_1424f1860
