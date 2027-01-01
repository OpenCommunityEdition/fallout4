#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"

// @f4 0x14146f020
// <lambda_f46d4e0cd0fbea403f8485ff2166b3a0>::operator()   bgsgamescripttimereventhandler.cpp:220
namespace f4m_14146f030 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The engine's spin-lock acquire, written out where the compiler inlined it.
template <class T>
struct BSAutoLockInlinePolicy
{
    static __forceinline void Lock(T& arLock)
    {
        uint32_t uiThreadID = GetCurrentThreadId();
        if (arLock.owningThread == uiThreadID) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThreadID;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Variable, 0x10 bytes)
    class Variable
    {
    public:
        Variable() : uiRawType(0) { uiType = 0; pValue = 0; }
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        union {
            uint64_t uiRawType;   // 00
            uint32_t uiType;
        };
        void* pValue;             // 08
    };
}

// the timer's script receiver (intrusively ref-counted)
class TimerTarget
{
public:
    virtual ~TimerTarget();
    virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual void FireTimer(uint32_t auiTimerID, BSScript::Variable& arResult);   // 49

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef() { if (_InterlockedDecrement(&iRefCount) == 0) delete this; }

    long iRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) pNew->IncRef();
            pObject = pNew;
            if (pOld) pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // src: PC_PDB_2019 (GameScript::TimerEventHandler::WaitingTimer, 0x10 bytes)
        struct WaitingTimer
        {
            WaitingTimer() : uiTimerID(0) {}

            uint32_t uiFireTime;                  // 00
            uint32_t uiTimerID;                   // 04
            BSTSmartPointer<TimerTarget> spTarget;   // 08
        };
    }
}

// src: PC_PDB_2019 (BSTBinaryHeap<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTArrayHeapAllocator>, reduced)
class WaitingTimerHeap : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTBinaryHeap_PopImpl();   // PopImpl

    GameScript::TimerEventHandler::WaitingTimer& Top() const { return *(GameScript::TimerEventHandler::WaitingTimer*)data; }
};

// the timer queue's shared data (its lock at 20)
struct TimerQueueData
{
    char kHeader[0x20];
    BSSpinLock kLock;   // 20
};

// Fires every waiting timer whose time has come, each outside the queue lock.
void lambda_f46d4e0c_op_call(TimerQueueData* const& arpData, WaitingTimerHeap& arTimers, uint32_t auiNow) throw()
{
    BSScript::Variable kResult;
    GameScript::TimerEventHandler::WaitingTimer kTimer;
    bool bFire;
    do {
        BSSpinLock& kLock = arpData->kLock;
        BSAutoLockInlinePolicy<BSSpinLock>::Lock(kLock);
        bFire = arTimers.size != 0 && (kTimer = arTimers.Top(), kTimer.uiFireTime <= auiNow);
        if (bFire) {
            arTimers.BSTBinaryHeap_PopImpl();
        }
        kLock.Unlock();
        if (bFire) {
            kTimer.spTarget->FireTimer(kTimer.uiTimerID, kResult);
        }
    } while (bFire);
}
}   // namespace f4m_14146f030

// @f4 0x1414708f0
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::ConditionalRemoveImpl<GameSc   bstbinaryheap.inl:204
namespace f4m_141470900 {
namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    volatile long uiRefCount;
    uint32_t uiTimerId;
    uint64_t uiFireTime;
    const void* pObject;
};
}
namespace TimerEventHandler {
struct ScriptTimerCompare {};
}
namespace {
struct RemoveTimerItemWithObjectFunctor {
    const void* pObject;
    bool operator()(const GameScript::Internal::ScriptTimer* apTimer) const {
        return apTimer->pObject == pObject;
    }
};
}
}

