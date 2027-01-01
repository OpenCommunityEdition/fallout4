#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "OBJ_REFR.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <stddef.h>
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1411f85e0
// CombatPathUtilities::CreateAnimatedPath   combatpathutilities.cpp:293
namespace f4m_1411f85f0 {
class Actor;
class NiPoint3;

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

template <class T>
class CombatFlagsT {
public:
    T iFlags;
};

class CombatPath {
public:
    unsigned char pad00[0x50];
};

class CombatAnimatedPath : public CombatPath {
public:
    CombatAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

};

class CombatPathUtilities {
public:
    static CombatPath* CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);
};

// src: PC_PDB_2019 0x1411f85f0
CombatPath* CombatPathUtilities::CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags)
{
    return new CombatAnimatedPath(apActor, arPoint, aFlags);
}
}   // namespace f4m_1411f85f0

// @f4 0x1411f8660
// CombatPathUtilities::CreateOrbitPath   combatpathutilities.cpp:306
namespace f4m_1411f8670 {
class Actor;
class CombatPath;
class TESForm;

// A location in a worldspace.  src: PC_PDB_2019 (layout)
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
};

// The flag sets' common base. It has a destructor of its own: that is what keeps a copy of a flag set in memory
// (the game stores the changed flags to a stack slot before passing them by value); its name is not known.
class CombatFlagsBase
{
public:
    ~CombatFlagsBase() {}
};

// A set of path flags.
template <class T>
class CombatFlagsT : public CombatFlagsBase
{
public:
    void Set(T aiFlags) { iFlags |= aiFlags; }

    T iFlags;
};

// The default destination radius.
extern float CombatPath_DEFAULT_RADIUS;

class BSPathingRequest
{
public:
    // The scalar deleting destructor (vtable slot 0), called with 1 to free the object.
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long iRefCount;   // 0x08
};

// A reference to an object that counts its own references.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// A path request to orbit around the destination.
class CombatPathRequestOrbit
{
public:
    explicit CombatPathRequestOrbit(float afRadius);

    BSTSmartPointer<BSPathingRequest> spRequest;   // 0x00
    float fRadius;                                 // 0x08
};

// Where a path should end: a point in a space and how close counts as arrived.
class CombatPathDestinationLocation
{
public:
    explicit CombatPathDestinationLocation(const BGSWorldLocation& arLocation)
        : kLocation(arLocation.kLocation), pSpace(arLocation.pSpace), fRadius(CombatPath_DEFAULT_RADIUS)
    {
    }

    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
    float fRadius;           // 0x18
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters);

protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const REQUEST& arRequest, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8670
// Builds a path that orbits a world location at a radius.
CombatPath* CombatPathUtilities::CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation kDestination(arDestinationWorldLoc);
    CombatPathRequestOrbit kRequest(afOrbitRadius);
    CombatFlagsT<__int64> kParameters(aParameters);
    kParameters.Set(0x400);
    return CreateCombatPath(apActor, kRequest, kDestination, kParameters);
}
}   // namespace f4m_1411f8670

// @f4 0x1411f8700
// CombatPathUtilities::CreateLandingPath   combatpathutilities.cpp:322
namespace f4m_1411f8710 {
class Actor;
class BGSInventoryList;
class CombatPath;
struct LOADED_REF_DATA;
class TESForm;
class TESObjectCELL;

// A world position and the cell or worldspace it belongs to (0x18 bytes).
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // 00
    TESForm* pSpace;  // 10
};

// Path destination holding a world location and goal radius (0x20 bytes).
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Destination;  // 00
    float fRadius;                 // 18
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

class CombatPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~CombatPathingRequest();
};

// Private stand-in of the flag-only TESObjectREFR.h, which does not declare GetWorldLocation.
class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;

    uint8_t unk00[0xb8];
    TESObjectCELL* pParentCell;         // b8
    OBJ_REFR data;                      // c0
    LOADED_REF_DATA* pLoadedData;       // f0
    BGSInventoryList* pInventoryList;   // f8
    uint8_t unk100[0x8];                // 100
    unsigned short usRefScale;          // 108
    unsigned char eModelState;          // 10a
    bool bPredestroyed;                 // 10b
    uint8_t unk10c[4];
};

// CombatPath::DEFAULT_RADIUS (-1.0f), unnamed in the shared symbol map.
extern const float CombatPath_DEFAULT_RADIUS;

enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType, float afSearchRadius);

    ~CombatPathRequestLanding()
    {
        CombatPathingRequest* p = pRequest;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }

    CombatPathingRequest* pRequest;                                               // 00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;   // 08
    float fHeading;                                                               // 0c
    LANDING_TYPE eLandingType;                                                    // 10
    float fSearchRadius;                                                          // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                         CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8710
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                                   CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    float fRadius = CombatPath_DEFAULT_RADIUS;
    // Q14: copy through __restrict pointers in this function so the back end hoists loads ahead of stores and reuses xmm0 for z.
    const BGSWorldLocation* __restrict pWorldLocation = &apLandingRef->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Destination;
    location.fRadius = fRadius;
    pLocation->Point.x = pWorldLocation->Point.x;
    pLocation->Point.y = pWorldLocation->Point.y;
    pLocation->Point.z = pWorldLocation->Point.z;
    pLocation->pSpace = pWorldLocation->pSpace;
    CombatPathRequestLanding landRequest(apLandingRef, apLandingRef->data.Angle.z, aeLandingType, 0.0f);

    return CreateCombatPath<CombatPathRequestLanding, CombatPathDestinationLocation>(apActor, landRequest, location, aParameters | 0x400);
}
}   // namespace f4m_1411f8710

// @f4 0x1411f8910
// CombatPathUtilities::CreateFlyingAttackPath   combatpathutilities.cpp:370
namespace f4m_1411f8920 {
class Actor;
class CombatPath;
class CombatPathDestinationNone;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    ~BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatPathRequestData
{
public:
    virtual void DeleteThis(unsigned int);
    void DecRefCount() { if (!_InterlockedDecrement(&uiRefCount)) DeleteThis(1); }
    volatile long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class CombatPathRequestFlyingAttack
{
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget);

    NiPointer<CombatPathRequestData> spData;
    uint64_t data08[2];
};

template <class T>
class CombatFlagsT
{
public:
    struct Value { T v; Value(T a) : v(a) {} };
    CombatFlagsT(T f) : Flags(f) {}
    Value Flags;
};
class CombatPathUtilities
{
public:
    static CombatPath* CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters);
protected:
    template <class Req, class Dest>
    static CombatPath* CreateCombatPath(Actor* apActor, const Req& arRequest, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8920
CombatPath* CombatPathUtilities::CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestFlyingAttack flyingAttackRequest(apTarget->GetHandle());
    return CreateCombatPath<CombatPathRequestFlyingAttack, CombatPathDestinationNone>(apActor, flyingAttackRequest, CombatFlagsT<__int64>(aParameters.Flags.v | 0x400));
}
}   // namespace f4m_1411f8920

// @f4 0x1411f8e10
// CombatPathUtilities::GetChildPath   combatpathutilities.cpp:483
namespace f4m_1411f8e20 {
extern const char DAT_142d09110[]; // "CombatCoveredPath"
extern unsigned int DAT_145a59524; // CombatCoveredPath::GetClassType class type
extern unsigned int DAT_145a59528; // CombatCoveredPath::GetClassType static guard

// src: PDB 1.10.155
struct AITimer
{
    int iTimer;
    float fTimer;
};

// src: PDB 1.10.155
struct BSUntypedPointerHandle
{
    unsigned int uiHandle;
};

// src: PDB 1.10.155
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
class CombatObjectBase : public NiRefObject
{
public:
    static unsigned int GenerateClassType(const char* apClassName); // 0x14108a550
};

// src: PDB 1.10.155
class CombatObject : public CombatObjectBase
{
};

// src: PDB 1.10.155
class CombatPathController : public CombatObject
{
};

// src: PDB 1.10.155
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kStateNone = 0
    };
    enum SPEED
    {
        kSpeedNone = 0
    };

    virtual unsigned int GetObjectType();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int auiPoint);
    virtual bool GetPathDestination_2(void* apLocation);
    virtual bool GetPathDistance(float* apfDistance);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float afDistance, void* apLocation);
    virtual void SetSpeed(float afSpeed);
    virtual void SetSpeed_2(SPEED aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiPoint);
    virtual void* GetRequest();
    virtual void* GetPathingRequest();
    virtual unsigned int GetPathType() const;

    BSUntypedPointerHandle hActor;         // 0x10
    STATE eState;                          // 0x14
    STATE eLastState;                      // 0x18
    SPEED eSpeed;                          // 0x1c
    AITimer RetryTimer;                    // 0x20
    AITimer WaitTimer;                     // 0x28
    NiPointer<CombatPathController> spPathController; // 0x30
    int iFlags;                            // 0x38
};

// src: PDB 1.10.155
class CombatCoveredPath : public CombatPath
{
public:
    static unsigned int GetClassType()
    {
        unsigned int uiClassType;

        if ((DAT_145a59528 & 1) == 0)
        {
            DAT_145a59528 |= 1;
            uiClassType = CombatObjectBase::GenerateClassType(DAT_142d09110);
            DAT_145a59524 = uiClassType;
        }
        else
        {
            uiClassType = DAT_145a59524;
        }
        return uiClassType;
    }

