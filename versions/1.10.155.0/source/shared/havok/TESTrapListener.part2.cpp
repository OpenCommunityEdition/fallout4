#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "Setting.h"

// @f4 0x140640990
// TrapTargetEntry::DataSetupFinished   testraplistener.cpp:114
namespace f4m_1406409a0 {
// src: PC_PDB_2019 0x1406409a0
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject; // +0x20
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->kHandleRefObject.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : H(rhs) {}
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);


namespace TESTrapHitEvent { enum TrapHitEventType { kHit = 0 }; }
namespace hknpMotionPropertiesId { enum Preset { kInvalid = 0xffff }; }
namespace TESObjectREFR_Events
{
    void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeType, const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTarget,
                     const hkVector4f& arLocation, const hkVector4f& arVelocity, unsigned int auiMaterial, bool abFlag, hknpMotionPropertiesId::Preset aePreset);
}

static __forceinline NiPointer<TESObjectREFR> GetRef_1406409a0(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> sp;
    BSPointerHandleManagerInterface_GetSmartPointer(ahHandle, sp);
    return sp;
}

class ZoneEntry
{
public:
    char pad00[0x1c];
    BSPointerHandle<TESObjectREFR> hRef; // +0x1c
    void* pTargets;                      // +0x20
};

class TargetEntry
{
public:
    virtual ~TargetEntry();
    bool bFlag : 1;                      // +0x08
    char pad09[0x13];
    BSPointerHandle<TESObjectREFR> hRef; // +0x1c
    char pad20[0x20];
    unsigned int uiMaterial;             // +0x40
};

class TrapTargetEntry : public TargetEntry
{
public:
    virtual void DataSetupFinished(ZoneEntry* apZone, bool abIsNewlyAdded);
};

void TrapTargetEntry::DataSetupFinished(ZoneEntry* apZone, bool abIsNewlyAdded)
{
    if (abIsNewlyAdded)
    {
        NiPointer<TESObjectREFR> spref = GetRef_1406409a0(hRef);
        if (spref)
        {
            hkVector4f trapLoc; trapLoc.setZero();
            hkVector4f trapVel; trapVel.setZero();
            const bool bFlagCopy = bFlag;
            const unsigned int uiMaterialCopy = uiMaterial;
            TESObjectREFR_Events::SendTrapHit(TESTrapHitEvent::kHit, GetRef_1406409a0(apZone->hRef), spref, trapLoc, trapVel, uiMaterialCopy, bFlagCopy, hknpMotionPropertiesId::kInvalid);
        }
    }
}
}   // namespace f4m_1406409a0

// @f4 0x140640ad0
// ActiveTriggers::ContactEvent   testraplistener.cpp:577
namespace f4m_140640ae0 {
class HandleManager;

// src: PC_PDB_2019 0x140411410 (handle type of TESObjectREFR::GetHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 0x140411410
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; reference count at 08, released through DeleteThis)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: PC_PDB_2019 0x140641870 (NiPointer<TESObjectREFR> parameter of BodyInTrigger)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: modding-community layout (scoped owner of a reference looked up by handle; releases it at scope end)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x14063baf0 (hknpBodyId is a struct; invalid value 0x7fffffff)
struct hknpBodyId
{
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    uint32_t value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;                  // 00
};

// src: reasoned layout (Havok hknpBody: transform, then the body flags; 0x90 bytes per body)
class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1, IS_DYNAMIC = 2 };

    // A body slot is in use when the body is static or dynamic.
    unsigned int isValid() const { return m_flags & (IS_STATIC | IS_DYNAMIC); }

    float m_rotation[3][4];                     // 00
    float m_position[4];                        // 30
    uint32_t m_flags;                           // 40
    uint32_t m_collisionFilterInfo;             // 44
    const void* m_shape;                        // 48
    uint64_t unk50;                             // 50
    uint64_t unk58;                             // 58
    hknpBodyId m_id;                            // 60
    uint32_t unk64;                             // 64
    uint64_t unk68;                             // 68
    uint64_t unk70;                             // 70
    uint64_t unk78;                             // 78
    uint64_t unk80;                             // 80
    uint64_t unk88;                             // 88
};

