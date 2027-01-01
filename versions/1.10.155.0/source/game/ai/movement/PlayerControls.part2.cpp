#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"

// @f4 0x140f42a80
// PlayerControls::QAllowChangePOV   playercontrols.cpp:2775
namespace f4m_140f42a90 {
extern void* DAT_1458d0780;
extern void* DAT_1458ceb28;

bool BSInputEnableManager_UserEventEnabled(void* settings, int id);
bool BSInputEnableManager_OtherEventEnabled(void* settings, int id);

class Part
{
public:
    virtual void Unused();
    virtual void Destroy();
    uint32_t refCount;
};

class Sub
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual void Unused0B();
    virtual void Unused0C();
    virtual void Unused0D();
    virtual void Unused0E();
    virtual void Unused0F();
    virtual void Unused10();
    virtual bool GetFlag(uint32_t id, uint8_t* value);
};

class EntryBase
{
public:
    virtual void Unused();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Part part;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class Entry : public EntryBase, public Sub
{
public:
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t flags;
};

struct Globals
{
    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint32_t limit;
};

extern Globals* DAT_1458d0898;

bool PlayerCamera_GetCameraTarget(void* source, Entry** out);

struct EntryRef
{
    EntryRef() : ptr(0) {}
    ~EntryRef()
    {
        if (ptr) {
            Part* part = &ptr->part;
            if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
                part->Destroy();
        }
    }
    Entry* ptr;
};

bool PlayerControls_QAllowChangePOV(void* self)
{
    EntryRef entry;
    uint8_t flag = 0;
    if (!BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0x20))
        return false;
    if (!BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 8))
        return false;
    if (PlayerCamera_GetCameraTarget(DAT_1458ceb28, &entry.ptr)) {
        if (!(((entry.ptr->flags >> 14) & 0xf) - 6 & 0xfffffffd))
            return false;
        if (entry.ptr->GetFlag(0x12, &flag) && flag)
            return false;
    }
    if (DAT_1458d0898->limit > 0)
        return false;
    return true;
}
}   // namespace f4m_140f42a90

// @f4 0x140f43610
// PlayerControls::ForceReleaseHeldStateHandlers   playercontrols.cpp:401
namespace f4m_140f43620 {
// src: PC_PDB_2019 (BSFixedString constructors, operator=, destructor)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

extern unsigned int DAT_1458d4178;   // the first-use flags of the empty string below
extern BSFixedString DAT_1458d4170;  // "empty"; src: PC_PDB_2019 data names
extern const char DAT_142c4bb83[];   // ""
void __cdecl QEmptyString_2_destroy_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

extern unsigned int DAT_145ad42d8;   // the first-use flags of the name below
extern BSFixedString DAT_145ad42d0;  // ForceReleaseStr ("ForceRelease"); src: PC_PDB_2019 data names
extern const char DAT_142d490b0[];   // "ForceRelease"
void __cdecl QForceRelease_2_destroy_ForceReleaseStr();        // destroys it at exit

// src: modding community (InputEvent, IDEvent, ButtonEvent layouts)
class InputEvent
{
public:
    InputEvent() : eDevice(-1), iDeviceID(0), eEventType(7), pNext(0), uiTimeCode(-1), eHandled(0) {}
    virtual ~InputEvent() {}

    int eDevice;              // 0x08
    int iDeviceID;            // 0x0c
    int eEventType;           // 0x10
    InputEvent* pNext;        // 0x18
    int uiTimeCode;           // 0x20
    int eHandled;             // 0x24
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(QEmptyString()) {}

    BSFixedString strUserEvent;   // 0x28
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : uiIDCode(-1), bDisabled(false), fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = 0; }

    int uiIDCode;             // 0x30
    bool bDisabled;           // 0x34
    float fValue;             // 0x38
    float fHeldDownSecs;      // 0x3c
};

// src: PC_PDB_2019 (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;   // guards the held-state handler list

// src: PC_PDB_2019 (PlayerInputHandler, HeldStateHandler); slot 8 takes a button event and slot 11 sets the held state (names assumed)
class PlayerInputHandler
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void OnButtonEvent(const ButtonEvent* apEvent);
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void UpdateHeldStateActive(bool abActive);

    char cHandlerData08[0x18];
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    bool bUnknown20;
    bool bHeldStateActive;   // 0x21
};

// The engine's dynamic array over the shared allocator and base.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(Allocator::data) + size; }
};

// src: PC_PDB_2019 (PlayerControls layout)
class PlayerControls
{
public:
    void ForceReleaseHeldStateHandlers();

    char cControlsData[0x90];
    BSTArray<PlayerInputHandler*> HandlersA;          // 0x90
    BSTArray<HeldStateHandler*> HeldStateHandlersA;   // 0xa8
};

// Releases every held-state handler that is still held.
// src: PC_PDB_2019 0x140f43620
void PlayerControls::ForceReleaseHeldStateHandlers()
{
    ButtonEvent kEvent;
    if (!(DAT_145ad42d8 & 1))
    {
        DAT_145ad42d8 |= 1;
        new (&DAT_145ad42d0) BSFixedString(DAT_142d490b0);
        atexit(QForceRelease_2_destroy_ForceReleaseStr);
    }
    kEvent.strUserEvent = DAT_145ad42d0;
    BSAutoReadLock kLock(&nsPlayerControls_HeldStateHandlerArrayLock);
    for (BSTArray<HeldStateHandler*>::iterator it = HeldStateHandlersA.begin(), itEnd = HeldStateHandlersA.end(); it != itEnd; ++it)
    {
        HeldStateHandler* pHandler = *it;
        if (pHandler->bHeldStateActive)
        {
            pHandler->OnButtonEvent(&kEvent);
            kEvent.eHandled = 1;
            pHandler->UpdateHeldStateActive(false);
            pHandler->bHeldStateActive = false;
        }
    }
}
}   // namespace f4m_140f43620

// @f4 0x140f43d50
// PlayerControls::UnregisterActor   playercontrols.cpp:2665
namespace f4m_140f43d60 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct HandleList {
    void PlayerControls_UnregisterActor(const uint32_t* handle);

    uint8_t unk00[0x1c0];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t unk1d4;
    BSSpinLock lock;
};

// Removes handle from the list under the lock.
void HandleList::PlayerControls_UnregisterActor(const uint32_t* handle) {
    BSAutoLock locker(&lock);
    int32_t found = -1;
    uint32_t count = base.size;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1) {
            break;
        }
        if (static_cast<uint32_t*>(allocator.data)[i] == *handle) {
            found = i;
        }
    }
    if (found != -1) {
        if (count == 1) {
            if (allocator.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(allocator.data, found, found + 1, count - found - 1, sizeof(uint32_t));
            --base.size;
        }
    }
}
}   // namespace f4m_140f43d60

// @f4 0x140f446b0
// PlayerControls::NotifyHandlers   playercontrols.cpp:421
namespace f4m_140f446c0 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
};

class InputEvent
{
public:
    enum HANDLED_RESULT { kUnhandled = 0, kContinue = 1, kStop = 2 };

    virtual ~InputEvent();

    uint32_t eDevice;
    int _DeviceID;
    uint32_t eEventType;   // 0 = button event
    InputEvent* pNext;
    uint32_t uiTimeCode;
    HANDLED_RESULT eHandled;
};