    STATE eInternalState;                  // 0x40
    NiPointer<CombatPath> spCoveredPath;   // 0x48
};

// src: PDB 1.10.155
class CombatPathUtilities
{
public:
    static CombatPath* GetChildPath(const CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411f8e20
CombatPath* CombatPathUtilities::GetChildPath(const CombatPath* apPath)
{
    const NiPointer<CombatPath>& rChildPath = static_cast<const CombatCoveredPath*>(apPath)->spCoveredPath;

    return apPath->GetPathType() == CombatCoveredPath::GetClassType() ?
        rChildPath : NiPointer<CombatPath>();
}
}   // namespace f4m_1411f8e20

// @f4 0x1411f9570
// CombatPathUtilities::CheckUseCoveredPath   combatpathutilities.cpp:644
namespace f4m_1411f9580 {
extern uint32_t BSUntypedPointerHandle_hNull;
extern float DAT_14371ea70;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor;

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : kHandle() {}
    BSPointerHandle(uint32_t auiBits) : kHandle(auiBits) {}

    Handle kHandle;
};

typedef BSPointerHandle<Actor> ActorHandle;

class HandleManager;

struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

class CombatGroup {
public:
    bool GetTargetObserved(Actor* apTarget) const;
};

class CombatController {
public:
    ActorHandle GetTargetHandle() const { return hTarget; }
    Actor* GetCachedTarget() const { return pCachedTarget; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    uint64_t unk00[8];
    CombatGroup* pCombatGroup;
    uint64_t unk48[4];
    uint32_t unk68;
    ActorHandle hTarget;
    uint64_t unk70[34];
    Actor* pCachedTarget;
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    bool TESObjectREFR_IsCellAttached();
};

class Actor : public TESObjectREFR {
public:
    bool CanEnterCover() const;
    bool CanUseCover() const;
    bool IsFleeing();

    uint64_t unk30[95];
    CombatController* pCombatController;
};

float CombatUtilities_CalculateAttackRange(Actor* apTarget, Actor* apActor);

class CombatHandlePtr {
public:
    CombatHandlePtr(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const ActorHandle*>(&BSUntypedPointerHandle_hNull) : arHandle)
    {
        spActor.pObject = 0;
        if (hHandle.kHandle.iBits != 0) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hHandle, spActor);
            pActor = spActor.pObject;
        } else {
            pActor = pCached;
        }
    }

    Actor* const& GetPtr() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
    Actor* pCached;
    ActorHandle hHandle;
};

template <class T>
class CombatFlagsT {
public:
    bool TestAny(T aMask) const { return (Flags & aMask) != 0; }
    bool TestBit(int aBit) const { return ((static_cast<uint64_t>(Flags) >> aBit) & 1) != 0; }

    T Flags;
};

class CombatPathUtilities {
protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aParameters);
};

static inline bool IsBeyondCoverMaxRange(Actor* apTarget, Actor* apActor) {
    const float fMaxRange = DAT_14371ea70;
    return CombatUtilities_CalculateAttackRange(apTarget, apActor) > fMaxRange;
}

// src: PC_PDB_2019 0x1411f9580
bool CombatPathUtilities::CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aParameters) {
    bool bUseCovered = false;
    if (apActor->CanEnterCover() && apActor->CanUseCover() && apActor->TESObjectREFR_IsCellAttached() && !apActor->IsFleeing()) {
        if (!aParameters.TestAny(0x10400)) {
            if (aParameters.TestBit(11)) {
                bUseCovered = true;
            } else if (apActor->pCombatController) {
                CombatController* pController = apActor->pCombatController;
                CombatHandlePtr sptarget(pController->GetCachedTarget(), pController->GetTargetHandle());
                Actor* pTarget = sptarget.GetPtr();
                if (pTarget) {
                    if (!apActor->pCombatController->GetCombatGroup()->GetTargetObserved(pTarget) ||
                        IsBeyondCoverMaxRange(pTarget, apActor)) {
                        bUseCovered = true;
                    }
                }
            }
        }
    }
    return bUseCovered;
}
}   // namespace f4m_1411f9580