// src: PC_PDB_2019 0x1414b2500
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();   // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();   // src: PC_PDB_2019 0x1414b2640
};

// src: reasoned name (scoped read-access check on a world, released when it goes out of scope)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: reasoned layout (Havok hknpBodyManager: owning world, then the body array)
struct hknpBodyManager
{
    // Number of body slots: the array capacity without its flag bits.
    int getCapacity() const { return m_bodiesCapacityAndFlags & 0x3fffffff; }

    class hknpWorld* m_world;                   // 00
    uint64_t unk08;                             // 08
    hknpBody* m_bodies;                         // 10
    int m_bodiesSize;                           // 18
    int m_bodiesCapacityAndFlags;               // 1c
};

// src: reasoned layout (Havok hknpWorld: body manager at 10, thread-safety check at 690)
class hknpWorld
{
public:
    // Whether a body id names a body slot that is in use, read under the world's read check.
    __forceinline unsigned int isBodyInUse(hknpBodyId aBodyId)
    {
        hknpReadAccessScope access(m_threadSafetyCheck);
        return aBodyId.value() < (uint32_t)m_bodyManager.getCapacity() &&
            m_bodyManager.m_bodies[(int)aBodyId.value()].isValid();
    }

    // The body for a body id, read under the world's read check.
    __forceinline const hknpBody& readBody(hknpBodyId aBodyId)
    {
        hknpReadAccessScope access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[(int)aBodyId.value()];
    }

    virtual ~hknpWorld();                       // 00

    uint32_t m_memSizeAndRefCount;              // 08
    hknpBodyManager m_bodyManager;              // 10
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;   // 30
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088;   // 60
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;   // 90
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;   // c0
    uint64_t unk0f0, unk0f8, unk100, unk108, unk110, unk118;   // f0
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148;   // 120
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178;   // 150
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;   // 180
    uint64_t unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;   // 1b0
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;   // 1e0
    uint64_t unk210, unk218, unk220, unk228, unk230, unk238;   // 210
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268;   // 240
    uint64_t unk270, unk278, unk280, unk288, unk290, unk298;   // 270
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;   // 2a0
    uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;   // 2d0
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328;   // 300
    uint64_t unk330, unk338, unk340, unk348, unk350, unk358;   // 330
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388;   // 360
    uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;   // 390
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8;   // 3c0
    uint64_t unk3f0, unk3f8, unk400, unk408, unk410, unk418;   // 3f0
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448;   // 420
    uint64_t unk450, unk458, unk460, unk468, unk470, unk478;   // 450
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8;   // 480
    uint64_t unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;   // 4b0
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;   // 4e0
    uint64_t unk510, unk518, unk520, unk528, unk530, unk538;   // 510
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568;   // 540
    uint64_t unk570, unk578, unk580, unk588, unk590, unk598;   // 570
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;   // 5a0
    uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;   // 5d0
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628;   // 600
    uint64_t unk630, unk638, unk640, unk648, unk650, unk658;   // 630
    uint64_t unk660, unk668, unk670, unk678, unk680, unk688;   // 660
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

// src: PC_PDB_2019 0x14063baf0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x140640ae0 (pdb layout)
struct hknpEventHandlerInput
{
    hknpWorld* m_world;                         // 00
    void* m_solverData;                         // 08
    void* m_commandWriter;                      // 10
    void* m_simulationThreadContext;            // 18
    unsigned int m_bodiesAreReversed;           // 20
};

// src: reasoned layout (Havok hkCommand header, 6 bytes)
struct hkCommand
{
    uint16_t m_sizePaddedTo16;                  // 00
    uint16_t m_filterBits;                      // 02
    uint16_t m_primaryType;                     // 04
};

// src: PC_PDB_2019 0x140640ae0 (pdb layout: hkCommand base, 6 bytes)
struct hknpEvent : public hkCommand
{
};

// src: reasoned layout (Havok hknpBinaryBodyEvent: the two bodies of the event)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];                    // 08
};

// src: reasoned layout (Havok hknpTriggerEvent: entered or left)
struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Type { ENTERED = 0, EXITED = 1 };

    uint8_t unk10;                              // 10
    uint8_t m_type;                             // 11
};

