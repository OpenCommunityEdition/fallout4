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

// @f4 0x1410922c0
// CombatTargetLocation::SaveGame   combattargetmap.cpp:126
namespace f4m_1410922d0 {
// src: PC_PDB_2019 0x1410922d0 (function name, parameter name)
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

// src: PDB 1.10.155 (members, the copy constructor and copy assignment it declares, with their parameter)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, SaveFormID by id, the
// SaveFormID template for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with
// their parameters); SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and
// SaveSimpleData grows the buffer when needed; the handle overload resolves the handle and saves the form it names, as
// the game's own copies of them do (SaveData for NiPoint3 0x140007c30; SaveSimpleData<NiPoint3> 0x140007870;
// SaveFormID<Actor, BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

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

// src: PDB 1.10.155 (SaveGame; the size, 0x10)
class CombatTargetLocationAngle
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObject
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

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatTargetLocation : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
    unsigned int uiTargetID;
    CombatTargetLocationAngle Angle;
    NiPoint3 LocationOffset;
};

// Saves the owner the handle names (none when the handle is stale), the target's form id, the angle and the offset of
// the location. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatTargetLocation::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hOwner, 0);
    apSaveGameBuffer->SaveFormID(uiTargetID, 0);
    Angle.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&LocationOffset, sizeof(LocationOffset), 0);
}
}   // namespace f4m_1410922d0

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

// @f4 0x141093d00
// CombatTargetLocationSearchResult::GetResult   combattargetmap.cpp:477
namespace f4m_141093d10 {
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            T* pNew = arOther.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class CombatObject : public NiRefObject
{
};

class CombatTargetLocation : public CombatObject
{
};

class CombatTargetLocationSearch : public CombatObject
{
public:
    unsigned char pad10[0x60];
    BSSpinLock Lock;
};

class CombatTargetLocationSearchResult : public CombatObject
{
public:
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
    NiPointer<CombatTargetLocation> spTargetLocation;

    bool GetResult(NiPointer<CombatTargetLocation>& arspTargetLocation);
};

// src: PC_PDB_2019 0x141093d10
bool CombatTargetLocationSearchResult::GetResult(NiPointer<CombatTargetLocation>& arspTargetLocation)
{
    arspTargetLocation = 0;
    if (spTargetLocation)
    {
        BSAutoLock<BSSpinLock> lock(spTargetLocationSearch->Lock);
        arspTargetLocation = spTargetLocation;
        spTargetLocation = 0;
    }
    return true;
}
}   // namespace f4m_141093d10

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

// @f4 0x141097a30
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,CombatPathingGoalPolicyFindTargetLocation,CombatPathi   combatpathbuilder.inl:53
namespace f4m_141097a40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyFindTargetLocation {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_141097a40

// @f4 0x141098370
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatTargetReservation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_141098380 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

// Only the array member is used here; its element type is not known.
class CombatTargetReservation
{
public:
    uint64_t uiUnknown00;                                     // meaning unknown
    BSTArray<uint64_t, BSTArrayHeapAllocator> UnknownArray;   // guess: element type and name unknown
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };   // enumerator names are guesses

    template <class K, class V>
    class HashMapDeleter
    {
    public:
        ForEachResult operator()(const K&, V aValue)
        {
            delete aValue;
            return kContinue;
        }
    };
}

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apMemory) const
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};

template <class K, class V, class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x141098380
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typename Traits::entry_type* entry = pTable;
    if (entry)
    {
        unsigned int remaining = this->uiSize;
        while (remaining--)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage> ReservationEntry;
typedef BSTScatterTableTraits<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ReservationEntry>, 8> ReservationTraits;
template void BSTScatterTableBase<ReservationTraits>::KillTable<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation*> >(
    BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation*>&, bool);
}   // namespace f4m_141098380

// @f4 0x141099a50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,Comb   combatpathbuilder.inl:203
namespace f4m_141099a60 {
class CombatNavmeshSearch; class CombatPathBuilder; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
class CombatPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };
class NiPoint3 { public: float x,y,z; NiPoint3() {} NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {} };
extern NiPoint3 NiPoint3_ZERO;
template<class T,class E> class AStarNode;
struct BSIntrusiveRefCounted { unsigned int refCount; };
class AStarSearchBase : public BSIntrusiveRefCounted {};
struct BSTObjectArenaHeapAlloc {};
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class BSPrecisionTimer { public: __int64 iStartTime,iTargetTime; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(NiPoint3_ZERO),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class BSNavmesh;
struct BSFastNavmeshTriHandle { BSNavmesh* pNavMesh;unsigned short usTriangle; };
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle { NiPoint3 Location; };
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy { public: BSFastNavmeshTriLocation Goal; };
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class NiRefObject {
public: virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;
 void DecRefCount() { unsigned int newRefCount=_InterlockedDecrement(&m_uiRefCount);if(newRefCount==0) DeleteThis(); }
};
class CombatObject : public NiRefObject {};
class CombatTargetLocationSearch : public CombatObject {};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object) object->DecRefCount(); }
};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
// src: PC_PDB_2019 0x141099a60
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicyFindTargetLocation::Setup(this);
 CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}


}   // namespace f4m_141099a60