// @f4 0x1411fa0f0
// CombatApproachTargetPathController::SaveGame   combatpathutilities.cpp:866
namespace f4m_1411fa100 {
// src: PC_PDB_2019 0x1411fa100 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base, the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
class CombatPath
{
public:
    enum SPEED
    {
    };
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatApproachTargetPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// Saves the path controller, then the target the handle names (none when the handle is stale), the inner and outer
// radius and pathing distance, the flags, the speed and the update timer. The speed, an enumeration, goes through
// SaveDataEndian with its own size, as the game's code calls it. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void CombatApproachTargetPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fInnerRadius, sizeof(fInnerRadius), 0);
    apSaveGameBuffer->SaveData(&fOuterRadius, sizeof(fOuterRadius), 0);
    apSaveGameBuffer->SaveData(&fPathingDistance, sizeof(fPathingDistance), 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1411fa100

// @f4 0x1411fa3c0
// CombatFollowTargetPathController::Start   combatpathutilities.cpp:913
namespace f4m_1411fa3d0 {
class HandleManager;
class CombatController;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
    uint8_t referenceData[0x328 - 0x30];

public:
    CombatController* pCombatController;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);
extern "C" float AITimer_fTimer;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class CombatAimController : public NiRefObject {
public:
    enum PRIORITY { kMatchTargetPriority = 3 };

    bool CanUpdate() const { return bUpdateDisabled == 0; }

    void Start()
    {
        if (AITimer_fTimer - fLastUpdate >= fUpdateInterval && CanUpdate())
            Update();
    }

private:
    virtual void ReservedSlot2();
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual bool CheckAim(float time);
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void Update();

    uint8_t aimData[0x34 - 0x10];
    unsigned int : 1;
    unsigned int bUpdateDisabled : 1;
    float fLastUpdate;
    float fUpdateInterval;
};

class CombatMatchTargetAimController : public CombatAimController {
public:
    CombatMatchTargetAimController(CombatController* apController, BSPointerHandle<Actor> ahTarget,
        PRIORITY aePriority);

    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }
};

template <class T>
class CombatFlagsT {
public:
    bool Test(T mask) const { return (iFlags & mask) != 0; }
    void Set(T mask) { iFlags |= mask; }

private:
    T iFlags;
};

class CombatPath {
    uint8_t pathData[0x10];

public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathController : public NiRefObject {
    virtual void ReservedSlot2();
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);
    virtual void ReservedSlot5();

public:
    virtual void Start(CombatPath* apPath);

private:
    uint8_t pathControllerData[0x8];
};

class CombatFollowTargetPathController : public CombatPathController {
public:
    void Start(CombatPath* apPath) override;

private:
    enum { kSkipAimController = 1, kStartedAimController = 2 };

    BSPointerHandle<Actor> hTarget;
    uint8_t followData[0x28 - 0x1c];
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

template <class T>
class CombatHandlePtrProxy {
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, pointer);
        resolved = pointer.get();
    }

    T* get() const { return resolved; }
    T* operator->() const { return resolved; }

private:
    // The owning pointer keeps the resolved object alive for the proxy's lifetime.
    NiPointer<T> pointer;
    T* resolved;
};

// src: PC_PDB_2019 0x1411fa3d0
void CombatFollowTargetPathController::Start(CombatPath* apPath)
{
    __declspec(align(16)) CombatHandlePtrProxy<Actor> spactor(apPath->hActor);

    if (spactor.get()) {
        if (spactor->pCombatController && !Flags.Test(kSkipAimController)) {
            spAimController = new CombatMatchTargetAimController(spactor->pCombatController, hTarget,
                CombatAimController::kMatchTargetPriority);
            spAimController->Start();
            Flags.Set(kStartedAimController);
        }
    }
}
}   // namespace f4m_1411fa3d0

// @f4 0x1411fa9b0
// CombatFollowTargetPathController::SaveGame   combatpathutilities.cpp:999
namespace f4m_1411fa9c0 {
// src: PC_PDB_2019 0x1411fa9c0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base, the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base: CombatAimControllerBase, itself a combat object)
class CombatAimController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatFollowTargetPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
    AITimer UpdateTimer;
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

// Saves the path controller, then the target the handle names (none when the handle is stale), the distance to keep,
// the update timer, the aim controller and the flags. The metadata argument is unused by these writes and the game's
// code shows no value for it: written 0.
void CombatFollowTargetPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1411fa9c0

// @f4 0x1411fbbf0
// CombatPathingGoalPolicyFollow::SaveGame   combatpathutilities.cpp:1264
namespace f4m_1411fbc00 {
class HandleManager;
class CombatPathingGoalPolicyFollow;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

private:
    friend class CombatPathingGoalPolicyFollow;

    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BGSSaveLoadBuffer {
    friend class CombatPathingGoalPolicyFollow;

    uint8_t* data;
};

class BGSSaveGameBuffer {
    friend class CombatPathingGoalPolicyFollow;

public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

class CombatPathingSolution {
public:
    BSTSmartPointer<BSPathingSolution> spPath;
    float fPathParameter;
};

class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0();
    virtual bool DoWrite(float value);

private:
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();

public:
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>& solution);

private:
    virtual void ReservedSlot14();

public:
    virtual ~BSPathingStreamWrite();
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    ~PathingStreamSaveGame() override;

private:
    BGSSaveGameBuffer* pSaveGameBuffer;
};

class CombatPathingGoalPolicyFollow {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t goalPolicyData[0x28];
    BSPointerHandle<Actor> hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    uint8_t goalLocationData[0x20];
    CombatPathingSolution TargetPath;
};

static_assert(offsetof(CombatPathingSolution, fPathParameter) == 0x8, "Path parameter offset");
static_assert(sizeof(CombatPathingGoalPolicyFollow) == 0x68, "Follow policy layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "Save buffer layout");
static_assert(sizeof(PathingStreamSaveGame) == 0x10, "Save stream layout");

// src: PC_PDB_2019 0x1411fbc00
void CombatPathingGoalPolicyFollow::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        __declspec(align(16)) NiPointer<Actor> target = { nullptr };
        BSPointerHandle<Actor> handle = hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, target);
        Actor* actor = target.object;
        apSaveGameBuffer->SaveFormID(actor, 0);
        if (actor) {
            BSHandleRefObject* referencedObject = actor;
            if ((_InterlockedDecrement(&referencedObject->refCountAndHandle) & 0x3ff) == 0)
                referencedObject->DeleteThis();
        }
    }

    {
        const float value = fTargetAimHeading;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fTargetRadius;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fDistance;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    PathingStreamSaveGame saveStream(apSaveGameBuffer);
    BSPathingStreamWrite& stream = saveStream;
    stream.DoWritePathingSolution(TargetPath.spPath);
    stream.DoWrite(TargetPath.fPathParameter);
}
}   // namespace f4m_1411fbc00

