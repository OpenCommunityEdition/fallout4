#include "f4_common.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x1408ab820
// CombatCoveredPath::GetPathDistance   combatcoveredpath.cpp:654
namespace f4m_1408ab830 {
// Private declarations: the shared headers do not define these types yet.
struct PathPoint {
    float x, y, z;
    float tangent[3];
    float extra[12];
};

struct CurvePath {
    char reserved[0x90];
    PathPoint* points;
};

struct BSPathingLocation {
    float x, y, z;
    float rest[9];
    BSPathingLocation();
    ~BSPathingLocation();

};

float MeasurePathLength(const CurvePath& path, unsigned int from, unsigned int to) throw();

struct PathFollower {
    char reserved[0x170];
    CurvePath* curve;
    char reserved2[0x10];
    unsigned int index;
};

struct CombatPath {
    virtual void Slot0() throw();
    virtual void Slot1() throw();
    virtual void Slot2() throw();
    virtual void Slot3() throw();
    virtual void Slot4() throw();
    virtual void Slot5() throw();
    virtual void Slot6() throw();
    virtual void Slot7() throw();
    virtual void Slot8() throw();
    virtual bool GetDestination(BSPathingLocation& destination) const throw();
    virtual bool GetPathDistance(float& arfPathDistance) const throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual PathFollower* GetFollower() const throw();
    void* fields[7];
    unsigned int eInternalState;
};

struct CombatCoveredPath : CombatPath {
    CombatPath* spCoveredPath;
    bool GetPathDistance(float& arfPathDistance) const;
};

// src: PC_PDB_2019 0x1408ab830
bool CombatCoveredPath::GetPathDistance(float& arfPathDistance) const
{
    bool result = false;
    if (!spCoveredPath) {
        if (eInternalState == 2)
            return CombatPath::GetPathDistance(arfPathDistance);
        return false;
    }
    {
        float fcoveredPathDistance = 0.0f;
        BSPathingLocation coveredPathDestination;
        if (spCoveredPath->GetPathDistance(fcoveredPathDistance) &&
            spCoveredPath->GetDestination(coveredPathDestination)) {
            PathFollower* follower = spCoveredPath->GetFollower();
            float length = MeasurePathLength(*follower->curve, follower->index, 0xFFFFFFFF);
            const PathPoint& p = follower->curve->points[follower->index];
            __m128 dx = _mm_sub_ss(_mm_load_ss(&coveredPathDestination.x), _mm_load_ss(&p.x));
            __m128 dz = _mm_sub_ss(_mm_load_ss(&coveredPathDestination.z), _mm_load_ss(&p.z));
            __m128 dy = _mm_sub_ss(_mm_load_ss(&coveredPathDestination.y), _mm_load_ss(&p.y));
            float total = length + fcoveredPathDistance;
            __m128 sq = _mm_add_ss(_mm_add_ss(_mm_mul_ss(dx, dx), _mm_mul_ss(dy, dy)), _mm_mul_ss(dz, dz));
            arfPathDistance = _mm_cvtss_f32(_mm_sqrt_ps(sq)) + total;
            result = true;
        }
        return result;
    }
}
}   // namespace f4m_1408ab830

// @f4 0x1408acc40
// CombatCoveredPath::StartCoveredPath   combatcoveredpath.cpp:459
namespace f4m_1408acc50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern float DAT_142c4b1f4;
extern float DAT_143721890;
extern float AITimer_fTimer;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer {
public:
    T* m_pObject;
    void Release()
    {
        T* p = m_pObject;
        if (p) {
            m_pObject = 0;
            if (AtomicDecrement(&p->refCount) == 0)
                p->DeleteThis();
        }
    }
};

class CombatCoverLocation : public NiRefObject {};
class CombatPathController : public NiRefObject { public: char pad[0x30]; };

// src: RTTI
class CombatEnterCoverPathController : public CombatPathController {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
};

