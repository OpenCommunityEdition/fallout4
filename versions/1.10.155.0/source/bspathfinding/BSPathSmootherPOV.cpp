#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <string.h>
#include <atomic>
#include <stddef.h>
#include <math.h>
#include <type_traits>

// @f4 0x1424cc730
// BSPathSmootherPOVSearch::BSPathSmootherPOVSearch   bspathsmootherpov.cpp:75
namespace f4m_1424cc740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1a8];
    void* m1b0; // +0x1b0
    void* m1b8; // +0x1b8
    unsigned short m1c0; // +0x1c0
    uint8_t pad1c2[0x6];
    float m1c8; // +0x1c8
    float m1cc; // +0x1cc
    float m1d0; // +0x1d0
    uint8_t pad1d4[0x4];
    void* m1d8; // +0x1d8
    unsigned short m1e0; // +0x1e0
    uint8_t pad1e2[0x6];
    float m1e8; // +0x1e8
    float m1ec; // +0x1ec
    float m1f0; // +0x1f0
    uint8_t pad1f4[0x4];
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    void* m208; // +0x208
    void* m210; // +0x210
    void* m218; // +0x218
    void* m220; // +0x220
    void* m228; // +0x228
    void* m230; // +0x230
    int m238; // +0x238
    uint8_t pad23c[0x4];
    unsigned char m240; // +0x240
    uint8_t pad241[0x7];
    void* m248; // +0x248
    void* m250; // +0x250
    int m258; // +0x258
    uint8_t pad25c[0x4];
    unsigned char m260; // +0x260
    uint8_t pad261[0x7];
    void* m268; // +0x268
    void* m270; // +0x270
    int m278; // +0x278
    uint8_t pad27c[0x4];
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    void* m290; // +0x290
    int m298; // +0x298
    uint8_t pad29c[0x4];
    unsigned char m2a0; // +0x2a0
    uint8_t pad2a1[0x7];
    void* m2a8; // +0x2a8
    void* m2b0; // +0x2b0
    int m2b8; // +0x2b8
    uint8_t pad2bc[0x4];
    unsigned char m2c0; // +0x2c0
    uint8_t pad2c1[0x7];
    void* m2c8; // +0x2c8
    void* m2d0; // +0x2d0
    int m2d8; // +0x2d8
    uint8_t pad2dc[0x4];
    unsigned char m2e0; // +0x2e0
    uint8_t pad2e1[0x7];
    void* m2e8; // +0x2e8
    void* m2f0; // +0x2f0
    void* m2f8; // +0x2f8
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_14302e7d0[];
void BSTArrayBase_ctor(void*);
void AStarSearch_ctor(void*, void*, void*, void*);

void* BSPathSmootherPOVSearch_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8)
{
    AStarSearch_ctor(apArg1, apArg2, apArg3, apArg4);
    apArg1->m1b0 = apArg2;
    apArg1->m0 = DAT_14302e7d0;
    apArg1->m1b8 = 0;
    apArg1->m1c0 = 0xffff;
    apArg1->m1c8 = NiPoint3_ZERO;
    apArg1->m1cc = DAT_145c08da4;
    (&apArg1->m1d0)[0] = DAT_145c08da8;
    apArg1->m1e0 = 0xffff;
    apArg1->m1d8 = 0;
    apArg1->m1e8 = NiPoint3_ZERO;
    apArg1->m1ec = DAT_145c08da4;
    (&apArg1->m1f0)[0] = DAT_145c08da8;
    apArg1->m1f8 = apArg6;
    apArg1->m210 = apArg4;
    apArg1->m200 = apArg7;
    apArg1->m220 = apArg3;
    apArg1->m208 = apArg8;
    (&apArg1->m218)[0] = apArg5;
    apArg1->m228 = 0;
    apArg1->m230 = 0;
    apArg1->m238 = 0;
    BSTArrayBase_ctor(&apArg1->m240);
    apArg1->m248 = 0;
    apArg1->m250 = 0;
    apArg1->m258 = 0;
    BSTArrayBase_ctor(&apArg1->m260);
    apArg1->m268 = 0;
    apArg1->m270 = 0;
    apArg1->m278 = 0;
    BSTArrayBase_ctor(&apArg1->m280);
    apArg1->m288 = 0;
    apArg1->m290 = 0;
    apArg1->m298 = 0;
    BSTArrayBase_ctor(&apArg1->m2a0);
    apArg1->m2a8 = 0;
    apArg1->m2b0 = 0;
    apArg1->m2b8 = 0;
    BSTArrayBase_ctor(&apArg1->m2c0);
    apArg1->m2c8 = 0;
    apArg1->m2d0 = 0;
    apArg1->m2d8 = 0;
    BSTArrayBase_ctor(&apArg1->m2e0);
    apArg1->m2e8 = 0;
    apArg1->m2f0 = 0;
    apArg1->m2f8 = 0;
    return apArg1;
}
}   // namespace f4m_1424cc740

// @f4 0x1424cce50
// BSPathSmootherPOVSearch::GetNodeConnections   bspathsmootherpov.cpp:1021
namespace f4m_1424cce60 {
// src: PC_PDB_2019 0x1424cce60

struct BSPathSmootherPOV
{
    int32_t ePovType;   // 0x00
};

struct BSPathSmootherPOVLink
{
    char unk00[0x60];
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOV* pPov;   // 0x00
    char unk08[8];             // 0x08
};

template <class Node, class Link>
class AStarNode
{
public:
    float fCost;        // 0x00
    float fHeuristic;   // 0x04
    Node NodeData;      // 0x08
};

template <class T>
class BSScrapArray
{
public:
    T* data;             // 0x00
    uint32_t size;       // 0x08
    uint32_t capacity;   // 0x0c
    char unk10[16];      // 0x10
};

template <class T, int N>
class BSTSmallArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    T inlineData[N];
};

class BSPathSmootherPOVSearch
{
public:
    virtual bool GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

private:
    bool CheckAndAddNodeConnection(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                   const BSPathSmootherPOV& aPov,
                                   BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);
    void CheckAndAddNodeConnections(const BSScrapArray<BSPathSmootherPOV*>& aPovs,
                                    const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

    char unk08[0x220];                                            // 0x08
    BSScrapArray<BSPathSmootherPOV*> LeftPOVs;                    // 0x228
    BSScrapArray<BSPathSmootherPOV*> RightPOVs;                   // 0x248
    BSScrapArray<BSPathSmootherPOV*> AvoidNodePOVs;               // 0x268
    BSScrapArray<BSPathSmootherPOV*> StartEdgeHelperPOVs;         // 0x288
    BSScrapArray<BSPathSmootherPOV*> GoalEdgeHelperPOVs;          // 0x2a8
    BSScrapArray<BSPathSmootherPOV*> AvoidNodeHelpers;            // 0x2c8
    char unk2e8[8];                                               // 0x2e8
    BSPathSmootherPOV* pGoalPov;                                  // 0x2f0
};

bool BSPathSmootherPOVSearch::GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                                 BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes)
{
    CheckAndAddNodeConnection(apNode, *pGoalPov, arRetNodes);

    int32_t ePovType = apNode->NodeData.pPov->ePovType;
    if (ePovType == 0)
    {
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 1)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 2)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(StartEdgeHelperPOVs, apNode, arRetNodes);
    }
    else
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }

    CheckAndAddNodeConnections(AvoidNodePOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(GoalEdgeHelperPOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(AvoidNodeHelpers, apNode, arRetNodes);
    return true;
}
}   // namespace f4m_1424cce60

// @f4 0x1424ccf60
// BSPathSmootherPOVSearch::IsGoalNode   bspathsmootherpov.cpp:1298
namespace f4m_1424ccf70 {
class BSPathSmootherPOVSearch;

// src: RTTI (slot 2 of BSPathSmootherPOVSearch's vtable); the function's name is not known. Answers whether the state
// record the argument points to (its pointer at +0x8) has the value 3 in its first field.
bool BSPathSmootherPOVSearch_IsGoalNode(BSPathSmootherPOVSearch* object, void** argument)
{
    return *static_cast<int*>(argument[1]) == 3;
}
}   // namespace f4m_1424ccf70

// @f4 0x1424ccf80
// BSPathSmootherPOVSearch::BuildPOVList   bspathsmootherpov.cpp:168
namespace f4m_1424ccf90 {
void BSPathSmootherPOVSearch_AddStartPOV(void*);
void BSPathSmootherPOVSearch_AddPOVsFromTrianglePath(void*);
void BSPathSmootherPOVSearch_AddPOVsFromAvoidNodes(void*);
void BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes(void*);
void BSPathSmootherPOVSearch_AddGoalPOV(void*);
void BSPathSmootherPOVSearch_AddGoalPOVsForGoalsOnNavMeshEdge(void*);

void BSPathSmootherPOVSearch_BuildPOVList(void* apArg1)
{
    BSPathSmootherPOVSearch_AddStartPOV(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromTrianglePath(apArg1);
    BSPathSmootherPOVSearch_AddGoalPOV(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromAvoidNodes(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes(apArg1);
    BSPathSmootherPOVSearch_AddGoalPOVsForGoalsOnNavMeshEdge(apArg1);
}
}   // namespace f4m_1424ccf90

// @f4 0x1424ccfd0
// BSPathSmootherPOVSearch::ClearPOVList   bspathsmootherpov.cpp:180
namespace f4m_1424ccfe0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void ClearArray_f(uint64_t, uint8_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSPathSmootherPOVSearch_ClearPOVList(int64_t argument1)

{
  uint64_t value1;
  uint64_t value2;
  
  ClearArray_f((uint64_t)(argument1 + 0x228),(uint8_t)(1));
  ClearArray_f((uint64_t)(argument1 + 0x248),(uint8_t)(1));
  ClearArray_f((uint64_t)(argument1 + 0x268),(uint8_t)(1));
  ClearArray_f((uint64_t)(argument1 + 0x288),(uint8_t)(1));
  ClearArray_f((uint64_t)(argument1 + 0x2a8),(uint8_t)(1));
  ClearArray_f((uint64_t)(argument1 + 0x2c8),(uint8_t)(1));
  value1 = *(uint64_t *)(argument1 + 0x2e8);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value2 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  ScrapHeap_Deallocate((uint64_t)(value2),(uint64_t)(value1));
  value1 = *(uint64_t *)(argument1 + 0x2f0);
  *(uint64_t *)(argument1 + 0x2e8) = 0;
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value2 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  ScrapHeap_Deallocate((uint64_t)(value2),(uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x2f0) = 0;
  return;
}
}   // namespace f4m_1424ccfe0

// @f4 0x1424cd0d0
// BSPathSmootherPOVSearch::AddStartPOV   bspathsmootherpov.cpp:197
namespace f4m_1424cd0e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x1c];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x1c8];
    int m1c8; // +0x1c8
    int m1cc; // +0x1cc
    int m1d0; // +0x1d0
    uint8_t pad1d4[0x114];
    Object3* m2e8; // +0x2e8
    uint8_t pad2f0[0x8];
    Object4* m2f8; // +0x2f8
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(void*);
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
Object* ScrapHeap_Allocate(void*, int, int);

void BSPathSmootherPOVSearch_AddStartPOV(Object2* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    Object* result3 = (Object*)(ScrapHeap_Allocate(result2, 0x40, 0x40 - 0x38));
    Object* value4;
    if (result3 != 0)
    {
        result3->m0 = 0xffffffff;
        result3->m4 = NiPoint3_ZERO;
        result3->m8 = DAT_145c08da4;
        (&result3->mc)[0] = DAT_145c08da8;
        result3->m10 = 0;
        result3->m30 = 0x3f800000;
        result3->m38 = 0;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apArg1->m2e8 = (Object3*)value4;
    value4->m0 = 2;
    Object3* value5 = apArg1->m2e8;
    apArg1->m2e8->m4 = apArg1->m1c8;
    value5->m8 = apArg1->m1cc;
    value5->mc = apArg1->m1d0;
    apArg1->m2e8->m10 = 0;
    if (apArg1->m2f8 != 0)
    {
        apArg1->m2f8->vf1(&apArg1->m2e8->m4); return;
    }
}
}   // namespace f4m_1424cd0e0

// @f4 0x1424cd7c0
// BSPathSmootherPOVSearch::AddPOVForVert   bspathsmootherpov.cpp:355
namespace f4m_1424cd7d0 {
class MemoryManager;
class ScrapHeap;

class NiPoint3 {
public:
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  float x, y, z;
};

class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  uint32_t uiAllocSize;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](uint32_t i) const { return static_cast<const T *>(pBuffer)[i]; }
  void Add(const T &item) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, uiAllocSize, sizeof(T));
    if (index != 0xffffffff)
      new (static_cast<T *>(pBuffer) + index) T(item);
  }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class MemoryManager {
protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};
class ScrapHeap {
public:
  void *Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
};

struct BSFastNavmesh {
  char pad00[0x10];
  NiPoint3 *pVertices;
};

struct BSFastNavmeshVertHandle {
  BSFastNavmesh *pNavmesh;
  unsigned short usVertex;
  const NiPoint3 &Location() const { return pNavmesh->pVertices[usVertex]; }
};

struct BSFastNavmeshTriangleHandle {
  BSFastNavmesh *pNavmesh;
  unsigned short usTriangle;
  BSFastNavmeshTriangleHandle() {}
  BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle &rhs)
      : pNavmesh(rhs.pNavmesh), usTriangle(rhs.usTriangle) {}
  BSFastNavmeshTriangleHandle &operator=(const BSFastNavmeshTriangleHandle &rhs) {
    pNavmesh = rhs.pNavmesh;
    usTriangle = rhs.usTriangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriangleHandle Triangle;
  int iEdge;
};

struct PathEdgeVert {
  BSFastNavmeshVertHandle Vert;
  BSFastNavmeshEdgeHandle Edge;
};

struct Sphere {
  Sphere(const NiPoint3 &c, float r) : Center(c), fRadius(r) {}
  NiPoint3 Center;
  float fRadius;
};

struct BSPathSmootherPOV {
  BSPathSmootherPOV() : eType(-1), Bound(NiPoint3_ZERO, 0.0f), fCost(1.0f), pParent(0) {}
  static void *operator new(size_t aSize) {
    return MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(aSize, 8);
  }
  int eType;
  Sphere Bound;
  char pad14[4];
  BSFastNavmeshEdgeHandle Edge;
  float fCost;
  BSPathSmootherPOV *pParent;
};

struct BSPathingRequest {
  char pad00[0xc0];
  float fRadius;
};

struct IPathSmootherTracker {
  virtual void Unk0();
  virtual void AddPoint(const NiPoint3 &arPoint);
};

