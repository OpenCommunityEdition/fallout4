#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include <new>

// @f4 0x14113ac80
// CombatBehaviorFleeToAlly::Enter   combatbehaviorflee.cpp:232
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14113ac90 {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class BGSWorldLocation
{
public:
	NiPoint3 kLocation;
	void* pWorldSpace;
};

class TESObjectREFR : public TESForm
{
public:
	BGSWorldLocation GetWorldLocation() const;
};
class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool Actor_DoesSwim() const;   // a flag of the actor's race/process data (unbound in the map)
	float GetRadius() const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	__forceinline NiPointer& operator=(T* apObject)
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
	NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};


struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }
	CombatController* GetCombatController() const { return pTree->pController; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class RefCounted : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern float AITimer_fTimer;

class AITimer
{
public:
	bool IsExpired() const { return AITimer_fTimer - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

class CombatObject : public RefCounted
{
public:
	__forceinline void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
};

class CombatCoverLocation : public RefCounted
{
};

class CombatCoverSearch : public RefCounted
{
};

class CombatCoverSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatCoverLocation>& arspLocation);
};

class CombatPathController : public CombatObject
{
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
	CombatEnterCoverPathController(CombatCoverLocation* apLocation, float af1, float af2, float af3, float af4);

	uint8_t pad10[0x40 - 0x10];
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT() { kFlags = 0; }
	CombatFlagsT(T aValue) : kFlags(aValue) {}

	struct Value
	{
		Value() {}
		Value(T aValue) : iValue(aValue) {}
		Value& operator=(T aValue) { iValue = aValue; return *this; }
		T iValue;
	};
	Value kFlags;
};

class CombatAimController : public CombatObject
{
public:
	enum PRIORITY
	{
		PRIORITY_5 = 5
	};

	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf10();
	virtual void vf11();
	virtual void vf12();
	virtual void vf13();

	bool QFlag(uint32_t n) const { return (uiFlags >> n) & 1; }
	bool IsNotFlag1() const { return !((uiFlags >> 1) & 1); }

	uint8_t pad10[0x34 - 0x10];
	uint32_t uiFlags;
	AITimer Timer;
};

class CombatDisableAimController : public CombatAimController
{
public:
	CombatDisableAimController(CombatController* apController, PRIORITY aePriority, CombatFlagsT<int> aFlags);

};

class CombatPathingRequestStandIn
{
public:
	void SetFlag2(bool abSet) { if (abSet) ucFlagsDC |= 2; else ucFlagsDC &= ~2; }

	uint8_t pad00[0xba];
	uint16_t usFlagsBA;
	uint8_t padbc[0xdc - 0xbc];
	uint8_t ucFlagsDC;
};

class CombatPath : public CombatObject
{
public:
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void Update();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf0a();
	virtual void vf0b();
	virtual void vf0c();
	virtual void vf0d();
	virtual void vf0e();
	virtual void vf0f();
	virtual void vf10();
	virtual CombatPathingRequestStandIn* GetRequest();   // slot 17 (+0x88)

	enum SPEED
	{
		SPEED_5 = 5
	};
	static float CalculateSpeed(Actor* apActor, SPEED aeSpeed);
	void AddPathController(CombatPathController* apController);
	bool IsDone() const { return eState == 5 || eState == 6; }
	bool IsFailed() const { return eState == 6; }

	uint32_t unk10;
	uint32_t eState;
	uint32_t eLastState;
};

class CombatBehaviorFleeBase
{
public:
	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
};

class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiThreadID;
	volatile uint32_t uiLockCount;
};

class BSAutoReadLock
{
public:
	BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
	~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

	BSReadWriteLock* pLock;
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
	K key;
	V value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class E, unsigned int N>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class S, class H, class A>
struct BSTScatterTableTraits
{
};

template <class TRAITS>
class BSTScatterTableBase
{
public:
	// ForEachImpl<VisitReferenceHandle_141141eb0> (0x141141eb0); the map's decorated name for it is malformed
	// (two '@' short, no compiler can emit it), so the call binds by its address placeholder.
	void BSTScatterTableBase_ForEachImpl(const struct VisitReferenceHandle_141141eb0& arFunctor) const;

