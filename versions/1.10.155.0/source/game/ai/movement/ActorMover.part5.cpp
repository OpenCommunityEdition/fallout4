#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include <float.h>
#include <math.h>
#include <new>
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

// @f4 0x140f1fc70
// ActorMover::RequestRotateActor   actormover.cpp:441
namespace f4m_140f1fc80 {
// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern const float DEG_TO_RAD_f;  // DEG_TO_RAD
extern const NiPoint3 NiPoint3_INFINITY_POINT3;  // NiPoint3::INFINITY_POINT3
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the base and IncRef / DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1; }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member pPtr; the constructors, the destructor, GetPtr and operator->)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    template <class TDerived>
    BSTSmartPointer(const BSTSmartPointer<TDerived, RefCountPolicy>& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (this != &arspOther)
        {
            RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pPtr);
            pPtr = arspOther.pPtr;
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESRace;
class Actor;
class MovementControllerNPC;

// src: PDB 1.10.155 (class TESForm: primary virtual slots 0 to 73; the size, 0x18)
class TESForm
{
public:
    virtual ~TESForm();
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
    virtual void unknown0a0();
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
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    uint8_t pad008[0x10];
};

// src: PDB 1.10.155 (class TESObjectREFR: the base, primary virtual slots 74 to 197 with GetVisualsRace at 0x488; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual TESRace* GetVisualsRace() const;
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t pad018[0xf8];
};

// src: PDB 1.10.155 (the race data at 0x180 and fAngleTolerance at its 0x54; the size, 0x100)
struct RACE_DATA
{
    uint8_t unknown000[0x54];
    float fAngleTolerance;
    uint8_t unknown058[0xa8];
};

// src: PDB 1.10.155 (class TESRace: the base, Data at 0x180; the size, 0x6d8)
class TESRace : public TESForm
{
public:
    uint8_t pad018[0x168];
    RACE_DATA Data;
    uint8_t pad280[0x458];
};

// src: PDB 1.10.155 (class Actor: the primary base, the new virtual slots 198 and 199 with GetHeading at 0x638; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual void unknown630();
    virtual float GetHeading() const;

    // src: PC_PDB_2019 0x140d71b70
    unsigned char GetTraversalFlags() const;
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;

    uint8_t pad110[0x380];
};

// src: PDB 1.10.155 (class BSPathingCell: the virtual destructor slot and the reference-counted base; the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
};

// src: PDB 1.10.155 (class MovementControllerNPC: the reference-counted base at 0x8, primary virtual slots 0 to 3 with the overloaded GetInterface)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unknown008();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

class BSPathingRequest;

// src: PDB 1.10.155 (class IMovementSetGoal: the base and SetGoal at virtual slot 1)
class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest) = 0;
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

class BSNavmeshInfo;
class BSTArrayHeapAllocator;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (class BSPathingLocation: its members; the size, 0x30)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x1424891f0
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (class BSPathingStart: Location and Tangent; the size, 0x38)
class BSPathingStart
{
public:
    void SetLocation(const BSPathingLocation& arDestination)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arDestination;
        Location.uiClientData = ucClientData;
    }

    BSPathingLocation Location;
    float Tangent;
};

// src: PDB 1.10.155 (struct BSPathingFaceTarget: the enumeration and its members; the size, 0x1c)
struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PDB 1.10.155 (class BSPathingGoal: its members; the size, 0x50)
class BSPathingGoal
{
public:
    void SetLocation(const BSPathingLocation& aDestination)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = aDestination;
        Location.uiClientData = ucClientData;
    }

    // src: PC_PDB_2019 0x1425035e0
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingLockData;

// src: PDB 1.10.155 (class BSPathingActorAttributes: ucTraversalFlags at 0x1c; the size, 0x20)
class BSPathingActorAttributes
{
public:
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ucTraversalFlags = aucTraversalFlags; }

    float fRadius;
    float fHeight;
    float fFloatHeight;
    uint8_t pad00c[4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
    uint8_t pad01d[3];
};

