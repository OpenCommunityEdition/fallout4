#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14203b830
// Scaleform::Ptr<Scaleform::Waitable::HandlerArray>::operator=   sf_refcount.h:455
namespace f4m_14203b840 {
namespace Scaleform {

struct AllocInfo;
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, void* sysAlloc);
    virtual void DestroyArena(uint64_t arena);
    virtual bool ArenaIsEmpty(uint64_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(uint64_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Lock {
public:
    ~Lock();
    char cs[40];
};

struct HandlerStruct { void* Handler; void* pUserData; };

struct HandlerArrayData {
    ~HandlerArrayData() { if (Data) Scaleform_Memory_pGlobalHeap->Free(Data); }
    HandlerStruct* Data;
    uint64_t Size;
    uint64_t Policy;
};

class Waitable {
public:
    struct HandlerArray {
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release() { if (_InterlockedDecrement(&RefCount) == 0) delete this; }

        volatile long RefCount;
        HandlerArrayData Handlers;
        Lock HandlersLock;
    };
};

template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* pObject;
};

// src: PC_PDB_2019 0x14203b840
template class Ptr<Waitable::HandlerArray>;

}
}   // namespace f4m_14203b840

// @f4 0x14203ba50
// Scaleform::Semaphore::operator+=   sf_threads.cpp:795
namespace f4m_14203ba60 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();
    char data[0x28];

    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay);
    char data[8];
};

class Semaphore
{
public:
    virtual ~Semaphore();
    int operator+=(int count);

    char pad08[0x18];
    int MaxValue;
    volatile int Value;
    Mutex ValueMutex;
    WaitCondition ValueWaitCondition;
};

// src: PC_PDB_2019 0x14203ba60
int Semaphore::operator+=(int count)
{
    Mutex::Locker lock(&ValueMutex);
    while (Value + count > MaxValue)
        ValueWaitCondition.Wait(&ValueMutex, 0xFFFFFFFF);
    Value += count;
    return Value;
}

}
}   // namespace f4m_14203ba60

// @f4 0x14203c460
// Scaleform::AcquireInterface_MultipleWaitHandler   sf_threads.cpp:329
namespace f4m_14203c470 {
// The engine heap (Scaleform::Memory::pGlobalHeap); its Free() is vtable slot 12 (offset 0x60).
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

struct GlobalHeap {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Free(void* block) {}
};

namespace Scaleform {

// Smart pointer that keeps a reference on the object it holds.  // src: PDB 1.10.155 Scaleform::Ptr
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(T* pobj) : pObject(pobj) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(T* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; return *this; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    T* pObject;
};

// Two-stage resource acquisition interface.  // src: PDB 1.10.155
class AcquireInterface {
public:
    virtual ~AcquireInterface() { }
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// Platform critical section.  // src: PDB 1.10.155
class Lock {
public:
    ~Lock();
private:
    unsigned __int64 criticalSection[0x05];
};

// Mutex of a waitable object.  // src: PDB 1.10.155
class Mutex {
public:
    void DoLock();
    void Unlock();
private:
    unsigned __int64 impl[0x05];
};

// Condition variable of a waitable object.  // src: PDB 1.10.155
class WaitCondition {
public:
    void NotifyAll();
private:
    unsigned __int64 impl[0x01];
};

// Base of an object other threads wait on.  // src: PDB 1.10.155
class Waitable {
public:
    struct HandlerStruct {
        void* pHandler;
        void* pUserData;
    };

    // Ref-counted list of wait handlers; outlives the waitable object.
    // src: PDB 1.10.155 Scaleform::Waitable::HandlerArray
    struct HandlerArray {
        volatile long RefCount;      // 0x00
        HandlerStruct* pHandlerList; // 0x08
        unsigned __int64 Size;       // 0x10
        unsigned __int64 Capacity;   // 0x18
        Lock HandlersLock;           // 0x20

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void CallWaitHandlers();

        // Drops a reference; the last one destroys the list and frees it.
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                this->~HandlerArray();
                if (pHandlerList != 0)
                    ((GlobalHeap*)Scaleform_Memory_pGlobalHeap)->Free(pHandlerList);
                ((GlobalHeap*)Scaleform_Memory_pGlobalHeap)->Free(this);
            }
        }
    };