class CombatCoverSearchResult : public NiRefObject {
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arLocation);
};

class CombatPath : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Start();   // slot 7
    void AddPathController(CombatPathController* apController);
    char pad10[4];
    int eState;             // 0x14
    char pad18[0x40 - 0x18];
};

class CombatPathManager {
public:
    void RemovePath(const CombatPath* apPath);
};
extern CombatPathManager* DAT_145a5c770;

struct AITimer_FUN {
    float a;
    float b;
};

// src: RTTI
class CombatCoveredPath : public CombatPath {
public:
    bool StartCoveredPath();

    int eInternalState;                                 // 0x40
    char pad44[4];
    NiPointer<CombatPath> spCoveredPath;                // 0x48
    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x50
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 0x58
    char pad60[0x10];
    AITimer_FUN CoverTimer;                             // 0x70
};

// src: PC_PDB_2019 0x1408acc50
bool CombatCoveredPath::StartCoveredPath()
{
    CombatPathController* controller = 0;
    if (spCoverSearchResult.m_pObject->GetResult(spCoverLocation))
    {
        controller = new CombatEnterCoverPathController(spCoverLocation.m_pObject, DAT_142c4b1f4, DAT_142c4b1f4, 0.0f, 0.0f);
        spCoveredPath.m_pObject->AddPathController(controller);
        spCoveredPath.m_pObject->Start();
    }
    if (spCoveredPath.m_pObject->eState != 6)
    {
        float resetTime = DAT_143721890;
        float startTime = AITimer_fTimer;
        CoverTimer.a = startTime;
        CoverTimer.b = resetTime;
        DAT_145a5c770->RemovePath(this);
    }
    else
    {
        spCoveredPath.Release();
    }
    return spCoveredPath.m_pObject != 0;
}
}   // namespace f4m_1408acc50

// @f4 0x1408ad940
// CombatPathingRequestCovered::CreateBuilder   combatcoveredpath.cpp:91
namespace f4m_1408ad950 {
// CombatPathingRequestCovered::CreateBuilder: the path builder for a covered pathing request.

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager<T>::Acquire(pObject);
    }
    template <class Y>
    BSTSmartPointer(BSTSmartPointer<Y, RefManager>&& arOther) : pObject(arOther.pObject)
    {
        arOther.pObject = 0;
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager<T>::Release(p);
    }

    T* pObject;
};

class BSPathingSolution;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    volatile long iRefCount;    // 08

    uint32_t QRequestFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x144); }
    bool QFlag(uint32_t auiBit) const { return ((QRequestFlags() >> auiBit) & 1) != 0; }
};

class CombatPathBuilder
{
public:
    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution);
    virtual ~CombatPathBuilder();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class CombatPathBuilderCovered : public CombatPathBuilder
{
public:
    CombatPathBuilderCovered(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution)
        : CombatPathBuilder(arspRequest, arspSolution)
    {
    }
    virtual ~CombatPathBuilderCovered();

    // stand-ins for the builder state (0x80 in all)
    void* pRequest;             // 08
    void* pSolution;            // 10
    void* pGoalPolicy;          // 18
    void* pSearchPolicy;        // 20
    void* pPathingContext;      // 28
    void* pNodeArray;           // 30
    void* pAvoidNodes;          // 38
    void* pCoverData;           // 40
    void* pCoverEdges;          // 48
    void* pCoverTarget;         // 50
    void* pCoverLocation;       // 58
    void* pDebugInfo;           // 60
    uint64_t uiState;           // 68
    uint64_t uiFlags;           // 70
    uint64_t uiTimeStamp;       // 78
};

class CombatPathingRequestCovered : public CombatPathingRequest
{
public:
    virtual CombatPathBuilder* CreateBuilder(const BSTSmartPointer<BSPathingSolution>& arspSolution);
};

class CombatPathingGoalPolicyStandard;
class CombatPathingSearchPolicyStandard;