namespace TESHavokUtilities {
    // src: PC_PDB_2019 0x14063baf0
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace ActiveTriggers {
    // src: PC_PDB_2019 0x140641870
    void BodyInTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arTrapRef);
    // src: PC_PDB_2019 0x140641c50
    void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arTrapRef);
    void ContactEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
}

// src: PC_PDB_2019 0x140640ae0
void ActiveTriggers::ContactEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpTriggerEvent& triggerEvent = static_cast<const hknpTriggerEvent&>(arEvent);
    // Q14: both body ids are read through one pointer to the id pair; indexing triggerEvent.m_bodyIds directly
    // gives the event and the constant 1 (also the valid flag) each other's saved registers.
    const hknpBodyId* pBodyIds = triggerEvent.m_bodyIds;

    // The trap is the reference that owns the trigger body.
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(*static_cast<const hknpBSWorld*>(arInput.m_world),
        pBodyIds[arInput.m_bodiesAreReversed]);
    if (pTrap) {
        // Q14: the holder looks the trap up in its constructor; a default holder handed to GetSmartPointer
        // clears the pointer before the handle is fetched instead of after.
        BSScopedHandleRef<TESObjectREFR> sptriggeredTrap(pTrap->GetHandle());

        // The other body entered or left the trigger; tell the trap about it if that body still exists.
        hknpBodyId otherBodyId = pBodyIds[1 - arInput.m_bodiesAreReversed];
        if (otherBodyId.isValid() && arInput.m_world->isBodyInUse(otherBodyId)) {
            if (triggerEvent.m_type == hknpTriggerEvent::ENTERED)
                BodyInTrigger(arInput.m_world->readBody(otherBodyId), sptriggeredTrap);
            else if (triggerEvent.m_type == hknpTriggerEvent::EXITED)
                BodyLeftTrigger(arInput.m_world->readBody(otherBodyId), sptriggeredTrap);
        }
    }
}
}   // namespace f4m_140640ae0

// @f4 0x140640f70
// TESTrapListener::GetListener   testraplistener.cpp:808
namespace f4m_140640f80 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140640f80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140640f80SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140640f80Array<void*> actorValueSinks;
    Unknown140640f80Array<void*> actorValuePendingRegisters;
    Unknown140640f80Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140640f80SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class hkTaskQueue;
class hkbnpPhysicsInterface;
class hknpBSWorld;
class hclBSWorld;
class bhkIWorldStepListener;
class bhkCharProxyController;
class bhkCharRigidBodyController;
class bhkWorld;
struct ZoneEntry;

// A Havok reference-counted pointer.  src: PC_PDB_2019 hkRefPtr<T>
template <class T>
class Unknown140640f80RefPtr {
public:
    T* m_pntr;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown140640f80HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// Gets told before and after each physics step.  src: PC_PDB_2019 bhkIWorldStepListener (16 bytes)
class Unknown140640f80WorldStepListener {
public:
    virtual ~Unknown140640f80WorldStepListener();

    void* pWorld;
};

// src: PC_PDB_2019 bhkCharProxyManager
class bhkCharProxyManager : public Unknown140640f80WorldStepListener {
public:
    Unknown140640f80Array<bhkCharProxyController*> ProxyControllersA;
    Unknown140640f80HashMap mProxyControllerIndex;
    // BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>
    Unknown140640f80Array<void*> DeferredCommandsA;
};

// src: PC_PDB_2019 bhkCharRigidBodyManager
class bhkCharRigidBodyManager : public Unknown140640f80WorldStepListener {
public:
    Unknown140640f80Array<bhkCharRigidBodyController*> RigidBodyControllersA;
    Unknown140640f80HashMap mRigidBodyControllerIndex;
    // BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>
    Unknown140640f80Array<void*> DeferredCommandsA;
};

// The base of every reference-counted scene object.  src: PC_PDB_2019 NiObject (NiRefObject)
// src: PC_PDB_2019 bhkTrapListener
class bhkTrapListener {
public:
    virtual ~bhkTrapListener();