// src: PDB 1.10.155 (class BSPathingRequest: the reference-counted base, Start, Goal and ActorAttributes at their offsets; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetOrigin(const BSPathingLocation& arOrigin) { Start.SetLocation(arOrigin); }
    void SetDestination(const BSPathingLocation& aDestination) { Goal.SetLocation(aDestination); }
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ActorAttributes.SetTraversalFlags(aucTraversalFlags); }

    uint8_t pad00c[4];
    BSPathingStart Start;
    BSPathingGoal Goal;
    uint8_t unknown098[0x28];
    BSPathingActorAttributes ActorAttributes;
    uint8_t unknown0e0[0x60];
};

// src: PDB 1.10.155 (class PathingRequestRotate: the base; the size, 0x140)
class PathingRequestRotate : public BSPathingRequest
{
public:
    // src: PC_PDB_2019 0x140798090
    PathingRequestRotate();
};

// src: PDB 1.10.155 (class Pathing: MakePathingLocation)
class Pathing
{
public:
    // src: PC_PDB_2019 0x140768570
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* DAT_1458cd038;  // the Pathing singleton's instance pointer
extern const BSFixedString IMovementSetGoal_TypeString;  // IMovementSetGoal::TypeString

// src: PDB 1.10.155 (class ActorMover: pActor at 0x8; the size, 0x10)
class ActorMover
{
public:
    virtual ~ActorMover();

    bool RequestRotateActor(float afTargetAngle, float afAngleTolerance);

    Actor* pActor;
};

// src: PC_PDB_2019 0x140f1fc80
bool ActorMover::RequestRotateActor(float afTargetAngle, float afAngleTolerance)
{
    if (afAngleTolerance == FLT_MIN)
    {
        if (pActor->GetVisualsRace())
            afAngleTolerance = DEG_TO_RAD_f * pActor->GetVisualsRace()->Data.fAngleTolerance;
        else
            afAngleTolerance = fDefaultAngleTolerance.Float();
    }

    float fAngleDifference = pActor->GetHeading() - afTargetAngle;
    const float fMinimumAngle = -3.14159274f;
    const float fMaximumAngle = 3.14159274f;
    if (fAngleDifference > fMaximumAngle)
        fAngleDifference = fmodf(fAngleDifference - fMinimumAngle, fMaximumAngle - fMinimumAngle) + fMinimumAngle;
    else if (fAngleDifference < fMinimumAngle)
        fAngleDifference = fmodf(fAngleDifference - fMinimumAngle, fMaximumAngle - fMinimumAngle) + fMaximumAngle;

    bool bResult = false;
    if (fabsf(fAngleDifference) > afAngleTolerance)
    {
        BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRequest = new PathingRequestRotate;
        spRequest->SetTraversalFlags(pActor->GetTraversalFlags());
        spRequest->SetOrigin(DAT_1458cd038->MakePathingLocation(pActor));
        spRequest->SetDestination(DAT_1458cd038->MakePathingLocation(pActor));

        BSPathingFaceTarget faceTarget;
        faceTarget.eType = BSPathingFaceTarget::FACE_TARGET_ANGLE;
        faceTarget.Point = NiPoint3_INFINITY_POINT3;
        faceTarget.fAngle = afTargetAngle;
        faceTarget.fAngleToleranceCCW = afAngleTolerance;
        faceTarget.fAngleToleranceCW = afAngleTolerance;
        spRequest->Goal.SetFaceTarget(faceTarget);

        const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& rspController = pActor->QMovementControllerNPC();  // the controller smart pointer returned by the actor
        MovementControllerNPC* pController = rspController.GetPtr();  // Q14: the controller pointer, kept for the bytes (the PDB lists no such local); 732 B with it (exact), 727 B without
        BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController = rspController;
        if (pController)
        {
            IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(IMovementSetGoal_TypeString));
            if (pSetGoal)
                pSetGoal->SetGoal(spRequest);
        }

        bResult = true;
    }

    return bResult;
}
}   // namespace f4m_140f1fc80