extern "C" void* Internal_ScriptTimer_scalar_deleting_destructor(GameScript::Internal::ScriptTimer* apTimer, uint32_t auiFlags);
uint32_t BSTBinaryHeap_MoveDown(void* apHeap, uint32_t auiIndex);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            Internal_ScriptTimer_scalar_deleting_destructor(apPtr, 1);
        }
    }
};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (pPtr) {
            RM<T>::Release(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    void Swap(BSTSmartPointer& arOther) {
        T* pTemp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTemp;
    }
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
    uint32_t QSize() const { return size; }
    bool IsValidIndex(uint32_t auiIndex) const {
        if (auiIndex < size) {
            return true;
        }
        return false;
    }
    void PopBack() {
        (*this)[size - 1].~T();
        --size;
    }
};

template <class T, class Compare, class Allocator = BSTArrayHeapAllocator>
class BSTBinaryHeap : public Compare {
public:
    BSTArray<T, Allocator> HeapArray;

    template <class Functor>
    uint32_t ConditionalRemoveImpl(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x141470900
template <class T, class Compare, class Allocator>
template <class Functor>
uint32_t BSTBinaryHeap<T, Compare, Allocator>::ConditionalRemoveImpl(const Functor& arFunctor)
{
    uint32_t uiRemoved = 0;
    for (uint32_t uiIndex = 0; HeapArray.IsValidIndex(uiIndex); ++uiIndex) {
        if (arFunctor(HeapArray[uiIndex])) {
            uint32_t uiLast = HeapArray.QSize() - 1;
            if (uiIndex == uiLast) {
                HeapArray.PopBack();
                ++uiRemoved;
                continue;
            }
            HeapArray[uiIndex].Swap(HeapArray[uiLast]);
            HeapArray.PopBack();
            BSTBinaryHeap_MoveDown(this, uiIndex);
            ++uiRemoved;
        }
    }
    return uiRemoved;
}

template uint32_t BSTBinaryHeap<
    BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
    GameScript::TimerEventHandler::ScriptTimerCompare,
    BSTArrayHeapAllocator>::ConditionalRemoveImpl<GameScript::RemoveTimerItemWithObjectFunctor>(
        const GameScript::RemoveTimerItemWithObjectFunctor& arFunctor);
}   // namespace f4m_141470900

// @f4 0x1414719b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_9bb0063a395270cebfdcc140d6668582> >   bsscriptivirtualmachine.h:537
namespace f4m_1414719c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5950;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_7(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5950;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414719c0

// @f4 0x141471ab0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >   bsscriptivirtualmachine.h:537
namespace f4m_141471ac0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5968;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_9(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5968;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471ac0

// @f4 0x141472380
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >   bsscripterrorlogger.h:159
namespace f4m_141472390 {
extern char DAT_142db5968;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_12(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5968;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472390

// @f4 0x141473aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473ab0 {
// src: RTTI (BSFixedString constructor symbol in the executable)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    bool operator==(const BSFixedString& other) const { return m_data == other.m_data; }
    void* m_data;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty_2();

void lambda_a066242f_op_call(void* context, BSFixedString* message);
void BSFixedString_op_assign(void* destination, BSFixedString* source);
void atexit_f(void* cleanup);

struct CachedErrorMessage {
    void* unk00;
    void* unk08;
    BSFixedString cachedMessage;
};

void Internal_CachedErrorMessageImpl_GetErrorMsg_8(CachedErrorMessage* self, BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1u)) {
        DAT_1458d4178 |= 1u;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f((void*)&QEmptyString_2_destroy_empty_2);
    }
    if (self->cachedMessage == DAT_1458d4170) {
        lambda_a066242f_op_call(self->unk08, &self->cachedMessage);
    }
    BSFixedString_op_assign(out, &self->cachedMessage);
}
}   // namespace f4m_141473ab0

// @f4 0x141473b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473b30 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ad594db7_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_9(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ad594db7_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141473b30

// @f4 0x141473c70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473c80 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f81463f1_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_10(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f81463f1_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141473c80

// @f4 0x141473d70
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_141473d80 {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

struct Element_141473d80
{
    uint32_t key;
    uint8_t unk04[12];
};

struct Heap_141473d80
{
    Element_141473d80* elements;
    uint64_t unk08;
    uint32_t count;
};

uint32_t BSTBinaryHeap_MoveDown_2(Heap_141473d80* heap, uint32_t index)
{
    uint32_t count = heap->count;
    if (index >= count / 2)
        return index;

    Element_141473d80 saved;
    memcpy_s(&saved, 0x10, &heap->elements[index], 0x10);

    count = heap->count;
    uint32_t original = index;
    if (index >= count / 2)
        return index;

    do
    {
        uint32_t child = index * 2 + 1;
        if (child < count - 1)
        {
            uint32_t right = child + 1;
            if (heap->elements[child].key > heap->elements[right].key)
                child = right;
        }

        if (heap->elements[child].key > saved.key)
            break;

        memcpy_s(&heap->elements[index], 0x10, &heap->elements[child], 0x10);
        index = child;
        count = heap->count;
    } while (index < count / 2);

    if (index != original)
        memcpy_s(&heap->elements[index], 0x10, &saved, 0x10);

    return index;
}
}   // namespace f4m_141473d80

// @f4 0x141473e70
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_141473e80 {
// An intrusive reference count for BSTSmartPointer.  src: RTTI
class BSTSmartPointerIntrusiveRefCount
{
};

// A pending script timer; m_uiFireTime orders it inside the timer heap.  src: PDB 2019-10-20
namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer
        {
        public:
            uint32_t m_uiUnused;   // 0x00
            uint32_t m_uiFireTime; // 0x04
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t aiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00
};

// Moves the element at aiIndex down to where it belongs, copying the elements it passes on its way up.
// src: PC_PDB_2019 0x141473e80
uint32_t BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= (HeapArray.size >> 1))
        return aiIndex;

    BSTSmartPointer<GameScript::Internal::ScriptTimer> tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    uint32_t uiHeapSize = HeapArray.size;
    uint32_t uiFirstIndex = aiIndex;
    if (aiIndex < (uiHeapSize >> 1))
    {
        uint32_t uiChild;
        do
        {
            uiChild = 2 * aiIndex + 1;
            if (uiChild < uiHeapSize - 1)
            {
                BSTSmartPointer<GameScript::Internal::ScriptTimer>* const pRight = &HeapArray[uiChild + 1];
                GameScript::Internal::ScriptTimer* const pLeft = HeapArray[uiChild].m_pObject;
                if (pLeft == nullptr || pRight->m_pObject == nullptr || pLeft->m_uiFireTime > pRight->m_pObject->m_uiFireTime)
                    uiChild = uiChild + 1;
            }

            GameScript::Internal::ScriptTimer* const pChild = HeapArray[uiChild].m_pObject;
            if (pChild == nullptr)
                break;
            if (tempBuffer.m_pObject == nullptr)
                break;
            if (pChild->m_uiFireTime > tempBuffer.m_pObject->m_uiFireTime)
                break;

            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[uiChild], sizeof(tempBuffer));
            uiHeapSize = HeapArray.size;
            aiIndex = uiChild;
        } while (uiChild < (uiHeapSize >> 1));

        if (aiIndex != uiFirstIndex)
            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    }

    return aiIndex;
}
}   // namespace f4m_141473e80