    const bhkWorld* pWorld;
};

// A physics world.  src: PC_PDB_2019 bhkWorld
class bhkWorld : public NiObject {
public:
    Unknown140640f80RefPtr<hkTaskQueue> spTaskQueue;
    Unknown140640f80Array<bhkIWorldStepListener*> StepListenerA;
    Unknown140640f80RefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    __m128 Origin;
    Unknown140640f80RefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    Unknown140640f80RefPtr<hclBSWorld> spClothWorld;
    char* pClothStepBuffer;
    int32_t iClothStepBufferSize;
    int32_t eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// A cell.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::GetHavokWorld)
    bhkWorld* GetHavokWorld();
};

// Tells zone targets when references enter.  src: PC_PDB_2019 BGSZoneTargetListener
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();

    ZoneEntry* pZones;
};

// Watches trap collisions in a physics world.  src: PC_PDB_2019 TESTrapListener
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    static TESTrapListener* GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap);
    static TESTrapListener* GetListener(TESObjectREFR* apTrap);

    bool bForceUpdateAll;
};

// Returns the trap listener of the physics world the handle's reference is in.
// src: PC_PDB_2019 0x140640f80
TESTrapListener* TESTrapListener::GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap)
{
    NiPointer<TESObjectREFR> sptrap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTrap, sptrap);
    TESTrapListener* pListener = nullptr;
    if (sptrap && sptrap->pParentCell) {
        bhkWorld* pWorld = sptrap->pParentCell->GetHavokWorld();
        if (pWorld && pWorld->pTrapListener) {
            pListener = static_cast<TESTrapListener*>(pWorld->pTrapListener);
        }
    }
    return pListener;
}
}   // namespace f4m_140640f80

// @f4 0x140641070
// TESTrapListener::Update   testraplistener.cpp:848
namespace f4m_140641080 {
class TESObjectREFR;
class bhkWorld;
class TargetEntry;
struct hknpBodyId { uint32_t value; };

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle; // guessed name
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefHandle;

template <class T>
class bhkTTNode {
public:
    virtual ~bhkTTNode();
    uint32_t uiUnknown08; // meaning unknown
    bhkTTNode* next; // guessed name
};
class ZoneEntry : public bhkTTNode<RefHandle> {
public:
    virtual TargetEntry* AddTarget(RefHandle, hknpBodyId, uint32_t, bool&);
    virtual void UnknownVirtual10(bhkWorld*, bool&);
};
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* zones; // guessed name
};
class bhkTrapListener {
public:
    virtual void Update(float);
    bhkWorld* world; // guessed name
};
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    virtual void Update(float);
    bool bForceUpdateAll;
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocalFlag;
    union { void* pHeapBuffer; hknpBodyId localBody; };
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pEntry = rhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t, uint32_t);
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(!size ? 0 : static_cast<T*>(this->data) + size);
    }
    iterator RemoveAt(iterator it) {
        uint32_t index = static_cast<uint32_t>(it.pEntry - static_cast<T*>(this->data));
        Remove(index, 1);
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }
};

