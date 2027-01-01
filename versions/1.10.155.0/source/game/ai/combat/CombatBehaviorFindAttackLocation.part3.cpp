#include "f4_common.h"
#include <math.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <stddef.h>
#include <new>
#include "BSTArray.h"
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1411081e0
// CombatPathingGoalPolicyFindAttackLocation::GetHeuristic   combatbehaviorfindattacklocation.cpp:308
namespace f4m_1411081f0 {
struct Cls_1411081f0 {
    uint8_t unk00[0x18];
    float unk18;
    float unk1c;
    float unk20;
    uint8_t unk24[0xc];
    float unk30;
    float unk34;
};

struct Cls_1411081f0_b {
    uint8_t unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
};

extern "C" float CombatPathingGoalPolicyFindAttackLocation_GetHeuristic(const Cls_1411081f0* self, const Cls_1411081f0_b* other)
{
    float dx = other->unk10 - self->unk18;
    float dy = other->unk14 - self->unk1c;
    float dz = other->unk18 - self->unk20;
    float distSq = dy * dy + dx * dx + dz * dz;
    float inner = self->unk30;
    if (distSq < inner * inner) {
        return inner - sqrtf(distSq);
    }
    float outer = self->unk34;
    if (distSq > outer * outer) {
        return sqrtf(distSq) - outer;
    }
    return 0.0f;
}
}   // namespace f4m_1411081f0

// @f4 0x141109610
// CombatBehaviorFindHoldPositionAttackLocation::Enter   combatbehaviorfindattacklocation.cpp:594
namespace f4m_141109620 {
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

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	const NiPoint3& GetPosition() const { return data.location; }
	float GetRadius() const throw();

	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	void Release() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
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

class TESForm;

class BGSWorldLocation
{
public:
	NiPoint3 kLocation;
	TESForm* pSpace;
};

class CombatInventory
{
public:
	uint8_t pad00[0x1b0];
	float fMaxRange1b0;
	uint8_t pad1b4[0x1dc - 0x1b4];
	float fRange1dc;
};

class CombatObjectBase
{
public:
	static uint32_t GenerateClassType(const char* apName) throw();
};

extern uint32_t DAT_145a5cce0;
extern uint32_t DAT_145a5cce4;

class CombatArea
{
public:
	virtual ~CombatArea();
	virtual void vf01();
	virtual uint32_t GetClassType() const;   // +0x10
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual BGSWorldLocation GetWorldLocation() const;   // +0x48
};

class CombatAreaHoldPosition : public CombatArea
{
public:
	static uint32_t GetStaticClassType()
	{
		if (!(DAT_145a5cce4 & 1))
		{
			DAT_145a5cce4 |= 1;
			DAT_145a5cce0 = CombatObjectBase::GenerateClassType("CombatAreaHoldPosition");
		}
		return DAT_145a5cce0;
	}
};

class ActorStance
{
public:
	ActorStance(uint8_t aucStance, bool abFlag, bool abMirrored) : ucStance(aucStance), bFlag(abFlag), bMirrored(abMirrored) {}

	uint8_t ucStance;
	bool bFlag;
	bool bMirrored;
};

class CombatCoverSearchStandIn
{
public:
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual bool vf07(const ActorStance& arStance, const NiPoint3& arLocation);   // +0x38
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0xb0 - 0x70];
	CombatCoverSearchStandIn* pCoverSearch;
	uint8_t padb8[0xf8 - 0xb8];
	CombatArea* pCombatArea;
	uint8_t pad100[0x178 - 0x100];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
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
	void SetFailed(bool abFailed) throw();
	void Ascend() throw();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;
extern const float DAT_142c4b7a8;
extern const float CombatPath_DEFAULT_RADIUS;
extern const float DAT_143722910;

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint) throw();
};

class CombatPositionMap
{
public:
	bool CheckLOF(Actor* apActor, const NiPoint3& arLocation) const throw();
};
extern CombatPositionMap* DAT_145a5cd58;

class CombatThreatMap
{
public:
	bool CheckLocationForThreats(BSPointerHandle<Actor> ahActor, const NiPoint3& arLocation, float afRadius, float afTime) const throw();
};
extern CombatThreatMap* DAT_1458d3478;

class AITimer
{
public:
	void Start(float afInterval) { fStart = AITimer_fTimer; fEnd = afInterval; }