class ButtonEvent;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void UnknownVirtual10();   // placeholders: slots this function does not use
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();

    void HandleInputEvent(const InputEvent* apEvent);

    bool bInputEventHandlingEnabled;   // name is a guess
};

class PlayerInputHandler : public BSInputEventUser
{
public:
    virtual void UnknownVirtual48();   // placeholder: not used here

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    virtual void UpdateHeldStateActive(const ButtonEvent* apEvent);   // name is a guess
    virtual void SetHeldStateActive(bool abFlag);                     // name is a guess

    bool bHeldStateActive;      // name is a guess
    bool bTriggerReleaseEvent;  // name is a guess
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

// The game's free Find helper (out-of-line copies such as 0x1409eec70): index of the first slot equal to arItem, or -1.
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arItem)
{
    uint32_t uiIndex = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.size && uiIndex == uint32_t(-1); ++i)
    {
        if (arArray.GetData()[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

class PlayerControls
{
public:
protected:
    void NotifyHandlers(InputEvent const* apEvent);
public:

    uint64_t uiUnknown00;   // base classes and Data, not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator> HandlersA;
    BSTArray<HeldStateHandler*, BSTArrayHeapAllocator> HeldStateHandlersA;
    uint32_t uiTopGraphPoint[3];   // real arrays in the source (pdb layout)
    float pfGraphPointsA[3][10][2];
    uint32_t uiUnknown1BC;  // padding
    uint64_t uiUnknown1C0;  // ActionInterestedActorA, not used here
    uint64_t uiUnknown1C8;
    uint64_t uiUnknown1D0;
    BSSpinLock ActorArraySpinLock;
    void* pMovementHandler;
    void* pLookHandler;
    void* pSprintHandler;
    void* pReadyWeaponHandler;
    void* pAutoMoveHandler;
    void* pToggleRunHandler;
    void* pActivateHandler;
    void* pJumpHandler;
    void* pAttackHandler;
    void* pRunHandler;
    void* pSneakHandler;
    void* pTogglePOVHandler;
    void* pMeleeThrowHandler;
    void* pGrabRotationHandler;
    bool bNotifyingHandlers;
    bool bBlockPlayerInput;
    float CameraAutoRotationX;
    float CameraAutoRotationY;
};

extern BSReadWriteLock nsPlayerControls_HandlerArrayLock;   // lock over the handler list (file-static in the source)
extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;   // lock over the held-state handler list (file-static in the source)

// src: PC_PDB_2019 0x140f446c0
void PlayerControls::NotifyHandlers(InputEvent const* apEvent)
{
    MemoryContextScope kContext(0x66);
    bNotifyingHandlers = true;
    nsPlayerControls_HandlerArrayLock.LockForRead();
    for (BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>::iterator it = HandlersA.begin();
         apEvent->eHandled != InputEvent::kStop && it != HandlersA.end(); ++it)
    {
        (*it)->HandleInputEvent(apEvent);
        if ((*it)->ShouldHandleEvent(apEvent) && apEvent->eEventType == 0)
        {
            nsPlayerControls_HeldStateHandlerArrayLock.LockForRead();
            if (Find(HeldStateHandlersA, *it) != uint32_t(-1))
            {
                static_cast<HeldStateHandler*>(*it)->UpdateHeldStateActive(reinterpret_cast<const ButtonEvent*>(apEvent));
                static_cast<HeldStateHandler*>(*it)->bTriggerReleaseEvent = false;
            }
            nsPlayerControls_HeldStateHandlerArrayLock.UnlockRead();
        }
    }
    bNotifyingHandlers = false;
    nsPlayerControls_HandlerArrayLock.UnlockRead();
}
}   // namespace f4m_140f446c0

// @f4 0x140f44b40
// PlayerControls::GetControllerOutput   playercontrols.cpp:607
namespace f4m_140f44b50 {
// Movement output for one frame (PC_PDB_2019 layout).
struct MovementData
{
    NiPoint3A MovementRotation;   // 0x00
    NiPoint3A RotationSpeed;      // 0x10
    float fMovementSpeed;         // 0x20
};

struct PlayerControlsMovementData : public MovementData
{
    NiPoint3A TargetAngle_WS;   // 0x30
};

class TESCamera;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const void* apEvent);
    bool bInputEventHandlingEnabled;   // 0x08
};

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }
    long iRefCount;   // 0x00
};

class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
public:
    TESCamera* pCamera;   // 0x18
    unsigned int uiID;    // 0x20
};

class ThirdPersonState : public TESCameraState
{
public:
    unsigned char unknown_0028[0xf4 - 0x28];   // 0x28: not needed here
    float fCurrentYaw;                          // 0xf4
};

// Reference policy of BSTSmartPointer: the object counts its own references.
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }
};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { if (arOther.pPtr) RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager<T>::Release(pPtr); }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;   // 0x00
};

class TESCamera
{
public:
    virtual ~TESCamera();
    float RotationInput[2];     // 0x08
    float TranslationInput[3];  // 0x10
    float fZoomInput;           // 0x1c
    void* spCameraRoot;         // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
    bool bEnabled;              // 0x30
    BSTSmartPointer<TESCameraState> QCameraState() const { return spCurrentState; }
};

class PlayerCamera : public TESCamera
{
public:
    // The third-person family of camera states starts at ID 8.
    bool IsInThirdPerson() const { return spCurrentState.pPtr ? spCurrentState.pPtr->uiID >= 8 : false; }
};

extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera singleton (pinstanceS)

// The movement-state interface inside Actor (at ActorState): only the slot called here is named.
class ActorMovementStateSlots
{
public:
    virtual void unresolved_vfunc_0();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(void* apLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
};

// Actor's own virtual table up to ShouldPivotToFaceCamera; the shared Actor.h declares no virtual functions.
class ActorSlots
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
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
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual void unresolved_vfunc_275();
    virtual void unresolved_vfunc_276();
    virtual bool ShouldPivotToFaceCamera();   // +0x8a8
};

class IMovementPlayerControls
{
public:
    virtual ~IMovementPlayerControls();
    virtual void GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData) = 0;
};

// The part of PlayerControls in front of its IMovementPlayerControls base (0x30 bytes: the input receiver and four event sinks).
class PlayerControlsHeader
{
public:
    virtual void unresolved_vfunc_0();
    void* unknown_08[5];   // 0x08
};

class PlayerControls : public PlayerControlsHeader, public IMovementPlayerControls
{
protected:
    virtual void GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData);
private:
    void CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arData);
    void CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arData);
};

void BSWrap(float& arValue, float afMin, float afMax);
TESForm* TESForm_GetFormByNumericID(unsigned int aiFormID);          // TESForm::GetFormByNumericID
bool Actor_UseScreenSpaceMovement(const Actor* apActor);               // Actor::UseScreenSpaceMovement
unsigned char Actor_GetMobilityCrippled(const Actor* apActor);      // Actor::GetMobilityCrippled
extern const float DAT_142c49dd8;   // upper bound of the wrapped yaw
extern const float DAT_142c49ddc;   // lower bound of the wrapped yaw
extern float DAT_14371b7b0;         // speed multiplier with one crippled leg
extern float DAT_14371b7c8;         // speed multiplier with both legs crippled