namespace CombatPathBuilderUtilities
{
    template <class Request, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(Request* apRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution);
}

// src: PC_PDB_2019 0x1408ad950
CombatPathBuilder* CombatPathingRequestCovered::CreateBuilder(const BSTSmartPointer<BSPathingSolution>& arspSolution)
{
    return (QFlag(1) && QFlag(0))
        ? CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestCovered, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(this, arspSolution)
        : new CombatPathBuilderCovered(BSTSmartPointer<CombatPathingRequestCovered>(this), arspSolution);
}
}   // namespace f4m_1408ad950

// @f4 0x1408add00
// CombatPathingRequestCovered::LoadGame   combatcoveredpath.cpp:1020
namespace f4m_1408add10 {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown1408add10HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown1408add10SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown1408add10SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown1408add10HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), RTTI (vtable order)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(BSTSmartPointer<BSPathingSolution>& arspSolution);
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait {
        static bool Read(BSPathingStreamRead& arStream, T& arValue)
        {
            return arStream.Unknown70(arValue);
        }
    };
}

// Reads pathing data from a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

// How a covered path advances.  src: PC_PDB_2019 CombatCoveredPathParameters
class CombatCoveredPathParameters {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fAdvanceDistance;
    float fStopDistance;
    float fActorHeading;
    uint32_t uiCoverKey;
};

// A combat request for a path from cover to cover.  src: PC_PDB_2019 CombatPathingRequestCovered
class CombatPathingRequestCovered : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
    BSTSmartPointer<BSPathingSolution> spPath;
    CombatCoveredPathParameters Parameters;
    uint32_t uiPathNode;
};

// Reads the request, the cover search, the path node, the parameters and the path from a save game.
// The save game still holds one more combat object after the path; it is read and dropped.
// src: PC_PDB_2019 0x1408add10
void CombatPathingRequestCovered::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&uiPathNode, sizeof(uiPathNode), sizeof(uiPathNode));
    Parameters.LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution> >::Read(stream, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
}
}   // namespace f4m_1408add10

// @f4 0x1408aef80
// CombatCoveredPathDebugData::CombatCoveredPathDebugData   combatcoveredpath.cpp:1245
namespace f4m_1408aef90 {
// src: PC_PDB_2019 0x1408aef90
// Game/AI/Combat/CombatCoveredPath.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& kString);
    ~BSFixedString();

    void* pData;  // BSStringPool::Entry*
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingSolution;
class CombatCoverSearchDebugData;

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatCoveredPathDebugData : public CombatObject
{
public:
    CombatCoveredPathDebugData(const BSFixedString& arName);
    virtual ~CombatCoveredPathDebugData();

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator> CoverSearchDataArray;
    BSFixedString Name;
};

CombatCoveredPathDebugData::CombatCoveredPathDebugData(const BSFixedString& arName) : Name(arName)
{
}
}   // namespace f4m_1408aef90

// @f4 0x1408aeff0
// CombatCoveredPathDebugData::SaveGame   combatcoveredpath.cpp:1269
namespace f4m_1408af000 {
// src: PC_PDB_2019 0x1408af000

class BSPathingSolution;
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
class CombatCoverSearchDebugData;
class BSTSmartPointerIntrusiveRefCount { };

// The raw save block a save game buffer writes into.
class BGSSaveLoadBuffer
{
public:
    void* pBuffer;                  // 0x00
};

// The buffer a save file is written through.
class BGSSaveGameBuffer;

// Grows the save block to hold at least auiSize bytes.
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int auiSize);

class BGSSaveGameBuffer
{
public:
    virtual void Unused00();

    void SaveString(const char* apString, unsigned int auiSize);
    void SaveVariableSizedValue(unsigned int auiValue);