	uint8_t pad00[0x30];
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, ObjectRefHandle, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, ObjectRefHandle, BSTScatterTableDefaultKVStorage>, 8> > > ReferenceHandleTable;

// The singleton at pLoadedReferenceCollection holds a read-write lock and a table of reference handles at +0xe0 (stand-in layout).
class ReferenceHandleRegistry
{
public:
	struct LockedTable
	{
		BSReadWriteLock kLock;
		uint8_t pad08[0x10 - 0x08];
		ReferenceHandleTable kTable;
	};

	uint8_t pad00[0xe0];
	LockedTable kReferences;
};

extern ReferenceHandleRegistry* pLoadedReferenceCollection;

template <class T1, class T2>
struct BSTTuple
{
	T1 first;
	T2 second;
};

class BSScrapArrayAllocatorInit : public BSScrapArrayAllocator
{
public:
	BSScrapArrayAllocatorInit()
	{
		heap = 0;
		data = 0;
		capacity = 0;
	}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocatorInit>
{
};

class CombatBehaviorContextFlee
{
public:
	static void AddFleeAvoidNodes(CombatPath* apPath, float afCost);
};

class CombatPathUtilities
{
public:
	static CombatPath* CreatePath(Actor* apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> >& arLocations, CombatFlagsT<__int64> aFlags);
};

class CombatPathSpeed
{
};

// The reference visitor's captures (stand-in for the game's lambda).
struct FleeToAllyVisitor
{
	ActorSmartPtr<Actor>* pAttacker;
	ActorSmartPtr<Actor>* pTarget;
	BGSWorldLocation* pAttackerLocation;
	BGSWorldLocation* pTargetLocation;
	float* pRadius;
	float* pSpeed;
	BSScrapArray<BSTTuple<BGSWorldLocation, float> >* pLocations;
};

struct VisitReferenceHandle_141141eb0
{
	const FleeToAllyVisitor* pVisitor;
};

extern const float DAT_142c48d68;

class CombatBehaviorFleeToAlly : public CombatBehaviorFleeBase
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x14113ac90
void CombatBehaviorFleeToAlly::Enter()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
	if (sptarget.pPointer)
	{
		BGSWorldLocation attackerLocation = spattacker.pPointer->GetWorldLocation();
		BGSWorldLocation targetLocation = sptarget.pPointer->GetWorldLocation();
		float fSpeed = CombatPath::CalculateSpeed(spattacker.pPointer, CombatPath::SPEED_5);
		BSScrapArray<BSTTuple<BGSWorldLocation, float> > allyLocations;
		float fRadius = spattacker.pPointer->GetRadius();
		FleeToAllyVisitor kVisitor = { &spattacker, &sptarget, &attackerLocation, &targetLocation, &fRadius, &fSpeed, &allyLocations };
		{
			ReferenceHandleRegistry::LockedTable& kReferences = pLoadedReferenceCollection->kReferences;
			BSAutoReadLock kLock(&kReferences.kLock);
			VisitReferenceHandle_141141eb0 kVisit = { &kVisitor };
			kReferences.kTable.BSTScatterTableBase_ForEachImpl(kVisit);
		}
		if (allyLocations.size)
		{
			spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, allyLocations, CombatFlagsT<__int64>(7));
			spPath->GetRequest()->SetFlag2(spattacker.pPointer->Actor_DoesSwim());
			CombatBehaviorContextFlee::AddFleeAvoidNodes(spPath, DAT_142c48d68);
			spPath->vf07();
			spAimController = new CombatDisableAimController(CombatBehaviorController_pCurrentThread->GetCombatController(), CombatAimController::PRIORITY_5, CombatFlagsT<int>());
			if (spAimController->Timer.IsExpired() && spAimController->IsNotFlag1())
				spAimController->vf13();
		}
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_14113ac90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14113b820
// CombatBehaviorFleeToCover::Enter   combatbehaviorflee.cpp:406
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14113b830 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

extern SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin;
extern SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax;
extern SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius;
extern SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax;

struct EngineHeap {
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}
};

class NiRefObject : public EngineHeap {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0)
            DeleteThis();
    }