// src: PC_PDB_2019 0x140f44b50
void PlayerControls::GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData)
{
    TESForm* pForm = TESForm_GetFormByNumericID(aeNumericID);
    Actor* pActor = pForm ? (pForm->cFormType == 0x41 ? static_cast<Actor*>(pForm) : 0) : 0;
    if (pActor)
    {
        if (DAT_1458ceb28->IsInThirdPerson() && Actor_UseScreenSpaceMovement(pActor))
        {
            CalculateScreenSpaceMovement(*pActor, arNormalizedOutputData);
        }
        else
        {
            CalculateCameraLockedMovement(*pActor, arNormalizedOutputData);
            if (DAT_1458ceb28->IsInThirdPerson() && reinterpret_cast<ActorSlots*>(pActor)->ShouldPivotToFaceCamera())
            {
                // Turn the movement by the difference between the camera yaw and the actor's heading.
                NiPoint3 currentOrientation_WS;
                reinterpret_cast<ActorMovementStateSlots*>(static_cast<ActorState*>(pActor))->DoGetEulerAngles(currentOrientation_WS);
                ThirdPersonState* pThirdPerson;
                {
                    BSTSmartPointer<TESCameraState> spState(DAT_1458ceb28->QCameraState());
                    pThirdPerson = spState ? static_cast<ThirdPersonState*>(spState.get()) : 0;
                }
                float fCameraYaw = pThirdPerson->fCurrentYaw;
                float fWrapMax = DAT_142c49dd8;
                float fWrapMin = DAT_142c49ddc;
                float& rfAngle = arNormalizedOutputData.MovementRotation.z;
                rfAngle += fCameraYaw - currentOrientation_WS.z;
                BSWrap(rfAngle, fWrapMin, fWrapMax);
            }
        }

        // Crippled legs slow the actor down.
        unsigned char eMobilityCrippled = Actor_GetMobilityCrippled(pActor);
        if (eMobilityCrippled)
        {
            float fSpeedMultiplier = eMobilityCrippled == 1 ? DAT_14371b7b0 : DAT_14371b7c8;
            arNormalizedOutputData.fMovementSpeed *= fSpeedMultiplier;
        }
    }
}
}   // namespace f4m_140f44b50

// @f4 0x140f44cb0
// PlayerControls::RegisterHandlers   playercontrols.cpp:2526
namespace f4m_140f44cc0 {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct MemoryAutoTag {
    uint32_t prev;
    __forceinline MemoryAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    __forceinline ~MemoryAutoTag() {
        etMemContextS = prev;
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* instanceBuf, unsigned int* initState);
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[1];
extern "C" unsigned int DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

static __forceinline void* MemoryManager_Alloc(size_t size) {
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
}

struct PlayerControlsData {
    uint8_t unk00[0x4c];
};

class BSInputEventUser {
public:
    bool InputEventHandlingEnabled;

    virtual ~BSInputEventUser();
    __forceinline BSInputEventUser(bool enabled) : InputEventHandlingEnabled(enabled) {}

    static __forceinline void* operator new(size_t size) {
        return MemoryManager_Alloc(size);
    }
    static __forceinline void operator delete(void*) {}
};

class PlayerInputHandler : public BSInputEventUser {
public:
    PlayerControlsData& rData;
    bool InQuickContainer;

    __forceinline PlayerInputHandler(PlayerControlsData& data)
        : BSInputEventUser(true), rData(data), InQuickContainer(false) {}
};

class HeldStateHandler : public PlayerInputHandler {
public:
    bool bHeldStateActive;
    bool bTriggerReleaseEvent;