// @f4 0x14109cf70
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_14109cf80 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14109cf80 {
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

// Owning reference to a Shared_14109cf80.
struct SharedRef_14109cf80 {
    SharedRef_14109cf80(Shared_14109cf80* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14109cf80()
    {
        if (object)
            object->DecRef();
    }

    Shared_14109cf80* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14109cf80 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14109cf80* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_14109cf80* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14109cf80 {
    RequestRef_14109cf80(Request_14109cf80* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14109cf80()
    {
        Request_14109cf80* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14109cf80* request;
};

// The object whose first field the request is made for.
struct Source_14109cf80 {
    Shared_14109cf80* target;       // 0x00
};

struct Queue_14109cf80;
struct Handler_14109cf80;

extern Queue_14109cf80* DAT_1458ceb18;
extern Handler_14109cf80* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_14109cf80* queue, const SharedRef_14109cf80& target, const RequestRef_14109cf80& request);
bool CombatPathManager_SetPath(Handler_14109cf80* handler, void* argument, const SharedRef_14109cf80& target,
                   const RequestRef_14109cf80& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build(Source_14109cf80* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14109cf80 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14109cf80

// @f4 0x14109d0e0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_14109d0f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == CombatPathingRequestGeneric_GetClassType()) {
        CountedPointer local(holder);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14109d0f0

// @f4 0x14109d460
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard> >::CloneRequest   combatpath.h:295
namespace f4m_14109d470 {
// Creates a find-target-location pathing request, hands it to the current request, then makes it the current one.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // Returns the heap, setting it up on first use.  src: reasoned name
    static MemoryManager& Get();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Get()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: RTTI (class key)
class CombatPathingRequest {
public:
    // src: PC_PDB_2019 0x1411ed6e0
    CombatPathingRequest();
    static void* operator new(size_t size) { return MemoryManager::Get().Allocate(size, 0, false); }
    static void operator delete(void* block);
    virtual ~CombatPathingRequest();
    virtual void Unk08();
    virtual void Unk10(CombatPathingRequest* request);

    long refCount;
    uint32_t unk0C;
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
};

// Part of the find-target-location request.
struct Unknown14109d470Data {
    Unknown14109d470Data() : unk00(0), unk08(0), unk10(0), unk18(0x10000), unk1C(false) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    bool unk1C;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

// src: RTTI (class key)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    CombatPathingRequestGeneric() : unk168(0) {}

    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    Unknown14109d470Data unk190;
};

// An intrusive reference to a pathing request.
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* old = ptr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            ptr = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    T* get() const { return ptr; }

    T* ptr;
};

CombatPathingRequest* CombatPathRequest_CloneRequest(BSTSmartPointer<CombatPathingRequest>& current)
{
    CombatPathingRequest* request = new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>();
    current->Unk10(request);
    current = request;
    return current.get();
}
}   // namespace f4m_14109d470

// @f4 0x14109d800
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_14109d810 {
class MemoryManager;
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

class CombatPathingRequest;
extern void CombatPathingRequest_ctor(CombatPathingRequest*);

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    char pathingState[0x138];
};
class __declspec(novtable) CombatPathingRequest : public BSPathingRequest {
public:
    CombatPathingRequest() { CombatPathingRequest_ctor(this); }
    char combatState[0x28];
};

struct BSFastNavmeshTriHandle {
    const void* pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatPathingGoalPolicyLocation {
    CombatPathingRequest* pRequest;
    BSFastNavmeshTriLocation Goal;
public:
    CombatPathingGoalPolicyLocation() : pRequest(nullptr) {}
};
class CombatTargetLocationSearch;
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
    CombatTargetLocationSearch* spTargetLocationSearch;
public:
    CombatPathingGoalPolicyFindTargetLocation() : spTargetLocationSearch(nullptr) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual ~CombatPathingRequestGeneric();
    Goal GoalData;
    Search SearchData;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,
                                    CombatPathingSearchPolicyStandard> TargetLocationRequest;
template<class Derived, class Base> class BSTDerivedCreator;
template<> class BSTDerivedCreator<TargetLocationRequest, BSPathingRequest> {
public:
    virtual BSPathingRequest* Create() const;
};

// src: PC_PDB_2019 0x14109d810
BSPathingRequest* BSTDerivedCreator<TargetLocationRequest, BSPathingRequest>::Create() const
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(TargetLocationRequest), 0, false);
    return new (storage) TargetLocationRequest;
}
}   // namespace f4m_14109d810

// @f4 0x1410a03a0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard> >::LoadGame   combatpath.inl:185
namespace f4m_1410a03b0 {
struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}
}   // namespace f4m_1410a03b0

// @f4 0x1410a04a0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_1410a04b0 {
class BGSLoadGameBuffer;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *DAT_145a5c770;

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0xb8 - 0x10];
  int eState;
  char padbc[0xc0 - 0xbc];
};
class CombatCoveredPath : public CombatPath {};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0xd0 - sizeof(T)];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x40];
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};
class CombatPathingGoalPolicyFindTargetLocation;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x30];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410a04b0
template <>
void CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatCoveredPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_1410a04b0