    // Appends one 32-bit value to the block, growing it first when it is full.
    void SaveUInt32(unsigned int auiValue)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(auiValue);
        if (uiNewPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, uiNewPosition);
        *(unsigned int*)((char*)Buffer.pBuffer + iBufferPosition) = auiValue;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;       // 0x08
    unsigned int iBufferSize;       // 0x10
    unsigned int iBufferPosition;   // 0x14
};

// The reference-counted smart pointer the engine keeps its pathing solutions in.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject;                     // 0x00
};

// The write side of the pathing stream hierarchy.
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();                                                                    // 0
    virtual void Unused01();                                                                            // 1
    virtual void Unused02();                                                                            // 2
    virtual void Unused03();                                                                            // 3
    virtual void Unused04();                                                                            // 4
    virtual void Unused05();                                                                            // 5
    virtual void Unused06();                                                                            // 6
    virtual void Unused07();                                                                            // 7
    virtual void Unused08();                                                                            // 8
    virtual void Unused09();                                                                            // 9
    virtual void Unused10();                                                                            // 10
    virtual void Unused11();                                                                            // 11
    virtual void Unused12();                                                                            // 12
    virtual void WritePath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath); // 13
};

// A stream that writes pathing data into a save game buffer.
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* pBuffer;     // 0x08
};

// A counted pointer that does not touch the reference count.
template <class T>
class NiPointer
{
public:
    T* Get() const { return pObject; }

    T* pObject;                     // 0x00
};

// A pair as the engine stores it in its arrays.
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

// The save/load half of the combat object hierarchy.
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;

    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    uint8_t pad08[8];               // 0x08
};

class CombatCoverSearchDebugData : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// The covered-path debugging data a combat object keeps.
class CombatCoveredPathDebugData : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;                    // 0x10
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>
        CoverSearchDataArray;                                                                      // 0x18
    BSFixedString Name;                                                                            // 0x30
};

void CombatCoveredPathDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);

    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite* pStream = &stream;
    pStream->WritePath(spPath);

    apSaveGameBuffer->SaveString(Name.QString(), 0);

    // The array is written only when the data holds one.
    const BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>*
        pSearchData = &CoverSearchDataArray;
    unsigned int uiCount = pSearchData ? CoverSearchDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (unsigned int i = 0; i < uiCount; i++)
    {
        const BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >& entry = (*pSearchData)[i];
        apSaveGameBuffer->SaveUInt32(entry.first);
        CombatObject::Save(apSaveGameBuffer, entry.second.Get());
    }
}
}   // namespace f4m_1408af000

// @f4 0x1408af0e0
// CombatCoveredPathDebugData::LoadGame   combatcoveredpath.cpp:1286
namespace f4m_1408af0f0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    uint32_t LoadVariableSizedValue();

    // Reads a pooled string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadStringA)
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& arFixedString);
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (CombatObjectBase)
class CombatObjectBase : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatCoverSearchDebugData)
class CombatCoverSearchDebugData : public CombatObject {
};

// A BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>.
// src: PC_PDB_2019 CombatCoveredPathDebugData::CoverSearchDataArray
class Unknown1408af0f0SearchDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_SetSize(uint32_t auiSize);

    BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >*>(data)[auiIndex];
    }
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSPathingSolution;

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), RTTI (vtable order)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(BSTSmartPointer<BSPathingSolution>& arspSolution);
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait {
        static bool Read(BSPathingStreamRead& arStream, T& arValue)
        {
            return arStream.Unknown70(arValue);
        }
    };
}

// Reads pathing data from a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

// What a covered path searched, for debugging.  src: PC_PDB_2019 CombatCoveredPathDebugData
class CombatCoveredPathDebugData : public CombatObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTSmartPointer<BSPathingSolution> spPath;
    Unknown1408af0f0SearchDataArray CoverSearchDataArray;
    BSFixedString Name;
};

