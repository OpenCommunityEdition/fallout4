#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "AITimeStamp.h"
#include "BSTArray_inst.h"

// @f4 0x141024b90
// CombatSearchLocation::GetModifiedScore   combatgroup.cpp:446
namespace f4m_141024ba0 {
struct Entry_141024ba0 { char pad[8]; float value; };

struct Obj_141024ba0
{
    char pad[0x1c];
    int index;
    float amount;

    float CombatSearchLocation_GetModifiedScore(void* other);
};

extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float AITimer_fTimer;
extern float DAT_142c4b1f0;
extern float DAT_143723ee8;
extern float DAT_143723f00;
extern Entry_141024ba0* DAT_1437b83e8[];

float BGSWorldLocation_GetDistanceSquared(void* a, Obj_141024ba0* b);

float Obj_141024ba0::CombatSearchLocation_GetModifiedScore(void* other)
{
    float a = amount;
    float base;
    if (a > DAT_142c4b1f4 && a < DAT_142c48d68)
        base = DAT_1437b83e8[index]->value - (AITimer_fTimer - a);
    else
        base = DAT_142c4b1f0;
    float d = BGSWorldLocation_GetDistanceSquared(other, this);
    float m = DAT_143723ee8 * DAT_143723ee8;
    if (d >= m)
        d = m;
    return base - d / (DAT_143723f00 * DAT_143723f00);
}
}   // namespace f4m_141024ba0

// @f4 0x141028200
// CombatGroup::GetTargetDetectionLevel   combatgroup.cpp:2011
namespace f4m_141028210 {
struct Local10;
struct Result1;

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	char pad00[0xc];
	unsigned int uc;
	unsigned short u10;
	char pad12[0x2];
	float f14;
};

unsigned __int64 Actor_GetActorHandle(unsigned __int64, void*);
Result1* CombatGroup_GetCombatTargetForActor(unsigned __int64, unsigned __int64);