    __forceinline HeldStateHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bHeldStateActive(false), bTriggerReleaseEvent(false) {}
};

struct MovementHandler : public PlayerInputHandler {
    virtual ~MovementHandler();
    __forceinline MovementHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct LookHandler : public PlayerInputHandler {
    float fThumbstickMaxedSec;
    virtual ~LookHandler();
    __forceinline LookHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), fThumbstickMaxedSec(0.0f) {}
};

struct SprintHandler : public HeldStateHandler {
    virtual ~SprintHandler();
    __forceinline SprintHandler(PlayerControlsData& data) : HeldStateHandler(data) {}
};

struct ReadyWeaponHandler : public PlayerInputHandler {
    bool bActionTaken;
    virtual ~ReadyWeaponHandler();
    __forceinline ReadyWeaponHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bActionTaken(false) {}
};

struct AutoMoveHandler : public PlayerInputHandler {
    virtual ~AutoMoveHandler();
    __forceinline AutoMoveHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct ToggleRunHandler : public PlayerInputHandler {
    virtual ~ToggleRunHandler();
    __forceinline ToggleRunHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct BSTSmartPointer {
    void* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
};

struct ActivateHandler : public HeldStateHandler {
    BSTSmartPointer spInputLayer;
    bool bPressRegistered;
    bool bButtonHoldDebounceGrab;
    bool bButtonHoldDebounceExitPowerArmor;
    bool bHeldButtonActionSuccess;
    bool bProcessingLoopingActivate;
    virtual ~ActivateHandler();
    __forceinline ActivateHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          spInputLayer() {
        bPressRegistered = false;
        bButtonHoldDebounceGrab = false;
        bButtonHoldDebounceExitPowerArmor = false;
        bHeldButtonActionSuccess = false;
        bProcessingLoopingActivate = false;
    }
};

struct JumpHandler : public PlayerInputHandler {
    bool bDebounceAlternateExit;
    virtual ~JumpHandler();
    __forceinline JumpHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bDebounceAlternateExit(false) {}
};

struct AttackBlockHandler : public HeldStateHandler {
    uint8_t unk28[0x58];
    AttackBlockHandler(PlayerControlsData& data);
};

struct RunHandler : public HeldStateHandler {
    bool buttonPressed;
    virtual ~RunHandler();
    __forceinline RunHandler(PlayerControlsData& data)
        : HeldStateHandler(data), buttonPressed(false) {}
};

struct SneakHandler : public PlayerInputHandler {
    virtual ~SneakHandler();
    __forceinline SneakHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct TogglePOVHandler : public HeldStateHandler {
    BSTSmartPointer spInputLayer;
    bool bPressRegistered;
    bool NearbyWorkshop;
    virtual ~TogglePOVHandler();
    __forceinline TogglePOVHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          spInputLayer() {
        bPressRegistered = false;
        NearbyWorkshop = false;
    }
};

struct MeleeThrowHandler : public HeldStateHandler {
    bool bButtonHoldDebounce;
    bool bPressRegistered;
    bool bQueueThrow;
    virtual ~MeleeThrowHandler();
    __forceinline MeleeThrowHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          bButtonHoldDebounce(false),
          bPressRegistered(false),
          bQueueThrow(false) {}
};

struct GrabRotationHandler : public HeldStateHandler {
    unsigned char ucCurrentGrabRotAxis;
    virtual ~GrabRotationHandler();
    __forceinline GrabRotationHandler(PlayerControlsData& data)
        : HeldStateHandler(data), ucCurrentGrabRotAxis(0) {}
};

class PlayerControls {
public:
    uint8_t unk00[0x44];
    PlayerControlsData Data;
    uint8_t unk90[0x150];
    MovementHandler* pMovementHandler;
    LookHandler* pLookHandler;
    SprintHandler* pSprintHandler;
    ReadyWeaponHandler* pReadyWeaponHandler;
    AutoMoveHandler* pAutoMoveHandler;
    ToggleRunHandler* pToggleRunHandler;
    ActivateHandler* pActivateHandler;
    JumpHandler* pJumpHandler;
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    SneakHandler* pSneakHandler;
    TogglePOVHandler* pTogglePOVHandler;
    MeleeThrowHandler* pMeleeThrowHandler;
    GrabRotationHandler* pGrabRotationHandler;

private:
    void RegisterHandlers();
    void RegisterHandler(PlayerInputHandler* handler, bool held);
};

// src: PC_PDB_2019 0x140f44cc0
void PlayerControls::RegisterHandlers() {
    MemoryAutoTag tag(0x56);
    pMovementHandler = new MovementHandler(Data);
    pLookHandler = new LookHandler(Data);
    pSprintHandler = new SprintHandler(Data);
    pReadyWeaponHandler = new ReadyWeaponHandler(Data);
    pAutoMoveHandler = new AutoMoveHandler(Data);
    pToggleRunHandler = new ToggleRunHandler(Data);
    pActivateHandler = new ActivateHandler(Data);
    pJumpHandler = new JumpHandler(Data);
    pAttackHandler = new AttackBlockHandler(Data);
    pRunHandler = new RunHandler(Data);
    pSneakHandler = new SneakHandler(Data);
    pTogglePOVHandler = new TogglePOVHandler(Data);
    pMeleeThrowHandler = new MeleeThrowHandler(Data);
    pGrabRotationHandler = new GrabRotationHandler(Data);

    RegisterHandler(pMovementHandler, false);
    RegisterHandler(pLookHandler, false);
    RegisterHandler(pReadyWeaponHandler, false);
    RegisterHandler(pAutoMoveHandler, false);
    RegisterHandler(pToggleRunHandler, false);
    RegisterHandler(pActivateHandler, true);
    RegisterHandler(pJumpHandler, false);
    RegisterHandler(pSprintHandler, true);
    RegisterHandler(pGrabRotationHandler, true);
    RegisterHandler(pAttackHandler, true);
    RegisterHandler(pRunHandler, true);
    RegisterHandler(pSneakHandler, false);
    RegisterHandler(pTogglePOVHandler, true);
    RegisterHandler(pMeleeThrowHandler, true);
}
}   // namespace f4m_140f44cc0

// @f4 0x140f45750
// PlayerControls::UnregisterHandler   playercontrols.cpp:2633
namespace f4m_140f45760 {
// src: PC_PDB_2019 (BSReadWriteLock::LockForWrite, UnlockWrite)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (PlayerInputHandler, HeldStateHandler)
class PlayerInputHandler
{
public:
    virtual ~PlayerInputHandler();
};

class HeldStateHandler : public PlayerInputHandler
{
};

extern BSReadWriteLock nsPlayerControls_HandlerArrayLock;   // guards the handler list
extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;   // guards the held-state handler list

// src: PC_PDB_2019 (PlayerControls layout)
class PlayerControls
{
private:
    void UnregisterHandler(PlayerInputHandler* apHandler);

public:
    char cControlsData[0x90];
    BSTArray<PlayerInputHandler*> HandlersA;               // 0x90
    BSTArray<HeldStateHandler*> HeldStateHandlersA;        // 0xa8
};

// Removes an input handler from the handler lists it is in.
// src: PC_PDB_2019 0x140f45760
void PlayerControls::UnregisterHandler(PlayerInputHandler* apHandler)
{
    const uint32_t uiIndex = HandlersA.GetItemIndex(apHandler);
    const uint32_t uiHeldIndex = HeldStateHandlersA.GetItemIndex(apHandler);
    if (uiIndex != (uint32_t)-1)
    {
        BSAutoWriteLock kLock(&nsPlayerControls_HandlerArrayLock);
        HandlersA.RemoveFast(uiIndex);
    }
    if (uiHeldIndex != (uint32_t)-1)
    {
        BSAutoWriteLock kLock(&nsPlayerControls_HeldStateHandlerArrayLock);
        HeldStateHandlersA.RemoveFast(uiHeldIndex);
    }
}
}   // namespace f4m_140f45760

// @f4 0x140f46270
// <lambda_3d28f62dafccdbc9125232fc823332f8>::operator()   playercontrols.cpp:1507
namespace f4m_140f46280 {
// src: PC_PDB_2019 0x140f46280

// The reference-counted string the event carries.
class BSFixedString {
public:
    BSFixedString(const char* str);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// Raised when a tutorial message is shown.
class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& aText) : text(aText), target(0) {}

    BSFixedString text;      // +0x00
    uintptr_t target;        // +0x08
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& event);
};

enum GUN_STATE : int {
    GUN_STATE_IRONSIGHTS = 6
};

enum DEFAULT_OBJECT : int {
    DEFAULT_OBJECT_ATTACK = 0x21
};

namespace ActionInput {
enum ACTIONPRIORITY : int {
    PRIORITY_NORMAL = 2
};
}

class Actor {
public:
    bool ChangeGunState(GUN_STATE state);

    uint8_t unknown000[0x134];
    uint32_t flags;          // +0x134, bit 4: in iron sights
};

class PlayerCharacter : public Actor {
public:
    bool CanEnterIronSights();
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT object, ActionInput::ACTIONPRIORITY priority);
};

// What the game loads so the interface can raise tutorial events.
class UI {
public:
    uint8_t unknown000[0x120];
    BSTEventSource<TutorialEvent> tutorialEvents;   // +0x120
};

// The pending power-attack delays of a weapon.
struct PowerAttackDelayState {
    uint8_t unknown000[0x38];
    int32_t initialized;                                            // +0x38
    const SettingT<INISettingCollection>* initialDelay;             // +0x40
    const SettingT<INISettingCollection>* subsequentDelay;          // +0x48
};

extern UI* DAT_1458d0898;
extern PlayerControls* DAT_1459da218;
extern PlayerCharacter* pPlayer;

extern SettingT<INISettingCollection> fInitialPowerAttackDelay_G;
extern SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G;

// The handler that toggles iron sights and arms the power-attack delays.
struct PlayerControlsActionHandler {
    bool* pCondition;                        // +0x00
    PowerAttackDelayState* pDelayState;      // +0x08

    void operator()();
};

void PlayerControlsActionHandler::operator()()
{
    if (*pCondition) {
        if (pPlayer->CanEnterIronSights()) {
            if (pPlayer->ChangeGunState(GUN_STATE_IRONSIGHTS)) {
                DAT_1458d0898->tutorialEvents.Notify(TutorialEvent(BSFixedString("IronSightsEntered")));
            }
        }
    } else {
        DAT_1459da218->DoAction(DEFAULT_OBJECT_ATTACK, ActionInput::PRIORITY_NORMAL);
        const bool inIronSights = (pPlayer->flags >> 4) & 1;
        if (!inIronSights) {
            if (!pDelayState->initialized) {
                pDelayState->initialDelay = &fInitialPowerAttackDelay_G;
                pDelayState->subsequentDelay = &fSubsequentPowerAttackDelay_G;
                pDelayState->initialized = 1;
            }
        }
    }
}
}   // namespace f4m_140f46280

// @f4 0x140f46380
// <lambda_77ee99e2725c8ab53956bd2e332ebc3d>::operator()   playercontrols.cpp:2334
namespace f4m_140f46390 {
// src: PDB 1.10.155
struct TESObjectWEAP;

class TBO_InstanceData
{
public:
	virtual void FUN_dtr_TBO_InstanceData(int a_delete);  // vtable slot 0

