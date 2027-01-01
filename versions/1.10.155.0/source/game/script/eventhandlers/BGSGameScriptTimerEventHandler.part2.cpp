#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <functional>

// @f4 0x14146d290
// GameScript::TimerEventHandler::LoadGame   bgsgamescripttimereventhandler.cpp:444
namespace f4m_14146d2a0 {
extern __declspec(thread) unsigned int etMemContextS;

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class GreaterThanOperator {
};

class BSTDefaultBinaryHeap {
};

template <class T, class Compare, class Heap>
class BSTPriorityQueue {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t unk10;
};

class GameVM {
public:
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMMenuModeTime() const;
    unsigned int GetCurrentVMGameTime() const;
};

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace GameScript {
namespace Internal {
class ScriptTimer;
}

// Q14: the timer lock is taken the way the game's code has it here, written out (the shared header's Lock is a call)
inline void LockTimers(BSSpinLock& lock)
{
    DWORD id = GetCurrentThreadId();
    if (lock.owningThread == id) {
        InterlockedIncrement(&lock.lockCount);
    } else {
        uint32_t spins = 0;
        while (InterlockedCompareExchange(&lock.lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = id;
        _mm_mfence();
    }
}

class TimerEventHandler {
public:
    struct WaitingTimer {
        uint64_t unk00;
        uint64_t unk08;
    };
    struct ScriptTimerCompare {
    };
    typedef BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitQueue;
    typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueueType;

    bool LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);

private:
    bool LoadWaitingTimer(const BSStorage& aStorage, unsigned int auiCurrentTime, unsigned int auiMaxTime, WaitQueue& arQueue);
    bool LoadTimer(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, unsigned int auiCurrentTime, unsigned int auiMaxTime, TimerQueueType& arQueue, bool& arDataValid);

public:
    void* unk00;
    uint64_t unk08;
    GameVM& rGameVM;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock WaitTimerLock;
    WaitQueue WaitingTimers;
    WaitQueue MenuModeWaitingTimers;
    WaitQueue GameTimeWaitingTimers;
    BSSpinLock TimerLock;
    TimerQueueType TimerQueue;
    TimerQueueType TimerGameTimeQueue;
};

// src: PC_PDB_2019 0x14146d2a0
bool TimerEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid)
{
    AutoMemContext kMemContext(0x12);
    unsigned int uiCurrentTime = rGameVM.GetCurrentVMTime();
    unsigned int uiMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    unsigned int uiGameTime = rGameVM.GetCurrentVMGameTime();
    bool bResult;
    {
        BSAutoLock<BSSpinLock> kLock(WaitTimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadWaitingTimer(aStorage, uiCurrentTime, 86400000, WaitingTimers);
        if (bResult) {
            bResult = ReadValue(aStorage, uiCount);
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
                bResult = LoadWaitingTimer(aStorage, uiMenuModeTime, 86400000, MenuModeWaitingTimers);
        }
        if (bResult) {
            bResult = ReadValue(aStorage, uiCount);
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
                bResult = LoadWaitingTimer(aStorage, uiGameTime, 0, GameTimeWaitingTimers);
        }
    }
    if (bResult) {
        LockTimers(TimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadTimer(aStorage, aSaveLoadInterface, uiCurrentTime, 86400000, TimerQueue, arDataValid);
        TimerLock.Unlock();
    }
    if (bResult) {
        LockTimers(TimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadTimer(aStorage, aSaveLoadInterface, uiGameTime, 0, TimerGameTimeQueue, arDataValid);
        TimerLock.Unlock();
    }
    return bResult;
}
}
}   // namespace f4m_14146d2a0

// @f4 0x14146df00
// GameScript::TimerEventHandler::CancelAllTimers   bgsgamescripttimereventhandler.cpp:629
namespace f4m_14146df10 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14146df10
{
    explicit ScopedMemoryContext_14146df10(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14146df10() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct RemoveTimerItemWithObjectFunctor_14146df10
{
    BSScript::Object* object;
};

void BSTBinaryHeap_ConditionalRemoveImpl(void* queue, RemoveTimerItemWithObjectFunctor_14146df10* functor);

namespace GameScript {

class TimerEventHandler
{
public:
    void CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    char pad00[0x70];
    BSSpinLock TimerLock;                   // 0x70
    char TimerQueue[0x18];                  // 0x78
};

// src: PC_PDB_2019 0x14146df10
void TimerEventHandler::CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (apObject.pPtr) {
        ScopedMemoryContext_14146df10 memoryContext(0x12);
        BSAutoLock<BSSpinLock> guard(TimerLock);
        RemoveTimerItemWithObjectFunctor_14146df10 kfunctor = { apObject.pPtr };
        BSTBinaryHeap_ConditionalRemoveImpl(TimerQueue, &kfunctor);
    }
}

}
}   // namespace f4m_14146df10

// @f4 0x14146e350
// GameScript::TimerEventHandler::CancelAllGameTimeTimers   bgsgamescripttimereventhandler.cpp:688
namespace f4m_14146e360 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_14146e360 {
    explicit MemoryContextScope_14146e360(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_14146e360() { etMemContextS = saved; }
    uint32_t saved;
};

struct Set_14146e360 {
    void BSTBinaryHeap_ConditionalRemoveImpl(void* const& a_object);   // ConditionalRemoveImpl<RemoveTimerItemWithObjectFunctor>
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };

namespace GameScript {
class TimerEventHandler {
public:
    void CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    uint8_t unk00[0x70];
    BSSpinLock lock;           // +0x70
    uint8_t unk78[0x18];
    Set_14146e360 gameTimeTimers;   // +0x90
};
}

// src: PC_PDB_2019 0x14146e360
// Removes every game-time timer of the object, under the lock, with the memory context set to 0x12.
void GameScript::TimerEventHandler::CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (apObject.ptr) {
        MemoryContextScope_14146e360 context(0x12);
        BSAutoLock<BSSpinLock> guard(lock);
        void* object = apObject.ptr;
        gameTimeTimers.BSTBinaryHeap_ConditionalRemoveImpl(object);
    }
}
}   // namespace f4m_14146e360

// @f4 0x14146e410
// GameScript::TimerEventHandler::DumpTimerInfoToLog   bgsgamescripttimereventhandler.cpp:700
namespace f4m_14146e420 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StrRef_146e420 {
    void* vtbl;
    const char* lit;
    uint64_t bsStr;
};

struct VObj_146e420 {
    uint8_t unk00[8];
};

struct Obj_146e420 {
    uint8_t unk00[0x18];
    VObj_146e420* vobj;
    uint8_t unk20[0x70 - 0x20];
    BSSpinLock lock;
    uint8_t sub78[0x90 - 0x78];
    uint8_t sub90[8];
};

extern uint8_t DAT_142d8dce0;
extern "C" void __fastcall BSScript_ICachedErrorMessage_ctor(StrRef_146e420* s);
extern "C" void __fastcall BSFixedString_ctor(uint64_t* bsStr);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* bsStr);
extern "C" void __fastcall BSScript_ICachedErrorMessage_dtor(StrRef_146e420* s);
extern "C" void __fastcall BSTArray_ForEach(void* sub, Obj_146e420** pSelf);
extern "C" void __fastcall BSTArray_ForEach_2(void* sub, Obj_146e420** pSelf);

typedef void (__fastcall *V1e8_146e420)(VObj_146e420*, StrRef_146e420*, uint32_t);

void __fastcall target_14146e420(Obj_146e420* self) {
    LockGuard guard(&self->lock);
    {
        VObj_146e420* v = self->vobj;
        StrRef_146e420 s;
        BSScript_ICachedErrorMessage_ctor(&s);
        s.vtbl = &DAT_142d8dce0;
        s.lit = "Real-time timers:";
        BSFixedString_ctor(&s.bsStr);
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<V1e8_146e420>(vtbl[0x1e8 / 8])(v, &s, 0);
        BSFixedString_dtor(&s.bsStr);
        BSScript_ICachedErrorMessage_dtor(&s);
    }
    Obj_146e420* tmp1 = self;
    BSTArray_ForEach(self->sub78, &tmp1);
    {
        VObj_146e420* v = self->vobj;
        StrRef_146e420 s;
        BSScript_ICachedErrorMessage_ctor(&s);
        s.vtbl = &DAT_142d8dce0;
        s.lit = "Game-time timers:";
        BSFixedString_ctor(&s.bsStr);
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<V1e8_146e420>(vtbl[0x1e8 / 8])(v, &s, 0);
        BSFixedString_dtor(&s.bsStr);
        BSScript_ICachedErrorMessage_dtor(&s);
    }
    Obj_146e420* tmp2 = self;
    BSTArray_ForEach_2(self->sub90, &tmp2);
}
}   // namespace f4m_14146e420