class BSPrecisionTimer {
public:
    int64_t start; // guessed name
};
namespace ActiveTriggers {
struct TrapTriggerInfo {
    RefHandle trigger;
    RefHandle ref;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > bodies;
    BSPrecisionTimer timer;
};
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;

// src: PC_PDB_2019 0x140641080
void TESTrapListener::Update(float)
{
    bool bshouldDelete = false;
    for (ZoneEntry* zone = zones; zone; ) {
        ZoneEntry* next = static_cast<ZoneEntry*>(zone->next);
        zone->UnknownVirtual10(world, bshouldDelete);
        zone = next;
    }
    bForceUpdateAll = false;

    BSAutoLock<BSSpinLock> lock(ActiveTriggers_TriggerDataLock);
    auto it = ActiveTriggers_ActiveTriggersA.begin();
    while (it != ActiveTriggers_ActiveTriggersA.end()) {
        if (it->bodies.size == 0) {
            it = ActiveTriggers_ActiveTriggersA.RemoveAt(it);
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140641080

// @f4 0x140641370
// TESTrapListener::contactPointRemovedCallback   testraplistener.cpp:715
namespace f4m_140641380 {
class HandleManager;
class hknpBSWorld;
class hkVector4f;
class ZoneEntry;

// src: PC_PDB_2019 0x140411410 (handle type of TESObjectREFR::GetHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 0x140411410 (user copy constructor: passed by value through a copy in memory)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; reference count at 08, released through DeleteThis)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESForm) and modding-community layout
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class Actor;

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    inline Actor* AsActor();

    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: RTTI (Actor : TESObjectREFR)
class Actor : public TESObjectREFR
{
};

// src: modding-community layout (form type 0x41 is an actor reference)
// The reference as an actor when it is one, else null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 0x140437ae0 (NiPointer<TESObjectREFR> parameters of SendTrapHit)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: modding-community layout (scoped owner of a reference looked up by handle; releases it at scope end)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};

// src: PC_PDB_2019 0x14063baf0 (hknpBodyId is a struct)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;                  // 00
};

// src: PC_PDB_2019 0x140641380 (pdb layout; the two hkVector4f members are written as SSE values)
struct hknpCollisionResult
{
    // src: reasoned layout (Havok hknpCollisionResult::BodyInfo, 0x18 bytes)
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // 00
        uint32_t m_shapeKey;                    // 04
        uint16_t m_shapeMaterialId;             // 08
        uint32_t m_shapeCollisionFilterInfo;    // 0c
        uint64_t m_shapeUserData;               // 10
    };

    __m128 m_position;                          // 00
    __m128 m_normal;                            // 10
    float m_fraction;                           // 20
    BodyInfo m_queryBodyInfo;                   // 28
    BodyInfo m_hitBodyInfo;                     // 40
    uint32_t m_queryType;                       // 58
    uint32_t m_hitResult;                       // 5c
};

// src: reasoned layout (bhkWorld: its Havok world at 60)
class bhkWorld
{
public:
    virtual ~bhkWorld();

    uint32_t m_uiRefCount;                      // 08
    uint64_t unk10, unk18, unk20, unk28;        // 10
    uint64_t unk30, unk38, unk40, unk48;        // 30
    uint64_t unk50, unk58;                      // 50
    hknpBSWorld* m_pWorld;                      // 60
};

// src: PC_PDB_2019 0x140641380 (TESTrapListener base at 10; the world it listens to at 08)
class bhkTrapListener
{
protected:
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& arCollision);

public:
    bhkWorld* m_pWorld;                         // 08
};

// src: PC_PDB_2019 0x14062ffa0 (TESTrapListener base at 00; one pointer at 08, cleared by the constructor)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();

    // src: PC_PDB_2019 0x14062ffa0
    ZoneEntry* RemoveTargetFromZone(hknpBodyId aZoneBodyId, BSPointerHandle<TESObjectREFR> ahTarget);

    void* m_pZones;                             // 08
};

// src: PC_PDB_2019 0x140641380 (pdb layout: BGSZoneTargetListener at 00, bhkTrapListener at 10)
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& arCollision);

public:
    bool bForceUpdateAll;                       // 20
};

// src: reasoned names (the trap hit events of the scripts: OnTrapHitStart, OnTrapHitStop)
struct TESTrapHitEvent
{
    enum TrapHitEventType { TRAP_HIT_START = 0, TRAP_HIT_STOP = 1 };
};

// src: PC_PDB_2019 0x140437ae0 (Havok motion properties preset; 0xffff is the invalid id)
struct hknpMotionPropertiesId
{
    enum Preset { INVALID = 0xffff };
};

namespace TESHavokUtilities {
    // src: PC_PDB_2019 0x14063baf0
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace TESObjectREFR_Events {
    // src: PC_PDB_2019 0x140437ae0
    void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeType, const NiPointer<TESObjectREFR>& arTrap,
        const NiPointer<TESObjectREFR>& arTarget, const hkVector4f& arVelocity, const hkVector4f& arPosition,
        unsigned int auiMaterial, bool abInitialHit, hknpMotionPropertiesId::Preset aeMotionType);
}