class BSPathSmootherPOVSearch {
public:
  char base[432];
  BSPathingRequest &rRequest;
  char pad1b8[0x228 - 0x1b8];
  BSScrapArray<BSPathSmootherPOV *> LeftPOVs;
  BSScrapArray<BSPathSmootherPOV *> RightPOVs;
  char pad268[0x2f8 - 0x268];
  IPathSmootherTracker *pTracker;

private:
  void AddPOVForVert(const BSScrapArray<PathEdgeVert> &arVerts, unsigned int aiIndex, bool abMakeLeftPOV);
};

// src: PC_PDB_2019 0x1424cd7d0
void BSPathSmootherPOVSearch::AddPOVForVert(const BSScrapArray<PathEdgeVert> &arVerts, unsigned int aiIndex,
                                            bool abMakeLeftPOV) {
  const BSFastNavmeshVertHandle &rVert = arVerts[aiIndex].Vert;
  BSPathSmootherPOV *pPOV = new BSPathSmootherPOV;
  pPOV->eType = abMakeLeftPOV ? 0 : 1;
  pPOV->Edge = arVerts[aiIndex].Edge;
  pPOV->Bound.Center = rVert.Location();
  pPOV->Bound.fRadius = rRequest.fRadius;
  if (abMakeLeftPOV)
    LeftPOVs.Add(pPOV);
  else
    RightPOVs.Add(pPOV);
  if (pTracker)
    pTracker->AddPoint(pPOV->Bound.Center);
}
}   // namespace f4m_1424cd7d0

// @f4 0x1424ce4f0
// BSPathSmootherPOVSearch::AddGoalPOV   bspathsmootherpov.cpp:212
namespace f4m_1424ce500 {
extern char     DAT_1438cc980[];  // MemoryManager instance
extern uint32_t DAT_1438cce00;    // MemoryManager init state

class ScrapHeap
{
public:
	void* Allocate(size_t aSize, size_t aAlignment) throw();
};

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}
	ScrapHeap* GetThreadScrapHeap() throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

class NiPoint3
{
public:
	NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
	float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

struct BSPathSmootherPOV
{
	BSPathSmootherPOV() : eType(0xFFFFFFFF), Position(NiPoint3_ZERO), unk10(0), fWeight(1.0f), pParent(0) {}

	static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(aSize, 8); }
	static void operator delete(void*) {}

	uint32_t eType;        // 00
	NiPoint3 Position;     // 04
	uint32_t unk10;        // 10
	uint8_t unk14[0x1C];   // 14
	float fWeight;         // 30
	uint32_t pad34;        // 34
	void* pParent;         // 38
};

class BSPathSmootherPOVSearchListener
{
public:
	virtual void Unk00();
	virtual void OnGoalPOVAdded(const NiPoint3& arPosition);  // 08
};

class BSPathSmootherPOVSearch
{
public:
	void AddGoalPOV();

	uint8_t unk000[0x1E8];
	NiPoint3 GoalPosition;                        // 1E8
	uint8_t unk1F4[0xFC];
	BSPathSmootherPOV* pGoalPOV;                  // 2F0
	BSPathSmootherPOVSearchListener* pListener;   // 2F8
};

// src: PC_PDB_2019 0x1424ce500
void BSPathSmootherPOVSearch::AddGoalPOV()
{
	pGoalPOV = new BSPathSmootherPOV();
	pGoalPOV->eType = 3;
	pGoalPOV->Position = GoalPosition;
	pGoalPOV->unk10 = 0;
	if (pListener)
		pListener->OnGoalPOVAdded(pGoalPOV->Position);
}
}   // namespace f4m_1424ce500

// @f4 0x1424cf2f0
// BSPathSmootherPOVSearch::CreatePathingNodes   bspathsmootherpov.cpp:963
namespace f4m_1424cf300 {
struct AngleSinCos {
    AngleSinCos(const AngleSinCos& angle) : fCos(angle.fCos), fSin(angle.fSin) {}

    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION : int {};

struct AngleSinCosArc {
    // Body of the kept constructor at 0x1424d3940.
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* uiUnknown00;  // meaning unknown
    uint16_t uiUnknown08;  // meaning unknown
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

struct BSPathSmootherPOV;

struct BSPathSmootherPOVNode {
    const BSPathSmootherPOV& uiUnknown00;  // meaning unknown
    ANGLE_DIRECTION uiUnknown08;  // meaning unknown
};

struct BSPathSmootherPOVLink {
    AngleSinCos uiUnknown00;  // meaning unknown
    AngleSinCos uiUnknown08;  // meaning unknown
    BSFastNavmeshEdgeLocation uiUnknown10;  // meaning unknown
    BSFastNavmeshEdgeLocation uiUnknown38;  // meaning unknown
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation&, const NiPoint3&);
    virtual bool GenerateNodesForArc(const AngleSinCosArc&, const BSPathSmootherPOV&,
                                     const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeLocation&) = 0;
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeLocation&) = 0;
};

template<class N, class E> class AStarNode;

struct BSTObjectArenaHeapAlloc {};

template<class T, class Alloc, unsigned PageSize>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

template<class N, class E, unsigned Count>
class AStarNodeHeap : public BSTObjectArena<AStarNode<N, E>, BSTObjectArenaHeapAlloc, Count> {};

template<class K, class V, class Entry, class Alloc, unsigned Bytes, unsigned Flags>
class BSTBTreePolicy : public Alloc {
    struct Node;
    uint32_t uiUnknown00;  // meaning unknown
    uint32_t uiUnknown04;  // meaning unknown
    Node* uiUnknown08;  // meaning unknown
    Node* uiUnknown10;  // meaning unknown
};

template<class K, class V, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template<class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template<class K, class V, class Entry, class Alloc, unsigned Bytes, unsigned Flags>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K, V,
    BSTBTreePolicy<K, V, Entry, Alloc, Bytes, Flags> > > {};

template<class N, class E>
class AStarQueue {
    float uiUnknown00;  // meaning unknown
    AStarNode<N, E>* uiUnknown08[20];  // meaning unknown; queue buckets
};

class BSPrecisionTimer {
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
};

template<int Bytes>
class BSTSmallArrayHeapAllocator {
    uint32_t uiUnknown00;  // meaning unknown
    union {
        void* uiUnknown08;  // meaning unknown
        unsigned char ExtendedBuffer[Bytes];  // Inline element storage used when the array has no heap allocation.
    };
};

template<class T, unsigned Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

class AStarSearchBase {
public:
    virtual ~AStarSearchBase();

private:
    uint32_t uiUnknown08;  // meaning unknown
};

template<class N, class E, int Connections>
class AStarSearch : public AStarSearchBase {
    typedef AStarNode<N, E> Node;
    struct MapEntry;
    AStarNodeHeap<N, E, 512> NodeHeap;
    BSTBTree<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<N, E> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<Node*, Connections> ConnectedNodes;
    bool bIsRunningInTasklet;

public:
    virtual ~AStarSearch();
};

class BSPathingRequest;
struct IPathSmootherRayCast;
struct ISmoothingRayValidator;

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
    void CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode>& arNodes,
                            const BSScrapArray<BSPathSmootherPOVLink>& arLinks);

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast& rPreferredRayCast;
    ISmoothingRayValidator& rRayValidator;
    IPathingNodeGenerator& rNodeGenerator;
};

// src: PC_PDB_2019 0x1424cf300
void BSPathSmootherPOVSearch::CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode>& arNodes,
                                               const BSScrapArray<BSPathSmootherPOVLink>& arLinks)
{
    rNodeGenerator.AddPathingNode(arLinks[0].uiUnknown10, NiPoint3::ZERO);
    rNodeGenerator.GenerateNodesForSegment(arLinks[0].uiUnknown10, arLinks[0].uiUnknown38);
    if (arLinks.size - 1) {
        uint32_t linkIndex = 1;
        do {
            const BSPathSmootherPOVNode& node = arNodes[linkIndex];
            AngleSinCosArc arc(arLinks[linkIndex - 1].uiUnknown08, (*(const BSPathSmootherPOVLink*)(linkIndex * sizeof(BSPathSmootherPOVLink) + (uintptr_t)arLinks.data)).uiUnknown00, node.uiUnknown08);
            const BSPathSmootherPOVLink* links = &arLinks[0];
            rNodeGenerator.GenerateNodesForArc(arc, node.uiUnknown00, links[linkIndex - 1].uiUnknown38, links[linkIndex].uiUnknown10);
            rNodeGenerator.GenerateNodesForSegment(links[linkIndex].uiUnknown10, links[linkIndex].uiUnknown38);
            ++linkIndex;
        } while (linkIndex - 1 < arLinks.size - 1);
    }
    rNodeGenerator.AddPathingNode(arLinks[arLinks.size - 1].uiUnknown38, NiPoint3::ZERO);
}
}   // namespace f4m_1424cf300

// @f4 0x1424cf480
// BSPathSmootherPOVSearch::AddIntersectingPOVsAsBadNodes   bspathsmootherpov.cpp:1532
namespace f4m_1424cf490 {
namespace NavEdges {
struct Point {
    float x, y, z;
    Point() {}
    float distanceSquared(const Point& p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
struct Mesh {
    bool BSNavmesh_GetEdgeVertices(unsigned short triangle, int edge, Point& first, Point& second) const;
};
struct Edge {
    Mesh* mesh;
    unsigned short triangle;
    unsigned short flags;
    unsigned adjacency;
    int side;
    unsigned state;
    bool operator==(const Edge& other) const {
        return mesh == other.mesh && triangle == other.triangle && side == other.side;
    }
};
struct EdgeList {
    void* allocator;
    Edge* data;
    unsigned capacity, allocationState, count;
    void BSTArray_Add(const Edge& edge);
    void AddUnique_f(const Edge& edge);
    void addUnique(const Edge& edge) {
        int index = -1;
        unsigned size = count;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (data[i] == edge)
                index = i;
        if (index == -1)
            BSTArray_Add(edge);
    }
};
struct Obstacle {
    unsigned type;
    Point center;
    float radius;
};
struct Agent {
    char movement[0xc0];
    float radius;
};
struct Query {
    char searchState[0x1b0];
    Agent* agent;
    char pathState[0x60];
    EdgeList* edges;
    EdgeList* selected;
    char obstacleState[0x48];
    Obstacle** obstacles;
    unsigned capacity, allocationState, obstacleCount;
};
bool BSPathSmootherPOVSearch_AddIntersectingPOVsAsBadNodes(Query* query) {
    bool selected = false;
    float diameter = query->agent->radius * 2.0f;
    float limit = diameter * diameter;
    for (unsigned i = 0; i < query->edges->count; ++i) {
        Point a, b;
        query->edges->data[i].mesh->BSNavmesh_GetEdgeVertices(
            query->edges->data[i].triangle, query->edges->data[i].side, a, b);
        if (!(a.distanceSquared(b) >= limit)) {
            query->selected->addUnique(query->edges->data[i]);
            selected = true;
        } else {
            bool inside = false;
            for (unsigned j = 0; !inside && j < query->obstacleCount; ++j) {
                const Obstacle* obstacle = query->obstacles[j];
                if (obstacle->type == 5) {
                    float reach = query->agent->radius + obstacle->radius;
                    float radiusSquared = reach * reach;
                    if (!(a.distanceSquared(obstacle->center) >= radiusSquared) &&
                        !(b.distanceSquared(obstacle->center) >= radiusSquared)) {
                        query->selected->AddUnique_f(query->edges->data[i]);
                        selected = true;
                        inside = true;
                    }
                }
            }
        }
    }
    return selected;
}
}
}   // namespace f4m_1424cf490

// @f4 0x1424cff40
// BSPathSmootherPOVSearch::CheckAndAddNodeConnections   bspathsmootherpov.cpp:1003
namespace f4m_1424cff50 {
void BSPathSmootherPOVSearch_CheckAndAddNodeConnection(uint64_t, uint64_t, uint64_t, uint64_t);

void BSPathSmootherPOVSearch_CheckAndAddNodeConnections(uint64_t argument1,int64_t argument2,int64_t argument3,uint64_t argument4)



{

  int64_t value1;

  int64_t value2;

  uint64_t value3;

  

  if (*(uint32_t *)(argument2 + 0x18) != 0) {

    value3 = (uint64_t)*(uint32_t *)(argument2 + 0x18);

    value2 = 0;

    do {

      value1 = *(int64_t *)(value2 + *(int64_t *)(argument2 + 8));

      if ((value1 != 0) && (value1 != *(int64_t *)(argument3 + 8))) {

        BSPathSmootherPOVSearch_CheckAndAddNodeConnection((uint64_t)(argument1),(uint64_t)(argument3),(uint64_t)(value1),(uint64_t)(argument4));

      }

      value2 = value2 + 8;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_1424cff50

// @f4 0x1424d1530
// `anonymous namespace'::FindValidTangents   bspathsmootherpov.cpp:1089
namespace f4m_1424d1540 {
// src: PC_PDB_2019, direction argument to ComputeTangentPoints
enum ANGLE_DIRECTION
{
    kLeft,
    kRight
};

// src: PC_PDB_2019
struct Sphere
{
    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

// src: PC_PDB_2019, sine and cosine components of a planar angle
struct AngleSinCos
{
    float sine;
    float cosine;

    // src: reasoned from the sine and cosine of the angle
    void Set(float newSine, float newCosine)
    {
        sine = newSine;
        cosine = newCosine;
    }
};

// src: PC_PDB_2019, fields used for tangent selection
struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        kStart = 0,
        kSphere = 1,
        kCorner = 2,
        kPortal = 3,
        kStartCorner = 8,
        kGoalPortal = 9
    };

    // src: reasoned from the point types requiring an entry turn test
    bool IsCircle() const
    {
        return eType == kStart || eType == kSphere;
    }

    // src: reasoned from the direct corner traversal
    bool IsCorner() const
    {
        return eType == kCorner;
    }

    POV_TYPE eType;
    Sphere SphereData;
};

// src: PC_PDB_2019
struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

// src: PC_PDB_2019, angular fields of a link
struct BSPathSmootherPOVLink
{
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
};

// src: PC_PDB_2019 0x1424c8ce0
class BSNavmeshMath
{
public:
    // src: reasoned from the tangent directions, angles, and side indices
    struct CCTResult
    {
        unsigned int side;
        float directionX;
        float directionY;
        AngleSinCos angle;
    };

    struct CCTResults
    {
        unsigned int count;
        CCTResult tangents[2];
    };

    static int ComputeTangentPoints(const Sphere& from, const Sphere& to, ANGLE_DIRECTION direction, CCTResults& results);
};

extern const AngleSinCos AngleSinCos_AngleSinCosPI2;

namespace
{
    // src: PC_PDB_2019, output layout of FindValidTangents
    struct BSPathSmootherPOVTangent
    {
        float directionX;
        float directionY;
        AngleSinCos angle;
        unsigned int side;

        // src: reasoned from the start direction of the traversal
        void SetDirection(float x, float y)
        {
            directionX = x;
            directionY = y;
        }
    };

    // src: reasoned from the sine and cosine of the relative turn
    inline unsigned int GetTurnQuadrant(float directionX, float directionY, float sine, float cosine,
        ANGLE_DIRECTION direction)
    {
        float dot = directionX * sine + directionY * cosine;
        float cross = directionY * sine - directionX * cosine;
        unsigned int quadrant = 0;
        if (!(cross >= 0.0f))
            quadrant = 3;
        if (!(dot >= 0.0f))
            quadrant ^= 1;
        if (direction == kRight)
            quadrant -= 2;
        return quadrant;
    }

    // src: PC_PDB_2019 0x1424d1540
    unsigned int FindValidTangents(const BSPathSmootherPOVNode& arParentPOVNode,
        const BSPathSmootherPOVLink& arParentPOVLink, const BSPathSmootherPOV& arThisPOV,
        BSPathSmootherPOVTangent* const apOutTraversals)
    {
        unsigned int validCount = 0;
        if ((arParentPOVNode.rPOV.IsCorner() ||
                arParentPOVNode.rPOV.eType == BSPathSmootherPOV::kStartCorner) &&
            (arThisPOV.eType == BSPathSmootherPOV::kPortal ||
                arThisPOV.eType == BSPathSmootherPOV::kGoalPortal))
        {
            validCount = 1;
            apOutTraversals[0].SetDirection(0.0f, 1.0f);
            apOutTraversals[0].angle.sine = 0.0f;
            apOutTraversals[0].angle.cosine = 1.0f;
            apOutTraversals[0].side = 0;
        }
        else
        {
            BSNavmeshMath::CCTResults tangentResults;
            unsigned int count = BSNavmeshMath::ComputeTangentPoints(
                arParentPOVNode.rPOV.SphereData, arThisPOV.SphereData, arParentPOVNode.eDir, tangentResults);
            for (const BSNavmeshMath::CCTResult* tangent = tangentResults.tangents; count >= 1; ++tangent, --count)
            {
                const AngleSinCos& entry = arParentPOVNode.rPOV.IsCorner()
                    ? AngleSinCos_AngleSinCosPI2
                    : arParentPOVLink.EntryAngle;
                float sine = entry.sine;
                float cosine = entry.cosine;
                float directionX = tangent->directionX;
                float directionY = tangent->directionY;

                if (!arParentPOVNode.rPOV.IsCircle() ||
                    GetTurnQuadrant(directionX, directionY, sine, cosine, arParentPOVNode.eDir) <= 1)
                {
                    BSPathSmootherPOVTangent& out = apOutTraversals[validCount++];
                    out.SetDirection(directionX, directionY);
                    out.angle.Set(tangent->angle.sine, tangent->angle.cosine);
                    out.side = tangent->side;
                }
            }
        }
        return validCount;
    }
}
}   // namespace f4m_1424d1540

// @f4 0x1424d16a0
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::Add<AngleSinCos,AngleSinCos,enum ANGLE_DIRECTION>   bstarray.inl:653
namespace f4m_1424d16b0 {
// src: PC_PDB_2019 0x1424d16b0

struct AngleSinCos
{
public:
    AngleSinCos(const AngleSinCos& aSrc) : fCos(aSrc.fCos), fSin(aSrc.fSin) {}

    float fCos;    // 0x00
    float fSin;    // 0x04
};

enum ANGLE_DIRECTION : int;

struct AngleSinCosArc
{
    AngleSinCosArc(AngleSinCos aStart, AngleSinCos aEnd, ANGLE_DIRECTION aDirection)
        : start(aStart), end(aEnd), direction(aDirection) {}

    AngleSinCos start;          // 0x00
    AngleSinCos end;            // 0x08
    ANGLE_DIRECTION direction;  // 0x10
};

class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1, class P2>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1, P2 aP2)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1, aP2);
        return uiIndex;
    }
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> AngleSinCosArcArray;

template unsigned int AngleSinCosArcArray::Add<AngleSinCos, AngleSinCos, ANGLE_DIRECTION>(
    AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2);
}   // namespace f4m_1424d16b0

// @f4 0x1424d1750
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::Add<BSFastNavmeshVertHandle,BSFastNavmeshEdgeHandle>   bstarray.inl:641
namespace f4m_1424d1760 {
// src: PC_PDB_2019 0x1424d1760

class BSNavmesh;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aSrc)
        : pNavMesh(aSrc.pNavMesh), usTriangle(aSrc.usTriangle) {}

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

struct BSFastNavmeshVertHandle
{
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle& aSrc)
        : pNavMesh(aSrc.pNavMesh), usVertex(aSrc.usVertex) {}