// @f4 0x14146e550
// GameScript::TimerEventHandler::ForEachTimer   bgsgamescripttimereventhandler.cpp:748
namespace f4m_14146e560 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace BSScript {
    class Object {
    public:
        uint32_t uiFlags;
        uint32_t pad04;
        void* pType;
        const char* sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        uint32_t uiRefCountAndHandleLock;
        uint32_t pad2C;
    };
}

class GameVM {
public:
    uint32_t GetCurrentVMTime() const;
};

extern GameVM* DAT_1458d3308;

template <class Sig>
class BSTThreadScrapFunction : public std::function<Sig> {
};

template <class T>
struct BSTSmartPointer {
    T* pPointer;
    T* operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};

namespace GameScript {
    namespace Internal {
        struct ScriptTimer {
            uint32_t unk00;
            uint32_t uiExpireTime;
            uint32_t uiTimerID;
            uint32_t pad0C;
            const BSScript::Object* pObject;
        };
    }

    struct TimerQueue {
        BSTArrayHeapAllocator alloc;
        BSTArrayBase base;

        struct const_iterator {
            const BSTSmartPointer<Internal::ScriptTimer>* p;
            const_iterator(const BSTSmartPointer<Internal::ScriptTimer>* ptr) : p(ptr) {}
            bool operator!=(const const_iterator& o) const { return p != o.p; }
            const_iterator& operator++() { ++p; return *this; }
            const BSTSmartPointer<Internal::ScriptTimer>& operator*() const { return *p; }
        };