unsigned int CombatGroup_GetTargetDetectionLevel(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	unsigned __int64 r0 = Actor_GetActorHandle(auiArg1, &kLocal10);
	Result1* r1 = CombatGroup_GetCombatTargetForActor(auiArg0, r0);
	if (r1)
	{
	if ((short)((unsigned short)r1->u10) > 0)
	{
	unsigned int v0 = r1->uc >> 0x11;
	if (0.0f < r1->f14 || ((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return (short)((unsigned short)r1->u10);
	}
	}
	return 0xfffffc18;
}
}   // namespace f4m_141028210

// @f4 0x141028270
// CombatGroup::GetTargetDetectionData   combatgroup.cpp:2029
namespace f4m_141028280 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class AITimeStamp
{
public:
    float fTimeStamp;
};

class CombatTarget
{
public:
    bool IsLost() const
    {
        return (static_cast<uint8_t>(flags >> 17) & 1) != 0;
    }

    int GetDetectionLevel() const
    {
        if (detectionLevel > 0 && (unk14 > 0.0f || IsLost()))
        {
            return 0;
        }
        return detectionLevel;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;             // 0x0c
    int16_t detectionLevel;     // 0x10
    uint16_t pad12;
    float unk14;                // 0x14
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
    uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70;
    uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90;
    uint64_t unk98; uint64_t unkA0; uint32_t unkA8;
    AITimeStamp lastDetectedTimeStamp; // 0xac
};

class CombatGroup
{
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> handle) const;
    bool GetTargetDetectionData(Actor* apTarget, int& ariDetectionLevel, AITimeStamp& arfLastDetectedTimeStamp,
        bool& arbKnown, bool& arbLost, bool& arbSuspected, bool& arbInvestigated, bool& arbConfirmed) const;
};

// src: PC_PDB_2019 0x141028280
bool CombatGroup::GetTargetDetectionData(Actor* apTarget, int& ariDetectionLevel, AITimeStamp& arfLastDetectedTimeStamp,
    bool& arbKnown, bool& arbLost, bool& arbSuspected, bool& arbInvestigated, bool& arbConfirmed) const
{
    const CombatTarget* target = apTarget ? GetCombatTargetForActor(apTarget->GetActorHandle()) : 0;
    if (target)
    {
        ariDetectionLevel = target->GetDetectionLevel();
        arfLastDetectedTimeStamp = target->lastDetectedTimeStamp;
        arbKnown = (target->flags & 0x10000) != 0;
        arbLost = (target->flags & 0x20000) != 0;
        arbSuspected = (target->flags & 0x100000) != 0;
        arbInvestigated = (target->flags & 0x400000) != 0;
        arbConfirmed = (target->flags & 0x200000) != 0;
    }
    else
    {
        ariDetectionLevel = -1000;
        arfLastDetectedTimeStamp.fTimeStamp = -FLT_MAX;
        arbKnown = false;
        arbLost = false;
        arbSuspected = false;
        arbInvestigated = false;
        arbConfirmed = false;
    }
    return target != 0;
}
}   // namespace f4m_141028280

// @f4 0x1410286e0
// CombatGroup::GetTargetIdentified   combatgroup.cpp:2132
namespace f4m_1410286f0 {
extern const float DAT_142c4b1f4;

struct Entry_1410286f0
{
    char pad00[0xAC];
    float value;   // 0xac
};

struct Source_1410286f0;
void* Actor_GetActorHandle(Source_1410286f0* source, uint32_t* out);

class Owner_1410286f0
{
public:
    Entry_1410286f0* CombatGroup_GetCombatTargetForActor(void* key);
    bool CombatGroup_GetTargetIdentified(Source_1410286f0* source);
};

bool Owner_1410286f0::CombatGroup_GetTargetIdentified(Source_1410286f0* source)
{
    if (source)
    {
        uint32_t tmp;
        Entry_1410286f0* entry = CombatGroup_GetCombatTargetForActor(Actor_GetActorHandle(source, &tmp));
        if (entry && DAT_142c4b1f4 != entry->value)
            return true;
    }
    return false;
}
}   // namespace f4m_1410286f0

// @f4 0x141028740
// CombatGroup::GetTargetHostile   combatgroup.cpp:2141
namespace f4m_141028750 {
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" void* CombatGroup_GetCombatTargetForActor(void* self, void* arg);
extern "C" float DAT_142c4b1f4;

extern "C" bool CombatGroup_GetTargetHostile(void* self, void* arg)
{
    if (arg == nullptr) {
        goto fail;
    }
    {
        void* out;
        void* r = Actor_GetActorHandle(arg, &out);
        void* p = CombatGroup_GetCombatTargetForActor(self, r);
        if (p == nullptr) {
            goto fail;
        }
        if (DAT_142c4b1f4 == *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0xB4)) {
            goto fail;
        }
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_141028750

// @f4 0x1410287a0
// CombatGroup::GetTargetObserved   combatgroup.cpp:2150
namespace f4m_1410287b0 {
// addr: 0x1410287b0
// src: PC_PDB_2019 0x1410287b0
// src: public symbol name, PC_PDB_2019 0x1410287b0

class BSReadWriteLock_1410287b0;
class Actor_1410287b0;
class CombatTarget_1410287b0;
class CombatGroup_1410287b0;

struct BSPointerHandle_1410287b0 {
    uint32_t m_uiHandle;
};

// BSReadWriteLock::LockForRead, UnlockRead, Actor::GetActorHandle, CombatGroup::GetCombatTargetForActor
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_1410287b0* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_1410287b0* self) throw();
extern BSPointerHandle_1410287b0* Actor_GetActorHandle(Actor_1410287b0* self, BSPointerHandle_1410287b0* result) throw();
extern const CombatTarget_1410287b0* CombatGroup_GetCombatTargetForActor(const CombatGroup_1410287b0* self, BSPointerHandle_1410287b0* ahActor) throw();

class BSReadWriteLock_1410287b0 {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }

    uint32_t uiWriterThread;
    int32_t iLock;
};

// Holds a read lock for the lifetime of the scope.
class BSAutoReadLock_1410287b0 {
public:
    explicit BSAutoReadLock_1410287b0(BSReadWriteLock_1410287b0* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock_1410287b0() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock_1410287b0* pLock;
};

// A combat group's record of one target; the two floats hold -FLT_MAX until set.
class CombatTarget_1410287b0 {
public:
    uint8_t ucUnknown00[0xAC];
    float fUnknownAC;
    uint32_t uiUnknownB0;
    float fUnknownB4;
};

class CombatGroup_1410287b0 {
public:
    bool CombatGroup_GetTargetObserved(Actor_1410287b0* apTarget) const;

    uint8_t ucUnknown000[0x120];
    mutable BSReadWriteLock_1410287b0 Lock;
};

// CombatGroup::GetTargetObserved
bool CombatGroup_1410287b0::CombatGroup_GetTargetObserved(Actor_1410287b0* apTarget) const {
    BSAutoReadLock_1410287b0 lock(&Lock);
    if (apTarget) {
        BSPointerHandle_1410287b0 hTarget;
        const CombatTarget_1410287b0* pTarget = CombatGroup_GetCombatTargetForActor(this, Actor_GetActorHandle(apTarget, &hTarget));
        if (pTarget && (-FLT_MAX != pTarget->fUnknownAC || -FLT_MAX != pTarget->fUnknownB4)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410287b0

// @f4 0x1410289e0
// CombatGroup::GetTargetLastSeenLocation   combatgroup.cpp:2204
namespace f4m_1410289f0 {
// CombatGroup_GetTargetLastSeenLocation: fetches the last known position record for a_ref if it is younger than a_maxAge,
// copying it to a_out. Returns whether a fresh record was found.

struct RefHandle
{
    RefHandle() {}

    uint32_t value;
};

struct TESObjectREFR
{
    RefHandle Actor_GetActorHandle();
};

struct KnownPosition
{
    unsigned char pad00[0x48];
    float x;
    float y;
    float z;
    uint32_t pad54;
    void* cell;
    unsigned char pad60[0x48];
    float timestamp;
};

struct KnownPositionOut
{
    float x;
    float y;
    float z;
    uint32_t pad0c;
    void* cell;
};

extern float AITimer_fTimer;

struct PositionMemory
{
    bool CombatGroup_GetTargetLastSeenLocation(TESObjectREFR* a_ref, KnownPositionOut* a_out, float a_maxAge);
    KnownPosition* CombatGroup_GetCombatTargetForActor(const RefHandle& a_handle);
};

bool PositionMemory::CombatGroup_GetTargetLastSeenLocation(TESObjectREFR* a_ref, KnownPositionOut* a_out, float a_maxAge)
{
    KnownPosition* known;
    if (a_ref && (known = CombatGroup_GetCombatTargetForActor(a_ref->Actor_GetActorHandle())) != 0 &&
        AITimer_fTimer - known->timestamp < a_maxAge) {
        a_out->x = known->x;
        a_out->y = known->y;
        a_out->z = known->z;
        a_out->cell = known->cell;
    } else {
        known = 0;
    }
    return known != 0;
}
}   // namespace f4m_1410289f0

// @f4 0x141028c30
// CombatGroup::GetTargetLastSuspectedLocation   combatgroup.cpp:2268
namespace f4m_141028c40 {
class TESForm;

class NiPoint3
{
public:
	NiPoint3& operator=(const NiPoint3& arPoint)
	{
		x = arPoint.x;
		y = arPoint.y;
		z = arPoint.z;
		return *this;
	}

	float x;
	float y;
	float z;
};

class BGSWorldLocation
{
public:
	NiPoint3 Point;
	TESForm* pSpace;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class Actor
{
public:
	BSPointerHandle<Actor> GetActorHandle();
};

// The combat system's current time (no symbol yet).
extern float g_145ac7a08;

class CombatTarget
{
public:
	unsigned char pad00[0x18];
	BGSWorldLocation LastDetectedLocation;
	unsigned char pad30[0x78 - 0x30];
	BGSWorldLocation LastSeenLocation;
	unsigned char pad90[0xb0 - 0x90];
	float fLastDetectedTime;
	float fLastSeenTime;
};

class CombatGroup
{
public:
	const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;
	bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLastSuspectedLocation, float afMaxTime) const;
};

// A target this group has seen or detected within the given time, or null.
inline const CombatTarget* FindRecentTarget(const CombatGroup* apGroup, Actor* apTarget, float afMaxTime)
{
	if (apTarget)
	{
		const CombatTarget* pTarget = apGroup->GetCombatTargetForActor(apTarget->GetActorHandle());
		if (pTarget)
		{
			const float currentTime = g_145ac7a08;
			if (currentTime - pTarget->fLastSeenTime < afMaxTime || currentTime - pTarget->fLastDetectedTime < afMaxTime)
			{
				return pTarget;
			}
		}
	}
	return 0;
}

// src: PC_PDB_2019 0x141028c40
bool CombatGroup::GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLastSuspectedLocation, float afMaxTime) const
{
	const CombatTarget* pTarget = FindRecentTarget(this, apTarget, afMaxTime);
	if (pTarget)
	{
		arLastSuspectedLocation = pTarget->fLastSeenTime > pTarget->fLastDetectedTime ? pTarget->LastSeenLocation : pTarget->LastDetectedLocation;
	}
	return pTarget != 0;
}
}   // namespace f4m_141028c40

// @f4 0x141029000
// CombatGroup::GetMaxTargetDetectionLevel   combatgroup.cpp:2333
namespace f4m_141029010 {
struct TESForm;
struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};
struct DetectionLevels {
    short sVisualLevel;
    short sSoundLevel;
};
struct CombatFlagsT {
    int value;
    bool IsSet(int bit) const { return ((unsigned)value >> bit) & 1; }
};
struct CombatActor {
    unsigned hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT Flags;
};
struct CombatTarget : CombatActor {
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    float fLastSeenTimeStamp;
    float fLastDetectedTimeStamp;
    float fLastKnownTimeStamp;
    float fLastAttackTimeStamp;
    float fLastDetectedEventTimeStamp;
    float fSuspectedTimeStamp;
    float fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatTarget& operator[](unsigned i) const { return ((const CombatTarget*)data)[i]; }
};

class CombatGroup {
public:
    unsigned uiGroupID;
    unsigned uiGroupNum;
    CombatTargetArray TargetArray;

    int GetMaxTargetDetectionLevel() const;
};

// src: PC_PDB_2019 0x141029010
int CombatGroup::GetMaxTargetDetectionLevel() const
{
    int best = -1000;
    for (unsigned i = 0; i < TargetArray.size; i++) {
        const CombatTarget& t = TargetArray[i];
        int level = (t.DetectionLevel.sVisualLevel > 0 && (0.0f < t.fStealthPoints || t.Flags.IsSet(17))) ? 0 : t.DetectionLevel.sVisualLevel;
        best = (best > level) ? best : level;
    }
    return best;
}
}   // namespace f4m_141029010

// @f4 0x141029a70
// CombatGroup::CreateFlankingAvoidNodeArray   combatgroup.cpp:2448
namespace f4m_141029a80 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float a, float b, float c) throw() : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) throw() : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &p) const throw() {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const throw() {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const throw() {
    return NiPoint3(x * f, y * f, z * f);
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
};
extern float DAT_143725da8;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &p, float r, float c) throw()
      : Point1(p), fRadius(r), fCost(c), eType(0) {}
};
template <class T, class Allocator> struct BSTArray {
  Allocator allocator;
  BSTArrayBase array;
};
template <class T, class Allocator>
struct BSTArrayRefCounted : public BSTArray<T, Allocator> {
  unsigned m_uiRefCount;
};
class BSPathingAvoidNodeArray
    : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
  BSPathingAvoidNodeArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&array);
    m_uiRefCount = 0;
  }
  void push_back(const BSPathingAvoidNode &n) throw() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(&allocator);
    unsigned index = array.AddUninitialized(f, allocator.capacity, sizeof(n));
    new (static_cast<BSPathingAvoidNode *>(allocator.data) + index)
        BSPathingAvoidNode(n);
  }
};
class Actor;
class CombatGroup {
public:
  BSPathingAvoidNodeArray *
  CreateFlankingAvoidNodeArray(Actor *, const NiPoint3 &, float,
                               BSPathingAvoidNodeArray *) const;
  void ComputeTargetBoundingBox(NiPoint3 *apCorners,
                                bool abAlreadyInitialized) const throw();
};
// src: PC_PDB_2019 0x141029a80
BSPathingAvoidNodeArray *CombatGroup::CreateFlankingAvoidNodeArray(
    Actor *, const NiPoint3 &, float,
    BSPathingAvoidNodeArray *apExistingAvoidNodeArray) const {
  float fRadius = 1024.0f;
  NiPoint3 corners[8];
  ComputeTargetBoundingBox(corners, false);
  NiPoint3 center = (corners[0] + corners[7]) * 0.5f;
  float fLengthSq = (corners[0] - corners[7]).SqrLength();
  if (fLengthSq > 1048576.0f)
    fRadius = sqrtf(fLengthSq);
  BSPathingAvoidNodeArray *result = apExistingAvoidNodeArray;
  if (!result) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void *storage = MemoryManager_Allocate(
        reinterpret_cast<MemoryManager *>(DAT_1438cc980), 32, 0, false);
    result = new (storage) BSPathingAvoidNodeArray;
  }
  result->push_back(BSPathingAvoidNode(center, fRadius, DAT_143725da8 * 4.0f));
  return result;
}
}   // namespace f4m_141029a80