    BSNavmesh* pNavMesh;    // 0x00
    unsigned short usVertex; // 0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& aSrc)
        : BSFastNavmeshTriHandle(aSrc), iEdgeIndex(aSrc.iEdgeIndex) {}

    int iEdgeIndex;  // 0x10
};

struct PathEdgeVert
{
    PathEdgeVert(BSFastNavmeshVertHandle aVert, BSFastNavmeshEdgeHandle aEdge)
        : vert(aVert), edge(aEdge) {}

    BSFastNavmeshVertHandle vert;   // 0x00
    BSFastNavmeshEdgeHandle edge;   // 0x10
};

class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<PathEdgeVert, BSScrapArrayAllocator> PathEdgeVertArray;

template unsigned int PathEdgeVertArray::Add<BSFastNavmeshVertHandle, BSFastNavmeshEdgeHandle>(
    BSFastNavmeshVertHandle aP0, BSFastNavmeshEdgeHandle aP1);
}   // namespace f4m_1424d1760

// @f4 0x1424d17f0
// AddUnique<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1424d1800 {
// src: PC_PDB_2019 0x1424d1800
class BSScrapArrayAllocator { };

struct BSFastNavmeshTriHandle {
    uint64_t surfaceId;
    uint16_t vertexIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

template <class T, class Allocator>
struct BSTArray : Allocator {
    void* unk0;
    T* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase entries;

    unsigned int Add(const T& value);
};

// Real name: AddUnique<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>
// src: PC_PDB_2019 0x1424d1800
unsigned int AddUnique_f(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           BSFastNavmeshEdgeHandle const& arValue) {
    unsigned int index = 0xFFFFFFFF;
    unsigned int count = arArray.entries.size;
    for (unsigned int i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (arArray.data[i].surfaceId == arValue.surfaceId &&
            arArray.data[i].vertexIndex == arValue.vertexIndex &&
            arArray.data[i].iEdgeIndex == arValue.iEdgeIndex)
            index = i;
    }
    unsigned int result = index;
    if (result == 0xFFFFFFFF)
        result = arArray.Add(arValue);
    return result;
}
}   // namespace f4m_1424d1800

// @f4 0x1424d1870
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::Allocate<BSPathSmootherPOVNode>   bstobjectarena.h:169
namespace f4m_1424d1880 {
struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_NONE = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate(const U& arU0);
};

// src: PC_PDB_2019 0x1424d1880
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate(const U& arU0)
{
    return new (Reserve()) T(arU0);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace f4m_1424d1880

// @f4 0x1424d18d0
// AllocateSufficient<BSPathSmootherPOVLink,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_1424d18e0 {
struct Array_1424d18e0 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 0x60-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_f(Array_1424d18e0* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        BSTArrayBase_SetAllocSize(array, functor, capacity, needed, 0x60);
    }
}
}   // namespace f4m_1424d18e0

// @f4 0x1424d1910
// AllocateSufficient<BSPathSmootherPOVNode,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_1424d1920 {
struct Array_1424d1920 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 16-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_2(Array_1424d1920* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        BSTArrayBase_SetAllocSize(array, functor, capacity, needed, 0x10);
    }
}
}   // namespace f4m_1424d1920

// @f4 0x1424d1950
// ArrayPartitionRecursive<AngleSinCosArc,int __cdecl(AngleSinCosArc const &,AngleSinCosArc const &),BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1424d1960 {
class ScrapHeap;

struct AngleSinCos { float fCos, fSin; };
enum ANGLE_DIRECTION : int;
struct AngleSinCosArc {
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int ArcOrder(const AngleSinCosArc&, const AngleSinCosArc&);

template <>
// src: PC_PDB_2019 0x1424d1960
unsigned ArrayPartitionRecursive<AngleSinCosArc, ArcOrder, BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator>& arArray,
                                 ArcOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const AngleSinCosArc& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(AngleSinCosArc)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1424d1960

// @f4 0x1424d1a40
// ArrayQuickSortRecursive<AngleSinCosArc,int __cdecl(AngleSinCosArc const &,AngleSinCosArc const &),BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1424d1a50 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1424d1a50

// @f4 0x1424d1ad0
// ArrayReverse<BSPathSmootherPOVLink,BSScrapArrayAllocator>   bstarrayalg.inl:404
namespace f4m_1424d1ae0 {
void BSTArrayInternal_SwapElements(uint64_t, uint64_t, uint64_t, uint64_t);

void ArrayReverse_f(int64_t argument1,uint32_t argument2,uint32_t argument3)



{

  uint8_t value1 [96];

  

  if (argument2 < argument3) {

    do {

      BSTArrayInternal_SwapElements((uint64_t)((uint64_t)argument2 * 0x60 + *(int64_t *)(argument1 + 8)),(uint64_t)(

                    (uint64_t)argument3 * 0x60 + *(int64_t *)(argument1 + 8)),(uint64_t)(value1),(uint64_t)(0x60));

      argument2 = argument2 + 1;

      argument3 = argument3 - 1;

    } while (argument2 < argument3);

  }

  return;

}
}   // namespace f4m_1424d1ae0

// @f4 0x1424d1b40
// ArrayReverse<BSPathSmootherPOVNode,BSScrapArrayAllocator>   bstarrayalg.inl:404
namespace f4m_1424d1b50 {
struct Entry16_1424d1b50 {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray_1424d1b50 {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
};

void BSTArrayInternal_SwapElements(void* dest, void* src, void* temp, uint32_t size);

void ArrayReverse_2(EntryArray_1424d1b50* array, uint32_t first, uint32_t last)
{
    if (first >= last)
        return;

    uint32_t i = first;
    uint32_t j = last;
    do {
        Entry16_1424d1b50 temp;
        BSTArrayInternal_SwapElements(
            static_cast<char*>(array->allocator.data) + (uint64_t)i * 16,
            static_cast<char*>(array->allocator.data) + (uint64_t)j * 16,
            &temp,
            sizeof(Entry16_1424d1b50));
        ++i;
        --j;
    } while (i < j);
}
}   // namespace f4m_1424d1b50

// @f4 0x1424d1ba0
// ClearArray<BSPathSmootherPOV,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_1424d1bb0 {
// src: reasoned name unknown; kept as the placeholder.

class ScrapHeap
{
public:
    void ScrapHeap_Deallocate(void* p);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;   // the engine memory manager
extern int32_t DAT_1438cce00;         // its initialisation state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// A scrap-heap array of scrap-heap blocks.
struct BlockArray1424d1bb0 : BSScrapArrayAllocator, BSTArrayBase
{
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }

    void ClearArray_f(bool freeMemory);
};

void BlockArray1424d1bb0::ClearArray_f(bool freeMemory)
{
    for (void* block : *this)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.GetThreadScrapHeap()->ScrapHeap_Deallocate(block);
    }
    if (data)
    {
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1424d1bb0

// @f4 0x1424d1c70
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearEac   bstbtree.h:359
namespace f4m_1424d1c80 {
// Applies one removal step through the shared array helper.  src: reasoned name
extern "C" void BSTBTreePolicy_ClearNode(void* self, void* entry, void* arg, bool flag);

// Releases one list node through the memory manager.  src: reasoned name
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

// One node of the list: the link to the next node is far into the record.
// src: reasoned name
struct ListNode
{
    uint8_t unknown000[0x540];  // 0x000
    ListNode* next;             // 0x540
};

// The object cleared here.  src: reasoned name
struct ClearTarget
{
    uint32_t count;        // 0x00
    uint8_t unknown004[0x04];
    uint64_t item;         // 0x08
    ListNode* head;        // 0x10
};

// Clears the entry and, when asked, releases every node of the list.
// src: reasoned name
void BSTBTreePolicy_ClearEachImpl(ClearTarget* self, void* arg, bool releaseList)
{
    BSTBTreePolicy_ClearNode(self, &self->item, arg, releaseList);

    if (releaseList) {
        ListNode* node = self->head;
        while (node != NULL) {
            ListNode* current = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, current);
        }
    }

    self->count = 0;
}
}   // namespace f4m_1424d1c80

// @f4 0x1424d1cd0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearNod   bstbtree.h:1145
namespace f4m_1424d1ce0 {
struct TreeEntry_1424d1ce0
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry_1424d1ce0 entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool_1424d1ce0
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool_1424d1ce0* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode(TreePool_1424d1ce0* pool, TreeNode** nodePtr, void* context, bool release)
{
	TreeNode* node = *nodePtr;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				BSTBTreePolicy_ClearNode(pool, child, context, release);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode(pool, child, context, release);
		}
		if (release)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*nodePtr = 0;
}
}   // namespace f4m_1424d1ce0

// @f4 0x1424d1e60
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::ConstructItems<BSPathSmootherPOVLink const &>   bstarray.inl:1352
namespace f4m_1424d1e70 {
class BSNavmeshInfo;
class ScrapHeap;

struct MeshTriangle {
    BSNavmeshInfo *mesh;
    unsigned short triangle;
    MeshTriangle(const MeshTriangle &src) : mesh(src.mesh), triangle(src.triangle) {}
};

struct TriangleReference {
    MeshTriangle location;
    unsigned edge;
};

struct PathPosition {
    float x;
    float y;
    float z;
    PathPosition(const PathPosition &src) : x(src.x), y(src.y), z(src.z) {}
};

struct PathEndpoint {
    TriangleReference triangle;
    PathPosition point;
};

struct PathSegment {
    PathPosition position;
    unsigned index;
    PathEndpoint start;
    PathEndpoint end;
};

struct PathSegmentStorage {
    ScrapHeap *heap;
    PathSegment *entries;
};

void BSTArray_ConstructItems(PathSegmentStorage *storage, unsigned int start, unsigned int count,
                   const PathSegment &segment) {
    PathSegment *dest = storage->entries + start;
    for (unsigned int i = 0; i < count; ++i, ++dest)
        new (dest) PathSegment(segment);
}
}   // namespace f4m_1424d1e70

// @f4 0x1424d21d0
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::ConstructItems<AngleSinCos,AngleSinCos,enum ANGLE_DIRECTION>   bstarray.inl:1380
namespace f4m_1424d21e0 {
class ScrapHeap;

struct AngleSinCos {
    float fCos, fSin;
    AngleSinCos(const AngleSinCos& rhs) : fCos(rhs.fCos), fSin(rhs.fSin) {}
};
enum ANGLE_DIRECTION : int;
struct AngleSinCosArc {
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R> void ConstructItems(unsigned, unsigned, P, Q, R);
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> ArcArray;

template<> template<>
// src: PC_PDB_2019 0x1424d21e0
void ArcArray::ConstructItems(unsigned aiStartIndex, unsigned aiCount,
                              AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2) {
    AngleSinCosArc* next = static_cast<AngleSinCosArc*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AngleSinCosArc(aP0, aP1, aP2);
}
}   // namespace f4m_1424d21e0

// @f4 0x1424d2360
// Find<BSNavmesh *,ArrayEqualFunctor<BSNavmesh *,BSNavmesh *>,BSScrapArrayAllocator,BSNavmesh *>   bstarrayalg.h:197
namespace f4m_1424d2370 {
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int Find_f(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::Find_f(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}
}   // namespace f4m_1424d2370

// @f4 0x1424d23b0
// Find<BSNavmesh *,BSScrapArrayAllocator,BSNavmesh *>   bstarrayalg.h:220
namespace f4m_1424d23c0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1424d23c0

// @f4 0x1424d2400
// Find<BSFastNavmeshEdgeHandle,ArrayEqualFunctor<BSFastNavmeshEdgeHandle,BSFastNavmeshEdgeHandle>,BSScrapArrayAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:197
namespace f4m_1424d2410 {
struct Entry_1424d2410
{
    uint64_t unk00;   
    uint16_t unk08;   
    uint16_t unk0a;   
    uint32_t unk0c;   
    uint32_t unk10;   
    uint32_t unk14;   
};

struct EntryArray_1424d2410
{
    uint64_t unk00;              
    Entry_1424d2410* items;      
    uint32_t unk10;              
    uint32_t unk14;              
    uint32_t size;               
};

uint32_t Find_3(EntryArray_1424d2410* array, const Entry_1424d2410* key, uint32_t start)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t index = start;
    while (index < array->size && found == 0xFFFFFFFF)
    {
        const Entry_1424d2410* item = &array->items[index];
        if (item->unk00 == key->unk00 &&
            item->unk08 == key->unk08 &&
            item->unk10 == key->unk10)
        {
            found = index;
        }
        ++index;
    }
    return found;
}
}   // namespace f4m_1424d2410

// @f4 0x1424d2460
// Find<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:220
namespace f4m_1424d2470 {
// 24-byte record addressed by the array; only the first three fields take part
// in the equality test performed here.
struct SearchRecord {
    uint64_t mField00;
    uint16_t mField08;
    uint32_t mField0c;
    uint32_t mField10;
    uint32_t mField14;
};

struct SearchKey {
    uint64_t mField00;
    uint16_t mField08;
    uint32_t mField0c;
    uint32_t mField10;
};

class RecordArray {
public:
    int Find_4(const SearchKey* key) const;

private:
    void* mUnk00;
    SearchRecord* mData;
    uint32_t mUnk10;
    uint32_t mUnk14;
    uint32_t mCount;
};

int RecordArray::Find_4(const SearchKey* key) const
{
    int index = -1;
    for (uint32_t i = 0; i < mCount; ++i) {
        if (index != -1)
            break;
        const SearchRecord* rec = &mData[i];
        if (rec->mField00 == key->mField00 &&
            rec->mField08 == key->mField08 &&
            rec->mField10 == key->mField10)
            index = static_cast<int>(i);
    }
    return index;
}
}   // namespace f4m_1424d2470

// @f4 0x1424d24c0
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSPathSmootherPOV> >   bstarray.h:676
namespace f4m_1424d24d0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// A point of view along a smoothed path, kept on the thread's scrap heap.  src: PC_PDB_2019 (class name)
struct BSPathSmootherPOV {
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pvMem); }
};

// src: PC_PDB_2019 0x1424d24d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSPathSmootherPOV>&);
}   // namespace f4m_1424d24d0

// @f4 0x1424d2550
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::GetOrCreateAStarNode<CopyConstructNodeHelper<BSPathSmootherPOVNode,BSPathSmootherPOVLink> >   astarsearch.h:610
namespace f4m_1424d2560 {
// src: PC_PDB_2019 0x1424d2560

enum CREATE_ASTARNODE_RESULT {
    CREATE_ASTARNODE_RESULT_CREATED = 0,
    CREATE_ASTARNODE_RESULT_UPDATED = 1,
    CREATE_ASTARNODE_RESULT_OLD_BETTER = 2
};

struct Ndv1424d2560 {
    void* ptr;
    unsigned int value;
};

struct Node1424d2560 {
    float fCost;
    float fHeuristic;
    Ndv1424d2560 nodeData;
    char pad[0x60];
    unsigned __int64 iKey;
    Node1424d2560* pParent;
    Node1424d2560** ppPrev;
    Node1424d2560* pNext;
};

struct Helper1424d2560 {
    void* arena;
    Ndv1424d2560* rNodeData;
};

struct Search1424d2560 {
    char pad[0x50];
    void* map;
};

bool BSTBTreePolicy_GetAtImpl(void* map, unsigned __int64 const& key, Node1424d2560*& out);
Node1424d2560* BSTObjectArena_Reserve(void* arena);
void BSTBTreePolicy_SetAtImpl(void* map, unsigned __int64 const& key, Node1424d2560* const& out);

CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode(
    Search1424d2560* self,
    unsigned __int64 aiKey,
    float afCost,
    Helper1424d2560 const& arHelper,
    Node1424d2560*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT result;
    if (BSTBTreePolicy_GetAtImpl(&self->map, aiKey, arpRetNode)) {
        Node1424d2560* node = arpRetNode;
        if (afCost >= node->fCost) {
            result = CREATE_ASTARNODE_RESULT_OLD_BETTER;
            goto done;
        }
        if (node->ppPrev)
            *node->ppPrev = node->pNext;
        if (node->pNext)
            node->pNext->ppPrev = node->ppPrev;
        node->ppPrev = 0;
        node->pNext = 0;
        arpRetNode->fCost = afCost;
        result = CREATE_ASTARNODE_RESULT_UPDATED;
        goto done;
    }

    Ndv1424d2560 const* pData = arHelper.rNodeData;
    Node1424d2560* zeroNode = 0;
    Node1424d2560* node = BSTObjectArena_Reserve(arHelper.arena);
    if (node) {
        node->fCost = 0.0f;
        node->fHeuristic = 0.0f;
        node->nodeData.ptr = pData->ptr;
        unsigned int* pValue = &node->nodeData.value;
        *pValue = pData->value;
        node->iKey = 0;
        node->pParent = 0;
        node->ppPrev = 0;
        node->pNext = 0;
    } else {
        node = zeroNode;
    }
    arpRetNode = node;
    node->iKey = aiKey;
    arpRetNode->fCost = afCost;
    BSTBTreePolicy_SetAtImpl(&self->map, aiKey, arpRetNode);
    result = CREATE_ASTARNODE_RESULT_CREATED;
done:
    return result;
}
}   // namespace f4m_1424d2560

// @f4 0x1424d2670
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::GetPathToNode<BSScrapArrayAllocator>   astarsearch.h:450
namespace f4m_1424d2680 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424d2680Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1424d2680Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

const uint32_t kUnknown1424d2680Reserve = 0x20;

// A BSScrapArray of items of the given size.
template <class T>
struct Unknown1424d2680Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t needed = base.size + count;
        if (needed > allocator.capacity) {
            Unknown1424d2680Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &allocator;
            BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, needed, sizeof(T));
            functor.vtable = DAT_142c496c8;
        }
    }

    uint32_t AddUninitialized()
    {
        Unknown1424d2680Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        return index;
    }

    void Push(const T& item)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The key of a node.
struct Unknown1424d2680Key {
    Unknown1424d2680Key(const Unknown1424d2680Key& other) : unk00(other.unk00), unk08(other.unk08) {}

    void* unk00;
    uint32_t unk08;
};

// The value of a node (0x60 bytes).
struct Unknown1424d2680Value {
    uint64_t unk00;
    uint64_t unk08;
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
};

// A node of a singly linked list.
struct Unknown1424d2680Node {
    uint64_t unk00;
    Unknown1424d2680Key key;
    Unknown1424d2680Value value;
    uint64_t unk78;
    Unknown1424d2680Node* next;
};

typedef Unknown1424d2680Array<Unknown1424d2680Key> Unknown1424d2680Keys;
typedef Unknown1424d2680Array<Unknown1424d2680Value> Unknown1424d2680Values;

void BSTArray_ConstructItems(Unknown1424d2680Values* values, uint32_t index, uint32_t count, const Unknown1424d2680Value* source);
void Reverse_f(Unknown1424d2680Keys* keys);
void ArrayReverse_f(Unknown1424d2680Values* values, uint32_t first, uint32_t last);

class Unknown1424d2680 {
public:
    void AStarSearch_GetPathToNode(Unknown1424d2680Node* node, Unknown1424d2680Keys* keys, Unknown1424d2680Values* values);
};

// Copies the keys and values of the list starting at node into the two arrays, then sorts them.
void Unknown1424d2680::AStarSearch_GetPathToNode(Unknown1424d2680Node* node, Unknown1424d2680Keys* keys, Unknown1424d2680Values* values)
{
    if (node) {
        keys->Clear();
        values->Clear();
        keys->Reserve(kUnknown1424d2680Reserve);
        values->Reserve(kUnknown1424d2680Reserve);
        while (node->next) {
            keys->Push(node->key);
            uint32_t index = values->AddUninitialized();
            if (index != 0xffffffff) {
                BSTArray_ConstructItems(values, index, 1, &node->value);
            }
            node = node->next;
        }
        keys->Push(node->key);
        Reverse_f(keys);
        uint32_t count = values->base.size;
        if (count > 1) {
            ArrayReverse_f(values, 0, count - 1);
        }
    }
}
}   // namespace f4m_1424d2680

// @f4 0x1424d2870
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEn   bstbtree.h:531
namespace f4m_1424d2880 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 41);
      BSTBTreePolicy_ShiftRight(page, last, 41);
      putEntry(page, last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 42);
        BSTBTreePolicy_MoveToNode(right, 0, page, 43, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        BSTBTreePolicy_MoveToNode(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1424d2880

// @f4 0x1424d2ba0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEn   bstbtree.h:461
namespace f4m_1424d2bb0 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool BSTBTreePolicy_InsertEntry(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = BSTBTreePolicy_InsertEntry(pool, base, &count, &result, first, second, &item, flag);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = result.first;
        block->word8 = result.second;
        block->word548 = result.third;
        *slot = block;
    }
    pool->total += item.count;
    return found;
}
}   // namespace f4m_1424d2bb0

// @f4 0x1424d2c90
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEn   bstbtree.h:507
namespace f4m_1424d2ca0 {
// BSTBTreePolicy_InsertEntryAtRoot: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_2. The pool and its pages
// are private stand-ins in own words (the page layout as BSTBTreePolicy_MoveToNode_2 copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_2(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, bool flag)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    BSTBTreePolicy_InsertEntry_2(this, &current, first, second, third, flag);
}
}   // namespace f4m_1424d2ca0

// @f4 0x1424d2d40
// QuickSort<AngleSinCosArc,int __cdecl(AngleSinCosArc const &,AngleSinCosArc const &),BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1424d2d50 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1424d2d50

// @f4 0x1424d2de0
// Reverse<BSPathSmootherPOVNode,BSScrapArrayAllocator>   bstarrayalg.inl:415
namespace f4m_1424d2df0 {
void BSTArrayInternal_SwapElements(void* a, void* b, void* tmp, unsigned long long size);

struct Elem { char b[16]; };
struct Arr_1424d2df0 {
    char pad0[8];
    Elem* data;
    char pad10[8];
    unsigned int count;

    void Reverse_f();
};

void Arr_1424d2df0::Reverse_f()
{
    unsigned int n = count;
    if (n > 1) {
        unsigned int lo = 0;
        unsigned int hi = n - 1;
        while (lo < hi) {
            char tmp[16];
            BSTArrayInternal_SwapElements(&data[lo], &data[hi], tmp, 16);
            ++lo;
            --hi;
        }
    }
}
}   // namespace f4m_1424d2df0

// @f4 0x1424d2e40
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::Search<B   bstbtree.h:966
namespace f4m_1424d2e50 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode
{
    BTreeEntry Entries[84];
    BTreeNode* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x1424d2e50
bool BTreeNode::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace f4m_1424d2e50

// @f4 0x1424d2ee0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::Search<BSScrapArrayAllocator>   astarsearch.h:404
namespace f4m_1424d2ef0 {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;
class BSScrapArrayAllocator;

namespace BSPathManagerUtils
{
	bool QIsTaskletThread();
}

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Node, class Link> class AStarNode;

template <class Node, class Link, int N> class AStarSearch
{
public:
	virtual ~AStarSearch();

	template <class Alloc> bool Search(BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray,
		bool abReturnBestPathIfFailed);

	AStarNode<Node, Link>* BuildNodePath();
	template <class Alloc> void GetPathToNode(const AStarNode<Node, Link>* apNode, BSTArray<Node, Alloc>& aReturnArray,
		BSTArray<Link, Alloc>& aReturnLinkArray);

	char pad008[0x110 - 0x8];
	AStarNode<Node, Link>* pBestNodeSoFar;
	AStarNode<Node, Link>* pLastSearchedNode;
	char pad120[0x1a8 - 0x120];
	bool bIsRunningInTasklet;
};

// src: PC_PDB_2019 0x1424d2ef0 (BSPathfinding/BSPathSmootherPOV.cpp)
template <class Node, class Link, int N> template <class Alloc> bool AStarSearch<Node, Link, N>::Search(
	BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray, bool abReturnBestPathIfFailed)
{
	bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();
	AStarNode<Node, Link>* pNode = BuildNodePath();
	abReturnBestPathIfFailed = pNode ? true : (abReturnBestPathIfFailed ? (pNode = pBestNodeSoFar, false) : false);
	if (pNode && !pLastSearchedNode)
		GetPathToNode(pNode, aReturnArray, aReturnLinkArray);
	return abReturnBestPathIfFailed;
}

template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::Search<BSScrapArrayAllocator>(
	BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>& aReturnArray,
	BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>& aReturnLinkArray, bool abReturnBestPathIfFailed);
}   // namespace f4m_1424d2ef0

// @f4 0x1424d2f80
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::SetAtImp   bstbtree.h:251
namespace f4m_1424d2f90 {
void* BSTBTreePolicy_InsertEntryAtRoot(void* object, void* first, void* second, void* third, bool flag);

// Calls BSTBTreePolicy_InsertEntryAtRoot with every argument passed through and the flag cleared.
void* BSTBTreePolicy_SetAtImpl_2(void* object, void* first, void* second, void* third)
{
    return BSTBTreePolicy_InsertEntryAtRoot(object, first, second, third, false);
}
}   // namespace f4m_1424d2f90

// @f4 0x1424d2ff0
// AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>   astarqueue.h:77
namespace f4m_1424d3000 {
// Sets the first float to -1 and clears the 0xA0 bytes after it (from +0x8); returns the object.
char* AStarQueue_ctor(char* object)
{
    *reinterpret_cast<float*>(object) = -1.0f;
    memset(object + 8, 0, 0xA0);
    return object;
}
}   // namespace f4m_1424d3000

// @f4 0x1424d3110
// BSScrapArray<BSPathSmootherPOV *>::BSScrapArray<BSPathSmootherPOV *>   bsscraparray.inl:23
namespace f4m_1424d3120 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1424d3120

// @f4 0x1424d3140
// BSScrapArray<BSNavmesh *>::BSScrapArray<BSNavmesh *>   bsscraparray.inl:35
namespace f4m_1424d3150 {
class BSNavmesh;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSNavmesh*>: a BSTArray<BSNavmesh*, BSScrapArrayAllocator>.
class BSNavmeshPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshPtrScrapArray* BSNavmeshPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSNavmesh*));
    return this;
}
}   // namespace f4m_1424d3150