	volatile long refCount;  // 08
};

// src: PDB 1.10.155
struct BGSObjectInstance
{
	BGSObjectInstance() {}
	BGSObjectInstance(TESObjectWEAP* a_object, TBO_InstanceData* a_instance);
	BGSObjectInstance(const BGSObjectInstance& a_other);
	~BGSObjectInstance();
	BGSObjectInstance& operator=(const BGSObjectInstance& a_other);

	TESObjectWEAP* pObject;            // 00
	TBO_InstanceData* spInstanceData;  // 08
};

void BGSObjectInstance_ctor(BGSObjectInstance* a_this, TESObjectWEAP* a_object, TBO_InstanceData* a_instance);
void BGSObjectInstance_ctor_2(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);
BGSObjectInstance* BGSObjectInstance_op_assign(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);

inline BGSObjectInstance::BGSObjectInstance(TESObjectWEAP* a_object, TBO_InstanceData* a_instance)
{
	BGSObjectInstance_ctor(this, a_object, a_instance);
}

inline BGSObjectInstance::BGSObjectInstance(const BGSObjectInstance& a_other)
{
	BGSObjectInstance_ctor_2(this, &a_other);
}

inline BGSObjectInstance::~BGSObjectInstance()
{
	TBO_InstanceData* data = spInstanceData;
	if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
		data->FUN_dtr_TBO_InstanceData(1);
}

inline BGSObjectInstance& BGSObjectInstance::operator=(const BGSObjectInstance& a_other)
{
	BGSObjectInstance_op_assign(this, &a_other);
	return *this;
}

// src: PDB 1.10.155
struct EquippedWeapon
{
	BGSObjectInstance item;  // 00
	void* equipSlot;         // 10
	void* data;              // 20
};

// src: PDB 1.10.155 (TESObjectWEAP::InstanceData::eType)
struct TESObjectWEAP
{
	unsigned char unk000[0x2CF];
	unsigned char eType;
};

// src: PC_PDB_2019 0x140f46390
struct ThrowWeaponCapture
{
	BGSObjectInstance* thrownWeapon;  // 00
};

// src: PC_PDB_2019 0x140f46390
unsigned int lambda_77ee99e2_op_call(ThrowWeaponCapture* a_self, const EquippedWeapon& arEquippedWeapon)
{
	unsigned int result = 0;
	unsigned char type = arEquippedWeapon.item.pObject->eType;
	*a_self->thrownWeapon = (unsigned char)(type - 10) <= 1
		? BGSObjectInstance(arEquippedWeapon.item)
		: BGSObjectInstance(nullptr, nullptr);
	result = a_self->thrownWeapon->pObject == nullptr;
	return result;
}
}   // namespace f4m_140f46390

// @f4 0x140f4bae0
// AttackBlockHandler::PerFrameUpdate   playercontrols.cpp:1172
namespace f4m_140f4baf0 {
struct Event_140f4baf0;
struct Object_140f4baf0;
struct Object3_140f4baf0;

struct RefCounted_140f4baf0
{
    virtual void unk00(int flags);

    long refCount;                  
};

struct HandleGuard_140f4baf0
{
    void* object;                   
    RefCounted_140f4baf0* owner;    

    ~HandleGuard_140f4baf0()
    {
        RefCounted_140f4baf0* held = owner;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->unk00(1);
    }
};

struct Object3_140f4baf0
{
    void* unk00;                    
};

struct Event_140f4baf0
{
    void* vtable;                   
    int32_t field08;                
    int32_t field0c;                
    int32_t field10;                
    uint64_t field18;               
    uint32_t field20;               
    int32_t field24;                
    Object3_140f4baf0 name;     
    int32_t field30;                
    uint8_t field34;                
    uint64_t field38;               
};

struct Object_140f4baf0
{
    virtual void unk00();
    virtual bool unk08(Event_140f4baf0* event);

    uint8_t unknown08[0x48];        
    float threshold;                
    uint8_t unknown54[0x20];        
    uint8_t flag74;                 
    uint8_t flag75;                 
    uint8_t unknown76;              
    uint8_t flag77;                 
    uint8_t flag78;                 
};

extern void* pPlayer;
extern uint32_t BGSEquipIndex_DEFAULT;
extern uint32_t DAT_1458d4178;
extern Object3_140f4baf0 DAT_1458d4170;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty_2;

extern "C" {
extern char DAT_142d1e218[];
extern char DAT_142d1e238[];

void AttackBlockHandler_UpdateAttackTimer(Object_140f4baf0* object);
void Actor_GetEquippedItem(void* context, HandleGuard_140f4baf0* handle, uint32_t mode);
bool Actor_GetGraphSprinting(void* context);
uint16_t BGSEquipType_GetEquipTypeID(void* object);
void BSFixedString_ctor(Object3_140f4baf0* string, const char* text);
void BSFixedString_ctor_2(Object3_140f4baf0* destination, const Object3_140f4baf0* source);
void atexit_f(char* data);
uint64_t UserEvents_QPrimaryAttack();
void BSFixedString_op_assign(Object3_140f4baf0* name, uint64_t eventId);
void AttackBlockHandler_DoRightAttack(Object_140f4baf0* object);
void BSFixedString_dtor(Object3_140f4baf0* string);
uint8_t Actor_IsMeleeAttacking(void* context);
uint8_t AttackBlockHandler_IsPlayerThrowingWeapon(Object_140f4baf0* object);
}

void AttackBlockHandler_PerFrameUpdate(Object_140f4baf0* object)
{
    object->flag75 = 0;
    AttackBlockHandler_UpdateAttackTimer(object);

    HandleGuard_140f4baf0 handle;
    Actor_GetEquippedItem(pPlayer, &handle, BGSEquipIndex_DEFAULT);

    int invalidIndex = -1;
    if (object->flag74 && 0.0f >= object->threshold)
    {
        if (!Actor_GetGraphSprinting(pPlayer) || BGSEquipType_GetEquipTypeID(handle.object) != 9)
        {
            Event_140f4baf0 event;
            void* ideVtable = &DAT_142d1e218;
            uint64_t zero = 0;
            event.vtable = ideVtable;
            event.field08 = invalidIndex;
            event.field0c = static_cast<int32_t>(zero);
            event.field10 = 7;
            event.field18 = zero;
            event.field20 = 0xFFFFFFFFu;
            event.field24 = static_cast<int32_t>(zero);

            uint32_t flags = DAT_1458d4178;
            if ((flags & 1) == 0)
            {
                DAT_1458d4178 = flags | 1;
                BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
                atexit_f(&QEmptyString_2_destroy_empty_2);
            }
            BSFixedString_ctor_2(&event.name, &DAT_1458d4170);

            void* buttonVtable = &DAT_142d1e238;
            event.field30 = invalidIndex;
            event.vtable = buttonVtable;
            event.field34 = static_cast<uint8_t>(zero);
            event.field38 = zero;
            event.field10 = static_cast<int32_t>(zero);

            uint64_t eventId = UserEvents_QPrimaryAttack();
            BSFixedString_op_assign(&event.name, eventId);
            if (object->unk08(&event))
                AttackBlockHandler_DoRightAttack(object);
            object->flag74 = 0;
            BSFixedString_dtor(&event.name);
        }
    }

    object->flag77 = Actor_IsMeleeAttacking(pPlayer);
    object->flag78 = AttackBlockHandler_IsPlayerThrowingWeapon(object);
}
}   // namespace f4m_140f4baf0

// @f4 0x140f4bcf0
// AttackBlockHandler::PerformDualAttackCheck   playercontrols.cpp:1239
namespace f4m_140f4bd00 {
struct RefObject_140f4bd00
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
};

struct Item_140f4bd00
{
    void* handle;
};

struct Result_140f4bd00
{
    ~Result_140f4bd00() throw()
    {
        RefObject_140f4bd00* o = owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
    }
    Item_140f4bd00* item;
    RefObject_140f4bd00* owner;
};

extern void* pPlayer;

Item_140f4bd00** Actor_GetEquippedItem(void* manager, Result_140f4bd00* out, int flag);
int16_t BGSEquipType_GetEquipTypeID(Item_140f4bd00* item);
bool Actor_GetCanDualCast(void* manager);

class Owner_140f4bd00
{
public:
    bool AttackBlockHandler_PerformDualAttackCheck();