// @f4 0x14102a0b0
// CombatGroup::FindClosestMemberToLocation   combatgroup.cpp:2591
namespace f4m_14102a0c0 {
// src: PC_PDB_2019 0x14102a0c0

class Actor;
class TESForm;
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class U>
class BSPointerHandle : public U {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

template <class T, class H>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) throw();
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
    float GetDistanceSquared(BGSWorldLocation const& arOther) const throw();
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    unsigned char pad00[0x20];
    BSHandleRefObject m_refObject;

    BGSWorldLocation GetWorldLocation() const throw();
};

class Actor : public TESObjectREFR {
public:
    bool IsInActiveCombat() const throw();
};

struct CombatMember {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char pad04[0x14];
};

struct CombatMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class CombatGroup {
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    unsigned char pad08[0x18];
    CombatMemberArray MemberArray;

    Actor* FindClosestMemberToLocation(BGSWorldLocation const& arWorldLoc, Actor* apIgnoreMember, float afMaxDistance) const;
};

extern float DAT_142c48d68;
extern Actor* pPlayer_f;

static inline void ReleaseActor(Actor* apActor) throw()
{
    BSHandleRefObject* pRef = &apActor->m_refObject;
    long iRemaining = _InterlockedExchangeAdd(&pRef->m_refCount, -1) - 1;
    if ((iRemaining & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))pRef->m_vtable[1])(pRef);
}