    // Handle used to reach the handlers once the object may already be gone.
    class CallableHandlers {
        friend class Waitable;
        Ptr<HandlerArray> pArray;
    public:
        CallableHandlers() { }
        void CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };
public:
    virtual ~Waitable();
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
    void CallWaitHandlers();
    void GetCallableHandlers(CallableHandlers* ph) { if (pHandlers) ph->pArray = pHandlers; }
private:
    volatile long RefCount;       // 0x08
    unsigned char pad0C[0x04];    // 0x0C
    HandlerArray* pHandlers;      // 0x10
};

// Event whose wait state lasts until the next waiter is released.  // src: PDB 1.10.155
class Event : public Waitable, public AcquireInterface {
    volatile bool State;              // 0x20
    volatile bool Temporary;          // 0x21
    Mutex StateMutex;                 // 0x28
    WaitCondition StateWaitCondition; // 0x50
public:
    // Sets the event for one release and wakes the waiting threads.
    void PulseEvent()
    {
        StateMutex.DoLock();
        State = 1;
        Temporary = 1;
        StateWaitCondition.NotifyAll();

        // Must AddRef the handlers before unlocking.
        CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        StateMutex.Unlock();
        handlers.CallWaitHandlers();
    }
};

// Work item a multi-object wait runs from.  // src: PDB 1.10.155 SF_Threads.cpp
struct AcquireInterface_AcquireDesc {
    Waitable** pWaitList;            // 0x00
    unsigned WaitCount;              // 0x08
    unsigned char pad0C[0x04];       // 0x0C
    Event* pEvent;                   // 0x10
    AcquireInterface** pAcquireList; // 0x18
};

// Wakes the waiters of a multi-object wait once every object can be acquired.
// src: PC_PDB_2019 0x14203c470
void AcquireInterface_MultipleWaitHandler(void* pdata)
{
    AcquireInterface_AcquireDesc* pdesc = (AcquireInterface_AcquireDesc*)pdata;

    // If at least a single object cannot be acquired, fail
    for (unsigned i = 0; i < pdesc->WaitCount; i++)
        if (!pdesc->pAcquireList[i]->CanAcquire())
            return;
    // All resources can be acquired, signal the event
    pdesc->pEvent->PulseEvent();
}

}
}   // namespace f4m_14203c470

// @f4 0x14203d160
// Scaleform::Waitable::AddWaitHandler   sf_threads.cpp:47
namespace f4m_14203d170 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; uint64_t SpinCount; };
}
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Scaleform::_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Scaleform::_RTL_CRITICAL_SECTION* cs);
namespace Scaleform {
class Mutex {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    _RTL_CRITICAL_SECTION cs;
};
class Waitable {
public:
    typedef void (*WaitHandler)(void* pdata);
    class HandlerStruct {
    public:
        HandlerStruct(WaitHandler h, void* pd) : Handler(h), pUserData(pd) {}
        HandlerStruct(const HandlerStruct& o) : Handler(o.Handler), pUserData(o.pUserData) {}
        WaitHandler Handler;
        void* pUserData;
    };
    struct HandlerArray {
        int RefCount;   // 00
        ArrayData<HandlerStruct, AllocatorGH<HandlerStruct, 2>, ArrayConstPolicy<0, 16, true> > Handlers;   // 08
        Mutex HandlersLock;   // 20
    };
    bool AddWaitHandler(WaitHandler handler, void* pdata);
    uint64_t unk00;
    uint64_t unk08;
    HandlerArray* pHandlers;   // 10
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x14203d170
bool Waitable::AddWaitHandler(WaitHandler handler, void* pdata) {
    if (!pHandlers)
        return false;
    Mutex::Locker lock(&pHandlers->HandlersLock);
    pHandlers->Handlers.PushBack(HandlerStruct(handler, pdata));
    return true;
}
}   // namespace f4m_14203d170

// @f4 0x14203dac0
// Scaleform::Semaphore::ReleaseSemaphore   sf_threads.cpp:736
namespace f4m_14203dad0 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Lock
    {
    public:
        ~Lock();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class WaitCondition
    {
    public:
        void Notify();
        void NotifyAll();

        void* unk00;
    };