    long m_uiRefCount;                  // 0x08

    static unsigned int ms_uiObjects;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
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

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if ((c & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class Actor {
public:
    bool Actor_DoesSwim();

    char m_unk00[0x20];
    BSHandleRefObject m_handleRef;      // 0x20
    char m_unk30[0x2d0 - 0x30];
    bool IsPlayerTeammate() const { return (uiBoolBits >> 26) & 1; }

    unsigned int uiBoolBits;            // 0x2d0
};

template <>
class NiPointer<Actor> {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->m_handleRef.DecRefCount();
    }
    Actor* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspOut);
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject)
    {
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    char m_unk00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 0x68
    char m_unk6C[0x178 - 0x6c];
    Actor* pCachedAttacker;             // 0x178
};

struct CombatBehaviorTreeData {
    char m_unk00[0x68];
    CombatController* pController;      // 0x68
};

struct CombatBehaviorThreadData {
    char m_unk00[0x158];
    CombatBehaviorTreeData* pTreeData;  // 0x158
};

extern "C" __declspec(thread) CombatBehaviorThreadData* CombatBehaviorController_pCurrentThread;

inline CombatController* GetCurrentCombatController() { return CombatBehaviorController_pCurrentThread->pTreeData->pController; }

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};

template <class T>
__forceinline CombatFlagsT<T> MakeFlags(T aFlags)
{
    CombatFlagsT<T> k(aFlags);
    CombatFlagsT<T>* ap[1] = { &k };
    ap[0]->Flags = aFlags;
    return k;
}

class CombatRange {
public:
    CombatRange(float afMin, float afMax) : fMin(afMin), fMax(afMax) {}
    float fMin;
    float fMax;
};

class CombatCoverSearchData {
public:
    CombatCoverSearchData(CombatController* apController, CombatFlagsT<int> aFlags, const CombatRange& arRange,
                          const CombatRange& arDistanceRange);
    ~CombatCoverSearchData();

    char m_unk00[0x78];
};

class CombatPathingSearchArea;

class CombatCoverSearch : public NiRefObject {
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);
    void SetSearchArea(CombatPathingSearchArea* apArea);

    char m_unk10[0x178 - 0x10];
};

class CombatCoverSearchResult : public NiRefObject {
public:
    CombatCoverSearchResult(CombatCoverSearch* apSearch);

    char m_unk10[0x20 - 0x10];
};

extern "C" unsigned char CombatMathUtilities_ShapeT_uiShapeType;

namespace CombatMathUtilities {
struct Sphere {
    Sphere(const float* apCenter, float afRadius) : usFlags(0), ucType(CombatMathUtilities_ShapeT_uiShapeType), bInverted(false)
    {
        fCenter[0] = apCenter[0];
        fCenter[1] = apCenter[1];
        fCenter[2] = apCenter[2];
        fRadius = afRadius;
    }

    unsigned short usFlags;
    unsigned char ucType;
    bool bInverted;
    float fCenter[3];
    float fRadius;
};

class GenericShape {
public:
    GenericShape(const Sphere& arSphere) { memcpy_s(Data, sizeof(Data), &arSphere, sizeof(arSphere)); }
    char Data[0xa0];
};
} // namespace CombatMathUtilities

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0), bLocal(1) {}
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    void ConstructItems(unsigned int auiIndex, unsigned int auiCount, U aItem);

    void push_back(const T& arItem)
    {
        unsigned int index =
            AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->uiCapacity, sizeof(T));
        if (index != 0xffffffff)
            ConstructItems<const T&>(index, 1, arItem);
    }
};

class CombatObject : public NiRefObject {
public:
};

struct CombatPathingSearchAreaShapes {
    BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > Shapes;   // 0x10
};