// src: PC_PDB_2019 0x14102a0c0
Actor* CombatGroup::FindClosestMemberToLocation(BGSWorldLocation const& arWorldLoc, Actor* apIgnoreMember, float afMaxDistance) const
{
    float fMaxDistanceSquared;
    if (afMaxDistance == DAT_142c48d68)
        fMaxDistanceSquared = DAT_142c48d68;
    else
        fMaxDistanceSquared = afMaxDistance * afMaxDistance;

    Actor* pClosest = 0;
    unsigned int uiCount = MemberArray.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = ((CombatMember*)MemberArray.data)[i].hActor;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            Actor* pMember = spmember.m_pObject;
            if (pMember) {
            if (pMember != apIgnoreMember && pMember != pPlayer_f && pMember->IsInActiveCombat()) {
                BGSWorldLocation memberWorldLoc = pMember->GetWorldLocation();
                float fDistance = arWorldLoc.GetDistanceSquared(memberWorldLoc);
                if (fDistance < fMaxDistanceSquared) {
                    fMaxDistanceSquared = fDistance;
                    pClosest = pMember;
                }
                ReleaseActor(pMember);
            } else {
                ReleaseActor(pMember);
            }
            }
        }
    }
    return pClosest;
}
}   // namespace f4m_14102a0c0

// @f4 0x14102bf80
// CombatGroup::UpdateSearchLocations   combatgroup.cpp:3527
namespace f4m_14102bf90 {
// src: PC_PDB_2019 0x14102bf90  CombatGroup::UpdateSearchLocations

// src: PC_PDB_2019 0x14102bf90 (name, declaration, CombatGroup layout); setting names from the symbol map

extern SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold;
extern SettingT<GameSettingCollection>* DAT_1437b83e8[];  // base score setting per search-location type
extern float AITimer_fTimer;                                // current AI timer time
extern float DAT_142c48d68;                                // validity upper bound

class AITimeStamp
{
public:
    bool IsValid() const { return fTime > -FLT_MAX && fTime < DAT_142c48d68; }
    float GetAge() const { return AITimer_fTimer - fTime; }

    float fTime;
};

class CombatSearchLocation
{
public:
    enum FLAGS
    {
        kFlag_Assigned = 1
    };

    float GetScore() const { return DAT_1437b83e8[iType]->uValue.f - TimeStamp.GetAge(); }
    void SetAssigned(bool abSet)
    {
        if (abSet)
            uiFlags |= kFlag_Assigned;
        else
            uiFlags &= ~kFlag_Assigned;
    }

    char _pad0[0x1c];
    int iType;                // 1c
    AITimeStamp TimeStamp;    // 20
    unsigned int _pad24;
    unsigned int uiFlags;     // 28
    unsigned int _pad2c;
};

template <class T>
class BSTSearchLocationArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    void RemoveFast(uint32_t index)
    {
        uint32_t n = (size - index - 1 < 1) ? size - index - 1 : 1;
        MoveItems(data, index, size - n, n, sizeof(T));
        --size;
    }
};

class CombatGroup
{
public:
    struct SearchLocationAssignedFunctor
    {
        CombatSearchLocation& rLocation;
    };

    int CombatGroup_ForEachActiveMemberT(const SearchLocationAssignedFunctor& afunctor, bool abArg) throw();
    void UpdateSearchLocations();

    char _pad0[0xe0];
    BSTSearchLocationArray<CombatSearchLocation> SearchLocations;  // e0
};