    // Q14: Ptr's members are __forceinline, as Scaleform's SF_INLINE is in its MSVC release builds; operator= must
    // inline into ReleaseSemaphore for the game's bytes.
    template <class C>
    class Ptr
    {
    protected:
        C* pObject;

    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline const Ptr<C>& operator=(C* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        __forceinline operator C*() const { return pObject; }
        __forceinline C* operator->() const { return pObject; }
    };

    // The handler list's storage (an ArrayLH of handler records in the SDK).
    struct HandlerStorage
    {
        void* Data;       // 00
        size_t Size;      // 08
        size_t Capacity;  // 10

        ~HandlerStorage()
        {
            if (Data)
                Scaleform_Memory_pGlobalHeap->Free(Data);
        }
    };

    class Waitable
    {
    public:
        struct HandlerArray
        {
            volatile long RefCount;  // 00
            HandlerStorage Handlers; // 08
            Lock HandlersLock;       // 20

            void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

            void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
            void Release()
            {
                if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
                    delete this;
            }

            void CallWaitHandlers();
        };

        class CallableHandlers
        {
            friend class Waitable;
            Ptr<HandlerArray> pArray;

        public:
            void CallWaitHandlers()
            {
                if (pArray)
                    pArray->CallWaitHandlers();
            }
        };

        virtual ~Waitable();

        void GetCallableHandlers(CallableHandlers* ph)
        {
            if (pHandlers)
                ph->pArray = pHandlers;
        }

        volatile long RefCount;   // 08
        HandlerArray* pHandlers;  // 10
    };

    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
    };

    class Semaphore : public Waitable, public AcquireInterface
    {
    public:
        bool ReleaseSemaphore(int count);

        int MaxValue;                      // 20
        volatile int Value;                // 24
        Mutex ValueMutex;                  // 28
        WaitCondition ValueWaitCondition;  // 50
    };

    // src: PC_PDB_2019 0x14203dad0
    bool Semaphore::ReleaseSemaphore(int count)
    {
        if (count == 0)
            return true;

        ValueMutex.DoLock();

        if ((Value - count) >= 0)
            Value -= count;
        else
            Value = 0;

        if (count == 1)
            ValueWaitCondition.Notify();
        else
            ValueWaitCondition.NotifyAll();

        CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        ValueMutex.Unlock();

        handlers.CallWaitHandlers();
        return true;
    }
}
}   // namespace f4m_14203dad0

// @f4 0x14203dbf0
// Scaleform::AcquireInterface_AcquireDesc::RemoveHandlers   sf_threads.cpp:321
namespace f4m_14203dc00 {
// f4_common.h pulls <string.h>, which declares memmove as an import thunk; the
// game links the CRT into the image, so memmove is a direct call here and the
// routine is declared by hand instead.

extern "C" void*    memmove(void* dest, const void* src, size_t count);

// The Windows SDK headers are not available here, so the kernel32 entry points
// used by the Scaleform lock are declared by hand.
struct CRITICAL_SECTION
{
    void*   DebugBody;
    long    LockCount;
    long    RecursionCount;
    void*   OwningThread;
    void*   LockingThread;
    void*   LockEvent;
};

extern "C"
{
__declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
}

namespace Scaleform
{

typedef uintptr_t UPInt;

// The heap interface as the game build lays it out: the free entry of the
// vtable sits at offset 0x60.
class MemoryHeap
{
public:
    virtual         ~MemoryHeap();

    virtual void    CreateArena(unsigned arena, void* sysAlloc);
    virtual void    DestroyArena(unsigned arena);
    virtual bool    ArenaIsEmpty(unsigned arena);

    virtual MemoryHeap* CreateHeap(const char* name);

    virtual void    SetLimitHandler(void* handler);
    virtual void    SetLimit(UPInt newLimit);

    virtual void    AddRef();
    virtual void    Release();