class CombatPathingSearchArea : public CombatObject, public CombatPathingSearchAreaShapes {
public:
    __forceinline CombatPathingSearchArea(const CombatMathUtilities::GenericShape& arShape) { Shapes.push_back(arShape); }
    virtual ~CombatPathingSearchArea();
};

struct PathingRequestData {
    char m_unk00[0xdc];
    unsigned char ucFlags;              // 0xdc

    void SetAllowWalk(bool abWalk)
    {
        if (abWalk)
            ucFlags |= 2;
        else
            ucFlags &= ~2;
    }
};

class CombatPath : public NiRefObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Start();                       // 0x30
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual PathingRequestData* GetRequestData();   // 0x88

    void CombatPath_SetSearchRadius(float afDistance);
    void CombatPath_SetSearchDistance(float afDistance);
};

class CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyFindCover(CombatCoverSearch* apSearch) : pUnk00(0), spCoverSearch(apSearch) {}

    void* pUnk00;
    NiPointer<CombatCoverSearch> spCoverSearch;
};

class CombatPathUtilities {
public:
    template <class T>
    static CombatPath* CreateGenericPath(Actor* apActor, const T& arGoal, CombatFlagsT<__int64> aFlags);
};

class CombatBehaviorContextFlee {
public:
    static void AddFleeAvoidNodes(CombatPath* apPath, float afDistance);
};

extern "C" char* pPlayer;
extern "C" unsigned char CombatMathUtilities_ShapeT_uiShapeType;

class CombatBehaviorFleeBase {
public:
    NiPointer<CombatPath> spCombatPath;     // 0x00
    char m_unk08[8];
};

class CombatCoverLocation : public NiRefObject {
};

class CombatBehaviorFleeToCover : public CombatBehaviorFleeBase {
public:
    void Enter();

    NiPointer<CombatCoverLocation> spCoverLocation;             // 0x10
    NiPointer<CombatCoverSearch> spCoverSearch;                 // 0x18
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;     // 0x20
};

__forceinline CombatController* StoreFlagAfterCtrl(CombatController* pCtrl)
{
    CombatFlagsT<int> k(0x102);
    CombatFlagsT<int>* ap[1] = { &k };
    ap[0]->Flags = 0x102;
    return pCtrl;
}
// src: PC_PDB_2019 0x14113b830
void CombatBehaviorFleeToCover::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCurrentCombatController()->GetAttacker());

    spCoverSearch = new CombatCoverSearch(CombatCoverSearchData(
        StoreFlagAfterCtrl(GetCurrentCombatController()), CombatFlagsT<int>(0x102),
        CombatRange(fCombatFleeCoverDistanceMax.uValue.f, FLT_MAX),
        CombatRange(fCombatFleeCoverDistanceMin.uValue.f, FLT_MAX)));
    spCoverSearchResult = new CombatCoverSearchResult(spCoverSearch);

    CombatPathingGoalPolicyFindCover findCoverGoal(spCoverSearch);
    if (spattacker.pObject->IsPlayerTeammate()) {
        spCoverSearch->SetSearchArea(new CombatPathingSearchArea(CombatMathUtilities::GenericShape(
            CombatMathUtilities::Sphere(reinterpret_cast<const float*>(pPlayer + 0xd0),
                                        fCombatHidePlayerTeammateDistanceMax.uValue.f))));
    }

    spCombatPath = CombatPathUtilities::CreateGenericPath(spattacker.pObject, findCoverGoal, CombatFlagsT<__int64>(7));
    spCombatPath->CombatPath_SetSearchRadius(fCombatFleeCoverSearchRadius.uValue.f);
    spCombatPath->CombatPath_SetSearchDistance(fCombatFleeCoverSearchDistance.uValue.f);
    CombatPath* ppath = spCombatPath;
    ppath->GetRequestData()->SetAllowWalk(spattacker.pObject->Actor_DoesSwim());
    CombatBehaviorContextFlee::AddFleeAvoidNodes(spCombatPath, FLT_MAX);
    spCombatPath->Start();
}
}   // namespace f4m_14113b830
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