    char pad00[0x28];
    void* field28;      // 0x28
};

bool Owner_140f4bd00::AttackBlockHandler_PerformDualAttackCheck()
{
    int a;
    {
        Result_140f4bd00 first;
        a = BGSEquipType_GetEquipTypeID(*Actor_GetEquippedItem(pPlayer, &first, 1));
    }
    int b;
    {
        Result_140f4bd00 second;
        b = BGSEquipType_GetEquipTypeID(*Actor_GetEquippedItem(pPlayer, &second, 0));
    }
    if (Actor_GetCanDualCast(pPlayer) || ((uint32_t)(a + 1) <= 7 && (uint32_t)(b + 1) <= 7) || field28)
        return true;
    return false;
}
}   // namespace f4m_140f4bd00

// @f4 0x142ab0460
// `dynamic initializer for 'bForceFirstPersonLerpGraph_G''   playercontrols.cpp:135
namespace f4m_142ab0470 {
// src: PC_PDB_2019 0x142ab0470: bForceFirstPersonLerpGraph_G. One definition, two functions: its dynamic initializer 0x142ab0470 and its atexit
// destructor 0x142be5a20.
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);
}   // namespace f4m_142ab0470

// @f4 0x142ab04c0
// `dynamic initializer for 'bGamePadRumble_G''   playercontrols.cpp:91
namespace f4m_142ab04d0 {
// src: PC_PDB_2019 0x142ab04d0: bGamePadRumble_G. One definition, two functions: its dynamic initializer 0x142ab04d0 and its atexit
// destructor 0x142be5a60.
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
}   // namespace f4m_142ab04d0

// @f4 0x142ab0520
// `dynamic initializer for 'bInvertYValues_G''   playercontrols.cpp:92
namespace f4m_142ab0530 {
// src: PC_PDB_2019 0x142ab0530: bInvertYValues_G. One definition, two functions: its dynamic initializer 0x142ab0530 and its atexit
// destructor 0x142be5aa0.
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
}   // namespace f4m_142ab0530

// @f4 0x142ab05f0
// `dynamic initializer for 'fAttackQueueThresholdSec''   playercontrols.cpp:150
namespace f4m_142ab0600 {
// src: PC_PDB_2019 0x142ab0600: fAttackQueueThresholdSec. One definition, two functions: its dynamic initializer 0x142ab0600 and its atexit
// destructor 0x142be5c10.
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
}   // namespace f4m_142ab0600

// @f4 0x142ab15f0
// `dynamic initializer for 'uPlayerControlScheme''   playercontrols.cpp:452
namespace f4m_142ab1600 {
// src: PC_PDB_2019 0x142ab1600: uPlayerControlScheme. One definition, two functions: its dynamic initializer 0x142ab1600 and its atexit
// destructor 0x142be64f0.
SettingT<INISettingCollection> uPlayerControlScheme("uPlayerControlScheme:Controls", 0u);
}   // namespace f4m_142ab1600

// @f4 0x142be58d0
// `dynamic atexit destructor for 'FirstToThirdPersonAngularScalarSC''
namespace f4m_142be58e0 {
// src: PC_PDB_2019 0x142ab0310: FirstToThirdPersonAngularScalarSC. One definition, two functions: its dynamic initializer 0x142ab0310 and its atexit
// destructor 0x142be58e0.
SettingT<INISettingCollection> FirstToThirdPersonAngularScalarSC("fFirstToThirdPersonAngularScalar:Controls", 4.0f);
}   // namespace f4m_142be58e0

// @f4 0x142be5920
// `dynamic atexit destructor for 'MaxAngleToConsiderFullInputSC''
namespace f4m_142be5930 {
// src: PC_PDB_2019 0x142ab03a0: MaxAngleToConsiderFullInputSC. One definition, two functions: its dynamic initializer 0x142ab03a0 and its atexit
// destructor 0x142be5930.
SettingT<INISettingCollection> MaxAngleToConsiderFullInputSC("fMaxAngleToConsiderFullInput:Controls", 60.0f);
}   // namespace f4m_142be5930

// @f4 0x142be5a10
// `dynamic atexit destructor for 'bForceFirstPersonLerpGraph_G''
namespace f4m_142be5a20 {
// src: PC_PDB_2019 0x142ab0470: bForceFirstPersonLerpGraph_G. One definition, two functions: its dynamic initializer 0x142ab0470 and its atexit
// destructor 0x142be5a20.
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);
}   // namespace f4m_142be5a20

// @f4 0x142be5a50
// `dynamic atexit destructor for 'bGamePadRumble_G''
namespace f4m_142be5a60 {
// src: PC_PDB_2019 0x142ab04d0: bGamePadRumble_G. One definition, two functions: its dynamic initializer 0x142ab04d0 and its atexit
// destructor 0x142be5a60.
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
}   // namespace f4m_142be5a60

// @f4 0x142be5a90
// `dynamic atexit destructor for 'bInvertYValues_G''
namespace f4m_142be5aa0 {
// src: PC_PDB_2019 0x142ab0530: bInvertYValues_G. One definition, two functions: its dynamic initializer 0x142ab0530 and its atexit
// destructor 0x142be5aa0.
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
}   // namespace f4m_142be5aa0

// @f4 0x142be5bc0
// `dynamic atexit destructor for 'fAlternateFurnitureExitDelayS''
namespace f4m_142be5bd0 {
// src: PC_PDB_2019 0x142ab0590: fAlternateFurnitureExitDelayS. One definition, two functions: its dynamic initializer 0x142ab0590 and its atexit
// destructor 0x142be5bd0.
SettingT<INISettingCollection> fAlternateFurnitureExitDelayS("fAlternateFurnitureExitDelay:Controls", 0.4f);
}   // namespace f4m_142be5bd0

// @f4 0x142be5c00
// `dynamic atexit destructor for 'fAttackQueueThresholdSec''
namespace f4m_142be5c10 {
// src: PC_PDB_2019 0x142ab0600: fAttackQueueThresholdSec. One definition, two functions: its dynamic initializer 0x142ab0600 and its atexit
// destructor 0x142be5c10.
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
}   // namespace f4m_142be5c10