	float fStart;
	float fEnd;
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

template <class T>
class FlagsWrap
{
public:
	FlagsWrap& operator=(const FlagsWrap& a) { v = a.v; return *this; }
	T v;
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { Flags.v = aFlags; }
	FlagsWrap<T> Flags;
};

class CombatPath
{
public:
	enum SPEED { SPEED_3 = 3 };
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();   // +0x38

	static float CalculateSpeed(Actor* apActor, SPEED aeSpeed) throw();
};

class CombatPathUtilities
{
public:
	static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, CombatFlagsT<__int64> aFlags) throw();
};

// NiPointer<CombatPath>, its assignment unbound in the map (NiPointer_op_assign); stand-in.
class CombatPathPointer
{
public:
	CombatPathPointer& NiPointer_op_assign(CombatPath* apPath) throw();
	CombatPath* operator->() const { return pPath; }
	operator CombatPath*() const { return pPath; }
	CombatPath* pPath;
};

inline float Sqrt(float af) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(af))); }

inline float GetSquaredDistance(const NiPoint3& a, const NiPoint3& b)
{
	float dx = a.x - b.x;
	float dy = a.y - b.y;
	float dz = a.z - b.z;
	return dx * dx + dy * dy + dz * dz;
}

class CombatBehaviorFindHoldPositionAttackLocation
{
public:
	void Enter();

	CombatPathPointer spPath;
	AITimer CheckLOSTimer;
};

bool CombatThreatMap_CheckLocationForThreats(const CombatThreatMap* apMap, const BSPointerHandle<Actor>& ahActor, const NiPoint3& arLocation, float afRadius, float afTime) throw();
// src: PC_PDB_2019 0x141109620
void CombatBehaviorFindHoldPositionAttackLocation::Enter()
{
	CombatController* pController = CombatBehaviorController_pCurrentThread->pTree->pController;
	CombatArea* pArea = pController->pCombatArea;
	CombatCoverSearchStandIn* pSearch = pController->pCoverSearch;
	if (pSearch && pArea && pArea->GetClassType() == CombatAreaHoldPosition::GetStaticClassType())
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
		BGSWorldLocation holdPositionWorldLoc = pArea->GetWorldLocation();
		if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, holdPositionWorldLoc.kLocation) > DAT_142c4b7a8)
		{
			float fRange = Min(pController->pInventory->fMaxRange1b0, pController->pInventory->fRange1dc);
			if (!(GetSquaredDistance(holdPositionWorldLoc.kLocation, sptarget.pPointer->GetPosition()) >= fRange * fRange)
				&& DAT_145a5cd58->CheckLOF(spattacker.pPointer, holdPositionWorldLoc.kLocation))
			{
				float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, holdPositionWorldLoc.kLocation));
				CombatThreatMap* pThreatMap = DAT_1458d3478;
				BSPointerHandle<Actor> h(CombatBehaviorController_pCurrentThread->pTree->pController->hAttacker);
				float fTime = fDistance / CombatPath::CalculateSpeed(spattacker.pPointer, CombatPath::SPEED_3);
				if (!CombatThreatMap_CheckLocationForThreats(pThreatMap, h, holdPositionWorldLoc.kLocation, spattacker.pPointer->GetRadius(), fTime)
					&& pSearch->vf07(ActorStance(0, false, false), holdPositionWorldLoc.kLocation))
				{
					spPath.NiPointer_op_assign(CombatPathUtilities::CreatePath(spattacker.pPointer, holdPositionWorldLoc, CombatPath_DEFAULT_RADIUS, CombatFlagsT<__int64>(3)));
					spPath->vf07();
					CheckLOSTimer.Start(DAT_143722910);
				}
			}
		}
		sptarget.spPointer.Release();
		spattacker.spPointer.Release();
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_141109620

// @f4 0x14110a860
// CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>,NiPoint3>   combatutilities.h:139
namespace f4m_14110a870 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared(void* param);
}

extern "C" float CombatUtilities_CalculateDistance(void* param_rcx)
{
    struct UnkStruct_14110a870 {
        uint64_t unk00;
        void* unk08;
    };

    UnkStruct_14110a870* self = (UnkStruct_14110a870*)param_rcx;
    return sqrtf(CombatUtilities_CalculateDistanceSquared(self->unk08));
}
}   // namespace f4m_14110a870