// @f4 0x140f20340
// ActorMover::RequestRotateActor   actormover.cpp:537
namespace f4m_140f20350 {
// src: PC_PDB_2019 0x140f20350
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 ActorMover::RequestRotateActor

class Actor;

class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IDebugText;
class IMovementParameters;
class Pathing;
template<class T0, class T1> class BSTArray;

extern BSFixedString IMovementQueryPathingState_TypeString; // IMovementQueryPathingState
extern BSFixedString IMovementSetGoal_TypeString; // IMovementSetGoal
extern const float DAT_142c9bdc0;   // FLT_MIN
extern const float DEG_TO_RAD_f;   // DEG_TO_RAD
extern const float DAT_14371c308;   // 5.0f
extern Pathing* DAT_1458cd038;      // Pathing::pinstanceS
extern const NiPoint3 NiPoint3_INFINITY_POINT3; // FLT_MAX, FLT_MAX, FLT_MAX

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            delete apObj;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* Get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return Get() != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation (private for dtor and operator=)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = arOther;
        uiClientData = ucClientData;
    }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle, float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};

class BSPathingSearchAreaRestrictions
{
public:
    NiPoint3 Center;
    float fRadius;
};

class BSPathingRestrictions
{
public:
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

class BSPathingSearchParameters
{
public:
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class BSPathingActorAttributes
{
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    void* ActorAvoidanceParameters[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    unsigned int MeanderSettings[5];
    void* OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    unsigned char pad_013b[5];
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
    PathingRequestRotate();
};

class IMovementQueryPathingState : public IMovementInterface
{
public:
    enum REQUEST_QUERY_RESULT
    {
        REQUEST_QUERY_FALSE = 0,
        REQUEST_QUERY_TRUE = 1,
        REQUEST_QUERY_DONT_KNOW = 2
    };

    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    // non-const before const so VC2012 places non-const at slot 3 (+0x18)
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 TESRace
struct RACE_DATA_View
{
    unsigned char pad0[0x54];
    float fAngleTolerance;
};

class TESRaceView
{
public:
    unsigned char pad0[0x180];
    RACE_DATA_View Data;
};

class ActorRaceVtableView
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual TESRaceView* GetRace();
};

const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& Actor_QMovementControllerNPC(const Actor* apActor);
unsigned char Actor_GetTraversalFlags(const Actor* apActor);

// src: PC_PDB_2019 0x140f20350
class ActorMover
{
public:
    virtual ~ActorMover();
    bool RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance);

    Actor* pActor;
};

bool ActorMover::RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance)
{
    bool bComplete = true;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(Actor_QMovementControllerNPC(pActor));
    if (spController)
    {
        IMovementQueryPathingState* pQueryPathingState = static_cast<IMovementQueryPathingState*>(spController->GetInterface(IMovementQueryPathingState_TypeString));
        if (pQueryPathingState)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            pQueryPathingState->GetCurrentRequest(spcurrentRequest);
            if (spcurrentRequest && spcurrentRequest == arRequest)
            {
                bComplete = (pQueryPathingState->DidRequestComplete(arRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE);
            }
            else
            {
                bComplete = false;
                IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(IMovementSetGoal_TypeString));
                if (pSetGoal)
                {
                    if (afAngleTolerance == DAT_142c9bdc0)
                    {
                        afAngleTolerance = reinterpret_cast<ActorRaceVtableView*>(pActor)->GetRace()
                            ? DEG_TO_RAD_f * reinterpret_cast<ActorRaceVtableView*>(pActor)->GetRace()->Data.fAngleTolerance
                            : DAT_14371c308;
                    }
                    BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRotateRequest(new PathingRequestRotate());
                    spRotateRequest->ActorAttributes.ucTraversalFlags = Actor_GetTraversalFlags(pActor);
                    spRotateRequest->Start.Location.SetKeepClientData(DAT_1458cd038->MakePathingLocation(pActor));
                    spRotateRequest->Goal.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
                    BSPathingFaceTarget faceTarget(
                        BSPathingFaceTarget::FACE_TARGET_ANGLE,
                        NiPoint3_INFINITY_POINT3,
                        afTargetAngle,
                        afAngleTolerance,
                        afAngleTolerance);
                    spRotateRequest->Goal.SetFaceTarget(faceTarget);
                    pSetGoal->SetGoal(spRotateRequest);
                }
            }
        }
    }
    return !bComplete;
}
}   // namespace f4m_140f20350