// @f4 0x142be5c40
// `dynamic atexit destructor for 'fDualCastChordTime''
namespace f4m_142be5c50 {
// src: PC_PDB_2019 0x142ab0690: fDualCastChordTime. One definition, two functions: its dynamic initializer 0x142ab0690 and its atexit
// destructor 0x142be5c50.
SettingT<INISettingCollection> fDualCastChordTime("fDualCastChordTime:Controls", 0.05f);
}   // namespace f4m_142be5c50

// @f4 0x142be5c80
// `dynamic atexit destructor for 'fEnterWorkshopDelay''
namespace f4m_142be5c90 {
// src: PC_PDB_2019 0x142ab0700: fEnterWorkshopDelay. One definition, two functions: its dynamic initializer 0x142ab0700 and its atexit
// destructor 0x142be5c90.
SettingT<INISettingCollection> fEnterWorkshopDelay("fEnterWorkshopDelay:Controls", 1.5f);
}   // namespace f4m_142be5c90

// @f4 0x142be5d40
// `dynamic atexit destructor for 'fGamepadLookAccelPitchMult''
namespace f4m_142be5d50 {
// src: PC_PDB_2019 0x142ab0860: fGamepadLookAccelPitchMult. One definition, two functions: its dynamic initializer 0x142ab0860 and its atexit
// destructor 0x142be5d50.
SettingT<INISettingCollection> fGamepadLookAccelPitchMult("fGamepadLookAccelPitchMult:Controls", 3.0f);
}   // namespace f4m_142be5d50

// @f4 0x142be5d80
// `dynamic atexit destructor for 'fGamepadLookAccelSec''
namespace f4m_142be5d90 {
// src: PC_PDB_2019 0x142ab08d0: fGamepadLookAccelSec. One definition, two functions: its dynamic initializer 0x142ab08d0 and its atexit
// destructor 0x142be5d90.
SettingT<INISettingCollection> fGamepadLookAccelSec("fGamepadLookAccelSec:Controls", 1.1f);
}   // namespace f4m_142be5d90

// @f4 0x142be5dc0
// `dynamic atexit destructor for 'fGamepadLookAccelYawMult''
namespace f4m_142be5dd0 {
// src: PC_PDB_2019 0x142ab0940: fGamepadLookAccelYawMult. One definition, two functions: its dynamic initializer 0x142ab0940 and its atexit
// destructor 0x142be5dd0.
SettingT<INISettingCollection> fGamepadLookAccelYawMult("fGamepadLookAccelYawMult:Controls", 3.0f);
}   // namespace f4m_142be5dd0

// @f4 0x142be5e00
// `dynamic atexit destructor for 'fGamepadLookMaxRotationSpring''
namespace f4m_142be5e10 {
// src: PC_PDB_2019 0x142ab09b0: fGamepadLookMaxRotationSpring. One definition, two functions: its dynamic initializer 0x142ab09b0 and its atexit
// destructor 0x142be5e10.
SettingT<INISettingCollection> fGamepadLookMaxRotationSpring("fGamepadLookMaxRotationSpring:Controls", 20.0f);
}   // namespace f4m_142be5e10

// @f4 0x142be5e40
// `dynamic atexit destructor for 'fGamepadLookMultExponent''
namespace f4m_142be5e50 {
// src: PC_PDB_2019 0x142ab0a20: fGamepadLookMultExponent. One definition, two functions: its dynamic initializer 0x142ab0a20 and its atexit
// destructor 0x142be5e50.
SettingT<INISettingCollection> fGamepadLookMultExponent("fGamepadLookMultExponent:Controls", 0.0f);
}   // namespace f4m_142be5e50

// @f4 0x142be5e80
// `dynamic atexit destructor for 'fHorseHeadingMovementMult_G''
namespace f4m_142be5e90 {
// src: PC_PDB_2019 0x142ab0a90: fHorseHeadingMovementMult_G. One definition, two functions: its dynamic initializer 0x142ab0a90 and its atexit
// destructor 0x142be5e90.
SettingT<INISettingCollection> fHorseHeadingMovementMult_G("fHorseHeadingMovementMult:Controls", 0.75f);
}   // namespace f4m_142be5e90

// @f4 0x142be5ec0
// `dynamic atexit destructor for 'fInitialPowerAttackDelay_G''
namespace f4m_142be5ed0 {
// src: PC_PDB_2019 0x142ab0b00: fInitialPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b00 and its atexit
// destructor 0x142be5ed0.
SettingT<INISettingCollection> fInitialPowerAttackDelay_G("fInitialPowerAttackDelay:Controls", 0.3f);
}   // namespace f4m_142be5ed0

// @f4 0x142be5f00
// `dynamic atexit destructor for 'fInitialPowerBashDelay_G''
namespace f4m_142be5f10 {
// src: PC_PDB_2019 0x142ab0b70: fInitialPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b70 and its atexit
// destructor 0x142be5f10.
SettingT<INISettingCollection> fInitialPowerBashDelay_G("fInitialPowerBashDelay:Controls", 0.3f);
}   // namespace f4m_142be5f10

// @f4 0x142be5f40
// `dynamic atexit destructor for 'fLookCurveSensitivityThreshold_G''
namespace f4m_142be5f50 {
// src: PC_PDB_2019 0x142ab0be0: fLookCurveSensitivityThreshold_G. One definition, two functions: its dynamic initializer 0x142ab0be0 and its atexit
// destructor 0x142be5f50.
SettingT<INISettingCollection> fLookCurveSensitivityThreshold_G("fLookCurveSensitivityThreshold:Controls", 0.1f);
}   // namespace f4m_142be5f50

// @f4 0x142be5f80
// `dynamic atexit destructor for 'fLookGraphCoefficient1''
namespace f4m_142be5f90 {
// src: PC_PDB_2019 0x142ab0c50: fLookGraphCoefficient1. One definition, two functions: its dynamic initializer 0x142ab0c50 and its atexit
// destructor 0x142be5f90.
SettingT<INISettingCollection> fLookGraphCoefficient1("fLookGraphCoefficient1:Controls", 0.115141f);
}   // namespace f4m_142be5f90

// @f4 0x142be5fc0
// `dynamic atexit destructor for 'fLookGraphCoefficient2''
namespace f4m_142be5fd0 {
// src: PC_PDB_2019 0x142ab0cc0: fLookGraphCoefficient2. One definition, two functions: its dynamic initializer 0x142ab0cc0 and its atexit
// destructor 0x142be5fd0.
SettingT<INISettingCollection> fLookGraphCoefficient2("fLookGraphCoefficient2:Controls", -0.382666f);
}   // namespace f4m_142be5fd0

// @f4 0x142be6000
// `dynamic atexit destructor for 'fLookGraphCoefficient3''
namespace f4m_142be6010 {
// src: PC_PDB_2019 0x142ab0d30: fLookGraphCoefficient3. One definition, two functions: its dynamic initializer 0x142ab0d30 and its atexit
// destructor 0x142be6010.
SettingT<INISettingCollection> fLookGraphCoefficient3("fLookGraphCoefficient3:Controls", 2.02865f);
}   // namespace f4m_142be6010