// @f4 0x1424d31b0
// BSScrapArray<AngleSinCosArc>::BSScrapArray<AngleSinCosArc>   bsscraparray.inl:35
namespace f4m_1424d31c0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AngleSinCosArc>: a BSTArray<AngleSinCosArc, BSScrapArrayAllocator>.
class AngleSinCosArcScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AngleSinCosArcScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AngleSinCosArcScrapArray* AngleSinCosArcScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 20  /* sizeof(AngleSinCosArc) */);
    return this;
}
}   // namespace f4m_1424d31c0

// @f4 0x1424d3220
// BSScrapArray<BSFastNavmeshEdgeLocation>::BSScrapArray<BSFastNavmeshEdgeLocation>   bsscraparray.inl:23
namespace f4m_1424d3230 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1424d3230

// @f4 0x1424d3250
// BSScrapArray<BSPathSmootherPOVLink>::BSScrapArray<BSPathSmootherPOVLink>   bsscraparray.inl:35
namespace f4m_1424d3260 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct __declspec(align(8)) BSScrapArrayAllocator
{
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSScrapArray<BSPathSmootherPOVLink>  // src: PDB 1.10.155
struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* apFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);

// BSScrapArray<BSPathSmootherPOVLink>::BSScrapArray  // src: PDB 1.10.155
ScrapArray* BSScrapArray_ctor_3(ScrapArray* apArray, uint32_t auiReserveSize)
{
    apArray->allocator.pScrapHeap = nullptr;
    apArray->allocator.pBuffer = nullptr;
    apArray->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&apArray->base);

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = DAT_142c49db8;
    arFunctor.pAllocator = &apArray->allocator;
    BSTArrayBase_InitialReserve(&apArray->base, &arFunctor, auiReserveSize, 0x60);
    return apArray;
}
}   // namespace f4m_1424d3260

// @f4 0x1424d32c0
// BSScrapArray<BSPathSmootherPOVNode>::BSScrapArray<BSPathSmootherPOVNode>   bsscraparray.inl:35
namespace f4m_1424d32d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSPathSmootherPOVNode>: a BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>.
class BSPathSmootherPOVNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVNodeScrapArray* BSPathSmootherPOVNodeScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSPathSmootherPOVNode) */);
    return this;
}
}   // namespace f4m_1424d32d0

// @f4 0x1424d3330
// BSScrapArray<PathEdgeVert>::BSScrapArray<PathEdgeVert>   bsscraparray.inl:35
namespace f4m_1424d3340 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<PathEdgeVert>: a BSTArray<PathEdgeVert, BSScrapArrayAllocator>.
class PathEdgeVertScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    PathEdgeVertScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathEdgeVertScrapArray* PathEdgeVertScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(PathEdgeVert) */);
    return this;
}
}   // namespace f4m_1424d3340

// @f4 0x1424d33a0
// BSScrapArray<StaticAvoidNode>::BSScrapArray<StaticAvoidNode>   bsscraparray.inl:35
namespace f4m_1424d33b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<StaticAvoidNode>: a BSTArray<StaticAvoidNode, BSScrapArrayAllocator>.
class StaticAvoidNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    StaticAvoidNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
StaticAvoidNodeScrapArray* StaticAvoidNodeScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 20  /* sizeof(StaticAvoidNode) */);
    return this;
}
}   // namespace f4m_1424d33b0

// @f4 0x1424d3410
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1424d3420 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1424d3420

// @f4 0x1424d3440
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:43
namespace f4m_1424d3450 {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Sets the first field to 0x80000000 and constructs the array at +0x68; returns the object.
char* BSTArray_ctor_2(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x68);
    return object;
}
}   // namespace f4m_1424d3450

// @f4 0x1424d3470
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::BSTArray<BSNavmesh *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1424d3480 {
class BSNavmesh;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
class BSNavmeshPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshPtrScrapBSTArray* BSNavmeshPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSNavmesh*));
    return this;
}
}   // namespace f4m_1424d3480

// @f4 0x1424d34e0
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::BSTArray<AngleSinCosArc,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1424d34f0 {
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct BSTArrayBaseInit_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBaseInit_FUN_141b10d00() throw();
    void BSTArrayBase_InitialReserve(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

class ScrapArray_FUN_1424d34f0 : public BSScrapArrayAllocator
{
public:
    ScrapArray_FUN_1424d34f0(uint32_t capacity) throw();

    BSTArrayBaseInit_FUN_141b10d00 base;    // 0x18
};

ScrapArray_FUN_1424d34f0::ScrapArray_FUN_1424d34f0(uint32_t capacity) throw()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    base.BSTArrayBase_InitialReserve(functor, capacity, 0x14);
}
}   // namespace f4m_1424d34f0

// @f4 0x1424d3550
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1424d3560 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_3(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1424d3560

// @f4 0x1424d3580
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1424d3590 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
class BSPathSmootherPOVLinkScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVLinkScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVLinkScrapBSTArray* BSPathSmootherPOVLinkScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 96  /* sizeof(BSPathSmootherPOVLink) */);
    return this;
}
}   // namespace f4m_1424d3590

// @f4 0x1424d35f0
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1424d3600 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
class BSPathSmootherPOVNodeScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVNodeScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVNodeScrapBSTArray* BSPathSmootherPOVNodeScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSPathSmootherPOVNode) */);
    return this;
}
}   // namespace f4m_1424d3600

// @f4 0x1424d3660
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::BSTArray<PathEdgeVert,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1424d3670 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
class PathEdgeVertScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    PathEdgeVertScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathEdgeVertScrapBSTArray* PathEdgeVertScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(PathEdgeVert) */);
    return this;
}
}   // namespace f4m_1424d3670

// @f4 0x1424d36d0
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::BSTArray<StaticAvoidNode,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1424d36e0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
class StaticAvoidNodeScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    StaticAvoidNodeScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
StaticAvoidNodeScrapBSTArray* StaticAvoidNodeScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 20  /* sizeof(StaticAvoidNode) */);
    return this;
}
}   // namespace f4m_1424d36e0

// @f4 0x1424d3760
// BSTBTree<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTree<unsig   bstbtree.h:1212
namespace f4m_1424d3770 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_1424d3770
{
    void* entries[168];
    PoolBlock_1424d3770* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_1424d3770* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_1424d3770* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_1424d3770* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_1424d3770
{
    void* header;
    BlockPool pool;
};

PoolOwner_1424d3770* BSTBTree_ctor(PoolOwner_1424d3770* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_1424d3770

// @f4 0x1424d37c0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTree   bstbtree.h:212
namespace f4m_1424d37d0 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* BSTObjectArenaHeapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace f4m_1424d37d0

// @f4 0x1424d3810
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStar   bsthashmap.h:151
namespace f4m_1424d3820 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_1424d3820
{
    void* entries[168];
    PoolBlock_1424d3820* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_1424d3820* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_1424d3820* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_1424d3820* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_1424d3820
{
    void* header;
    BlockPool pool;
};

PoolOwner_1424d3820* BSTHashMapBase_ctor(PoolOwner_1424d3820* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_1424d3820

// @f4 0x1424d3890
// BSTSmallArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,12>::BSTSmallArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,12>   bstsmallarray.inl:129
namespace f4m_1424d38a0 {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Marks the first field with 0x80000000, constructs the array at +0x68 and returns the object.
char* BSTSmallArray_ctor(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x68);
    return object;
}
}   // namespace f4m_1424d38a0

// @f4 0x1424d3ba0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::~AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>   astarsearch.h:290
namespace f4m_1424d3bb0 {
// The class's vtable, installed while its members are torn down.
// src: RTTI (AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>)
extern "C" char DAT_14302e7b0[];

// Releases the small array's storage.  src: traced callee
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);

// Trivial array-base destructor.  src: traced callee
extern "C" void BSTArrayBase_dtor(void* base);

// Destroys the members at 0x50 and 0x10.  src: traced callee
extern "C" void BSTBTreePolicy_dtor(void* member);
extern "C" void BSTObjectArena_dtor(void* member);

// A small array: flags at 0, an inline block or heap pointer at 8, and the
// element count at 0x68.  src: reasoned name
struct SmallArray {
    uint32_t flags;            // 0x000
    uint32_t capacity;         // 0x004
    void* data;                // 0x008
    uint8_t pad10[0x58];       // 0x010
    uint32_t count;            // 0x068
};

// The object being destroyed.  src: RTTI (AStarSearch)
struct SearchObject {
    void* vtable;              // 0x000
    uint8_t pad08[0x08];       // 0x008
    uint8_t member10[1];       // 0x010
    uint8_t pad11[0x3f];       // 0x011
    uint8_t member50[1];       // 0x050
    uint8_t pad51[0xe7];       // 0x051
    SmallArray array;          // 0x138
};

// Tears the object down, releasing its arrays and members.
// src: RTTI (AStarSearch)
void AStarSearch_dtor(SearchObject* self)
{
    *(void**)self = DAT_14302e7b0;

    SmallArray* array = &self->array;
    void* data = (array->flags & 0x80000000u) != 0
        ? (void*)&array->data
        : array->data;
    if (data != NULL) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);

    BSTBTreePolicy_dtor(self->member50);
    BSTObjectArena_dtor(self->member10);
}
}   // namespace f4m_1424d3bb0

// @f4 0x1424d3c10
// BSScrapArray<BSPathSmootherPOV *>::~BSScrapArray<BSPathSmootherPOV *>
namespace f4m_1424d3c20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3c20

// @f4 0x1424d3c40
// BSScrapArray<BSNavmesh *>::~BSScrapArray<BSNavmesh *>
namespace f4m_1424d3c50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3c50

// @f4 0x1424d3c70
// BSScrapArray<AngleSinCosArc>::~BSScrapArray<AngleSinCosArc>
namespace f4m_1424d3c80 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3c80

// @f4 0x1424d3ca0
// BSScrapArray<BSPathSmootherPOVLink>::~BSScrapArray<BSPathSmootherPOVLink>
namespace f4m_1424d3cb0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3cb0

// @f4 0x1424d3cd0
// BSScrapArray<BSPathSmootherPOVNode>::~BSScrapArray<BSPathSmootherPOVNode>
namespace f4m_1424d3ce0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_5();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_5()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3ce0

// @f4 0x1424d3d00
// BSScrapArray<PathEdgeVert>::~BSScrapArray<PathEdgeVert>
namespace f4m_1424d3d10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_6();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_6()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3d10

// @f4 0x1424d3d30
// BSScrapArray<StaticAvoidNode>::~BSScrapArray<StaticAvoidNode>
namespace f4m_1424d3d40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_7();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_7()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3d40

// @f4 0x1424d3d60
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::~BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3d70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3d70

// @f4 0x1424d3d90
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::~BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:155
namespace f4m_1424d3da0 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424d3da0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424d3da0 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_1424d3da0 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_1424d3da0::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1424d3da0

// @f4 0x1424d3dd0
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::~BSTArray<BSNavmesh *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3de0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3de0

// @f4 0x1424d3e00
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::~BSTArray<AngleSinCosArc,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3e10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3e10

// @f4 0x1424d3e30
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::~BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3e40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_5();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_5()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3e40

// @f4 0x1424d3e60
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::~BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3e70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_6();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_6()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3e70

// @f4 0x1424d3e90
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::~BSTArray<PathEdgeVert,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3ea0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_7();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_7()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3ea0

// @f4 0x1424d3ec0
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::~BSTArray<StaticAvoidNode,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424d3ed0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_8();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_8()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424d3ed0

// @f4 0x1424d3f20
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::~BSTBTre   bstbtree.h:237
namespace f4m_1424d3f30 {
// One key/value slot of a tree node.
struct TreeEntry {
    uint64_t key;
    uint64_t value;
};

// Tree node: 84 entries, 85 children, entry count.
struct TreeNode {
    TreeEntry entries[84];
    TreeNode* children[85];  // +0x540; children[0] links free nodes
    uint32_t count;          // +0x7e8
};

// Empty visitor handed to the subtree release.
struct TreeClearVisitor {
};

// Ordered tree with a pool of free nodes.
struct NodeTree {
    uint32_t size;
    uint32_t unk04;
    TreeNode* root;       // +0x08
    TreeNode* freeNodes;  // +0x10