// @f4 0x140f20640
// ActorMover::RequestRotateActor   actormover.cpp:483
namespace f4m_140f20650 {
// src: PC_PDB_2019 0x140f20650
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 ActorMover::RequestRotateActor

class Actor;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IDebugText;
class IMovementParameters;
class Pathing;
template<class T0, class T1> class BSTArray;

extern BSFixedString IMovementQueryPathingState_TypeString; // IMovementQueryPathingState
extern BSFixedString IMovementSetGoal_TypeString; // IMovementSetGoal
extern const float DAT_142c9bdc0;   // FLT_MIN
extern const float DEG_TO_RAD_f;   // DEG_TO_RAD
extern const float DAT_14371c308;   // 5.0f
extern Pathing* DAT_1458cd038;      // Pathing::pinstanceS

void* AllocateDefaultAlignedBytes(size_t uiSize);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            delete apObj;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* Get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return Get() != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation (private for dtor and operator=)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = arOther;
        uiClientData = ucClientData;
    }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle, float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};

class BSPathingSearchAreaRestrictions
{
public:
    NiPoint3 Center;
    float fRadius;
};

class BSPathingRestrictions
{
public:
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

class BSPathingSearchParameters
{
public:
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class BSPathingActorAttributes
{
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    void* ActorAvoidanceParameters[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    unsigned int MeanderSettings[5];
    void* OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    unsigned char pad_013b[5];
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
    static void* operator new(size_t uiSize) { return AllocateDefaultAlignedBytes(uiSize); }
    PathingRequestRotate();
};

class IMovementQueryPathingState : public IMovementInterface
{
public:
    enum REQUEST_QUERY_RESULT
    {
        REQUEST_QUERY_FALSE = 0,
        REQUEST_QUERY_TRUE = 1,
        REQUEST_QUERY_DONT_KNOW = 2
    };

    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    // non-const before const so VC2012 places non-const at slot 3 (+0x18)
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 TESRace
struct RACE_DATA_View
{
    unsigned char pad0[0x54];
    float fAngleTolerance;
};

class TESRaceView
{
public:
    unsigned char pad0[0x180];
    RACE_DATA_View Data;
};

class Actor
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual TESRaceView* GetVisualsRace();

    unsigned char pad_008[0x128];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;

    bool IsFlying() const
    {
        unsigned int uiFlyState = nFlyState;
        return uiFlyState != 0 && uiFlyState != 5;
    }

    unsigned char GetTraversalFlags() const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 0x140f20650
class ActorMover
{
public:
    virtual ~ActorMover();
    bool RequestRotateActor(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance);

    Actor* pActor;
};

bool ActorMover::RequestRotateActor(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance)
{
    bool bComplete = true;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementQueryPathingState* pQueryPathingState = static_cast<IMovementQueryPathingState*>(spController->GetInterface(IMovementQueryPathingState_TypeString));
        if (pQueryPathingState)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            pQueryPathingState->GetCurrentRequest(spcurrentRequest);
            if (spcurrentRequest && spcurrentRequest == arRequest)
            {
                bComplete = (pQueryPathingState->DidRequestComplete(arRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE);
            }
            else
            {
                bComplete = false;
                IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(IMovementSetGoal_TypeString));
                if (pSetGoal)
                {
                    if (afAngleTolerance == DAT_142c9bdc0)
                    {
                        afAngleTolerance = pActor->GetVisualsRace()
                            ? DEG_TO_RAD_f * pActor->GetVisualsRace()->Data.fAngleTolerance
                            : DAT_14371c308;
                    }
                    BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRotateRequest(new PathingRequestRotate());
                    spRotateRequest->ActorAttributes.ucTraversalFlags = pActor->GetTraversalFlags();
                    spRotateRequest->Start.Location.SetKeepClientData(DAT_1458cd038->MakePathingLocation(pActor));
                    spRotateRequest->Goal.SetLocation(DAT_1458cd038->MakePathingLocation(pActor));
                    BSPathingFaceTarget faceTarget(
                        pActor->IsFlying() ? BSPathingFaceTarget::FACE_TARGET_POINT_HEADING : BSPathingFaceTarget::FACE_TARGET_POINT,
                        aTargetPoint,
                        0.0f,
                        afAngleTolerance,
                        afAngleTolerance);
                    spRotateRequest->Goal.SetFaceTarget(faceTarget);
                    pSetGoal->SetGoal(spRotateRequest);
                }
            }
        }
    }
    return !bComplete;
}
}   // namespace f4m_140f20650