// src: PC_PDB_2019 0x140641380
bool TESTrapListener::contactPointRemovedCallback(const hknpCollisionResult& arCollision)
{
    // Q14: the result is declared first, before the world and the two references; declared after the two
    // references the actor test reads the call result register instead of the saved target, and set straight
    // from the removal (no false preset) the function keeps one saved register less.
    bool bRemoved = false;

    // The trap owns the hit body; the target is the body that touched it.
    const hknpBSWorld& rWorld = *m_pWorld->m_pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(rWorld, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(rWorld, arCollision.m_queryBodyInfo.m_bodyId);
    if (pTrap && pTarget && pTarget->AsActor()) {
        // The actor is no longer in the trap's zone.
        bRemoved = RemoveTargetFromZone(arCollision.m_hitBodyInfo.m_bodyId, pTarget->GetHandle()) != 0;
        if (bRemoved) {
            // Q14: hkVector4f is only declared in this unit, so the two vectors, which the stop event does not
            // use, are SSE values of the same size and alignment handed over as hkVector4f references; two
            // hkVector4f locals give the same code.
            __m128 kVelocity;
            __m128 kPosition;

            // Tell the scripts that the trap stopped hitting the actor.
            BSScopedHandleRef<TESObjectREFR> sptarget(pTarget->GetHandle());
            BSScopedHandleRef<TESObjectREFR> sptrap(pTrap->GetHandle());
            TESObjectREFR_Events::SendTrapHit(TESTrapHitEvent::TRAP_HIT_STOP, sptrap, sptarget,
                reinterpret_cast<const hkVector4f&>(kVelocity), reinterpret_cast<const hkVector4f&>(kPosition), 0,
                false, hknpMotionPropertiesId::INVALID);
        }
    }
    return bRemoved;
}
}   // namespace f4m_140641380

// @f4 0x140641860
// ActiveTriggers::BodyInTrigger   testraplistener.cpp:342
#pragma push_macro("VSLOT")
#pragma push_macro("VSLOT10")
namespace f4m_140641870 {
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

class BGSKeyword;
class TBO_InstanceData;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BSTEventSinkA_ { public: virtual void ProcessEventA_(); };
class BSTEventSinkB_ { public: virtual void ProcessEventB_(); };
class BSTEventSinkC_ { public: virtual void ProcessEventC_(); };
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
};

class TESBoundObject : public TESForm
{
public:
};

class NiAVObject;

class TESActorBaseData
{
public:
    uint8_t unk000[0x1ac];
    int32_t iLevel;
};

#define VSLOT(n) virtual void VSlot##n();
#define VSLOT10(a) VSLOT(a##0) VSLOT(a##1) VSLOT(a##2) VSLOT(a##3) VSLOT(a##4) VSLOT(a##5) VSLOT(a##6) VSLOT(a##7) VSLOT(a##8) VSLOT(a##9)

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkA_, public BSTEventSinkB_, public BSTEventSinkC_, public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    VSLOT10(0) VSLOT10(1) VSLOT10(2) VSLOT10(3) VSLOT10(4) VSLOT10(5) VSLOT10(6)
    VSLOT10(7) VSLOT10(8) VSLOT10(9) VSLOT10(10) VSLOT10(11) VSLOT10(12) VSLOT10(13)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143)
    virtual TESActorBaseData* GetActorBaseData() const;
    VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT10(15) VSLOT10(16) VSLOT10(17)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    virtual bool IsDead(bool abNotEssential) const;

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    TESBoundObject* GetObjectReference() const { return pObjectReference; }
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t unk058[0x88];
    TESBoundObject* pObjectReference;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
    void HandleMustStopTrigger();
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arRef, TESObjectREFR& arActivator);
};

struct hknpBodyId
{
public:
    uint32_t serialAndIndex;
};

class hknpBody
{
public:
    uint8_t unk00[0x44];
    uint32_t m_collisionFilterInfo;
    uint8_t unk48[0x18];
    hknpBodyId m_id;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);

    uint8_t unk00[0x10];
    NiAVObject* pSceneObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    const void* QBuffer() const { return bLocal ? (const void*)aBuffer : pHeap; }

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeap;
        char aBuffer[8];
    };
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    uint32_t Add(const T& arItem);
    T& operator[](uint32_t auiIndex) { return ((T*)Allocator::data)[auiIndex]; }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BSPrecisionTimer
{
public:
    static int64_t GetTimer();
};