// @f4 0x1411fbd30
// CombatPathingGoalPolicyFollow::LoadGame   combatpathutilities.cpp:1277
namespace f4m_1411fbd40 {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool Unknown20();
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(void* apSolution);
};

// A pathing stream over a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> > {
        static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arValue)
        {
            return arStream.Unknown70(&arValue);
        }
    };
}

class BSNavmesh;
class CombatNavmeshSearch;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
class BSFastNavmeshTriHandle {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

// A path an actor follows and how far along it is.  src: PC_PDB_2019 CombatPathingSolution
class CombatPathingSolution {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >::Read(stream, spPath);
        BSPathingStream::Trait<float>::Read(stream, fPosition);
    }

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// A BSTTuple3<unsigned int, float, NiPoint3>.  src: PC_PDB_2019 BSTTuple3
struct Unknown1411fbd40GoalLocation {
    uint32_t first;
    float second;
    NiPoint3 third;
};

// A BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown1411fbd40GoalLocationArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// A goal policy that follows a target actor.  src: PC_PDB_2019 CombatPathingGoalPolicyFollow
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    Unknown1411fbd40GoalLocationArray GoalLocationArray;
    uint32_t uiDesiredGoalIndex;
    uint32_t uiCurrentGoalIndex;
    CombatPathingSolution TargetPath;
};

// Reads the target, its heading, radius and distance, then the target's path from a save game.  src: PC_PDB_2019 0x1411fbd40
void CombatPathingGoalPolicyFollow::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fTargetAimHeading, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fTargetRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
    TargetPath.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1411fbd40

// @f4 0x14120e200
// CombatPathingRequestAdapter::CombatPathingRequestAdapter   combatpathingrequest.h:197
namespace f4m_14120e210 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer() : object(0) {}
    __forceinline NiPointer& operator=(T* other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        T* old = object;
        if (old != other) {
            object = other;
            other = old;
        }
        if (other) {
            if (_InterlockedDecrement(&other->refCount) == 0) {
                delete other;
            }
        }
        return *this;
    }
    T* object;
};

class CombatPathingRequest;
void BSPathingRequest_CopyTo(NiRefObject* request, void* adapter);

class __declspec(novtable) PathingRequestAdapter {
public:
    __forceinline PathingRequestAdapter() {
        CombatPathingRequest_ctor();
    }
    virtual ~PathingRequestAdapter();
    void CombatPathingRequest_ctor();

    uint8_t unk08[0x160];
};

class CombatPathingRequestAdapter : public PathingRequestAdapter {
public:
    CombatPathingRequestAdapter(NiRefObject* request);
    virtual ~CombatPathingRequestAdapter();

    NiPointer<NiRefObject> request;
};

CombatPathingRequestAdapter::CombatPathingRequestAdapter(NiRefObject* request) {
    this->request = request;
    BSPathingRequest_CopyTo(this->request.object, this);
}
}   // namespace f4m_14120e210