    virtual void*   Alloc(UPInt size, const void* info);
    virtual void*   Alloc(UPInt size, UPInt align, const void* info);
    virtual void*   Realloc(void* oldPtr, UPInt newSize);
    virtual void    Free(void* ptr);
};

// The global heap the allocation macros go through; unnamed in the symbol map.
extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Lock is the simplest mutual-exclusion lock; unlike Mutex it cannot be waited on.
class Lock
{
    CRITICAL_SECTION cs;

public:
    Lock(unsigned spinCount = 0);
    ~Lock();

    // Locking functions.
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    // Locker class, used for automatic locking
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

class Event;
class AcquireInterface;

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // A registered wait handler and the object waiting on it.
    class HandlerStruct
    {
    public:
        WaitHandler Handler;
        void*       pUserData;

        // Default constructor - only used in garray.
        HandlerStruct()
        {
            Handler   = 0;
            pUserData = 0;
        }
        HandlerStruct(WaitHandler h, void* pd)
        {
            Handler   = h;
            pUserData = pd;
        }

        bool operator == (const HandlerStruct &src) const
        {
            return (Handler == src.Handler) && (pUserData == src.pUserData);
        }
    };

    // The handler buffer keeps its capacity separately, and this array policy
    // never shrinks on its own.
    struct HandlerArrayType
    {
        HandlerStruct*  Data;
        UPInt           Size;
        UPInt           Capacity;

        UPInt GetSize() const                 { return Size; }
        HandlerStruct& operator [] (UPInt i)  { return Data[i]; }

        // Make the buffer hold newCapacity elements. The array policy never
        // shrinks, so a buffer that is already large enough is kept as it is;
        // growing rounds the capacity up to the policy granularity of 16.
        void Reserve(UPInt newCapacity)
        {
            if (newCapacity < Capacity)
                return;

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Scaleform_Memory_pGlobalHeap->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            else
            {
                newCapacity = (newCapacity + 15) / 16 * 16;
                if (Data)
                    Data = (HandlerStruct*)Scaleform_Memory_pGlobalHeap->Realloc(Data,
                                                    sizeof(HandlerStruct) * newCapacity);
                else
                    Data = (HandlerStruct*)Scaleform_Memory_pGlobalHeap->Alloc(
                                                    sizeof(HandlerStruct) * newCapacity, 0);
                Capacity = newCapacity;
            }
        }

        // Growing or dropping elements goes through Reserve; the size is only
        // written once the buffer is in its final state.
        void Resize(UPInt newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Capacity >> 1))
                    Reserve(newSize);
            }
            else if (newSize > Capacity)
            {
                Reserve(newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        void Clear() { Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Size == 1)
            {
                Clear();
            }
            else
            {
                memmove(Data + index, Data + index + 1,
                        sizeof(HandlerStruct) * (Size - index - 1));
                Size--;
            }
        }
    };

    // Handler array and lock are allocated in a separate ref-counted object.
    struct HandlerArray
    {
        int             RefCount;
        HandlerArrayType Handlers;
        Lock             HandlersLock;
    };

    // Handler array, only allocated if multiWait was requested.
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    // Register a handler to be notified when the wait is finished.
    bool RemoveWaitHandler(WaitHandler handler, void* pdata)
    {
        if (!pHandlers)
            return 0;

        HandlerStruct   hs(handler, pdata);
        bool            result = 0;
        Lock::Locker    lock(&pHandlers->HandlersLock);

        // Find and erase the element
        for (unsigned i = 0; i < pHandlers->Handlers.GetSize(); i++)
            if (pHandlers->Handlers[i] == hs)
            {
                pHandlers->Handlers.RemoveAt(i);
                result = 1;
                break;
            }
        return result;
    }
};

// Structure that describes a multi-object acquire, used to install the
// handlers of a wait on every object involved.
struct AcquireInterface_AcquireDesc
{
    Waitable**          pWaitList;
    unsigned            WaitCount;
    Event*              pEvent;
    AcquireInterface**  pAcquireList;