    void BSTBTreePolicy_ClearNode(TreeNode** child, TreeClearVisitor& visitor, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_dtor();
};

// Releases every node: the root's subtrees, the root, then the free-node list.
void NodeTree::BSTBTreePolicy_dtor() {
    TreeNode* node = root;
    if (node) {
        uint32_t count = node->count;
        if (count) {
            TreeClearVisitor visitor;
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(child, visitor, true);
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode(child, visitor, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(node);
        unk04 -= 0x54;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* freeNode = freeNodes;
    while (freeNode) {
        TreeNode* current = freeNode;
        freeNode = freeNode->children[0];
        BSTObjectArenaHeapAlloc_Deallocate(current);
    }
    size = 0;
}
}   // namespace f4m_1424d3f30

// @f4 0x1424d3fe0
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>   bstobjectarena.h:149
namespace f4m_1424d3ff0 {
struct Slot_1424d3ff0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18;
};

struct Block_1424d3ff0 {
    Slot_1424d3ff0 slots[512];
    Block_1424d3ff0* next;
};

struct BlockQueue_1424d3ff0 {
    Block_1424d3ff0* head;
    Block_1424d3ff0** tailPtr;
    Block_1424d3ff0* tail;
    Block_1424d3ff0* freeList;
    Slot_1424d3ff0* writeCur;
    Slot_1424d3ff0* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_1424d3ff0* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1424d3ff0::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_1424d3ff0* end = reinterpret_cast<Slot_1424d3ff0*>(&head->next);
        if (readCur >= end) {
            Block_1424d3ff0* next = *reinterpret_cast<Block_1424d3ff0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1424d3ff0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1424d3ff0* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1424d3ff0

// @f4 0x1424d40e0
// BSTSmallArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,12>::~BSTSmallArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,12>
namespace f4m_1424d40f0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424d40f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424d40f0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1424d40f0 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_1424d40f0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1424d40f0

// @f4 0x1424d4130
// BSPathSmootherPOV::operator new   bspathsmootherpovdata.h:89
namespace f4m_1424d4140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSPathSmootherPOV_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1424d4140

// @f4 0x1424d4180
// BSPathSmootherPOV::operator delete   bspathsmootherpovdata.h:93
namespace f4m_1424d4190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSPathSmootherPOV_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1424d4190

// @f4 0x1424d4390
// BSContainer::ArrayElementDeleter<BSPathSmootherPOV>::operator()   bstarrayalg.h:114
namespace f4m_1424d43a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

uint32_t BSContainer_ArrayElementDeleter_op_call(void*, void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), object);
    return 1;
}
}   // namespace f4m_1424d43a0

// @f4 0x1424d4410
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::`scalar deleting destructor'
namespace f4m_1424d4420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424d4420

// @f4 0x1424d4460
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::`scalar deleting destructor'
namespace f4m_1424d4470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void AStarSearch_dtor(void*, int);

void* AStarSearch_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AStarSearch_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424d4470

// @f4 0x1424d44c0
// BSPathSmootherPOVSearch::`scalar deleting destructor'
namespace f4m_1424d44d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathSmootherPOVSearch_dtor(void*, int);

void* BSPathSmootherPOVSearch_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathSmootherPOVSearch_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424d44d0

// @f4 0x1424d4520
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424d4530 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1424d4530

// @f4 0x1424d4580
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::Add   bstarray.inl:584
namespace f4m_1424d4590 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<96> SmallPointerStorage_1424d4590;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1424d4590> SmallPointerAllocator_1424d4590;

// An array of up to 12 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1424d4590 : public SmallPointerStorage_1424d4590
{
public:
    BSTArrayBase base;  // 0x68
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(SmallPointerArray_1424d4590* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1424d4590 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1424d4590

// @f4 0x1424d4600
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424d4610 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_4(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1424d4610

// @f4 0x1424d4660
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424d4670 {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_5(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x60));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_1424d4670

// @f4 0x1424d46d0
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424d46e0 {
// BSPathSmootherPOVNode
struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathSmootherPOVNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathSmootherPOVNodeArrayScrap::Add(const BSPathSmootherPOVNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOVNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathSmootherPOVNode*>(data)[index]) BSPathSmootherPOVNode(item);
    }
    return index;
}
}   // namespace f4m_1424d46e0

// @f4 0x1424d4740
// AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::AddNode   astarqueue.h:101
namespace f4m_1424d4750 {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;

// src: PC_PDB_2019 (AStarNode<Node, Link>, reduced to the fields used here)
template <class Node, class Link>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    char NodeData[0x78 - 0x08];      // 08 NodeData, ParentLink
    unsigned __int64 iKey;           // 78
    AStarNode* pParentAStarNode;     // 80
    AStarNode** ppPrevNode;          // 88
    AStarNode* pNextNode;            // 90
};

// src: PC_PDB_2019 (AStarQueue<Node, Link>): open list bucketed by fitness (cost + heuristic), each bucket sorted.
template <class Node, class Link>
class AStarQueue
{
public:
    enum { kNumBuckets = 20 };

    void AddNode(AStarNode<Node, Link>* apNode);

    float fMaxFitness;                               // 00
    AStarNode<Node, Link>* Buckets[kNumBuckets];     // 08
};

// src: PC_PDB_2019 0x1424d4750
template <class Node, class Link>
void AStarQueue<Node, Link>::AddNode(AStarNode<Node, Link>* apNode)
{
    float fFitness = apNode->fHeuristic + apNode->fCost;
    unsigned int uiBucket;
    if (fFitness >= fMaxFitness)
        uiBucket = kNumBuckets - 1;
    else
        uiBucket = (unsigned int)(fFitness * (float)(kNumBuckets - 1) / fMaxFitness);

    AStarNode<Node, Link>** ppNode = &Buckets[uiBucket];
    while (*ppNode) {
        if ((*ppNode)->fHeuristic + (*ppNode)->fCost >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode);
}   // namespace f4m_1424d4750

// @f4 0x1424d47d0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::AddNode   astarsearch.h:338
namespace f4m_1424d47e0 {
// Looks up or inserts an entry for a_key; a newly inserted entry gets a_value stored at +4 and is linked into the list
// at +0x68. Returns the entry, or null when the lookup fails.

struct Entry
{
	uint32_t unk00;  // 00
	float value;     // 04
};

struct EntryList
{
	void AStarQueue_AddNode(Entry* a_entry);
};

struct LookupContext
{
	void* storage;  // 00
	void* data;     // 08
};

struct Table1424d47e0
{
	int32_t AStarSearch_GetOrCreateAStarNode(uint64_t a_key, float a_weight, LookupContext* a_context, Entry** a_entry);
	Entry* AStarSearch_AddNode(uint64_t a_key, void* a_data, float a_weight, float a_value);

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint64_t unk20;     // 20
	uint64_t unk28;     // 28
	uint64_t unk30;     // 30
	uint64_t unk38;     // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t unk58;     // 58
	uint64_t unk60;     // 60
	EntryList unk68;    // 68
};

Entry* Table1424d47e0::AStarSearch_AddNode(uint64_t a_key, void* a_data, float a_weight, float a_value)
{
	Entry* entry = 0;
	LookupContext context = { &unk10, a_data };
	switch (AStarSearch_GetOrCreateAStarNode(a_key, a_weight, &context, &entry)) {
	case 0:
		entry->value = a_value;
		unk68.AStarQueue_AddNode(entry);
		return entry;
	case 1:
		return entry;
	case 2:
		return 0;
	default:
		return 0;
	}
}
}   // namespace f4m_1424d47e0

// @f4 0x1424d4850
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::AddStartNode   astarsearch.h:312
namespace f4m_1424d4860 {
void AStarSearch_AddStartNode(void* object, void* first, void* second, float start, float value);

// Calls AStarSearch_AddStartNode with a start of 0 and the given value, passing the other arguments through.
void AStarSearch_AddStartNode_2(void* object, void* first, void* second, float value)
{
    AStarSearch_AddStartNode(object, first, second, 0.0f, value);
}
}   // namespace f4m_1424d4860

// @f4 0x1424d4870
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::AddStartNode   astarsearch.h:323
namespace f4m_1424d4880 {
struct TreeNode {
    uint32_t unk00;
    float value;
};

struct NodeSearch {
    void* nodes;
    void* data;
};

struct WeightedTree;
uint32_t AStarSearch_GetOrCreateAStarNode(WeightedTree* tree, void* key, float weight, NodeSearch* search, TreeNode** node);

struct NodeHeap;
void AStarQueue_AddNode(NodeHeap* heap, TreeNode* node);

struct WeightedTree {
    TreeNode* AStarSearch_AddStartNode(void* key, void* data, float weight, float value);

    uint8_t unk000[0x10];
    uint8_t nodes[0x58];
    uint8_t heap[0xb8];
    TreeNode* root;
};

// Finds or inserts the node for the key; a new node takes the value and joins the heap.
TreeNode* WeightedTree::AStarSearch_AddStartNode(void* key, void* data, float weight, float value) {
    TreeNode* result = 0;
    TreeNode* node = 0;
    NodeSearch search;
    search.nodes = nodes;
    search.data = data;
    switch (AStarSearch_GetOrCreateAStarNode(this, key, weight, &search, &node)) {
    case 0:
        node->value = value;
        AStarQueue_AddNode(reinterpret_cast<NodeHeap*>(heap), node);
    case 1:
        result = node;
        break;
    case 2:
        result = 0;
        break;
    }
    if (!root) {
        root = result;
    }
    return result;
}
}   // namespace f4m_1424d4880

// @f4 0x1424d4900
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4910 {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOV*));
}
}   // namespace f4m_1424d4910

// @f4 0x1424d4940
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4950 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
};

struct Array_1424d4950 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to an array with a 0x60-byte inline buffer; returns its index.
uint32_t BSTArray_AddUninitialized(Array_1424d4950* array)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace f4m_1424d4950

// @f4 0x1424d4980
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4990 {
struct BSNavmesh;  // BSNavmesh
class ScrapHeap;

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
struct BSNavmeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmesh*));
}
}   // namespace f4m_1424d4990

// @f4 0x1424d49c0
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d49d0 {
struct AngleSinCosArc;  // AngleSinCosArc
class ScrapHeap;

// BSTArray<AngleSinCosArc, BSScrapArrayAllocator>
struct AngleSinCosArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AngleSinCosArcArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(AngleSinCosArc) */);
}
}   // namespace f4m_1424d49d0

// @f4 0x1424d4a00
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4a10 {
struct BSPathSmootherPOVLink;  // BSPathSmootherPOVLink
class ScrapHeap;

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
struct BSPathSmootherPOVLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVLinkArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSPathSmootherPOVLink) */);
}
}   // namespace f4m_1424d4a10

// @f4 0x1424d4a40
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4a50 {
struct BSPathSmootherPOVNode;  // BSPathSmootherPOVNode
class ScrapHeap;

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVNodeArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPathSmootherPOVNode) */);
}
}   // namespace f4m_1424d4a50

// @f4 0x1424d4a80
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4a90 {
struct PathEdgeVert;  // PathEdgeVert
class ScrapHeap;

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
struct PathEdgeVertArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathEdgeVertArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(PathEdgeVert) */);
}
}   // namespace f4m_1424d4a90

// @f4 0x1424d4ac0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::EntryAcc   bstbtree.h:151
namespace f4m_1424d4ad0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace f4m_1424d4ad0

// @f4 0x1424d4b10
// AStarNodeHeap<BSPathSmootherPOVNode,BSPathSmootherPOVLink,512>::AllocateNode   astarnodeheap.h:110
namespace f4m_1424d4b20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_NONE = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate_1424d4b20(const U& arU0);
};

// src: PC_PDB_2019 0x1424d4b20
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate_1424d4b20(const U& arU0)
{
    return new (Reserve()) T(arU0);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate_1424d4b20<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace f4m_1424d4b20

// @f4 0x1424d4b70
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::BuildNodePath   astarsearch.h:489
namespace f4m_1424d4b80 {
struct BSPathSmootherPOVNode
{
    char data[16];
};

struct BSPathSmootherPOVLink
{
    char data[96];
};

template <class N, class L>
class AStarNode
{
public:
    char data[152];
};

template <class N, class L>
class AStarQueue
{
public:
    AStarNode<N, L>* PopFront();
    __int64 data[0x15];
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 StartTime;      // 0x00
    __int64 TimeLimit;      // 0x08
};

class AStarSearchBase
{
public:
    unsigned int state;
};

template <class N, class L, int Size>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    AStarNode<N, L>* BuildNodePath();
    bool BuildPathStep();

    char pad10[0x68 - 0x10];
    AStarQueue<N, L> SearchQueue;           // 0x68
    AStarNode<N, L>* pBestNodeSoFar;        // 0x110
    AStarNode<N, L>* pLastSearchedNode;     // 0x118
    AStarNode<N, L>* pStartAStarNode;       // 0x120
    BSPrecisionTimer SearchTimer;           // 0x128
};

// src: PC_PDB_2019 0x1424d4b80
template <>
AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath()
{
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = SearchQueue.PopFront();
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* result = 0;
    bool done = false;
    while (!done)
    {
        if (!pLastSearchedNode)
            done = true;
        else if (SearchTimer.TimeLimit && BSPrecisionTimer::GetTimer() - SearchTimer.StartTime > SearchTimer.TimeLimit)
            done = true;
        else if (BuildPathStep())
        {
            result = pBestNodeSoFar;
            done = true;
        }
    }
    return result;
}
}   // namespace f4m_1424d4b80

// @f4 0x1424d4bf0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::BuildPathStart   astarsearch.h:502
namespace f4m_1424d4c00 {
void* AStarQueue_PopFront(void* member);

// Creates the object's cached entry from its member at +0x68 (AStarQueue_PopFront) unless it exists; stores it at +0x118
// and +0x110.
void AStarSearch_BuildPathStart(char* object)
{
    if (!*reinterpret_cast<void**>(object + 0x118)) {
        void* entry = AStarQueue_PopFront(object + 0x68);
        *reinterpret_cast<void**>(object + 0x118) = entry;
        *reinterpret_cast<void**>(object + 0x110) = entry;
    }
}
}   // namespace f4m_1424d4c00