// @f4 0x14121bef0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_14121bf00 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14121bf00 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_14121bf00.
struct SharedRef_14121bf00 {
    SharedRef_14121bf00(Shared_14121bf00* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14121bf00()
    {
        if (object)
            object->DecRef();
    }

    Shared_14121bf00* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14121bf00 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14121bf00* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_14121bf00* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14121bf00 {
    RequestRef_14121bf00(Request_14121bf00* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14121bf00()
    {
        Request_14121bf00* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14121bf00* request;
};

// The object whose first field the request is made for.
struct Source_14121bf00 {
    Shared_14121bf00* target;       // 0x00
};

struct Queue_14121bf00;
struct Handler_14121bf00;

extern Queue_14121bf00* DAT_1458ceb18;
extern Handler_14121bf00* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_14121bf00* queue, const SharedRef_14121bf00& target, const RequestRef_14121bf00& request);
bool CombatPathManager_SetPath(Handler_14121bf00* handler, void* argument, const SharedRef_14121bf00& target,
                   const RequestRef_14121bf00& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build(Source_14121bf00* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14121bf00 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14121bf00

// @f4 0x14121c060
// CombatPathRequest<CombatPathingRequestMultiGoal>::Build   combatpath.inl:120
namespace f4m_14121c070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c070_Node {
    long refCount;
};

struct _14121c070_NodePtr {
    _14121c070_Node* ptr;
    _14121c070_NodePtr(_14121c070_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c070_NodePtr() {
        _14121c070_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c070_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c070_RefPtr {
    _14121c070_Ref* ptr;
    _14121c070_RefPtr(_14121c070_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c070_RefPtr() {
        _14121c070_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c070_RefPtr& a, _14121c070_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c070_RefPtr& a, _14121c070_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14121c070(_14121c070_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14121c070_NodePtr node(mem ? (_14121c070_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, *self, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14121c070

// @f4 0x14121c1d0
// CombatPathRequest<CombatPathingRequestStandard>::Build   combatpath.inl:120
namespace f4m_14121c1e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c1e0_Node {
    long refCount;
};

struct _14121c1e0_NodePtr {
    _14121c1e0_Node* ptr;
    _14121c1e0_NodePtr(_14121c1e0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c1e0_NodePtr() {
        _14121c1e0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c1e0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c1e0_RefPtr {
    _14121c1e0_Ref* ptr;
    _14121c1e0_RefPtr(_14121c1e0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c1e0_RefPtr() {
        _14121c1e0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c1e0_RefPtr& a, _14121c1e0_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c1e0_RefPtr& a, _14121c1e0_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14121c1e0(_14121c1e0_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14121c1e0_NodePtr node(mem ? (_14121c1e0_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, *self, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14121c1e0

// @f4 0x14121c340
// CombatPathRequestAdapter<PathingRequestFly>::Build   combatpath.inl:161
namespace f4m_14121c350 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c350_Node {
    long refCount;
};

struct _14121c350_NodePtr {
    _14121c350_Node* ptr;
    _14121c350_NodePtr(_14121c350_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c350_NodePtr() {
        _14121c350_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c350_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c350_Owner {
    uint8_t pad00[0x168];
    _14121c350_Ref* sub;
};

struct _14121c350_OwnerPtr {
    _14121c350_Owner* ptr;
};

struct _14121c350_RefPtr {
    _14121c350_Ref* ptr;
    _14121c350_RefPtr(_14121c350_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c350_RefPtr() {
        _14121c350_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c350_RefPtr& a, _14121c350_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c350_RefPtr& a, _14121c350_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c350(_14121c350_OwnerPtr* owner, void* arg2) {
    _14121c350_Ref* r = owner->ptr->sub;
    _14121c350_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14121c350_NodePtr node(mem ? (_14121c350_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, r, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c350

// @f4 0x14121c4e0
// CombatPathRequestAdapter<PathingRequestFlyAction>::Build   combatpath.inl:161
namespace f4m_14121c4f0 {
// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown14121c4f0Object {
public:
    virtual ~Unknown14121c4f0Object();

    int unk08;
};

// Holds a reference to an Unknown14121c4f0Object.
class Unknown14121c4f0Ref {
public:
    Unknown14121c4f0Ref(Unknown14121c4f0Object* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
        }
    }
    Unknown14121c4f0Ref(const Unknown14121c4f0Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
        }
    }
    ~Unknown14121c4f0Ref()
    {
        Unknown14121c4f0Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk08))) {
            delete held;
        }
    }

    Unknown14121c4f0Object* object;
};

// A block whose reference count sits at 0x00.
class Unknown14121c4f0Data {
public:
    int unk00;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

Unknown14121c4f0Data* BSPathingSolution_ctor(void* memory);
void BSPathingSolution_dtor(Unknown14121c4f0Data* data);

// Holds a reference to an Unknown14121c4f0Data.
class Unknown14121c4f0DataRef {
public:
    explicit Unknown14121c4f0DataRef(Unknown14121c4f0Data* data) : data(data)
    {
        if (data) {
            _InterlockedIncrement(reinterpret_cast<long*>(&data->unk00));
        }
    }
    ~Unknown14121c4f0DataRef()
    {
        Unknown14121c4f0Data* held = data;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk00))) {
            BSPathingSolution_dtor(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    Unknown14121c4f0Data* data;
};

class Unknown14121c4f0Arg;

class Unknown14121c4f0Source {
public:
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
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    Unknown14121c4f0Object* unk168;
};

class Unknown1458ceb18;
extern Unknown1458ceb18* DAT_1458ceb18;
class Unknown145a5c770;
extern Unknown145a5c770* DAT_145a5c770;

void BSPathingRequest_CopyTo(Unknown14121c4f0Source* source, Unknown14121c4f0Object* object);
bool BSPathing_BuildPath(Unknown1458ceb18* manager, const Unknown14121c4f0Ref& ref, Unknown14121c4f0DataRef* data);
bool CombatPathManager_SetPath(Unknown145a5c770* owner, Unknown14121c4f0Arg* arg, const Unknown14121c4f0Ref& ref, Unknown14121c4f0DataRef* data);

class Unknown14121c4f0 {
public:
    Unknown14121c4f0Source* unk00;

    bool CombatPathRequestAdapter_Build(Unknown14121c4f0Arg* arg);
};

bool Unknown14121c4f0::CombatPathRequestAdapter_Build(Unknown14121c4f0Arg* arg)
{
    Unknown14121c4f0Ref object(unk00->unk168);
    BSPathingRequest_CopyTo(unk00, object.object);
    void* memory = GetMemoryManager().Allocate(0xb0, 0, false);
    Unknown14121c4f0DataRef data(memory ? BSPathingSolution_ctor(memory) : nullptr);
    bool added = BSPathing_BuildPath(DAT_1458ceb18, Unknown14121c4f0Ref(object), &data);
    return added ? CombatPathManager_SetPath(DAT_145a5c770, arg, object.object, &data) : false;
}
}   // namespace f4m_14121c4f0

// @f4 0x14121c680
// CombatPathRequestAdapter<PathingRequestFlyHover>::Build   combatpath.inl:161
namespace f4m_14121c690 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c690_Node {
    long refCount;
};

struct _14121c690_NodePtr {
    _14121c690_Node* ptr;
    _14121c690_NodePtr(_14121c690_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c690_NodePtr() {
        _14121c690_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c690_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c690_Owner {
    uint8_t pad00[0x168];
    _14121c690_Ref* sub;
};

struct _14121c690_OwnerPtr {
    _14121c690_Owner* ptr;
};

struct _14121c690_RefPtr {
    _14121c690_Ref* ptr;
    _14121c690_RefPtr(_14121c690_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c690_RefPtr() {
        _14121c690_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c690_RefPtr& a, _14121c690_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c690_RefPtr& a, _14121c690_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c690(_14121c690_OwnerPtr* owner, void* arg2) {
    _14121c690_Ref* r = owner->ptr->sub;
    _14121c690_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14121c690_NodePtr node(mem ? (_14121c690_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, r, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c690

// @f4 0x14121c820
// CombatPathRequestAdapter<PathingRequestFlyLand>::Build   combatpath.inl:161
namespace f4m_14121c830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c830_Node {
    long refCount;
};

struct _14121c830_NodePtr {
    _14121c830_Node* ptr;
    _14121c830_NodePtr(_14121c830_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c830_NodePtr() {
        _14121c830_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c830_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c830_Owner {
    uint8_t pad00[0x168];
    _14121c830_Ref* sub;
};

struct _14121c830_OwnerPtr {
    _14121c830_Owner* ptr;
};

struct _14121c830_RefPtr {
    _14121c830_Ref* ptr;
    _14121c830_RefPtr(_14121c830_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c830_RefPtr() {
        _14121c830_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c830_RefPtr& a, _14121c830_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c830_RefPtr& a, _14121c830_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c830(_14121c830_OwnerPtr* owner, void* arg2) {
    _14121c830_Ref* r = owner->ptr->sub;
    _14121c830_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14121c830_NodePtr node(mem ? (_14121c830_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, r, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c830

// @f4 0x14121c9c0
// CombatPathRequestAdapter<PathingRequestFlyOrbit>::Build   combatpath.inl:161
namespace f4m_14121c9d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c9d0_Node {
    long refCount;
};

struct _14121c9d0_NodePtr {
    _14121c9d0_Node* ptr;
    _14121c9d0_NodePtr(_14121c9d0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c9d0_NodePtr() {
        _14121c9d0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c9d0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c9d0_Owner {
    uint8_t pad00[0x168];
    _14121c9d0_Ref* sub;
};

struct _14121c9d0_OwnerPtr {
    _14121c9d0_Owner* ptr;
};

struct _14121c9d0_RefPtr {
    _14121c9d0_Ref* ptr;
    _14121c9d0_RefPtr(_14121c9d0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c9d0_RefPtr() {
        _14121c9d0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c9d0_RefPtr& a, _14121c9d0_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c9d0_RefPtr& a, _14121c9d0_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c9d0(_14121c9d0_OwnerPtr* owner, void* arg2) {
    _14121c9d0_Ref* r = owner->ptr->sub;
    _14121c9d0_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14121c9d0_NodePtr node(mem ? (_14121c9d0_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, r, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c9d0

// @f4 0x1412206c0
// CombatPathRequestAdapter<PathingRequestFlyLand>::CreateRequest   combatpath.h:317
namespace f4m_1412206d0 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Allocated{static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}};
struct Inner_FUN_140794f40:Allocated{char fields[0x180];Inner_FUN_140794f40();};
struct Outer_FUN_14120e210:Allocated{virtual void Destroy(unsigned);long count;char fields[0x164];Outer_FUN_14120e210(Inner_FUN_140794f40*);};
struct Owner{Outer_FUN_14120e210* value;Outer_FUN_14120e210* CombatPathRequestAdapter_CreateRequest();};
Outer_FUN_14120e210* Owner::CombatPathRequestAdapter_CreateRequest(){Outer_FUN_14120e210* created=new Outer_FUN_14120e210(new Inner_FUN_140794f40);Outer_FUN_14120e210* old=value;if(created!=old){if(created)_InterlockedIncrement(&created->count);value=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}return value;}
}   // namespace f4m_1412206d0

// @f4 0x1412399d0
// CombatPathRequestAdapter<PathingRequestFly>::Start   combatpath.inl:132
namespace f4m_1412399e0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x1412399e0
bool CombatPathRequestAdapter<PathingRequestFly>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.spObject.m_pObject || !spactor.spObject.m_pObject->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_1412399e0

// @f4 0x141239af0
// CombatPathRequestAdapter<PathingRequestFlyAction>::Start   combatpath.inl:132
namespace f4m_141239b00 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239b00 (PathingRequestFlyAction: the request type this adapter is made for)
class PathingRequestFlyAction;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239b00
bool CombatPathRequestAdapter<PathingRequestFlyAction>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239b00

// @f4 0x141239c10
// CombatPathRequestAdapter<PathingRequestFlyHover>::Start   combatpath.inl:132
namespace f4m_141239c20 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239c20 (PathingRequestFlyHover: the request type this adapter is made for)
class PathingRequestFlyHover;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239c20
bool CombatPathRequestAdapter<PathingRequestFlyHover>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239c20

// @f4 0x141239d30
// CombatPathRequestAdapter<PathingRequestFlyLand>::Start   combatpath.inl:132
namespace f4m_141239d40 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239d40 (PathingRequestFlyLand: the request type this adapter is made for)
class PathingRequestFlyLand;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239d40
bool CombatPathRequestAdapter<PathingRequestFlyLand>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239d40

// @f4 0x141239e50
// CombatPathRequestAdapter<PathingRequestFlyOrbit>::Start   combatpath.inl:132
namespace f4m_141239e60 {
class Actor;
class HandleManager;

// src: PC_PDB_2019 0x1424c22b0 (BSPathingRequest layout: vtable, reference count at 8)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apDest) const;

    volatile long uiRefCount;
};

// src: RTTI (PathingRequestFlyOrbit)
class PathingRequestFlyOrbit : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x1424c22b0 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 0x140dae310 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->uiRefCount);
        T* pOld = pObject;
        pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 0x140dae310 (Actor; handle reference object at 0x20)
class Actor
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);

    void* pVtable00;
    void* pVtable08;
    void* pVtable10;
    void* pVtable18;
    BSHandleRefObject kHandleRef;
};

// src: PC_PDB_2019 0x140023740 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSUntypedPointerHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandle)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspOut);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    ~CombatHandlePtrProxy()
    {
        if (spObject.pObject)
            spObject.pObject->kHandleRef.DecRefCount();
    }
    // src: reasoned name (the looked-up object, or null when the handle no longer resolves)
    T* GetObjectPtr() const { return spObject.pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 0x141220400 (CombatPathingRequestAdapter; request pointer at 0x168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint8_t aData[0x158];
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPath)
class CombatPath
{
public:
    void* pVtable;
    uint64_t uiCombatObject08;
    BSPointerHandle<Actor> hActor;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequest)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequestAdapter)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239e60
bool CombatPathRequestAdapter<PathingRequestFlyOrbit>::Start(CombatPath* apPath)
{
    bool bResult = true;
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Q14: the request pointer is default-constructed, then assigned; copy-constructing it in one step
    // keeps the adapter pointer in rbx instead of rax at the first load.
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.pObject);
    if (!spactor.GetObjectPtr() || !spactor.GetObjectPtr()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239e60