        const_iterator begin() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data));
        }
        const_iterator end() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data) + base.size);
        }

        template <class F>
        void ForEach(F aFunctor) const {
            for (const BSTSmartPointer<Internal::ScriptTimer>& spTimer : *this) {
                if (aFunctor(spTimer) != BSContainer::kContinue)
                    break;
            }
        }
    };

    class TimerEventHandler {
    public:
        virtual ~TimerEventHandler();

        void ForEachTimer(
            const BSScript::Object& aObject,
            const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const;

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        mutable BSSpinLock TimerLock;
        TimerQueue Timers;
    };
}

// src: PC_PDB_2019 0x14146e560
void GameScript::TimerEventHandler::ForEachTimer(
    const BSScript::Object& aObject,
    const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const
{
    BSAutoLock<BSSpinLock> lock(TimerLock);

    Timers.ForEach([&](const BSTSmartPointer<Internal::ScriptTimer>& spTimer) -> BSContainer::ForEachResult {
        if (spTimer && spTimer->pObject == &aObject)
        {
            float seconds = static_cast<float>(spTimer->uiExpireTime - DAT_1458d3308->GetCurrentVMTime()) * 0.001f;
            return aFunctor(spTimer->uiTimerID, seconds);
        }
        return BSContainer::kContinue;
    });
}
}   // namespace f4m_14146e560

// @f4 0x14146e670
// GameScript::TimerEventHandler::ForEachGameTimeTimer   bgsgamescripttimereventhandler.cpp:758
namespace f4m_14146e680 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace BSScript {
    class Object {
    public:
        uint32_t uiFlags;
        uint32_t pad04;
        void* pType;
        const char* sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        uint32_t uiRefCountAndHandleLock;
        uint32_t pad2C;
    };
}

class GameVM {
public:
    uint32_t GetCurrentVMTime() const;
    uint32_t GetCurrentVMGameTime() const;
};

extern GameVM* DAT_1458d3308;

template <class Sig>
class BSTThreadScrapFunction : public std::function<Sig> {
};

template <class T>
struct BSTSmartPointer {
    T* pPointer;
    T* operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};

namespace GameScript {
    namespace Internal {
        struct ScriptTimer {
            uint32_t unk00;
            uint32_t uiExpireTime;
            uint32_t uiTimerID;
            uint32_t pad0C;
            const BSScript::Object* pObject;
        };
    }

    struct TimerQueue {
        BSTArrayHeapAllocator alloc;
        BSTArrayBase base;

        struct const_iterator {
            const BSTSmartPointer<Internal::ScriptTimer>* p;
            const_iterator(const BSTSmartPointer<Internal::ScriptTimer>* ptr) : p(ptr) {}
            bool operator!=(const const_iterator& o) const { return p != o.p; }
            const_iterator& operator++() { ++p; return *this; }
            const BSTSmartPointer<Internal::ScriptTimer>& operator*() const { return *p; }
        };

        const_iterator begin() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data));
        }
        const_iterator end() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data) + base.size);
        }

        template <class F>
        void ForEach(F aFunctor) const {
            for (const BSTSmartPointer<Internal::ScriptTimer>& spTimer : *this) {
                if (aFunctor(spTimer) != BSContainer::kContinue)
                    break;
            }
        }
    };

    class TimerEventHandler {
    public:
        virtual ~TimerEventHandler();

        void ForEachTimer(
            const BSScript::Object& aObject,
            const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const;
        void ForEachGameTimeTimer(
            const BSScript::Object& aObject,
            const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const;

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        mutable BSSpinLock TimerLock;
        TimerQueue Timers;
        TimerQueue GameTimeTimers;
    };
}

// src: PC_PDB_2019 0x14146e680
void GameScript::TimerEventHandler::ForEachGameTimeTimer(
    const BSScript::Object& aObject,
    const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const
{
    BSAutoLock<BSSpinLock> lock(TimerLock);

    GameTimeTimers.ForEach([&](const BSTSmartPointer<Internal::ScriptTimer>& spTimer) -> BSContainer::ForEachResult {
        if (spTimer && spTimer->pObject == &aObject)
        {
            float hours = static_cast<float>(spTimer->uiExpireTime - DAT_1458d3308->GetCurrentVMGameTime()) * 0.001f * 24.0f;
            return aFunctor(spTimer->uiTimerID, hours);
        }
        return BSContainer::kContinue;
    });
}
}   // namespace f4m_14146e680
