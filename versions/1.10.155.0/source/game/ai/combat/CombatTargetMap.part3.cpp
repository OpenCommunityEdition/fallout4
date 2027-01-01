#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141092470
// CombatTargetLocationSearch::CombatTargetLocationSearch   combattargetmap.cpp:154
namespace f4m_141092480 {
extern volatile long NiRefObject_ms_uiObjects;

extern SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult;
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}

    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;
    BSPointerHandle<Actor> GetActorHandle();
};

float Actor_GetWidth(Actor* pActor);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class SpinLock_141092480 : public BSSpinLock
{
public:
    SpinLock_141092480()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class __declspec(novtable) CombatObject : public NiRefObject
{
};

class CombatTargetLocationSearchResult;
struct CombatTargetLocationData;

class CombatTargetLocationSearch : public CombatObject
{
public:
    enum STATE
    {
        STATE_INIT = 0
    };

    CombatTargetLocationSearch(Actor* apAttacker, Actor* apTarget, float afDistance);
    virtual ~CombatTargetLocationSearch();

    CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    BSTArray<unsigned int> GoalTriangleKeyArray;
    BSTArray<CombatTargetLocationData> GoalLocationArray;
    BSPointerHandle<Actor> hActor;
    BSPointerHandle<Actor> hTarget;
    unsigned int uiTargetID;
    NiPoint3 TargetLocation;
    float fDistance;
    float fActorSize;
    STATE eState;
    unsigned int uiGoalLocationIndex;
    SpinLock_141092480 ResultLock;
};

// src: PC_PDB_2019 0x141092480
CombatTargetLocationSearch::CombatTargetLocationSearch(Actor* apAttacker, Actor* apTarget, float afDistance)
    : pTargetLocationSearchResult(0), TargetLocation(NiPoint3_ZERO), fDistance(afDistance), eState(STATE_INIT), uiGoalLocationIndex(0xffffffff)
{
    float fRadiusMult = fCombatTargetLocationRadiusSizeMult.uValue.f;
    float fRadiusSize = apAttacker->GetRadius() * 2.0f * fRadiusMult;
    float fWidthMult = fCombatTargetLocationWidthSizeMult.uValue.f;
    float fWidthSize = Actor_GetWidth(apAttacker) * fWidthMult;
    fActorSize = fRadiusSize > fWidthSize ? fRadiusSize : fWidthSize;
    hActor = apAttacker->GetActorHandle();
    hTarget = apTarget->GetActorHandle();
    uiTargetID = apTarget->iFormID;
}
}   // namespace f4m_141092480

// @f4 0x1410954a0
// CombatTargetMap::CanReserveTarget   combattargetmap.cpp:918
namespace f4m_1410954b0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class Actor;

class CombatTargetLocationAngle
{
public:
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

class CombatTargetReservation
{
public:
    bool CanReserveTarget(BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle) const;
};

struct ReservationEntry
{
    unsigned int uiKey;
    CombatTargetReservation* pValue;
    ReservationEntry* pNext;
};

struct ReservationMap
{
    __forceinline const ReservationEntry* Find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        const ReservationEntry* pResult = 0;
        if (pEntries) {
            const ReservationEntry* pcur = &pEntries[uiHash & (uiCapacity - 1)];
            if (pcur && pcur->pNext) {
                do {
                    if (pcur->uiKey == auiKey) {
                        pResult = pcur;
                        break;
                    }
                    pcur = pcur->pNext;
                } while (pcur && pcur != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned int auiKey, CombatTargetReservation*& arValue) const
    {
        const ReservationEntry* pentry = Find(auiKey);
        const bool bfound = pentry != 0;
        if (bfound)
            arValue = pentry->pValue;
        return bfound;
    }

    unsigned int uiPad00;
    unsigned int uiPad04;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const ReservationEntry* pSentinel;
    uint64_t uiAllocPad;
    ReservationEntry* pEntries;
};

class CombatTargetMap
{
public:
    bool CanReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle) const;

    void* pSingletonPad;
    ReservationMap kReservationMap;
    mutable BSReadWriteLock kLock;
};

// src: PC_PDB_2019 0x1410954b0
bool CombatTargetMap::CanReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle) const
{
    BSAutoReadLock kLocker(&kLock);
    bool bResult;
    CombatTargetReservation* pReservation;
    if (kReservationMap.GetAt(auiTargetID, pReservation))
        bResult = pReservation->CanReserveTarget(ahActor, arAngle);
    else
        bResult = true;
    return bResult;
}
}   // namespace f4m_1410954b0

// @f4 0x1410975c0
// BSTArray<CombatTargetLocationData,BSTArrayHeapAllocator>::ConstructItems<unsigned int,float,float,NiPoint3>   bstarray.inl:1394
namespace f4m_1410975d0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

struct CombatTargetLocationAngle {
    float fAngle, fWidth, fStart, fEnd;
    void CombatTargetLocationAngle_ctor(float angle, float width);
    CombatTargetLocationAngle(float angle, float width) { CombatTargetLocationAngle_ctor(angle, width); }
};

struct CombatTargetLocationData {
    unsigned locationID;
    CombatTargetLocationAngle angle;
    NiPoint3 position;
    CombatTargetLocationData(unsigned id, float direction, float width, const NiPoint3& location)
        : locationID(id), angle(direction, width), position(location) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x1410975d0
void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::ConstructItems<unsigned, float, float, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, unsigned aP0, float aP1, float aP2, NiPoint3 aP3)
{
    CombatTargetLocationData* next = static_cast<CombatTargetLocationData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatTargetLocationData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_1410975d0