// Reads the path, the name and the cover searches from a save game.  src: PC_PDB_2019 0x1408af0f0
void CombatCoveredPathDebugData::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatObject::LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution> >::Read(stream, spPath);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(Name);
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    CoverSearchDataArray.BSTArray_SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >& data = CoverSearchDataArray[i];
        apLoadGameBuffer->LoadDataEndian(&data.first, sizeof(data.first), sizeof(data.first));
        data.second = static_cast<CombatCoverSearchDebugData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }
}
}   // namespace f4m_1408af0f0

// @f4 0x1408b1820
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::ForEach<<lambda_5f96744871952936dcf3a6d91e8dedbb> >   bstarray.h:712
namespace f4m_1408b1830 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class MovementMessage;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1408b1830Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;

// A point on the navmesh a path goes through.  src: PC_PDB_2019 (BSPathingLocation layout)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    void ClearTriangleData();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// One node of a path.  src: PC_PDB_2019 (layout)
class BSPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// A BSScrapArray<BSPathingLocation>.
class Unknown1408b1830Locations {
public:
    BSPathingLocation& operator[](uint32_t index) { return static_cast<BSPathingLocation*>(allocator.data)[index]; }

    uint32_t Add(const BSPathingLocation& item)
    {
        Unknown1408b1830Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPathingLocation));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BSPathingLocation* slot = static_cast<BSPathingLocation*>(allocator.data) + index;
            if (slot) {
                new (slot) BSPathingLocation(item);
            }
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The captures of the lambda: the array the node locations go to.
struct Unknown1408b1830Lambda {
    Unknown1408b1830Locations* pLocations;
};

// A BSTArray<BSPathingNode> on the heap allocator.  src: PC_PDB_2019 0x1408b1830
class Unknown1408b1830 {
public:
    const BSPathingNode* begin() const
    {
        const BSPathingNode* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSPathingNode*>(allocator.data);
        }
        return first;
    }
    const BSPathingNode* end() const
    {
        const BSPathingNode* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSPathingNode*>(allocator.data) + base.size;
        }
        return last;
    }

    // ForEach with the lambda that copies each node's location, without its triangle, into the target.
    BSContainer::ForEachResult BSTArray_ForEach(const Unknown1408b1830Lambda& functor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x1408b1830
BSContainer::ForEachResult Unknown1408b1830::BSTArray_ForEach(const Unknown1408b1830Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const BSPathingNode *it = begin(), *last = end(); it != last && result == BSContainer::kContinue; ++it) {
        uint32_t index = functor.pLocations->Add(it->Location);
        (*functor.pLocations)[index].ClearTriangleData();
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_1408b1830

// @f4 0x1408b8a20
// CombatPathRequest<CombatPathingRequestCovered>::CreateRequest   combatpath.h:294
namespace f4m_1408b8a30 {
// src: PC_PDB_2019 0x1408b8a30

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T> static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer& operator=(T* apPtr) {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr) RefManager::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld) RefManager::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pPtr; }
    T* pPtr;
};

class CombatCoverSearch;
class BSPathingSolution;

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
};

class CombatPathingRequest {
public:
    CombatPathingRequest();
    virtual ~CombatPathingRequest();
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }
    long iRefCount;
    char pUnknown0C[0x168 - 0x0C];
};

struct CombatCoveredPathParameters {
    CombatCoveredPathParameters() : pUnknown00(nullptr), pUnknown08(nullptr) {}
    void* pUnknown00;
    void* pUnknown08;
};

class CombatPathingRequestCovered : public CombatPathingRequest {
public:
    CombatPathingRequestCovered() : uiPathNode(0xFFFFFFFF) {}
    virtual ~CombatPathingRequestCovered();
    NiPointer<CombatCoverSearch> spCoverSearch;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    CombatCoveredPathParameters Parameters;
    unsigned int uiPathNode;
};

template <class T>
class CombatPathRequest {
public:
    T* CreateRequest();
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template <>
CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CreateRequest()
{
    spRequest = new CombatPathingRequestCovered;
    return static_cast<CombatPathingRequestCovered*>(spRequest.get());
}
}   // namespace f4m_1408b8a30