class BSPrecisionTimeStamp
{
public:
    BSPrecisionTimeStamp() : iTime(BSPrecisionTimer::GetTimer()) {}
    void Reset() { iTime = BSPrecisionTimer::GetTimer(); }
    float ElapsedTime() const;

    int64_t iTime;
};

namespace ActiveTriggers
{
    struct TrapTriggerInfo
    {
        TrapTriggerInfo(BSPointerHandle<TESObjectREFR> ahTrap, BSPointerHandle<TESObjectREFR> ahTriggered) : hTrap(ahTrap), hTriggered(ahTriggered)
        {
            Timer.Reset();
        }

        BSPointerHandle<TESObjectREFR> hTrap;
        BSPointerHandle<TESObjectREFR> hTriggered;
        BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > Bodies;
        BSPrecisionTimeStamp Timer;
    };

    __declspec(noalias) bool CompareTrapTriggerInfo(const TrapTriggerInfo& arA, const TrapTriggerInfo& arB);
    void BodyInTrigger(const hknpBody& arHitBody, NiPointer<TESObjectREFR>& arspTriggerRef);
}

template <>
class BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Add(const ActiveTriggers::TrapTriggerInfo& arItem);
    ActiveTriggers::TrapTriggerInfo& operator[](uint32_t auiIndex) { return ((ActiveTriggers::TrapTriggerInfo*)data)[auiIndex]; }
};

class BGSDefaultObjectManager
{
public:
    uint8_t unk000[0x690];
    BGSKeyword* pMustStopKeyword;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDestructibleObjectForm
{
public:
    struct Data
    {
        uint32_t uiHealth;
        uint8_t cNumStages;
        uint8_t cFlags;
    };

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);

    void* pVTable;
    Data* pData;
};

class TaskQueueInterface
{
public:
    void QueueScriptFunctionCall(uint32_t auiFunction, TESObjectREFR* apRef, ...);
};

namespace TESObjectREFR_Events
{
    void SendTrigger(const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTriggered);
    void SendTriggerEnter(const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTriggered);
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern SettingT<INISettingCollection> fTriggerEventDelayMS;

// src: PC_PDB_2019 0x140641870
void ActiveTriggers::BodyInTrigger(const hknpBody& arHitBody, NiPointer<TESObjectREFR>& arspTriggerRef)
{
    bhkNPCollisionObject* pcollision = bhkNPCollisionObject::Getbhk(arHitBody);
    if (!pcollision)
        return;
    TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pcollision->pSceneObject);
    if (!pref)
        return;
    if (arspTriggerRef->pObjectReference->formType == 0x1b && !TESObjectACTI::GetCanInteract(*pref, *arspTriggerRef))
        return;

    Actor* pactor = pref->formType == 0x41 ? static_cast<Actor*>(pref) : 0;
    bool bcheckDead = pactor && (arHitBody.m_collisionFilterInfo & 0x7f) != 0x1e;
    bool bdead = pref->IsDead(false) || (pactor && pactor->IsKnockedOut());
    if (bcheckDead && !bdead)
        return;

    BSAutoLock<BSSpinLock> locker(ActiveTriggers_TriggerDataLock);
    BSPointerHandle<TESObjectREFR> htriggeredRef = pref->GetHandle();
    TrapTriggerInfo temp(arspTriggerRef->GetHandle(), htriggeredRef);

    uint32_t uiindex = (uint32_t)-1;
    TrapTriggerInfo* pinfos = 0;
    const uint32_t uisize = ActiveTriggers_ActiveTriggersA.size;
    uint32_t i = 0;
    if (uisize)
    {
        pinfos = (TrapTriggerInfo*)ActiveTriggers_ActiveTriggersA.data;
        for (; i < uisize; ++i)
        {
            if (uiindex != (uint32_t)-1)
                break;
            if (CompareTrapTriggerInfo(pinfos[i], temp))
                uiindex = i;
        }
    }