    bool    AddHandlers(Waitable::WaitHandler handler);
    void    RemoveHandlers(Waitable::WaitHandler handler);
};

// src: PC_PDB_2019 0x14203dc00
void    AcquireInterface_AcquireDesc::RemoveHandlers(Waitable::WaitHandler handler)
{
    // Remove handlers from all waitable objects
    for (unsigned i = 0; i < WaitCount; i++)
        pWaitList[i]->RemoveWaitHandler(handler, this);
}

}
}   // namespace f4m_14203dc00

// @f4 0x14203e0c0
// Scaleform::Semaphore::TryAcquire   sf_threads.cpp:826
namespace f4m_14203e0d0 {
namespace Scaleform
{

// Wait never returns for this delay value.
const unsigned SF_WAIT_INFINITE = 0xffffffff;

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// Millisecond clock, used to bound a timed wait.
class Timer
{
public:
    static unsigned GetTicksMs();
};

class MutexImpl;

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitConditionImpl;

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    // Wait on a condition: returns 1 if the condition was signaled
    bool Wait(Mutex* pmutex, unsigned delay = SF_WAIT_INFINITE);
    void Notify();
    void NotifyAll();
};

// A semaphore can be acquired by more than one thread at a time.
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    // Semaphore value, its mutex and the wait condition
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;

public:
    // Constructor/destructor
    Semaphore(int maxValue = 1, bool multiWait = 0);
    ~Semaphore();

    // Get current value and max
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const;

    // Obtains multiple value of a semaphore.
    // Returns 0 if query failed (count > max value error or timeout)
    // Delay is specified in milliseconds (1/1000 of a second).
    bool ObtainSemaphore(int count = 1, unsigned delay = SF_WAIT_INFINITE)
    {
        if (count > MaxValue)
            return 0;

        Mutex::Locker  lock(&ValueMutex);

        // If value in range, done
        if ((Value + count) <= MaxValue)
        {
            Value += count;
            return 1;
        }

        // If delay == 0, return immediately
        if (delay == 0)
            return 0;

        // If infinite wait, special loop
        if (delay == SF_WAIT_INFINITE)
        {
            while ((Value + count) > MaxValue)
                ValueWaitCondition.Wait(&ValueMutex);
            Value += count;
            return 1;
        }

        // More complicated version of wait needs to take time into account
        unsigned    adjustedDelay = delay;
        unsigned    dt = Timer::GetTicksMs();

        while(ValueWaitCondition.Wait(&ValueMutex, adjustedDelay))
        {
            // If value in range, done
            if ((Value + count) <= MaxValue)
            {
                Value += count;
                return 1;
            }

            unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
            // If time has passed, fail
            if (delta >= delay)
                break;
            adjustedDelay = delay - delta;
        }

        // Time-out occurred
        return 0;
    }

    // Release semaphore values
    // Returns success code
    bool ReleaseSemaphore(int count = 1);

    // Waitable implementation
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e0d0
bool Semaphore::TryAcquire()
{
    return ObtainSemaphore(1, 0);
}

}
}   // namespace f4m_14203e0d0

// @f4 0x14203e310
// Scaleform::Event::Wait   sf_threads.cpp:541
namespace f4m_14203e320 {
namespace Scaleform {

class Mutex {
public:
    char pad00[0x28];
    void DoLock();
    void Unlock();

    struct Locker {
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition {
public:
    bool Wait(Mutex* pmutex, unsigned int delay);
};

class Event_14203e320 {
public:
    char pad00[0x20];
    volatile bool State; // +0x20
    volatile bool Temporary; // +0x21
    char pad22[6];
    Mutex StateMutex; // +0x28
    WaitCondition StateWaitCondition; // +0x50

    bool Wait_14203e320(unsigned int delay);
};

bool Event_14203e320::Wait_14203e320(unsigned int delay) {
    Mutex::Locker lock(&StateMutex);
    if (delay != 0) {
        if (delay != 0xFFFFFFFFu) {
            if (!State) {
                StateWaitCondition.Wait(&StateMutex, delay);
            }
        } else {
            while (!State) {
                StateWaitCondition.Wait(&StateMutex, 0xFFFFFFFFu);
            }
        }
    }
    bool s = State;
    if (Temporary) {
        Temporary = false;
        State = false;
    }
    return s;
}

}
}   // namespace f4m_14203e320