void CombatGroup::UpdateSearchLocations()
{
    for (uint32_t i = 0; i < SearchLocations.size; ++i)
    {
        CombatSearchLocation& rLocation = SearchLocations[i];
        if (rLocation.TimeStamp.IsValid() && rLocation.GetScore() >= fCombatSearchLocationRemoveScoreThreshold.uValue.f)
        {
            SearchLocationAssignedFunctor functor = { rLocation };
            bool bAssigned = CombatGroup_ForEachActiveMemberT(functor, false) != 0;
            SearchLocations[i].SetAssigned(bAssigned);
        }
        else
        {
            SearchLocations.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_14102bf90

// @f4 0x14102cf40
// CombatGroup::UpdateSearchArea   combatgroup.cpp:3234
namespace f4m_14102cf50 {
struct Object
{
    uint8_t pad0[0xc0];
    float mc0;
    float mc4;
    float mc8;
    uint8_t padcc[0x4];
    void* md0;
    float md8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0x4];
    void* m10;
};

extern float DAT_142c4cfe4;
extern float DAT_142c5bf78;

void CombatGroup_UpdateSearchLocations(Object*);
void CombatGroup_ComputeSearchArea(Object*);
float BGSWorldLocation_GetDistanceSquared(StackObj20*, Object*, float);
void CombatGroup_BuildSearchTeleportDoorArray(Object*);

bool CombatGroup_UpdateSearchArea(Object* apArg1)
{
    StackObj20 oldCenter;
    CombatGroup_UpdateSearchLocations(apArg1);
    float value2 = apArg1->mc0;
    void* value3 = apArg1->md0;
    float value4 = apArg1->mc8;
    oldCenter.m10 = value3;
    float value5 = apArg1->md8;
    oldCenter.m0 = value2;
    float value6 = apArg1->mc4;
    oldCenter.m4 = value6;
    oldCenter.m8 = value4;
    CombatGroup_ComputeSearchArea(apArg1);
    if (value5 > apArg1->md8 + DAT_142c4cfe4 ||
        value5 < apArg1->md8 - DAT_142c4cfe4 ||
        BGSWorldLocation_GetDistanceSquared(&oldCenter, (Object*)(&apArg1->mc0), DAT_142c4cfe4) > DAT_142c5bf78)
    {
        CombatGroup_BuildSearchTeleportDoorArray(apArg1);
        return true;
    }
    return false;
}
}   // namespace f4m_14102cf50

// @f4 0x14102dab0
// CombatGroup::FindSearchDoor   combatgroup.cpp:3548
namespace f4m_14102dac0 {
class TESObjectREFR;
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;

extern const NiPoint3 NiPoint3_ZERO;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation() throw() : pSpace(0) {
    Point.x = NiPoint3_ZERO.x;
    Point.y = NiPoint3_ZERO.y;
    Point.z = NiPoint3_ZERO.z;
  }
  float GetDistanceSquared(const BGSWorldLocation &) const throw();
};
class DoorTeleportData {
public:
  void GetTeleportWorldLocation(BGSWorldLocation &) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  DoorTeleportData *GetTeleport() const throw();
  BGSWorldLocation GetWorldLocation() const throw();
};
class CombatState {
public:
  bool CheckMovement(const BGSWorldLocation &) throw();
};
class CombatController {
public:
  char combatData[0x48];
  CombatState *pCombatState;
};
class TESRace {
public:
  char components[0x1a0];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class Actor : public TESObjectREFR {
public:
  char runtimeData[0x328 - 0x30];
  CombatController *pCombatController;
  char actorData[0x418 - 0x330];
  TESRace *pRace;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern int Actor_GetProcessLevel(const Actor *) throw();
class CombatUtilities {
public:
  static bool CanActorExistInSpace(Actor *, const BGSWorldLocation &) throw();
};
struct CombatSearchDoor {
  ObjectHandle hDoor, hLinkedDoor;
  unsigned char ucFailedAttempts;
  bool bInvestigated, bReserved;
};
extern unsigned DAT_1437240b0;
class CombatGroup {
public:
  char groupData[0xf8];
  struct DoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatSearchDoor &operator[](unsigned i) const {
      return static_cast<const CombatSearchDoor *>(data)[i];
    }
  } SearchTeleportDoors;
  TESObjectREFR *FindSearchDoor(Actor *, float) const;
};
// src: PC_PDB_2019 0x14102dac0
TESObjectREFR *CombatGroup::FindSearchDoor(Actor *apMember,
                                           float afMaxDistance) const {
  if (apMember->pRace->TestFlag(20))
    return 0;
  CombatController *controller = apMember->pCombatController;
  BGSWorldLocation memberWorldLoc = apMember->GetWorldLocation();
  float closest = afMaxDistance * afMaxDistance;
  TESObjectREFR *result = 0;
  bool highProcess = Actor_GetProcessLevel(apMember) == 0;
  for (unsigned i = 0; i < SearchTeleportDoors.size; ++i) {
    const CombatSearchDoor &door = SearchTeleportDoors[i];
    NiPointer<TESObjectREFR> spdoor;
    RefHandles::GetSmartPointer(door.hDoor, spdoor);
    NiPointer<TESObjectREFR> splinkedDoor;
    RefHandles::GetSmartPointer(door.hLinkedDoor, splinkedDoor);
    bool haveDoors = spdoor.ptr && splinkedDoor.ptr;
    if (!haveDoors)
      continue;
    if (door.ucFailedAttempts <= DAT_1437240b0 && !door.bReserved &&
        !door.bInvestigated) {
      DoorTeleportData *teleport = spdoor->GetTeleport();
      if (teleport) {
        bool canSearch = highProcess;
        if (!canSearch) {
          BGSWorldLocation teleportWorldLoc;
          teleport->GetTeleportWorldLocation(teleportWorldLoc);
          canSearch =
              CombatUtilities::CanActorExistInSpace(apMember, teleportWorldLoc);
        }
        if (canSearch) {
          BGSWorldLocation doorWorldLoc = spdoor->GetWorldLocation();
          bool reachable =
              !controller ||
              controller->pCombatState->CheckMovement(doorWorldLoc);
          if (reachable) {
            float distance = memberWorldLoc.GetDistanceSquared(doorWorldLoc);
            if (distance < closest) {
              result = spdoor.ptr;
              closest = distance;
            } else {
              continue;
            }
          }
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_14102dac0

// @f4 0x141030010
// CombatGroup::CalculateDetectionLevel   combatgroup.cpp:1945
namespace f4m_141030020 {
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* Get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class HandleManager;

// Turns handles into objects.  src: PC_PDB_2019
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor;

// src: PC_PDB_2019 (DetectionLevels)
class DetectionLevels
{
public:
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}
    DetectionLevels(short asVisualLevel, short asSoundLevel) : sVisualLevel(asVisualLevel), sSoundLevel(asSoundLevel) {}
    bool Merge(DetectionLevels aLevels);
    void Reset()
    {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }

    short sVisualLevel;
    short sSoundLevel;
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_COMBAT = 3
};

// src: PC_PDB_2019 (DetectionState)
class DetectionState
{
public:
    char pad000[0x4c];
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    DetectionState* RequestDetectionState(Actor* asptarget, DETECTION_PRIORITY aePriority);
};

// Actor::GetProcessLevel.  src: PC_PDB_2019
int Actor_GetProcessLevel(const Actor* apActor);

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apA, const TESObjectREFR* apB);
};

// src: PC_PDB_2019 (CombatFlagsT<int>)
template <class T> struct CombatFlagsT
{
    void SetFlag(T aFlag, bool abSet)
    {
        if (abSet) Flags |= aFlag;
        else Flags &= ~aFlag;
    }
    void ClearFlag(T aFlag) { Flags &= ~aFlag; }

    T Flags;
};

// src: PC_PDB_2019 (CombatActor)
struct CombatActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget : public CombatActor
{
public:
    DetectionLevels DetectionLevel;
    char pad014[0xb0];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
};

// src: PC_PDB_2019 (CombatMember)
struct CombatMember : public CombatActor
{
    void* spCluster;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// The range at which grouped low-process members share detection.
extern const float DAT_1437238b8;
static inline bool IsWithinShareRange(const Actor* apMember, const Actor* asptarget)
{
    const float fShareRange = DAT_1437238b8;
    return !(CombatUtilities::CalculateDistanceSquared(apMember, asptarget) >= fShareRange * fShareRange);
}

template <class T> struct CombatHandlePtr
{
    NiPointer<T> sp;
    T* pPtr;
};

// The null actor handle.
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    void CalculateDetectionLevel(CombatTarget* apCombatTarget) const;

    unsigned int uiGroupID;
    char pad004[0x1c];
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
};

// src: PC_PDB_2019 0x141030020
void CombatGroup::CalculateDetectionLevel(CombatTarget* apCombatTarget) const
{
    apCombatTarget->DetectionLevel.Reset();
    apCombatTarget->hDetectingMember = BSUntypedPointerHandle_hNull;
    apCombatTarget->Flags.ClearFlag(0xc0000);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget = apCombatTarget->hActor;
    CombatHandlePtr<Actor> spt;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spt.sp);
    spt.pPtr = spt.sp.Get();
    NiPointer<Actor>& sptarget = spt.sp;
    if (sptarget)
    {
        for (unsigned int i = 0; i < MemberArray.size; ++i)
        {
            const CombatMember& rMember = this->MemberArray[i];
            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = rMember.hActor;
            CombatHandlePtr<Actor> spmember;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spmember.sp);
            spmember.pPtr = spmember.sp.Get();
            Actor* const pMember = spmember.pPtr;
            if (pMember)
            {
                if (Actor_GetProcessLevel(pMember) == 0)
                {
                    DetectionState* pState = pMember->RequestDetectionState(sptarget, DETECTION_PRIORITY_COMBAT);
                    if (apCombatTarget->DetectionLevel.Merge(pState ? pState->DetectionLevel : DetectionLevels()))
                    {
                        bool b360LOS = pState ? pState->b360LOS : false;
                        bool bLOS = pState ? pState->bLOS : false;
                        apCombatTarget->hDetectingMember = rMember.hActor;
                        apCombatTarget->Flags.SetFlag(0x40000, bLOS);
                        apCombatTarget->Flags.SetFlag(0x80000, b360LOS);
                    }
                }
                else
                {
                    DetectionLevels levels = (Actor_GetProcessLevel(sptarget) != 0 && IsWithinShareRange(pMember, sptarget))
                                                 ? DetectionLevels(100, 100)
                                                 : DetectionLevels();
                    if (apCombatTarget->DetectionLevel.Merge(levels))
                    {
                        apCombatTarget->hDetectingMember = rMember.hActor;
                        apCombatTarget->Flags.SetFlag(0x40000, levels.sVisualLevel > 0);
                        apCombatTarget->Flags.SetFlag(0x80000, levels.sVisualLevel > 0);
                    }
                }
                pMember->DecRefCount();
            }
        }
        sptarget->DecRefCount();
    }
}
}   // namespace f4m_141030020

// @f4 0x141030c80
// CombatGroup::UpdateTargets   combatgroup.cpp:3883
namespace f4m_141030c90 {
// src: PDB 1.10.155
struct BGSWorldLocation {
    NiPoint3 Point;     // 0x00
    void* pSpace;       // 0x10
};

// src: PDB 1.10.155
struct AITimeStamp {
    float fTimeStamp;
};

// src: PDB 1.10.155
struct BSPointerHandle {
    uint32_t iBits;
};

// src: PDB 1.10.155
struct DetectionLevels {
    int16_t sVisualLevel;
    int16_t sSoundLevel;
};

// src: PDB 1.10.155
struct HandleRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;             // 0x08
};

// src: PDB 1.10.155
struct Actor {
    char pad00[0x20];
    HandleRefObject handleRef;          // 0x20
};

// src: PDB 1.10.155
struct CombatActor {
    BSPointerHandle hActor;             // 0x00
    float fWeightedDPS;                 // 0x04
    float fCombatStrength;              // 0x08
    int Flags;                          // 0x0c
};

// src: PDB 1.10.155
struct CombatTarget : CombatActor {
    DetectionLevels DetectionLevel;             // 0x10
    float fStealthPoints;                       // 0x14
    BGSWorldLocation LastKnownLocation;         // 0x18
    BGSWorldLocation LastDetectedLocation;      // 0x30
    BGSWorldLocation LastSeenLocation;          // 0x48
    BGSWorldLocation LastVisibleLocation;       // 0x60
    BGSWorldLocation LastAttackLocation;        // 0x78
    BGSWorldLocation LastDetectedEventLocation; // 0x90
    AITimeStamp fLastSeenTimeStamp;             // 0xa8
    AITimeStamp fLastDetectedTimeStamp;         // 0xac
    AITimeStamp fLastKnownTimeStamp;            // 0xb0
    AITimeStamp fLastAttackTimeStamp;           // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;    // 0xb8
    AITimeStamp fSuspectedTimeStamp;            // 0xbc
    AITimeStamp fLostTimeStamp;                 // 0xc0
    BSPointerHandle hDetectingMember;           // 0xc4
    uint16_t usAttackerCount;                   // 0xc8
};

// src: PDB 1.10.155
struct NiPointerActor {
    Actor* m_pObject;                   // 0x00
};

// src: PDB 1.10.155
struct CombatHandlePtr {
    NiPointerActor spObject;            // 0x00
    Actor* pObject;                     // 0x08
};

// The element array of a combat group (BSTArray, data and count).  src: PDB 1.10.155
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Only the two leading members and the target array are read here.  src: PDB 1.10.155
class CombatGroup {
public:
    uint32_t uiGroupID;                 // 0x00
    uint32_t uiGroupNum;                // 0x04
    CombatTargetArray TargetArray;      // 0x08

private:
    void UpdateTargets();
};

// src: PDB 1.10.155 (pPlayer.m_pObject and CombatDialogueManager's singleton instance pointer)
struct CombatDialogueManager;
extern Actor* pPlayer_f;
extern CombatDialogueManager* DAT_145a5c978;

void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* apHandle, NiPointerActor* apOut);
BGSWorldLocation* TESObjectREFR_GetWorldLocation(Actor* apRef, BGSWorldLocation* apLocation);
void CombatDialogueManager_StartDialogue(CombatDialogueManager* apManager, Actor* apSpeaker, Actor* apTarget, int aiPriority,
                   int aiDialogueTopic, bool abUnknown, float afDuration);
Actor* CombatGroup_FindClosestMemberToLocation(CombatGroup* apGroup, const BGSWorldLocation* apLocation, Actor* apSkip, float afMaxDistance);
void CombatGroup_RemoveTarget(CombatGroup* apGroup, uint32_t aiIndex);
bool CombatGroup_CheckRemoveCombatTarget(CombatGroup* apGroup, const CombatTarget* apTarget);

// src: PC_PDB_2019 0x141030c90
void CombatGroup::UpdateTargets()
{
    uint32_t iSize = TargetArray.size;
    for (uint32_t i = 0; i < iSize; ++i) {
        CombatTarget* target = static_cast<CombatTarget*>(TargetArray.data) + i;
        if (CombatGroup_CheckRemoveCombatTarget(this, target)) {
            if (iSize == 1) {
                CombatHandlePtr sptarget;
                BGSWorldLocation result;
                BGSWorldLocation targetLocation;
                sptarget.spObject.m_pObject = nullptr;
                uint32_t handle = target->hActor.iBits;
                BSPointerHandleManagerInterface_GetSmartPointer(&handle, &sptarget.spObject);
                Actor* member = sptarget.spObject.m_pObject;
                sptarget.pObject = member;

                Actor* closest;
                if ((member != nullptr
                     && (closest = CombatGroup_FindClosestMemberToLocation(this, TESObjectREFR_GetWorldLocation(member, &result), nullptr, 1000000.0f)) != nullptr)
                    || (closest = CombatGroup_FindClosestMemberToLocation(this, TESObjectREFR_GetWorldLocation(pPlayer_f, &targetLocation), nullptr,
                                                1000000.0f)) != nullptr) {
                    // A target detected or attacked at least once gets the engaged dialogue topic.
                    int nEngaged = -FLT_MAX != target->fLastDetectedTimeStamp.fTimeStamp
                                || -FLT_MAX != target->fLastAttackTimeStamp.fTimeStamp;
                    char bEngaged = nEngaged;
                    int aiDialogueTopic = bEngaged ? 72 : 68;
                    CombatDialogueManager_StartDialogue(DAT_145a5c978, closest, member, 5, aiDialogueTopic, true, -1.0f);
                }
                if (member != nullptr) {
                    HandleRefObject* ref = &member->handleRef;
                    long newRefCount = _InterlockedDecrement(&ref->refCount);
                    if ((newRefCount & 0x3ff) == 0)
                        ref->DeleteThis();
                }
            }
            CombatGroup_RemoveTarget(this, i--);
            --iSize;
        }
    }
}
}   // namespace f4m_141030c90

// @f4 0x141031050
// CombatGroup::UpdateStealthPoints   combatgroup.cpp:3938
namespace f4m_141031060 {
class BGSWorldLocation {
public:
  float pos[3];
  void *world;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    long remaining = _InterlockedDecrement(&references);
    if ((remaining & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  BGSWorldLocation GetWorldLocation() const throw();
  char form[0x20];
  BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {};
struct SingleActor {
  Actor *ptr;
};
struct ActorHandle {
  unsigned id;
  ActorHandle &operator=(const ActorHandle &rhs) {
    id = rhs.id;
    return *this;
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle &, Actor *&) throw();
struct CombatActorPtr {
  Actor *actor;
  explicit CombatActorPtr(Actor *value) : actor(value) {}
  ~CombatActorPtr() {
    if (actor)
      actor->handleRef.release();
  }
};
struct ResolvedActor {
  Actor *reference;
  Actor *actor;
  ResolvedActor(ActorHandle h) : reference(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(h, reference);
    actor = reference;
  }
};
class DetectionLevels {
public:
  short sVisualLevel, sSoundLevel;
  static short MaxLevel(short a, short b) { return a > b ? a : b; }
  short Highest() const { return MaxLevel(sVisualLevel, sSoundLevel); }
  DetectionLevels &operator=(const DetectionLevels &rhs) {
    sVisualLevel = rhs.sVisualLevel;
    sSoundLevel = rhs.sSoundLevel;
    return *this;
  }
  DetectionLevels(short level = -1000)
      : sVisualLevel(level), sSoundLevel(level) {}
};
struct CombatFlags {
  unsigned bits;
  bool has(unsigned bit) const { return (bits >> bit) & 1; }
  void clear(unsigned f) { bits &= ~f; }
  void set(unsigned f) { bits |= f; }
};
struct CombatActor {
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  CombatFlags Flags;
  void setFlag(unsigned flag, bool on) {
    if (on)
      Flags.set(flag);
    else
      Flags.clear(flag);
  }
};

class CombatTarget : public CombatActor {
public:
  DetectionLevels DetectionLevel;
  float fStealthPoints;
  BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation,
      LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
  float fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp,
      fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp,
      fLostTimeStamp;
  ActorHandle hDetectingMember;
  unsigned short usAttackerCount;
};
template <class T> struct CombatArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
extern float AITimer_fTimer;
struct AITimer {
  float start, duration;
  float Elapsed() const { return AITimer_fTimer - start; }
  bool IsExpired() const { return Elapsed() >= duration; }
  bool IsSet() const { return duration > -FLT_MAX; }
};
class CombatGroup {
  unsigned uiGroupID, uiGroupNum;
  CombatArray<CombatTarget> TargetArray;
  char membersAndTimers[80];
  AITimer StealthPointUpdateTimer;
  char searchState[104];
  CombatArray<class CombatSearchLocation> SearchLocations;

public:
  Actor *FindClosestMemberToLocation(const BGSWorldLocation &, Actor *,
                                     float) const throw();
private:
  void UpdateStealthPoints();
};
extern float AITimer_fTimer;
extern float AiFormulas_CalculateDetectionDistanceAttenuation(Actor *, Actor *) throw();
extern __declspec(noalias) unsigned Find_f(void *, unsigned &, unsigned,
                              CombatTarget ***) throw();
template <class T> static inline T Max(T a, T b) { return a > b ? a : b; }
template <class T> static inline T Min(T a, T b) { return a < b ? a : b; }
extern SettingT<GameSettingCollection> fCombatStealthPointMax;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenAttackedDelayTime;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenDetectedEventDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenSearchLocationDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult;
extern SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenMin;
extern SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold;
extern SettingT<GameSettingCollection>
    fCombatStealthPointLOSSoundValueThreshold;
// src: PC_PDB_2019 0x141031060
void CombatGroup::UpdateStealthPoints() {
  if (!StealthPointUpdateTimer.IsExpired())
    return;
  float elapsed = StealthPointUpdateTimer.IsSet()
                      ? StealthPointUpdateTimer.Elapsed()
                      : 0.1f;
  unsigned count = TargetArray.size;
  for (unsigned i = 0; i < count; ++i) {
    CombatTarget *pcombatTarget = &TargetArray[i];
    if (pcombatTarget->DetectionLevel.Highest() >= 0 &&
        pcombatTarget->fStealthPoints > 0) {
      const short visual = pcombatTarget->DetectionLevel.sVisualLevel;
      float floor =
          visual > 0 || (pcombatTarget->Flags.has(19) &&
                         pcombatTarget->DetectionLevel.sSoundLevel >=
                             fCombatStealthPointLOSSoundValueThreshold.uValue.f)
              ? 0.0f
              : fCombatStealthPointSoundThreshold.uValue.f;
      float drain = Max(visual * fCombatStealthPointDrainVisualMult.uValue.f,
                        pcombatTarget->DetectionLevel.sSoundLevel *
                            fCombatStealthPointDrainSoundMult.uValue.f);
      floor = Min(floor, pcombatTarget->fStealthPoints);
      pcombatTarget->fStealthPoints =
          Max(pcombatTarget->fStealthPoints - drain * elapsed, floor);
    } else if (pcombatTarget->Flags.has(17) &&
               pcombatTarget->fStealthPoints <
                   fCombatStealthPointMax.uValue.f) {
      CombatActorPtr sptarget(ResolvedActor(pcombatTarget->hActor).actor);
      Actor *targetActor = sptarget.actor;
      Actor *member = targetActor
                          ? FindClosestMemberToLocation(
                                targetActor->GetWorldLocation(), 0, 1000000.0f)
                          : 0;
      float attenuation = member ? AiFormulas_CalculateDetectionDistanceAttenuation(targetActor, member) : 0.0f;
      CombatTarget &target = *pcombatTarget;
      const float detected = target.fLastDetectedTimeStamp;
      float factor = detected != -FLT_MAX
                         ? fCombatStealthPointRegenLostMult.uValue.f
                     : target.fLastAttackTimeStamp != -FLT_MAX
                         ? fCombatStealthPointRegenHostileMult.uValue.f
                         : fCombatStealthPointRegenAlertMult.uValue.f;
      float rate = Max((1.0f - attenuation) * factor,
                       fCombatStealthPointRegenMin.uValue.f);
      float maximum = fCombatStealthPointMax.uValue.f;
      float current = target.fStealthPoints;
      float deficit = maximum - current;
      float regenTime = maximum / rate;
      unsigned index = 0;
      CombatTarget **targetLocation = &pcombatTarget;
      bool searching =
          Find_f(&SearchLocations, index, 0, &targetLocation) != ~0u;
      float delay = detected != -FLT_MAX
                        ? fCombatStealthPointRegenLostDelayTime.uValue.f
                        : fCombatStealthPointRegenAlertDelayTime.uValue.f;
      float known = delay - Min(AITimer_fTimer - target.fLostTimeStamp,
                                AITimer_fTimer - target.fLastKnownTimeStamp);
      float attack = fCombatStealthPointRegenAttackedDelayTime.uValue.f -
                     (AITimer_fTimer - target.fLastAttackTimeStamp);
      float event = fCombatStealthPointRegenDetectedEventDelayTime.uValue.f -
                    (AITimer_fTimer - target.fLastDetectedEventTimeStamp);
      if (!(known > attack && known > event))
        delay = event > attack
                    ? fCombatStealthPointRegenDetectedEventDelayTime.uValue.f
                    : fCombatStealthPointRegenAttackedDelayTime.uValue.f;
      float age = delay - Max(Max(known, attack), event);
      float totalDelay =
          (searching ? fCombatStealthPointRegenSearchLocationDelayTime.uValue.f
                     : 0.0f) +
          delay;
      if (age < totalDelay + regenTime) {
        float b = (totalDelay - age) * rate + deficit;
        rate =
            Max((sqrtf(4.0f * age * rate * deficit + b * b) - b) / (age * 2.0f),
                0.0f);
      }
      target.fStealthPoints = Min(current + rate * elapsed, maximum);
    }
  }
  StealthPointUpdateTimer.start = AITimer_fTimer;
  StealthPointUpdateTimer.duration = 0.1f;
}
}   // namespace f4m_141031060

// @f4 0x1410334b0
// ArrayPartitionRecursive<BSTTuple<float,BGSWorldLocation>,TupleUtils::FirstObjectSortingFunctor<float,BGSWorldLocation>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1410334c0 {
class ScrapHeap;
class TESForm;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, BGSWorldLocation> LocationEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> LocationOrder;

template <>
// src: PC_PDB_2019 0x1410334c0
unsigned ArrayPartitionRecursive(BSTArray<LocationEntry, BSScrapArrayAllocator>& arArray,
                                 const LocationOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const LocationEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(LocationEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1410334c0

// @f4 0x141033690
// CombatUtilities::CalculateDistance<Actor *,NiPoint3>   combatutilities.h:139
namespace f4m_1410336a0 {
class SquaredLengthSource;

// src: reasoned layout from this function: the owner (the source first)
struct SquaredLengthOwner {
    SquaredLengthSource* source;   // 00
};

float CombatUtilities_CalculateDistanceSquared(SquaredLengthSource* source);   // a squared length

// src: the function's name is not known. Returns the square root of CombatUtilities_CalculateDistanceSquared for the owner's source.
float CombatUtilities_CalculateDistance(SquaredLengthOwner* owner)
{
    return sqrtf(CombatUtilities_CalculateDistanceSquared(owner->source));
}
}   // namespace f4m_1410336a0

// @f4 0x141034940
// Find<CombatSearchLocation,<lambda_9bc4a40ed05a0dbc34cb7b94248a7f3b>,BSTArrayHeapAllocator,int>   bstarrayalg.h:197
namespace f4m_141034950 {
extern const float DAT_142c48d68;
extern float AITimer_fTimer;
extern SettingT<GameSettingCollection>* DAT_1437b83e8[16];
extern SettingT<GameSettingCollection>* DAT_1437b8408[4];

struct CombatSearchLocation
{
    uint8_t pad00[0x18];
    uint32_t actorHandle;
    int32_t typeIndex;
    AITimeStamp timestamp;
    uint8_t pad24[0x04];
    uint8_t flags;
    uint8_t pad29[0x07];
};

struct CombatTargetHandle
{
    uint32_t handle;
};

static inline int GetLocationPriority(float afScore)
{
    for (int i = 3; i > 0; --i)
    {
        if (afScore >= DAT_1437b8408[i]->uValue.f)
            return i;
    }
    return 0;
}

struct CombatSearchLocationFunctor
{
    CombatTargetHandle** ppTarget;

    bool operator()(const CombatSearchLocation& arLocation, const int&) const
    {
        if (arLocation.actorHandle != (*ppTarget)->handle)
            return false;

        float fScore = DAT_1437b83e8[arLocation.typeIndex]->uValue.f;
        if (GetLocationPriority(fScore) >= 2 && (arLocation.flags & 1) == 0)
        {
            float fTimestamp = arLocation.timestamp.fTimeStamp;
            float fRemaining = 0.0f;
            if (fTimestamp > -FLT_MAX && fTimestamp < DAT_142c48d68)
                fRemaining = fScore - (AITimer_fTimer - fTimestamp);
            if (fRemaining > 0.0f)
                return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 0x141034950
unsigned int Find_f(const BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>& arArray,
                           const int& arValue,
                           unsigned int aiStartIndex,
                           const CombatSearchLocationFunctor& arFunctor)
{
    unsigned int uiResult = 0xffffffffu;
    for (unsigned int i = aiStartIndex; i < arArray.BSTArrayBase::size && uiResult == 0xffffffffu; ++i)
    {
        const CombatSearchLocation* pData = static_cast<const CombatSearchLocation*>(arArray.BSTArrayHeapAllocator::data);
        if (arFunctor(pData[i], arValue))
            uiResult = i;
    }
    return uiResult;
}
}   // namespace f4m_141034950