// @f4 0x1410a0660
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_1410a0670 {
class BGSLoadGameBuffer;
class BSPathingSolution;
class CombatPathManager;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

class BSPathingSolution {
  long refCount;

public:
  void DecRef() throw() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) throw() {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(T *p) throw() : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
template <> inline BSTSmartPointer<BSPathingSolution>::~BSTSmartPointer() throw() {
  BSPathingSolution *p = pObject;
  if (p)
    p->DecRef();
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution) throw();
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual BSPathingRequest *GetPathingRequest() throw();
  char pathData[0x40 - 0x10];
};

extern void CombatSharedPathT_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void CombatPathRequest_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void CombatPathingSearchPolicyStandard_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void CombatPathDestinationActor_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern bool CombatPathManager_SetPath(CombatPathManager *self, const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
                          const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
extern bool CombatPathManager_QueueRequest(CombatPathManager *self, const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
extern CombatPathManager *DAT_145a5c770;

template <class T> class CombatSharedPathT : public T {
public:
  char sharedData[0x80 - 0x40];
  int eInternalState;
  char sharedTail[0x98 - 0x84];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() { CombatPathDestinationActor_LoadGame(this, apLoadGameBuffer); }
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() { CombatPathRequest_LoadGame(this, apLoadGameBuffer); }
  char data[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() { CombatPathingSearchPolicyStandard_LoadGame(this, apLoadGameBuffer); }
  char data[0x18];
};

template <class G, class S> class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy = CombatObjectT_Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationActor>
    ThisPath;

// src: PC_PDB_2019 0x1410a0670
template <>
void ThisPath::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT_LoadGame(this, apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::LoadGame(apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    CombatPathManager_SetPath(DAT_145a5c770, this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    CombatPathManager_QueueRequest(DAT_145a5c770, this, GetPathingRequest());
  }
}
}   // namespace f4m_1410a0670

// @f4 0x1410a0820
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_1410a0830 {
class BGSLoadGameBuffer;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *DAT_145a5c770;

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0x40 - 0x10];
  int eState;
  char pad44[0x78 - 0x44];
};
class CombatCoveredPath : public CombatPath {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x40];
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};
class CombatPathingGoalPolicyFindTargetLocation;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x30];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410a0830
template <>
void CombatPathT<CombatCoveredPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_1410a0830

// @f4 0x1410a09d0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_1410a09e0 {
class BGSLoadGameBuffer;
class BSPathingSolution;
class CombatPathManager;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

class BSPathingSolution {
  long refCount;

public:
  void DecRef() throw() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) throw() {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(T *p) throw() : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
template <> inline BSTSmartPointer<BSPathingSolution>::~BSTSmartPointer() throw() {
  BSPathingSolution *p = pObject;
  if (p)
    p->DecRef();
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution) throw();
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual BSPathingRequest *GetPathingRequest() throw();
  char pathData10[0x14 - 0x10];
  int eInternalState;
  char pathData[0x40 - 0x18];
};

extern void CombatPathRequest_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void CombatPathingSearchPolicyStandard_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void CombatPathDestinationActor_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern bool CombatPathManager_SetPath(CombatPathManager *self, const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
                          const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
extern bool CombatPathManager_QueueRequest(CombatPathManager *self, const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
extern CombatPathManager *DAT_145a5c770;

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() { CombatPathDestinationActor_LoadGame(this, apLoadGameBuffer); }
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() { CombatPathRequest_LoadGame(this, apLoadGameBuffer); }
  char data[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() { CombatPathingSearchPolicyStandard_LoadGame(this, apLoadGameBuffer); }
  char data[0x18];
};

template <class G, class S> class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw() {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy = CombatObjectT_Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationActor>
    ThisPath;

// src: PC_PDB_2019 0x1410a09e0
template <>
void ThisPath::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::LoadGame(apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    CombatPathManager_SetPath(DAT_145a5c770, this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    CombatPathManager_QueueRequest(DAT_145a5c770, this, GetPathingRequest());
  }
}
}   // namespace f4m_1410a09e0

// @f4 0x1410a25c0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard> >::Start   combatpath.inl:95
namespace f4m_1410a25d0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1410a25d0
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_1410a25d0

// @f4 0x142abab70
// `dynamic initializer for 'bDebugCombatTargetLocations''   combattargetmap.cpp:25
namespace f4m_142abab80 {
// src: PC_PDB_2019 0x142abab80: bDebugCombatTargetLocations. One definition, two functions: its dynamic initializer 0x142abab80 and its atexit
// destructor 0x142bead80.
SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);
}   // namespace f4m_142abab80

// @f4 0x142bead70
// `dynamic atexit destructor for 'bDebugCombatTargetLocations''
namespace f4m_142bead80 {
// src: PC_PDB_2019 0x142abab80: bDebugCombatTargetLocations. One definition, two functions: its dynamic initializer 0x142abab80 and its atexit
// destructor 0x142bead80.
SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);
}   // namespace f4m_142bead80