// @f4 0x1424d4e10
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::CheckSearchTimer   astarsearch.h:237
namespace f4m_1424d4e20 {
int64_t BSPrecisionTimer_GetTimer();  // the current tick count

// Answers whether the timer's limit (+0x130) is set and more ticks than that have passed since its start (+0x128).
bool AStarSearch_CheckSearchTimer(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0x130);
    if (limit && BSPrecisionTimer_GetTimer() - *reinterpret_cast<int64_t*>(object + 0x128) > *reinterpret_cast<int64_t*>(object + 0x130)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424d4e20

// @f4 0x1424d4e50
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424d4e60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4e60

// @f4 0x1424d4e80
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::Clear   bstarray.inl:1188
namespace f4m_1424d4e90 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424d4e90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

struct SmallArray_1424d4e90 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_1424d4e90 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_1424d4e90::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1424d4e90

// @f4 0x1424d4ec0
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424d4ed0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4ed0

// @f4 0x1424d4ef0
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424d4f00 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4f00

// @f4 0x1424d4f20
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424d4f30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_5(bool enable);
};

void NiCamera::BSTArray_Clear_5(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4f30

// @f4 0x1424d4f50
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424d4f60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_6(bool enable);
};

void NiCamera::BSTArray_Clear_6(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4f60

// @f4 0x1424d4f80
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424d4f90 {
struct BufferHolder
{
    void* unk00;
    void* buffer;
    int unk10;
    int unk14;
    int count;
    void BSScrapArrayAllocator_Deallocate();
    void BSTArray_Clear_7(bool release);
};

// Empties the holder when it has a buffer: frees the buffer first when release is set, then clears the count.
void BufferHolder::BSTArray_Clear_7(bool release)
{
    if (buffer)
    {
        if (release)
            BSScrapArrayAllocator_Deallocate();
        count = 0;
    }
}
}   // namespace f4m_1424d4f90

// @f4 0x1424d4fb0
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_1424d4fc0 {
struct _1424d4fc0_Item {
    uint8_t data[0x98];
};

struct _1424d4fc0_Page {
    _1424d4fc0_Item items[512];
    _1424d4fc0_Page* next;
};


struct _1424d4fc0_ChunkQueue {
    _1424d4fc0_Page* head;
    _1424d4fc0_Page** tailNext;
    _1424d4fc0_Page* tail;
    _1424d4fc0_Page* freeList;
    _1424d4fc0_Item* headPtr;
    _1424d4fc0_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(_1424d4fc0_ChunkQueue* q, _1424d4fc0_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _1424d4fc0_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _1424d4fc0_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_1424d4fc0_Item*)nxt;
            }
            if (freeChunks) {
                BSTObjectArenaHeapAlloc_Deallocate(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _1424d4fc0_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_1424d4fc0_Item*)nxt;
        }
        if (freeChunks) {
            BSTObjectArenaHeapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _1424d4fc0_Page* nxt = freeList->next;
            BSTObjectArenaHeapAlloc_Deallocate(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_1424d4fc0

// @f4 0x1424d50e0
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_1424d50f0 {
void BSTObjectArena_RemoveHeadPage(void* allocator);

// Steps the allocator's cursor (+0x28) by one 0x98-byte item; past the end of the 0x13000-byte block (+0x0) moves on
// with BSTObjectArena_RemoveHeadPage. Lowers the count at +0x30 either way.
void BSTObjectArena_ClearFront(char** allocator)
{
    char* blockEnd = allocator[0] + 0x13000;
    char*& cursor = allocator[5];
    cursor += 0x98;
    if (cursor >= blockEnd) {
        BSTObjectArena_RemoveHeadPage(allocator);
    }
    --*reinterpret_cast<uint32_t*>(allocator + 6);
}
}   // namespace f4m_1424d50f0

// @f4 0x1424d5120
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearImp   bstbtree.h:401
namespace f4m_1424d5130 {
// BSTBTreePolicy_ClearImpl: empties a block pool: BSTBTreePolicy_ClearNode clears what hangs from its root; when asked to release, every block
// of its chain (linked at +0x540) is given back (BSTObjectArenaHeapAlloc_Deallocate); the count goes to 0. The pool and its blocks are
// private stand-ins in own words.

struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    void BSTBTreePolicy_ClearImpl(bool release);
    void BSTBTreePolicy_ClearNode(PoolRoot* root, uint32_t* scratch, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(PoolBlock* block);   // gives a block back

    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

void BlockPool::BSTBTreePolicy_ClearImpl(bool release)
{
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(&root, &scratch, release);
    if (release)
    {
        PoolBlock* block = blocks;
        while (block)
        {
            PoolBlock* freed = block;
            block = block->next;
            BSTObjectArenaHeapAlloc_Deallocate(freed);
        }
    }
    count = 0;
}
}   // namespace f4m_1424d5130

// @f4 0x1424d5180
// CopyConstructNodeHelper<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::Create   astarsearch.h:695
namespace f4m_1424d5190 {
// src: PC_PDB_2019 0x1424d5190

class BSPathSmootherPOV;

enum ANGLE_DIRECTION
{
    kAngleDirection_Forward,
    kAngleDirection_Backward
};

struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV* rPOV;  // +0x00
    ANGLE_DIRECTION eDir;           // +0x08

    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV), eDir(arOther.eDir)
    {
    }
};

struct AngleSinCos
{
    float fCos;  // +0x00
    float fSin;  // +0x04
};

struct BSFastNavmeshEdgeHandle
{
    unsigned __int64 uiHandle;  // +0x00
    unsigned __int64 uiCell;    // +0x08
    unsigned __int64 uiEdge;    // +0x10
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;  // +0x18
};

struct BSPathSmootherPOVLink
{
    AngleSinCos ExitAngle;                    // +0x00
    AngleSinCos EntryAngle;                   // +0x08
    BSFastNavmeshEdgeLocation ExitLocation;   // +0x10
    BSFastNavmeshEdgeLocation EntryLocation;  // +0x38
};

struct BSTObjectArenaHeapAlloc
{
};

template <class TNode, class TLink>
class AStarNode;

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap;

// One page buffer of AStarNode objects; Reserve hands out the next slot.
template <class T, class TAlloc, int uiBlockSize>
class BSTObjectArena
{
    template <class TNode, class TLink, int uiHeapBlockSize>
    friend class AStarNodeHeap;

private:
    void* Reserve();
};

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap
{
public:
    AStarNode<TNode, TLink>* Reserve()
    {
        return static_cast<AStarNode<TNode, TLink>*>(Arena.Reserve());
    }

private:
    BSTObjectArena<AStarNode<TNode, TLink>, BSTObjectArenaHeapAlloc, uiBlockSize> Arena;  // +0x00
};

template <class TNode, class TLink>
class AStarNode
{
public:
    AStarNode(const TNode& arNodeData)
        : fCost(0.0f),
          fHeuristic(0.0f),
          NodeData(arNodeData),
          iKey(0),
          pParentAStarNode(0),
          ppPrevNode(0),
          pNextNode(0)
    {
    }

    float fCost;                   // +0x00
    float fHeuristic;              // +0x04
    TNode NodeData;                // +0x08
    TLink ParentLink;              // +0x18
    unsigned __int64 iKey;         // +0x78
    AStarNode* pParentAStarNode;   // +0x80
    AStarNode** ppPrevNode;        // +0x88
    AStarNode* pNextNode;          // +0x90
};

template <class TNode, class TLink>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<TNode, TLink, 512>& rHeap;  // +0x00
    const TNode& rNodeData;                   // +0x08

    AStarNode<TNode, TLink>* Create() const;
};

template <class TNode, class TLink>
AStarNode<TNode, TLink>* CopyConstructNodeHelper<TNode, TLink>::Create() const
{
    // Q14: the pointer local keeps the node data live across Reserve, as the original does.
    const TNode* pData = &rNodeData;
    AStarNode<TNode, TLink>* pNode = rHeap.Reserve();
    return pNode ? new (pNode) AStarNode<TNode, TLink>(*pData) : 0;
}

template struct CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>;
}   // namespace f4m_1424d5190

// @f4 0x1424d51e0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::DeleteNo   bstbtree.h:1122
namespace f4m_1424d51f0 {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_1424d51f0

// @f4 0x1424d5290
// AngleSinCos::DivideBy2   anglesincos.h:198
namespace f4m_1424d52a0 {
struct AngleSinCos
{
    float fCos;
    float fSin;
    void DivideBy2();
};

extern float AngleSinCos_fAngleSinCosDefaultToleranceC;

static inline float InverseSquareRoot(float value)
{
    const float half = value * 0.5f;
    union { float f; int i; } u;
    u.f = value;

    u.i = 0x5f3759df - (u.i >> 1);
    const float estimate = u.f;
    return estimate * (1.5f - half * estimate * estimate);
}

// src: PC_PDB_2019 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    const float cosine = fCos + 1.0f;
    const float sine = fSin;
    const float inverseLength = InverseSquareRoot(sine * sine + cosine * cosine);
    if (inverseLength >= AngleSinCos_fAngleSinCosDefaultToleranceC * AngleSinCos_fAngleSinCosDefaultToleranceC)
    {
        fCos = cosine * inverseLength;
        fSin = sine * inverseLength;
    }
    else
    {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}
}   // namespace f4m_1424d52a0

// @f4 0x1424d5330
// AngleSinCos::GetAngle   anglesincos.h:180
namespace f4m_1424d5340 {
// src: reasoned - atan2f(self[1], self[0])
float AngleSinCos_GetAngle(float* self)
{
    return atan2f(self[1], self[0]);
}
}   // namespace f4m_1424d5340

// @f4 0x1424d53e0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::GetAtImp   bstbtree.h:338
namespace f4m_1424d53f0 {
struct BTreeEntry_1424d53f0
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode_1424d53f0
{
    BTreeEntry_1424d53f0 entries[84];   // 000
    BTreeNode_1424d53f0* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap_1424d53f0
{
    uint64_t unk00;   // 00
    BTreeNode_1424d53f0* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl(const BTreeMap_1424d53f0* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode_1424d53f0* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == key)
            {
                value = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1424d53f0

// @f4 0x1424d5560
// AngleSinCosArc::GetLength   anglesincos.h:480
namespace f4m_1424d5570 {
float AngleSinCosArc_GetAngleLength(void* object, float value);

// Returns AngleSinCosArc_GetAngleLength's result for the value, scaled by the value again.
float AngleSinCosArc_GetLength(void* object, float value)
{
    return AngleSinCosArc_GetAngleLength(object, value) * value;
}
}   // namespace f4m_1424d5570

// @f4 0x1424d56a0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::GetOrCreateAStarNode   astarsearch.h:733
namespace f4m_1424d56b0 {
struct Pair_1424d56b0 {
    void* member;
    void* extra;
};

void AStarSearch_GetOrCreateAStarNode(void* object, void* first, void* second, Pair_1424d56b0* pair, void* fourth);

// Calls AStarSearch_GetOrCreateAStarNode with a local pair of the object's member at +0x10 and the third argument.
void AStarSearch_GetOrCreateAStarNode_2(char* object, void* first, void* second, void* third, void* fourth)
{
    Pair_1424d56b0 pair;
    pair.member = object + 0x10;
    pair.extra = third;
    AStarSearch_GetOrCreateAStarNode(object, first, second, &pair, fourth);
}
}   // namespace f4m_1424d56b0

// @f4 0x1424d56d0
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424d56e0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1424d56e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1424d56e0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1424d56e0

// @f4 0x1424d5710
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424d5720 {
// BSTArray_InitialReserve_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d5720 {
    void BSTArray_InitialReserve_2(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d5720::BSTArray_InitialReserve_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 20);
}
}   // namespace f4m_1424d5720

// @f4 0x1424d5750
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424d5760 {
// BSTArray_InitialReserve_3: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 96-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d5760 {
    void BSTArray_InitialReserve_3(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d5760::BSTArray_InitialReserve_3(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 96);
}
}   // namespace f4m_1424d5760

// @f4 0x1424d5790
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424d57a0 {
// BSTArray_InitialReserve_4: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d57a0 {
    void BSTArray_InitialReserve_4(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d57a0::BSTArray_InitialReserve_4(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace f4m_1424d57a0

// @f4 0x1424d57d0
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424d57e0 {
// BSTArray_InitialReserve_5: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 40-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d57e0 {
    void BSTArray_InitialReserve_5(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d57e0::BSTArray_InitialReserve_5(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 40);
}
}   // namespace f4m_1424d57e0

// @f4 0x1424d5810
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424d5820 {
// BSTArray_InitialReserve_6: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d5820 {
    void BSTArray_InitialReserve_6(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d5820::BSTArray_InitialReserve_6(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 20);
}
}   // namespace f4m_1424d5820

// @f4 0x1424d5850
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424d5860 {
struct Array_1424d5860 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves `count` 0x14-byte items of the array at +0x8 from index `source` to index `target`.
void BSTArray_MoveItems(char* object, uint32_t target, uint32_t source, uint32_t count)
{
    Array_1424d5860* array = reinterpret_cast<Array_1424d5860*>(object + 8);
    array->MoveItems(array->data, target, source, count, 0x14);
}
}   // namespace f4m_1424d5860

// @f4 0x1424d5880
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::MoveToNo   bstbtree.h:952
namespace f4m_1424d5890 {
// BSTBTreePolicy_MoveToNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1424d5890

// @f4 0x1424d5920
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::NewNode   bstbtree.h:1100
namespace f4m_1424d5930 {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace f4m_1424d5930

// @f4 0x1424d5980
// AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::PopFront   astarqueue.h:131
namespace f4m_1424d5990 {
// src: PC_PDB_2019 0x1424d5990
struct BSPathSmootherPOVNode {
    char pad[16];
};

struct BSPathSmootherPOVLink {
    char pad[96];
};

template <class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
class AStarQueue {
public:
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    // src: PC_PDB_2019 0x1424d5990
    AStarNode<TNode, TEdge>* PopFront();
};

template <class TNode, class TEdge>
AStarNode<TNode, TEdge>* AStarQueue<TNode, TEdge>::PopFront()
{
    AStarNode<TNode, TEdge>* ret = 0;
    for (unsigned int i = 0; i < 20; ++i) {
        AStarNode<TNode, TEdge>** p = Buckets + i;
        if (*p) {
            ret = *p;
            if (ret->pNextNode) {
                ret->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            ret->ppPrevNode = 0;
            ret->pNextNode = 0;
            break;
        }
    }
    return ret;
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();
}   // namespace f4m_1424d5990

// @f4 0x1424d59f0
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1424d5a00 {
struct Record_1424d5a00
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_QAllocSize(const Record_1424d5a00* record)
{
    return record->unk10;
}
}   // namespace f4m_1424d5a00

// @f4 0x1424d5a00
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1424d5a10 {
struct Record_1424d5a10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_QAllocSize_2(const Record_1424d5a10* record)
{
    return record->unk10;
}
}   // namespace f4m_1424d5a10

// @f4 0x1424d5a10
// BSPathSmootherPOV::QAvoidActor   bspathsmootherpovdata.h:66
namespace f4m_1424d5a20 {
bool BSPathSmootherPOV_QAvoidActor(const unsigned int* value)
{
    return *value == 0x5u;
}
}   // namespace f4m_1424d5a20

// @f4 0x1424d5a20
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QCost   astarnode.h:192
namespace f4m_1424d5a30 {
struct UnkObject {
    float unk00;
};

float AStarNode_QCost(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1424d5a30

// @f4 0x1424d5a30
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::QEmpty   bstobjectarena.h:157
namespace f4m_1424d5a40 {
// BSTObjectArena_QEmpty: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object_1424d5a40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BSTObjectArena_QEmpty();
};

bool Object_1424d5a40::BSTObjectArena_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_1424d5a40

// @f4 0x1424d5a40
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QFitness   astarnode.h:221
namespace f4m_1424d5a50 {
// Returns the sum of the two floats at the start of the object (the second plus the first).
float AStarNode_QFitness(const float* pair)
{
    return pair[1] + pair[0];
}
}   // namespace f4m_1424d5a50

// @f4 0x1424d5a50
// BSPathSmootherPOV::QGoal   bspathsmootherpovdata.h:59
namespace f4m_1424d5a60 {
bool BSPathSmootherPOV_QGoal(const unsigned int* value)
{
    return *value == 0x3u;
}
}   // namespace f4m_1424d5a60

// @f4 0x1424d5a60
// BSPathSmootherPOV::QGoalAvoidHelper   bspathsmootherpovdata.h:69
namespace f4m_1424d5a70 {
bool BSPathSmootherPOV_QGoalAvoidHelper(const unsigned int* value)
{
    return *value == 0x9u;
}
}   // namespace f4m_1424d5a70

// @f4 0x1424d5a70
// BSPathSmootherPOV::QGoalEdgeHelper   bspathsmootherpovdata.h:65
namespace f4m_1424d5a80 {
bool BSPathSmootherPOV_QGoalEdgeHelper(const unsigned int* value)
{
    return *value == 0x7u;
}
}   // namespace f4m_1424d5a80

// @f4 0x1424d5a80
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QHeuristic   astarnode.h:206
namespace f4m_1424d5a90 {
struct S1424d5a90 { int f00; float value04; };
float AStarNode_QHeuristic(S1424d5a90* self) { return self->value04; }
}   // namespace f4m_1424d5a90

// @f4 0x1424d5a90
// BSTSingletonExplicit<IStaticAvoidNodeManager>::QInitialized   bstsingleton.h:341
namespace f4m_1424d5aa0 {
extern void* DAT_1459d75b8;

bool BSTSingletonExplicit_QInitialized()
{
    return DAT_1459d75b8 != 0;
}
}   // namespace f4m_1424d5aa0

// @f4 0x1424d5aa0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry::QKey   astarsearch.h:139
namespace f4m_1424d5ab0 {
struct Object_1424d5ab0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t AStarSearch_MapEntry_QKey(const Object_1424d5ab0* object)
{
    return object->value;
}
}   // namespace f4m_1424d5ab0

// @f4 0x1424d5ab0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::Node::QL   bstbtree.h:180
namespace f4m_1424d5ac0 {
// Returns pointer `index` of the pointer table at offset 0x540 of the object.
void* BSTBTreePolicy_Node_QLeftEntryNode(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index];
}
}   // namespace f4m_1424d5ac0

// @f4 0x1424d5ac0
// BSPathSmootherPOV::QLeftVert   bspathsmootherpovdata.h:60
namespace f4m_1424d5ad0 {
struct Obj {
    int m_value;
};

bool BSPathSmootherPOV_QLeftVert(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1424d5ad0

// @f4 0x1424d5ad0
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QNodeData   astarnode.h:154
namespace f4m_1424d5ae0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* AStarNode_QNodeData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1424d5ae0

// @f4 0x1424d5ae0
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QParentLink   astarnode.h:179
namespace f4m_1424d5af0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* AStarNode_QParentLink(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1424d5af0

// @f4 0x1424d5af0
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QParentLink   astarnode.h:173
namespace f4m_1424d5b00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* AStarNode_QParentLink_2(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1424d5b00

// @f4 0x1424d5b00
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::Node::QR   bstbtree.h:184
namespace f4m_1424d5b10 {
// Returns the pointer that follows entry `index` in the pointer table at offset 0x540 of the object.
void* BSTBTreePolicy_Node_QRightEntryNode(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index + 1];
}
}   // namespace f4m_1424d5b10

// @f4 0x1424d5b10
// BSPathSmootherPOV::QRightVert   bspathsmootherpovdata.h:61
namespace f4m_1424d5b20 {
bool BSPathSmootherPOV_QRightVert(const unsigned int* value)
{
    return *value == 0x1u;
}
}   // namespace f4m_1424d5b20

// @f4 0x1424d5b20
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::QSearchFinished   astarsearch.h:211
namespace f4m_1424d5b30 {
// Answers whether the object's pointer at offset 0x118 is null.
bool AStarSearch_QSearchFinished(void* object)
{
    return *reinterpret_cast<void**>(static_cast<char*>(object) + 0x118) == 0;
}
}   // namespace f4m_1424d5b30

// @f4 0x1424d5b30
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::QSearchStarted   astarsearch.h:210
namespace f4m_1424d5b40 {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

bool AStarSearch_QSearchStarted(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1424d5b40

// @f4 0x1424d5b40
// BSPathSmootherPOV::QStart   bspathsmootherpovdata.h:58
namespace f4m_1424d5b50 {
bool BSPathSmootherPOV_QStart(const unsigned int* value)
{
    return *value == 0x2u;
}
}   // namespace f4m_1424d5b50

// @f4 0x1424d5b50
// BSPathSmootherPOV::QStartAvoidHelper   bspathsmootherpovdata.h:68
namespace f4m_1424d5b60 {
bool BSPathSmootherPOV_QStartAvoidHelper(const unsigned int* value)
{
    return *value == 0x8u;
}
}   // namespace f4m_1424d5b60

// @f4 0x1424d5b60
// BSPathSmootherPOV::QStartEdgeHelper   bspathsmootherpovdata.h:64
namespace f4m_1424d5b70 {
bool BSPathSmootherPOV_QStartEdgeHelper(const unsigned int* value)
{
    return *value == 0x6u;
}
}   // namespace f4m_1424d5b70

// @f4 0x1424d5b70
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry::QValue   astarsearch.h:141
namespace f4m_1424d5b80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* AStarSearch_MapEntry_QValue(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1424d5b80

// @f4 0x1424d5b80
// BSPathSmootherPOV::QVert   bspathsmootherpovdata.h:62
namespace f4m_1424d5b90 {
bool BSPathSmootherPOV_QVert(const unsigned int* value)
{
    return *value <= 0x1u;
}
}   // namespace f4m_1424d5b90

// @f4 0x1424d5b90
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424d5ba0 {
class Container_1424d5ba0
{
public:
	void BSTArray_RemoveFast(uint32_t index, uint32_t count);

	char pad00[0x8];
	void* data;                 // 0x08
	char pad10[0x18 - 0x10];
	BSTArrayBase base;          // 0x18
};

void Container_1424d5ba0::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
	uint32_t moved = count;
	uint32_t tail = base.size - index - count;
	if (tail < moved)
		moved = tail;
	uint32_t newEnd = base.size - moved;
	base.MoveItems(data, index, newEnd, moved, 0x14);
	base.size -= count;
}
}   // namespace f4m_1424d5ba0

// @f4 0x1424d5bf0
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1424d5c00 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaHeapAlloc_Deallocate(void* block);
};

// A stand-in for AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> (152 bytes, read from the page size).  src: reasoned
struct AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem {
    uint8_t bytes[0x98];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        BSTObjectArenaHeapAlloc_Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1424d5c00

// @f4 0x1424d5cc0
// BSTObjectArena<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_1424d5cd0 {
struct ArenaEntry
{
    std::aligned_storage<0x98, 8>::type entryState;
};

struct ArenaBlock
{
    ArenaEntry entries[512];
    ArenaBlock* next;
};

struct EntryArena
{
    ArenaBlock* blocks;
    ArenaBlock** tailLink;
    ArenaBlock* active;
    ArenaBlock* recycled;
    ArenaEntry* cursor;
    ArenaEntry* firstEntry;
    uint32_t count;
};

ArenaBlock* BSTObjectArenaHeapAlloc_Allocate(EntryArena* arena, uint32_t size);

ArenaEntry* BSTObjectArena_Reserve(EntryArena* arena)
{
    ArenaBlock* active = arena->active;
    if (!active || arena->cursor == active->entries + 512)
    {
        ArenaBlock* block = arena->recycled;
        if (block)
        {
            arena->recycled = block->next;
        }
        else
        {
            block = BSTObjectArenaHeapAlloc_Allocate(arena, sizeof(ArenaBlock));
        }

        if (block)
        {
            block->next = 0;
            *arena->tailLink = block;
            arena->tailLink = &block->next;
        }

        arena->active = block;
        arena->cursor = block ? block->entries : 0;
        if (!arena->firstEntry)
        {
            arena->firstEntry = arena->cursor;
        }
    }

    ArenaEntry* entry = arena->cursor;
    ++arena->count;
    arena->cursor = entry + 1;
    return entry;
}
}   // namespace f4m_1424d5cd0

// @f4 0x1424d5d70
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424d5d80 {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(BSPathSmootherPOV*));
}
}   // namespace f4m_1424d5d80

// @f4 0x1424d5db0
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424d5dc0 {
struct BSPathSmootherPOVLink;  // BSPathSmootherPOVLink
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
struct BSPathSmootherPOVLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVLinkArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 96  /* sizeof(BSPathSmootherPOVLink) */);
}
}   // namespace f4m_1424d5dc0

// @f4 0x1424d5df0
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424d5e00 {
struct BSPathSmootherPOVNode;  // BSPathSmootherPOVNode
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVNodeArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSPathSmootherPOVNode) */);
}
}   // namespace f4m_1424d5e00

// @f4 0x1424d5e40
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::SetAtImp   bstbtree.h:259
namespace f4m_1424d5e50 {
struct TreeKey_1424d5e50 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_1424d5e50 {
    TreeKey_1424d5e50 keys[84];
    TreeNode_1424d5e50* children[85];
    uint32_t keyCount;
};

struct TreeSplit_1424d5e50 {
    TreeKey_1424d5e50 key;
    TreeNode_1424d5e50* right;
    TreeSplit_1424d5e50() : right(0) {}
};

struct TreePosition_1424d5e50 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1424d5e50(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1424d5e50;
void* BSTObjectArenaHeapAlloc_Allocate(Tree_1424d5e50* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_1424d5e50* tree, TreeNode_1424d5e50* node, uint32_t& splitNeeded,
                   TreeSplit_1424d5e50& split, const TreeKey_1424d5e50& key, const uint64_t& value,
                   TreePosition_1424d5e50& position, bool replace);

struct Tree_1424d5e50 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_1424d5e50* root;
    TreeNode_1424d5e50* freeList;

    TreeNode_1424d5e50* AllocNode() {
        TreeNode_1424d5e50* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1424d5e50*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl(Tree_1424d5e50* tree, const TreeKey_1424d5e50& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1424d5e50* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1424d5e50* oldRoot = tree->root;
    TreeSplit_1424d5e50 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1424d5e50 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_1424d5e50* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1424d5e50

// @f4 0x1424d6000
// BSTBTreePolicy<unsigned __int64,AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ShiftRig   bstbtree.h:883
namespace f4m_1424d6010 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, size_t destinationSize, const void* source,
                                                        size_t count);

// Shifts count elements starting at index up by one slot.
template <class T>
inline void ShiftUp(T* items, uint32_t index, uint32_t count)
{
    memmove_s(items + index + 1, count * sizeof(T), items + index, count * sizeof(T));
}

// A 16-byte entry.
struct Entry16
{
    uint64_t first;
    uint64_t second;
};

// Two parallel fixed arrays: 16-byte entries and their 8-byte keys.
struct ParallelArrays
{
    Entry16 entries[84];
    uint64_t pad540;
    uint64_t keys[84];  // 0x548

    void BSTBTreePolicy_ShiftRight(uint32_t first, uint32_t last);
};

// Shifts the entries and keys in [first, last) up by one slot.
void ParallelArrays::BSTBTreePolicy_ShiftRight(uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count != 0)
    {
        ShiftUp(entries, first, count);
        size_t index = first;
        memmove_s(&keys[index + 1], count * sizeof(uint64_t), &keys[index], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1424d6010

// @f4 0x1424d6080
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1424d6090 {
struct Item_1424d6090 {
    char bytes[0x14];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x14-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_Swap(char* array, uint32_t first, uint32_t second)
{
    Item_1424d6090* items = *reinterpret_cast<Item_1424d6090**>(array + 8);
    char scratch[0x14];
    BSTArrayInternal_SwapElements(&items[first], &items[second], scratch, 0x14);
}
}   // namespace f4m_1424d6090

// @f4 0x1424d60c0
// BSTArray<BSPathSmootherPOVLink,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1424d60d0 {
struct Item_1424d60d0 {
    char bytes[0x60];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x60-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_Swap_2(char* array, uint32_t first, uint32_t second)
{
    Item_1424d60d0* items = *reinterpret_cast<Item_1424d60d0**>(array + 8);
    char scratch[0x60];
    BSTArrayInternal_SwapElements(&items[first], &items[second], scratch, 0x60);
}
}   // namespace f4m_1424d60d0

// @f4 0x1424d6110
// BSTArray<BSPathSmootherPOVNode,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1424d6120 {
struct Item_1424d6120 {
    char bytes[0x10];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 16-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_Swap_3(char* array, uint32_t first, uint32_t second)
{
    Item_1424d6120* items = *reinterpret_cast<Item_1424d6120**>(array + 8);
    char scratch[0x10];
    BSTArrayInternal_SwapElements(&items[first], &items[second], scratch, 0x10);
}
}   // namespace f4m_1424d6120

// @f4 0x1424d6150
// BSTArrayInternal::SwapItems<AngleSinCosArc,20>::Swap   bstarray.inl:1231
namespace f4m_1424d6160 {
extern "C" void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t size);

// src: reasoned name — swaps one 20-byte element through a temporary buffer.
void SwapElement(void* first, void* second)
{
    char temporary[0x14];
    BSTArrayInternal_SwapElements(first, second, temporary, 0x14);
}
}   // namespace f4m_1424d6160

// @f4 0x1424d6170
// BSTArrayInternal::SwapItems<BSPathSmootherPOVLink,96>::Swap   bstarray.inl:1231
namespace f4m_1424d6180 {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x60-byte items with room for one item on the stack.
void BSTArrayInternal_SwapItems_Swap(void* target, void* source)
{
    char scratch[0x60];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x60);
}
}   // namespace f4m_1424d6180

// @f4 0x1424d6190
// BSTArrayInternal::SwapItems<BSPathSmootherPOVNode,16>::Swap   bstarray.inl:1231
namespace f4m_1424d61a0 {
// A 16-byte array element.
struct Element16
{
    uint64_t first;
    uint64_t second;
};

struct ArrayStorage;

void BSTArrayInternal_SwapElements(ArrayStorage* array, uint32_t index, Element16* scratch, uint32_t itemSize);

// Calls the shared array code for 16-byte elements, giving it a scratch element on the stack.
void BSTArrayInternal_SwapItems_Swap_2(ArrayStorage* array, uint32_t index)
{
    Element16 scratch;
    BSTArrayInternal_SwapElements(array, index, &scratch, sizeof(scratch));
}
}   // namespace f4m_1424d61a0

// @f4 0x142b39250
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b39260 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b39260

// @f4 0x142b39270
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b39280 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b39280

// @f4 0x142b39290
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b392a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b392a0

// @f4 0x142b39320
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b39330 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b39330

// @f4 0x142b39340
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b39350 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b39350