// @f4 0x142be6040
// `dynamic atexit destructor for 'fLookGraphCoefficient4''
namespace f4m_142be6050 {
// src: PC_PDB_2019 0x142ab0da0: fLookGraphCoefficient4. One definition, two functions: its dynamic initializer 0x142ab0da0 and its atexit
// destructor 0x142be6050.
SettingT<INISettingCollection> fLookGraphCoefficient4("fLookGraphCoefficient4:Controls", -0.754499f);
}   // namespace f4m_142be6050

// @f4 0x142be6080
// `dynamic atexit destructor for 'fLookSnapToAxisStrength_G''
namespace f4m_142be6090 {
// src: PC_PDB_2019 0x142ab0e10: fLookSnapToAxisStrength_G. One definition, two functions: its dynamic initializer 0x142ab0e10 and its atexit
// destructor 0x142be6090.
SettingT<INISettingCollection> fLookSnapToAxisStrength_G("fLookSnapToAxisStrength:Controls", 0.15f);
}   // namespace f4m_142be6090

// @f4 0x142be60c0
// `dynamic atexit destructor for 'fMouseHeadingNormalizeMax''
namespace f4m_142be60d0 {
// src: PC_PDB_2019 0x142ab0ec0: fMouseHeadingNormalizeMax. One definition, two functions: its dynamic initializer 0x142ab0ec0 and its atexit
// destructor 0x142be60d0.
SettingT<INISettingCollection> fMouseHeadingNormalizeMax("fMouseHeadingNormalizeMax:Controls", 20.0f);
}   // namespace f4m_142be60d0

// @f4 0x142be6100
// `dynamic atexit destructor for 'fMouseHeadingSensitivityDefault''
namespace f4m_142be6110 {
// src: PC_PDB_2019 0x142ab0f30: fMouseHeadingSensitivityDefault. One definition, two functions: its dynamic initializer 0x142ab0f30 and its atexit
// destructor 0x142be6110.
SettingT<INISettingCollection> fMouseHeadingSensitivityDefault("fMouseHeadingSensitivityDefault:Controls", 0.03f);
}   // namespace f4m_142be6110

// @f4 0x142be6180
// `dynamic atexit destructor for 'fMouseHeadingXScale''
namespace f4m_142be6190 {
// src: PC_PDB_2019 0x142ab1010: fMouseHeadingXScale. One definition, two functions: its dynamic initializer 0x142ab1010 and its atexit
// destructor 0x142be6190.
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);
}   // namespace f4m_142be6190

// @f4 0x142be61c0
// `dynamic atexit destructor for 'fMouseHeadingYScale''
namespace f4m_142be61d0 {
// src: PC_PDB_2019 0x142ab1080: fMouseHeadingYScale. One definition, two functions: its dynamic initializer 0x142ab1080 and its atexit
// destructor 0x142be61d0.
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);
}   // namespace f4m_142be61d0

// @f4 0x142be6200
// `dynamic atexit destructor for 'fMovementAxisDeadzone_G''
namespace f4m_142be6210 {
// src: PC_PDB_2019 0x142ab10f0: fMovementAxisDeadzone_G. One definition, two functions: its dynamic initializer 0x142ab10f0 and its atexit
// destructor 0x142be6210.
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);
}   // namespace f4m_142be6210

// @f4 0x142be6240
// `dynamic atexit destructor for 'fPowerArmorExitDelay''
namespace f4m_142be6250 {
// src: PC_PDB_2019 0x142ab1160: fPowerArmorExitDelay. One definition, two functions: its dynamic initializer 0x142ab1160 and its atexit
// destructor 0x142be6250.
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);
}   // namespace f4m_142be6250

// @f4 0x142be6280
// `dynamic atexit destructor for 'fReloadReadyDelay''
namespace f4m_142be6290 {
// src: PC_PDB_2019 0x142ab11d0: fReloadReadyDelay. One definition, two functions: its dynamic initializer 0x142ab11d0 and its atexit
// destructor 0x142be6290.
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);
}   // namespace f4m_142be6290

// @f4 0x142be62c0
// `dynamic atexit destructor for 'fReverseDirThreshold_G''
namespace f4m_142be62d0 {
// src: PC_PDB_2019 0x142ab1240: fReverseDirThreshold_G. One definition, two functions: its dynamic initializer 0x142ab1240 and its atexit
// destructor 0x142be62d0.
SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);
}   // namespace f4m_142be62d0

// @f4 0x142be6300
// `dynamic atexit destructor for 'fSubsequentPowerAttackDelay_G''
namespace f4m_142be6310 {
// src: PC_PDB_2019 0x142ab12f0: fSubsequentPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab12f0 and its atexit
// destructor 0x142be6310.
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
}   // namespace f4m_142be6310

// @f4 0x142be6340
// `dynamic atexit destructor for 'fSubsequentPowerBashDelay_G''
namespace f4m_142be6350 {
// src: PC_PDB_2019 0x142ab1360: fSubsequentPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab1360 and its atexit
// destructor 0x142be6350.
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);
}   // namespace f4m_142be6350

// @f4 0x142be6380
// `dynamic atexit destructor for 'fThrowDelay_G''
namespace f4m_142be6390 {
// src: PC_PDB_2019 0x142ab13d0: fThrowDelay_G. One definition, two functions: its dynamic initializer 0x142ab13d0 and its atexit
// destructor 0x142be6390.
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);
}   // namespace f4m_142be6390

// @f4 0x142be63c0
// `dynamic atexit destructor for 'fTogglePOVDelay''
namespace f4m_142be63d0 {
// src: PC_PDB_2019 0x142ab1440: fTogglePOVDelay. One definition, two functions: its dynamic initializer 0x142ab1440 and its atexit
// destructor 0x142be63d0.
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);
}   // namespace f4m_142be63d0

// @f4 0x142be6400
// `dynamic atexit destructor for 'fTriggerLatchEngagePercent''
namespace f4m_142be6410 {
// src: PC_PDB_2019 0x142ab14b0: fTriggerLatchEngagePercent. One definition, two functions: its dynamic initializer 0x142ab14b0 and its atexit
// destructor 0x142be6410.
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);
}   // namespace f4m_142be6410

// @f4 0x142be6440
// `dynamic atexit destructor for 'fTriggerLatchReleasePercent''
namespace f4m_142be6450 {
// src: PC_PDB_2019 0x142ab1520: fTriggerLatchReleasePercent. One definition, two functions: its dynamic initializer 0x142ab1520 and its atexit
// destructor 0x142be6450.
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);
}   // namespace f4m_142be6450

// @f4 0x142be6480
// `dynamic atexit destructor for 'fZKeyDelay''
namespace f4m_142be6490 {
// src: PC_PDB_2019 0x142ab1590: fZKeyDelay. One definition, two functions: its dynamic initializer 0x142ab1590 and its atexit
// destructor 0x142be6490.
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);
}   // namespace f4m_142be6490

// @f4 0x142be64e0
// `dynamic atexit destructor for 'uPlayerControlScheme''
namespace f4m_142be64f0 {
// src: PC_PDB_2019 0x142ab1600: uPlayerControlScheme. One definition, two functions: its dynamic initializer 0x142ab1600 and its atexit
// destructor 0x142be64f0.
SettingT<INISettingCollection> uPlayerControlScheme("uPlayerControlScheme:Controls", 0u);
}   // namespace f4m_142be64f0