    if (uiindex != (uint32_t)-1)
    {
        AddUnique(pinfos[uiindex].Bodies, arHitBody.m_id);
        const float fdelay = fTriggerEventDelayMS.uValue.f;
        if (ActiveTriggers_ActiveTriggersA[uiindex].Timer.ElapsedTime() > fdelay)
        {
            {
                NiPointer<TESObjectREFR> sptriggered;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htriggeredRef, sptriggered);
                TESObjectREFR_Events::SendTrigger(arspTriggerRef, sptriggered);
            }
            ActiveTriggers_ActiveTriggersA[uiindex].Timer.Reset();
        }
    }
    else
    {
        temp.Bodies.Add(arHitBody.m_id);
        ActiveTriggers_ActiveTriggersA.Add(temp);
        if (pactor && pactor == TESObjectREFR_pPlayerRefr)
        {
            BGSKeyword* pkeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pMustStopKeyword;
            if (pkeyword && arspTriggerRef->HasKeyword(pkeyword, 0))
                pactor->HandleMustStopTrigger();
        }
        {
            NiPointer<TESObjectREFR> sptriggered;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htriggeredRef, sptriggered);
            TESObjectREFR_Events::SendTriggerEnter(arspTriggerRef, sptriggered);
        }
        if (pactor && pactor->GetActorBaseData()->iLevel >= 2)
        {
            BGSDestructibleObjectForm* pdestructible = BGSDestructibleObjectForm::GetDestructionForm(arspTriggerRef->GetObjectReference());
            if (pdestructible && pdestructible->pData && (pdestructible->pData->cFlags & 2) > 0)
                TaskQueueInterface_pInstance->QueueScriptFunctionCall(0x116c, arspTriggerRef, (double)(float)pdestructible->pData->uiHealth);
        }
    }
}
}   // namespace f4m_140641870
#pragma pop_macro("VSLOT")
#pragma pop_macro("VSLOT10")

// @f4 0x1406423a0
// <lambda_fcd86065518896d613a06576ac24d166>::operator()   testraplistener.cpp:773
namespace f4m_1406423b0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad0[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->handleRefObject.DecRefCount(); }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};

class hknpBody;

namespace ActiveTriggers {
void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arspTrigger);
}

struct BodyLeftFunctor
{
    const hknpBody* pBody;

    int operator()(BSPointerHandle<TESObjectREFR>& ahTrigger) const;
};

// src: PC_PDB_2019 0x1406423b0
int BodyLeftFunctor::operator()(BSPointerHandle<TESObjectREFR>& ahTrigger) const
{
    NiPointer<TESObjectREFR> spTrigger;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTrigger, spTrigger);
    ActiveTriggers::BodyLeftTrigger(*pBody, spTrigger);
    return 1;
}
}   // namespace f4m_1406423b0

// @f4 0x1429d9f20
// `dynamic initializer for 'fTrapHitEventDelayMS''   testraplistener.cpp:54
namespace f4m_1429d9f30 {
// src: PC_PDB_2019 0x1429d9f30: fTrapHitEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9f30 and its atexit
// destructor 0x142b70760.
SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
}   // namespace f4m_1429d9f30

// @f4 0x1429d9f90
// `dynamic initializer for 'fTriggerEventDelayMS''   testraplistener.cpp:55
namespace f4m_1429d9fa0 {
// src: PC_PDB_2019 0x1429d9fa0: fTriggerEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9fa0 and its atexit
// destructor 0x142b707a0.
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);
}   // namespace f4m_1429d9fa0

// @f4 0x142b70750
// `dynamic atexit destructor for 'fTrapHitEventDelayMS''
namespace f4m_142b70760 {
// src: PC_PDB_2019 0x1429d9f30: fTrapHitEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9f30 and its atexit
// destructor 0x142b70760.
SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
}   // namespace f4m_142b70760

// @f4 0x142b70790
// `dynamic atexit destructor for 'fTriggerEventDelayMS''
namespace f4m_142b707a0 {
// src: PC_PDB_2019 0x1429d9fa0: fTriggerEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9fa0 and its atexit
// destructor 0x142b707a0.
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);
}   // namespace f4m_142b707a0