// @f4 0x141110570
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_141110580 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x18];
    NiPoint3 kTarget;
    uint8_t unk24[0xc];
    float fMinDist;
    float fMaxDist;
    uint8_t unk38[0x60];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        float dx = arNode.kPoint.x - kTarget.x;
        float dy = arNode.kPoint.y - kTarget.y;
        float dz = arNode.kPoint.z - kTarget.z;
        float d2 = dy * dy + dx * dx + dz * dz;
        if (d2 < fMinDist * fMinDist) {
            return fMinDist - sqrtf(d2);
        }
        if (d2 > fMaxDist * fMaxDist) {
            return sqrtf(d2) - fMaxDist;
        }
        return 0.0f;
    }
};

// src: PC_PDB_2019 0x141110580
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMultiplier + apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fTotalCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_141110580

// @f4 0x141110710
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_141110720 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x18];
    NiPoint3 kTarget;
    uint8_t unk24[0xc];
    float fMinDist;
    float fMaxDist;
    uint8_t unk38[0x60];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        float dx = arNode.kPoint.x - kTarget.x;
        float dy = arNode.kPoint.y - kTarget.y;
        float dz = arNode.kPoint.z - kTarget.z;
        float d2 = dy * dy + dx * dx + dz * dz;
        if (d2 < fMinDist * fMinDist) {
            return fMinDist - sqrtf(d2);
        }
        if (d2 > fMaxDist * fMaxDist) {
            return sqrtf(d2) - fMaxDist;
        }
        return 0.0f;
    }
};

// src: PC_PDB_2019 0x141110720
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMultiplier + apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fTotalCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_141110720