// @f4 0x141473fe0
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_141473ff0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct HeapEntry_141473ff0
{
    uint32_t key;
    uint32_t data[3];
};

struct Heap_141473ff0
{
    HeapEntry_141473ff0* entries;
};

uint32_t BSTBinaryHeap_MoveUp(Heap_141473ff0* heap, uint32_t index)
{
    if (index == 0)
        return 0;

    HeapEntry_141473ff0 moving;
    memcpy_s(&moving, sizeof(moving), &heap->entries[index], sizeof(HeapEntry_141473ff0));
    uint32_t start = index;
    while (index > 0)
    {
        uint32_t parent = (index - 1) >> 1;
        if (!(heap->entries[parent].key > moving.key))
            break;
        memcpy_s(&heap->entries[index], sizeof(HeapEntry_141473ff0), &heap->entries[parent], sizeof(HeapEntry_141473ff0));
        index = parent;
    }
    if (index != start)
        memcpy_s(&heap->entries[index], sizeof(HeapEntry_141473ff0), &moving, sizeof(HeapEntry_141473ff0));
    return index;
}
}   // namespace f4m_141473ff0

// @f4 0x1414740a0
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_1414740b0 {
// The engine's array, instantiated for a heap block from BSTArray.h.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

// The CRT element-copy routine the timer code reaches through a pointer.
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace GameScript
{
    namespace Internal
    {
        // One queued script timer: its reference count, then the time it runs at.
        class ScriptTimer
        {
        public:
            uint32_t refCount;
            uint32_t time;
        };
    }
}

// The reference-count policy a smart pointer to a script timer uses.
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // Orders queued timers by their run time; a null timer sorts after everything.
        struct ScriptTimerCompare
        {
            bool operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& a,
                            const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& b) const
            {
                return a && b && a->time <= b->time;
            }
        };
    }
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> TimerPtr;

// src: PC_PDB_2019 0x1414740b0
template <>
unsigned int BSTBinaryHeap<TimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TimerPtr tempBuffer;
    imp_memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if ((*this)(HeapArray[parent], tempBuffer))
            break;
        imp_memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        imp_memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_1414740b0
