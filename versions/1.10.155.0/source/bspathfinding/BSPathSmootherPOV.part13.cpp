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

// @f4 0x1424d5b80
// BSPathSmootherPOV::QVert   bspathsmootherpovdata.h:62
namespace f4m_1424d5b90 {
bool BSPathSmootherPOV_QVert(const unsigned int* value)
{
    return *value <= 0x1u;
}
}   // namespace f4m_1424d5b90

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