// @f4 0x1411108a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411108b0 {
struct NavVec3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct NavSrc { NavObj* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3 pos; };
struct NavState {
    NavObj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CoverGoal {
    uint8_t pad00[0x18];
    float rMin;
    float rMax;
    uint8_t pad20[0x2c];
    NavVec3 center;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_AddNode(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub* p170;
    uint8_t pad178[0x70];
    NavVec3 center;
    uint8_t pad1f4[0xc];
    float rMin;
    float rMax;

    // src: PC_PDB_2019 0x1411108b0
    void* CombatNavmeshSearchT_AddStartNode(const NavSrc* src, float arg3);
};

void* NavSearchNode::CombatNavmeshSearchT_AddStartNode(const NavSrc* src, float arg3) {
    NavSub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, const_cast<NavVec3*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = src->q00;
    uint16_t w = src->w08;
    NavState st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.f20 = 0.0f; st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dx = x - this->center.x;
    float rmin = this->rMin;
    float dy = y - this->center.y;
    float dz = z - this->center.z;
    float d2 = dx * dx + dy * dy + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = this->rMax;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411108b0

// @f4 0x141110a20
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_141110a30 {
struct BSNavmeshVtbl
{
    void* reserved;
    unsigned int (__fastcall *QNavmeshID)(void* self);  // src: PDB 1.10.155
};

struct BSNavmesh
{
    BSNavmeshVtbl* vtable;  // src: PDB 1.10.155
};

struct __declspec(align(8)) BSFastNavmeshTriHandle  // src: PDB 1.10.155
{
    BSNavmesh* pNavMesh;        // +0x00
    unsigned short usTriangle;  // +0x08
    unsigned short pad0A;
    unsigned int pad0C;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle  // src: PDB 1.10.155
{
    NiPoint3 Location;  // +0x10
};

struct CombatFlagsT  // src: PDB 1.10.155
{
    char Flags;
};

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation  // src: PDB 1.10.155
{
    float fDistance;           // +0x20
    unsigned short usUserData; // +0x24
    unsigned char ucGoalIndex; // +0x26
    CombatFlagsT Flags;        // +0x27
};

struct CombatRange  // src: PDB 1.10.155
{
    float fMinRange;
    float fMaxRange;
};

struct CombatPathingSearchArea;  // src: PDB 1.10.155

struct CombatPathingRequest  // src: PDB 1.10.155
{
    char pad0[0xc0];
    float fRadius;  // +0xc0, ActorAttributes.fRadius
    char padC4[0x94];
    CombatPathingSearchArea* m_pObject;  // +0x158, spSearchArea.m_pObject
};

extern "C" bool CombatPathingSearchArea_CheckPreferredLocation(CombatPathingSearchArea* area, const NiPoint3* location, float radius);  // src: PDB 1.10.155 (CombatPathingSearchArea::CheckPreferredLocation)
extern "C" void* AStarSearch_AddNode(void* self, unsigned __int64 key, CombatNavmeshSearchNode* node, float cost, float heuristic);  // src: PDB 1.10.155 (AStarSearch::AddNode)

// AddStartNode of CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>.  // src: PDB 1.10.155
struct CombatNavmeshSearchT  // src: PDB 1.10.155
{
    char pad0[0x120];
    void* pStartAStarNode;  // +0x120
    char pad128[0x48];
    CombatPathingRequest* pPtr;  // +0x170, spRequest.pPtr
    char pad178[0x60];
    BSFastNavmeshTriLocation Goal;  // +0x1d8
    void* spAimController;          // +0x1f8
    CombatRange OptimalRange;       // +0x200

    void* CombatNavmeshSearchT_AddStartNode_2(const BSFastNavmeshTriLocation* arStartNode, float afCost);
};

void* CombatNavmeshSearchT::CombatNavmeshSearchT_AddStartNode_2(const BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* pPtr = this->pPtr;
    CombatPathingSearchArea* pArea = pPtr->m_pObject;
    int preferred = pArea != nullptr && CombatPathingSearchArea_CheckPreferredLocation(pArea, &arStartNode->Location, pPtr->fRadius);

    BSNavmesh* pNavMesh = arStartNode->pNavMesh;
    unsigned short usTriangle = arStartNode->usTriangle;
    NiPoint3 loc = arStartNode->Location;
    float y = loc.y;
    float x = loc.x;
    float z = loc.z;

    CombatNavmeshSearchNode node;
    node.fDistance = 0.0f;
    node.usUserData = 0;
    node.Location.x = x;
    node.Location.y = y;
    node.Location.z = z;
    node.pNavMesh = pNavMesh;
    node.usTriangle = usTriangle;
    node.Flags.Flags = (char)preferred ? 4 : 0;
    BSNavmeshVtbl* vtable = pNavMesh->vtable;
    node.ucGoalIndex = 0;
    unsigned int id = vtable->QNavmeshID(pNavMesh);
    unsigned int key = (id << 16) | usTriangle;

    float fMinRange = this->OptimalRange.fMinRange;
    float distSq = (y - this->Goal.Location.y) * (y - this->Goal.Location.y)
                 + (x - this->Goal.Location.x) * (x - this->Goal.Location.x)
                 + (z - this->Goal.Location.z) * (z - this->Goal.Location.z);
    float heuristic;
    if (distSq < fMinRange * fMinRange)
        heuristic = fMinRange - sqrtf(distSq);
    else
    {
        float fMaxRange = this->OptimalRange.fMaxRange;
        if (distSq > fMaxRange * fMaxRange)
            heuristic = sqrtf(distSq) - fMaxRange;
        else
            heuristic = 0.0f;
    }

    void* result = AStarSearch_AddNode(this, key, &node, afCost, heuristic);
    if (this->pStartAStarNode == nullptr)
        this->pStartAStarNode = result;
    return result;
}
}   // namespace f4m_141110a30

// @f4 0x141111500
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_141111510 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const PathLocation &start, const PathLocation &dest,
                     const PathEdge &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchFindAttackLocation {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[19];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindAttackLocation_GetHeuristic(TunnelSearchFindAttackLocation::GoalPolicy &,
                           const PathLocation &);
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode(TunnelSearchFindAttackLocation *search,
                          SearchNode *source, const PathLocation &dest,
                          const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicyFindAttackLocation_GetHeuristic(search->goal, dest);
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_141111510

// @f4 0x141111890
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_1411118a0 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavmeshSearchFindAttackLocationStandard {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[88];
  struct GoalPolicy {
    void *context[19];
  } goal;

  CostPolicy policy;
};
extern float
CombatPathingGoalPolicyFindAttackLocation_GetHeuristic(NavmeshSearchFindAttackLocationStandard::GoalPolicy &,
              const PathLocation &);
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat navmesh search.
SearchNode *CombatNavmeshSearchT_CreateNode_2(NavmeshSearchFindAttackLocationStandard *search,
                          SearchNode *source, const PathLocation &dest,
                          const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicyFindAttackLocation_GetHeuristic(search->goal, dest);
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_1411118a0

// @f4 0x141113330
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_141113340 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const PathTriangle &t, const NiPoint3 &p,
                          signed char f)
      : surface(t), position(p), distance(0), edge(0), depth(0), flags(f) {}
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
  bool IsTunnel() const { return ((flags >> 6) & 1) != 0; }
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
class CombatNavmeshSearch;
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicyFindAttackLocation {
  char policy[152];
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_2(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
public:
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141113340
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &node = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent =
        node.parent ? node.parent->location.surface : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(node.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 delta = edgeVertexArray[1] - edgeVertexArray[0];
      float lengthSq = delta.dot(delta);
      float projection =
          (node.location.position - edgeVertexArray[0]).dot(delta) /
          (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      NiPoint3 point = edgeVertexArray[0];
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_2(this, apNode, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_141113340

// @f4 0x141114740
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_141114750 {
// src: PC_PDB_2019 0x141114750

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z) {}
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSFastNavmesh {
public:
    virtual ~BSFastNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSFastNavmesh* pNavmesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavmesh(arRhs.pNavmesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavmesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

class AStarSearchBase {
public:
    uint64_t uiBaseState;
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingActorAttributes {
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* pLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    void* pUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatTargetLocationSearch {
    uint64_t aPrefix[13];
    uint32_t eState;
    uint32_t uiGoalLocationIndex;
    uint64_t uiLock;
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};


template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindAttackLocation::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindAttackLocation::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141114750

// @f4 0x1411153f0
// CombatInventory::QAdjustedOptimalMaxRange   combatinventory.h:131
namespace f4m_141115400 {
struct Obj_141115400 {
    uint8_t unk00[0x1b8];
    float unk1b8;
    uint8_t unk1bc[0x20];
    float unk1dc;
};

extern "C" float CombatInventory_QAdjustedOptimalMaxRange(Obj_141115400* self)
{
    float a = self->unk1dc;
    float b = self->unk1b8;
    if (b < a) {
        a = b;
    }
    return a;
}
}   // namespace f4m_141115400

// @f4 0x141116630
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_141116640 {
extern "C" {
int CombatNavmeshSearchT_Search(void* self);
}

struct _141116640_Vec3 {
    float x;
    float y;
    float z;
    _141116640_Vec3& operator+=(const _141116640_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _141116640_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _141116640_Mesh {
    uint8_t pad00[0x10];
    _141116640_Vec3* verts;
    uint8_t pad18[0x10];
    _141116640_Tri* tris;
};

struct _141116640_Item40 {
    _141116640_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _141116640_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _141116640_Item24 {
    _141116640_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _141116640_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_141116640_Array<_141116640_Item40>* arr, uint32_t idx, const _141116640_Item40* item);
void BSTArray_Insert_2(_141116640_Array<_141116640_Item24>* arr, uint32_t idx, const _141116640_Item24* item);
void BSTArray_Add_2(void* arr1a8, _141116640_Item40* item);
}

struct CombatPathingGoalPolicyFindAttackLocation_141116640 {};
struct CombatPathingSearchPolicyStandard_141116640 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_141116640 {
    uint8_t pad000[0x178];
    _141116640_Array<_141116640_Item40> a178;
    _141116640_Array<_141116640_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0xc4];
    uint8_t flag;
    int UpdateSearchTunnel_141116640();
};

static inline uint32_t _141116640_Find(_141116640_Array<_141116640_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_141116640<T0, T1>::UpdateSearchTunnel_141116640() {
    int ret = CombatNavmeshSearchT_Search(this);
    if (this->flag) {
        _141116640_Array<_141116640_Item24>* p190 = &this->a190;
        _141116640_Array<_141116640_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _141116640_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _141116640_Item40* arr = p178->data_ptr();
            _141116640_Mesh* mesh = arr[idx].mesh;
            const _141116640_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _141116640_Vec3* verts = mesh->verts;
            _141116640_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _141116640_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_Insert(p178, 0, &tmp);
                }
                {
                    _141116640_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_2(p1a8, p178->data_ptr());
                idx = 1;
            }
            _141116640_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_2(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_141116640<CombatPathingGoalPolicyFindAttackLocation_141116640, CombatPathingSearchPolicyStandard_141116640>::UpdateSearchTunnel_141116640();
}   // namespace f4m_141116640
