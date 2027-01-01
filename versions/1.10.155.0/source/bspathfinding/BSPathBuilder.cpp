#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1425203e0
// CheckLineOfSightFilterMisc::CanCrossEdge   bspathbuilder.cpp:2085
namespace f4m_1425203f0 {
struct BSNavmeshTriangle
{
    uint16_t auiVertices[3];
    uint16_t auiEdges[3];
    uint32_t uiUnk0C;
    uint32_t uiFlags10;
    uint8_t uiFlags14;
    uint8_t uiPad15[3];
};

struct BSNavmesh
{
    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
    uint64_t uiUnk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    uint16_t uiTriIndex;

    const BSNavmeshTriangle& GetTriangle() const
    {
        return pNavmesh->pTriangles[uiTriIndex];
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex;
};

namespace BSPathing
{
struct CheckLineOfSightFilter
{
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge) = 0;
};
}

struct CheckLineOfSightFilterMisc : BSPathing::CheckLineOfSightFilter
{
    bool bIsLargeCreature;

    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge);
};

// src: PC_PDB_2019 0x1425203f0
bool CheckLineOfSightFilterMisc::CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge)
{
    const BSNavmeshTriangle& rTri = hMatchingEdge.GetTriangle();
    if ((rTri.uiFlags14 & 4) == 0 &&
        (!bIsLargeCreature || (rTri.uiFlags14 & 1) == 0) &&
        (static_cast<uint8_t>(rTri.uiFlags10 >> 31) & 1) == 0 &&
        (rTri.uiFlags14 & 8) == 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425203f0

// @f4 0x142520430
// IPathBuilder::~IPathBuilder   bspathbuilder.cpp:91
namespace f4m_142520440 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d79dc0[];
}

void IPathBuilder_dtor(void* self)
{
    *(void**)self = DAT_142d79dc0;
}
}   // namespace f4m_142520440

// @f4 0x142520450
// IPathBuilderTracker::~IPathBuilderTracker   bspathbuilder.cpp:96
namespace f4m_142520460 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302e610[];
}

void IPathBuilderTracker_dtor(void* self)
{
    *(void**)self = DAT_14302e610;
}
}   // namespace f4m_142520460

// @f4 0x142520470
// IPathBuilderTracker::Message   bspathbuilder.cpp:102
namespace f4m_142520480 {
struct Log_142520480 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 0.
void IPathBuilderTracker_Message(Log_142520480* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(0, format, arguments);
}
}   // namespace f4m_142520480

// @f4 0x1425204a0
// IPathBuilderTracker::Warning   bspathbuilder.cpp:111
namespace f4m_1425204b0 {
struct Log_1425204b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 1.
void IPathBuilderTracker_Warning(Log_1425204b0* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(1, format, arguments);
}
}   // namespace f4m_1425204b0

// @f4 0x1425204e0
// IPathBuilderTracker::Error   bspathbuilder.cpp:120
namespace f4m_1425204f0 {
struct Log_1425204f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 2.
void IPathBuilderTracker_Error(Log_1425204f0* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(2, format, arguments);
}
}   // namespace f4m_1425204f0

// @f4 0x142520520
// IPathBuilderTracker::MessageWithPathingLocation   bspathbuilder.cpp:130
namespace f4m_142520530 {
struct Log_142520530 {
    virtual void Unused0();
    virtual void Print(void* channel, uint32_t level, const char* format, va_list arguments);
};

// Formats a message on the given channel with the log's second virtual function at level 0.
void IPathBuilderTracker_MessageWithPathingLocation(Log_142520530* log, void* channel, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(channel, 0, format, arguments);
}
}   // namespace f4m_142520530

// @f4 0x142520560
// NullPathBuilderTracker::~NullPathBuilderTracker   bspathbuilder.cpp:146
namespace f4m_142520570 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302e610[];
}

void NullPathBuilderTracker_dtor(void* self)
{
    *(void**)self = DAT_14302e610;
}
}   // namespace f4m_142520570

// @f4 0x142520580
// NullPathBuilderTracker::TrackMessageWithPathingLocation   bspathbuilder.cpp:163
namespace f4m_142520590 {
class NullPathBuilderTracker;

void NullPathBuilderTracker_TrackMessageWithPathingLocation(NullPathBuilderTracker*)
{
}
}   // namespace f4m_142520590

// @f4 0x142520590
// NullPathBuilderTracker::TrackMessage   bspathbuilder.cpp:155
namespace f4m_1425205a0 {
class NullPathBuilderTracker;

void NullPathBuilderTracker_TrackMessage(NullPathBuilderTracker*)
{
}
}   // namespace f4m_1425205a0

// @f4 0x1425205a0
// NullPathBuilderTracker::TrackNavmeshSearchResult   bspathbuilder.cpp:170
namespace f4m_1425205b0 {
class NullPathBuilderTracker;

void NullPathBuilderTracker_TrackNavmeshSearchResult(NullPathBuilderTracker*)
{
}
}   // namespace f4m_1425205b0

// @f4 0x1425205b0
// BSPathBuilder::BSPathBuilder   bspathbuilder.cpp:198
namespace f4m_1425205c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSPathBuilder;
struct Object2_1425205c0;
struct Object3_1425205c0;
struct Object4_1425205c0;
struct Object5_1425205c0;
struct Object6_1425205c0;

struct BSPathBuilder
{
    BSPathBuilder(Object2_1425205c0* aspRequest, Object4_1425205c0* aspSolution);
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    Object6_1425205c0* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2_1425205c0
{
    Object3_1425205c0* m0; // +0x0
};

struct Object3_1425205c0
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4_1425205c0
{
    Object5_1425205c0* m0; // +0x0
};

struct Object5_1425205c0
{
    int m0; // +0x0
};

struct Object6_1425205c0
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x47];
    unsigned char m58; // +0x58
};


extern int DAT_1438cce00;
extern unsigned char DAT_143031288[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_ctor(void*, void*, void*);
void* BSPathingLocation_op_assign(void*, void*);
void* BSPathingLocation_ResolveNavMeshLocation(void*);
void* BSPathingLocation_ClearTriangleData(void*);

// src: PC_PDB_2019 0x1425205c0
BSPathBuilder::BSPathBuilder(Object2_1425205c0* aspRequest, Object4_1425205c0* aspSolution)
{
    this->m0 = DAT_143031288;
    BSPathingLocation_ctor(&this->m8, aspRequest, aspSolution);
    this->m38 = (Object6_1425205c0*)aspRequest->m0;
    if (aspRequest->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspRequest->m0->m8);
    }
    this->m40 = aspSolution->m0;
    if (aspSolution->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspSolution->m0->m0);
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    Object6_1425205c0* value6 = this->m38;
    this->m50 = 0;
    this->m48 = result3;
    BSPathingLocation_ClearTriangleData(&value6->m10);
    BSPathingLocation_ClearTriangleData(&this->m38->m58);
    BSPathingLocation_op_assign(&this->m8, &this->m38->m10);
    BSPathingLocation_ResolveNavMeshLocation(&this->m8);
}
}   // namespace f4m_1425205c0

// @f4 0x142520690
// BSPathBuilder::~BSPathBuilder   bspathbuilder.cpp:210
namespace f4m_1425206a0 {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void* DAT_143031288;
extern "C" void* DAT_142d79dc0;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1425206a0 {
    volatile long refCount;
};

struct RefCounted2_1425206a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1425206a0 {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    void* unk40;
};

extern "C" void BSPathBuilder_dtor(Cls_1425206a0* self)
{
    void* rsi = self->unk40;
    self->vtable = &DAT_143031288;
    if (rsi != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1425206a0*>(rsi)->refCount) == 0) {
            BSPathingSolution_dtor(rsi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rsi, false);
        }
    }
    void* rcx = self->unk38;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted2_1425206a0*>(rcx)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    BSPathingLocation_dtor(&self->unk08);
    self->vtable = &DAT_142d79dc0;
}
}   // namespace f4m_1425206a0

// @f4 0x142520be0
// BSPathBuilder::CheckSearchFinished   bspathbuilder.cpp:343
namespace f4m_142520bf0 {
class BSPathBuilder;

bool BSPathBuilder_CheckSearchFinished(const BSPathBuilder*)
{
    return true;
}
}   // namespace f4m_142520bf0

// @f4 0x142520bf0
// BSPathBuilder::UpdateDetailedPath   bspathbuilder.cpp:407
namespace f4m_142520c00 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class MovementMessage;
class ScrapHeap;
class IPathBuilderTracker;
template<class T> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arOther) throw();
    ~BSPathingLocation() throw();
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    void SetLocation(BSPathingLocation& arLocation) throw();
};
template<class T, unsigned N> class BSTSmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T* heap;
        char storage[N * sizeof(T)];
    };
public:
    BSTArrayBase count;
    T& operator[](unsigned i) { return (local ? reinterpret_cast<T*>(storage) : heap)[i]; }
};
class BSPathingNode;
class BSPathingNodeArray {
public:
    void* data;
    unsigned capacity, pad;
    unsigned size;
};
class BSPathingSolution {
public:
    unsigned refCount;
    BSTSmallArray<BSVirtualPathingNode,2> VirtualPathingNodes;
    unsigned uiCurrentVirtualNode;
    int iLastLoadedNode;
    BSPathingNodeArray DetailedPathNodes;
    unsigned pad;
    bool bComplete;
    void ClearCurrentDetailedPath() throw();
};
IPathBuilderTracker& BSPathingRequest_GetPathBuilderTracker(BSPathingRequest*) throw();
IPathBuilderTracker& BSTSingletonImplicit_QInstance() throw();
void IPathBuilderTracker_Message(IPathBuilderTracker*, const char*, ...) throw();
extern const char DAT_143031560[];
void BSTArray_Remove(void* self, unsigned aiIndex, unsigned aiHowMany) throw();

namespace BSPathing {
enum UPDATE_DETAILED_PATH_RESULT { UDPR_FAILED = -1, UDPR_NO_CHANGE = 0, UDPR_CLEARED = 1, UDPR_BUILT = 2 };
}

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;

    IPathBuilderTracker& GetLog() const { return spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_QInstance(); }
    bool FindLoadedNodeIndices(unsigned aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex) throw();
    bool BuildDetailedPathForLoadedVirtualNodes() throw();
    bool BuildDetailedPath(unsigned aiFirstHighLevelNode) throw();
public:
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateDetailedPath(unsigned aiCurrentVirtualNodeIndex, const NiPoint3& aCurrentActorLocation);
};

// src: PC_PDB_2019 0x142520c00
BSPathing::UPDATE_DETAILED_PATH_RESULT BSPathBuilder::UpdateDetailedPath(unsigned aiCurrentVirtualNodeIndex, const NiPoint3& aCurrentActorLocation) {
    unsigned numNodes = spSolution->VirtualPathingNodes.count.size;
    IPathBuilderTracker_Message(&GetLog(), DAT_143031560, aiCurrentVirtualNodeIndex, numNodes - 1);
    int inewFirstLoadedNodeIndex = -1;
    int inewLastLoadedNodeIndex = -1;
    if (!FindLoadedNodeIndices(aiCurrentVirtualNodeIndex, inewFirstLoadedNodeIndex, inewLastLoadedNodeIndex)) {
        if (spSolution->DetailedPathNodes.size == 0)
            return BSPathing::UDPR_NO_CHANGE;
        spSolution->ClearCurrentDetailedPath();
        return BSPathing::UDPR_CLEARED;
    }
    if (spSolution->DetailedPathNodes.size > 0) {
        const int iLastLoaded = inewLastLoadedNodeIndex;
        if (spSolution->iLastLoadedNode >= iLastLoaded)
            return BSPathing::UDPR_NO_CHANGE;
        spSolution->uiCurrentVirtualNode = aiCurrentVirtualNodeIndex;
        BSPathingLocation actorLocation(aCurrentActorLocation, spSolution->VirtualPathingNodes[aiCurrentVirtualNodeIndex].Location);
        spSolution->VirtualPathingNodes[aiCurrentVirtualNodeIndex].SetLocation(actorLocation);
        unsigned numDetailed = spSolution->DetailedPathNodes.size;
        BSTArray_Remove(&spSolution->DetailedPathNodes, numDetailed - 1, 1);
        spSolution->iLastLoadedNode = iLastLoaded;
        bPathUpdate = true;
        if (!BuildDetailedPathForLoadedVirtualNodes() || spSolution->bComplete)
            return BSPathing::UDPR_FAILED;
        BSTArray_Remove(&spSolution->DetailedPathNodes, numDetailed - 1, 1);
    }
    else if (!BuildDetailedPath(aiCurrentVirtualNodeIndex))
        return BSPathing::UDPR_FAILED;
    return BSPathing::UDPR_BUILT;
}
}   // namespace f4m_142520c00

// @f4 0x142520dc0
// BSPathBuilder::UpdatePathMoveToLow   bspathbuilder.cpp:495
namespace f4m_142520dd0 {
void BSPathingSolution_ClearCurrentDetailedPath(void* target);

// Calls BSPathingSolution_ClearCurrentDetailedPath on the object's pointer at offset 0x40 and returns 1.
uint32_t BSPathBuilder_UpdatePathMoveToLow(char* object)
{
    BSPathingSolution_ClearCurrentDetailedPath(*reinterpret_cast<void**>(object + 0x40));
    return 1;
}
}   // namespace f4m_142520dd0

// @f4 0x142520de0
// BSPathBuilder::UpdatePathMoveToHigh   bspathbuilder.cpp:502
namespace f4m_142520df0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    uint8_t pad18[0x68];
    unsigned int m80;
};

void BSPathingLocation_ClearTriangleData(void*);
void BSVirtualPathingNode_UpdateNode(void*);
unsigned char BSPathBuilder_FindLoadedNodeIndices(void*, int, void*, void*);
unsigned char BSPathBuilder_BuildDetailedPath(void*, int);

int BSPathBuilder_UpdatePathMoveToHigh(Object* apArg1, int apArg2)
{
    int tmp;
    int tmp2;
    tmp2 = -1;
    tmp = -1;
    if ((BSPathBuilder_FindLoadedNodeIndices(apArg1, apArg2, &tmp2, &tmp)) == 0)
    {
        return 0;
    }
    Object2* value = apArg1->m40;
    int value5 = 0;
    int cur2 = 0;
    if (value->m80 > (unsigned int)cur2)
    {
        do
        {
            void* value4;
            if ((value->m8 & 0x80000000) != 0)
            {
                value4 = (uint8_t*)value + 0x10;
            }
            else
            {
                value4 = value->m10;
            }
            BSPathingLocation_ClearTriangleData((uint8_t*)value4 + (((unsigned __int64)(unsigned int)cur2) * 0x38));
            value = apArg1->m40;
            cur2 = cur2 + 1;
        } while ((unsigned int)cur2 < value->m80);
    }
    int value10 = tmp2;
    int value11 = tmp;
    if (tmp2 <= tmp)
    {
        int value6 = tmp2;
        int value7 = tmp;
        int cur3 = value6;
        do
        {
            void* value9;
            if ((apArg1->m40->m8 & 0x80000000) != 0)
            {
                value9 = &apArg1->m40->m10;
            }
            else
            {
                value9 = apArg1->m40->m10;
            }
            BSVirtualPathingNode_UpdateNode((uint8_t*)value9 + (((unsigned __int64)(unsigned int)cur3) * 0x38));
            cur3 = cur3 + 1;
        } while ((cur3) <= value7);
        value10 = cur3;
        value11 = value7;
    }
    return ((BSPathBuilder_BuildDetailedPath(apArg1, apArg2)) == 0 ? -1 : 2);
}
}   // namespace f4m_142520df0

// @f4 0x142522130
// BSPathBuilder::BuildHighLevelPath   bspathbuilder.cpp:349
namespace f4m_142522140 {

struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
};
struct NavmeshInfo { uint32_t id; };
struct PathingLog;
struct PathingRequest {
    uint8_t requestState[0x58];
    PathingLocation goal;
};
struct PathPointList;
PathingLocation* BSPathingLocation_ctor_2(PathingLocation*, const PathingLocation*);
uint32_t BSTArray_Add(PathPointList*, PathingLocation*);
PathingLog* BSPathingRequest_GetPathBuilderTracker(const PathingRequest*);
PathingLog* BSTSingletonImplicit_QInstance();
void IPathBuilderTracker_Message(PathingLog*, const char*, ...);
void IPathBuilderTracker_Warning(PathingLog*, const char*, ...);
void IPathBuilderTracker_Error(PathingLog*, const char*, ...);
extern bool DAT_1438a6c38, BSPathBuilder_bCreateDebugText;

struct PathPointList {
    uint32_t capacity;
    union {
        void* heap;
        uint8_t localPoints[2][0x38];
    } storage;
    uint32_t size;
    void Append(const PathingLocation& source) {
        PathingLocation copy;
        BSTArray_Add(this, BSPathingLocation_ctor_2(&copy, &source));
    }
};
struct PathingResult {
    void* state;
    PathPointList points;
};
struct NavmeshInfoSearch {
    void* state;
    PathingLocation start;
    PathingRequest* request;
    PathingResult* result;
    PathingLog* Log() const {
        return request ? BSPathingRequest_GetPathBuilderTracker(request) : BSTSingletonImplicit_QInstance();
    }
    bool FindPath(const NavmeshInfo* startMesh, const NavmeshInfo* goalMesh);
};
bool BSPathBuilder_BuildNavMeshInfoPath(NavmeshInfoSearch*, const NavmeshInfo*, const NavmeshInfo*);

// src: the NavmeshInfo Search diagnostics and the direct path for two locations on one mesh.
bool NavmeshInfoSearch::FindPath(const NavmeshInfo* startMesh, const NavmeshInfo* goalMesh)
{
    if (startMesh && goalMesh) {
        if (startMesh == goalMesh) {
            const uint32_t startID = startMesh->id;
            IPathBuilderTracker_Message(Log(), "Start and Goal are on the same Navmesh: 0x%08x", startID);
            result->points.Append(start);
            result->points.Append(request->goal);
            return true;
        }
        IPathBuilderTracker_Message(Log(), "Start and Goal are on different Navmeshes");
        if (BSPathBuilder_BuildNavMeshInfoPath(this, startMesh, goalMesh)) {
            const uint32_t count = result->points.size;
            IPathBuilderTracker_Message(Log(), "NavmeshInfo Search Succeeded and returned %u virtual navmesh infos", count);
            return true;
        }
        IPathBuilderTracker_Error(Log(), "NavmeshInfo Search Failed");
        return false;
    }
    if (DAT_1438a6c38 || BSPathBuilder_bCreateDebugText) {
        if (!startMesh) {
            if (!goalMesh)
                IPathBuilderTracker_Warning(Log(), "Neither Start or Goal Locations are on the navmesh");
            else
                IPathBuilderTracker_Warning(Log(), "Start Location is not on the navmesh");
        } else {
            IPathBuilderTracker_Warning(Log(), "Goal Location is not on the navmesh");
        }
    }
    return false;
}
}   // namespace f4m_142522140

// @f4 0x142524490
// BSPathBuilder::BuildStraightPathForVirtualNodes   bspathbuilder.cpp:2660
namespace f4m_1425244a0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct NiPoint3_1425244a0
{
    float x;                       
    float y;                       
    float z;                       
};

struct BSPathingLocation_1425244a0
{
    uint8_t unk00[0x2b];           
    uint8_t flags;                 
    uint8_t unk2c[4];              
};

struct ActionReference_1425244a0
{
    uint64_t unk00;                
};

struct VirtualNode_1425244a0 : BSPathingLocation_1425244a0
{
    ActionReference_1425244a0 action;   
};

struct PathNode_1425244a0
{
    uint8_t unk00[0x48];           
};

struct NavMeshInfo_1425244a0
{
    uint32_t unk00;                
    NiPoint3_1425244a0 location;   
};

struct PathData_1425244a0
{
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    VirtualNode_1425244a0* nodeBase;
    uint8_t unk18[0x78];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PathBuilder_1425244a0
{
    uint8_t unk00[0x40];                      
    PathData_1425244a0* path;                 
};

static inline VirtualNode_1425244a0* GetLocations_1425244a0(PathData_1425244a0* path)
{
    if ((path->flags & 0x80000000u) != 0)
        return reinterpret_cast<VirtualNode_1425244a0*>(reinterpret_cast<uintptr_t>(path) + 0x10);
    return path->nodeBase;
}

BSPathingLocation_1425244a0* BSPathingLocation_ctor_2(BSPathingLocation_1425244a0* dest, const BSPathingLocation_1425244a0* src);
NavMeshInfo_1425244a0* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation_1425244a0* location);
void BSPathingLocation_SetLocation(BSPathingLocation_1425244a0* location, const NiPoint3_1425244a0* position);
void BSPathingLocation_dtor(BSPathingLocation_1425244a0* location);
uint32_t BSTArray_Add_2(BSTArrayHeapAllocator* nodes,const BSPathingLocation_1425244a0* location, const NiPoint3_1425244a0* position);
bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(const VirtualNode_1425244a0* node);
void BSPathingNode_SetActionAtNode(PathNode_1425244a0* node, const ActionReference_1425244a0* action);

bool BSPathBuilder_BuildStraightPathForVirtualNodes(PathBuilder_1425244a0* builder, uint32_t start, uint32_t end)
{
    BSPathingLocation_1425244a0 location;
    BSPathingLocation_1425244a0 nodeLocation;

    for (uint32_t index = start; index <= end; ++index)
    {
        VirtualNode_1425244a0* locations = GetLocations_1425244a0(builder->path);
        BSPathingLocation_ctor_2(&location, &locations[index]);

        locations = GetLocations_1425244a0(builder->path);
        if ((locations[index].flags & 2) == 0)
        {
            NavMeshInfo_1425244a0* info = BSPathingLocation_GetBestNavMeshInfo(&location);
            BSPathingLocation_SetLocation(&location, &info->location);
        }

        NiPoint3_1425244a0 offset;
        offset.x = NiPoint3_ZERO;
        offset.y = DAT_145c08da4;
        offset.z = DAT_145c08da8;

        PathData_1425244a0* path = builder->path;
        BSPathingLocation_1425244a0* added = BSPathingLocation_ctor_2(&nodeLocation, &location);
        BSTArray_Add_2(&path->allocator, added, &offset);
        BSPathingLocation_dtor(&location);
    }

    VirtualNode_1425244a0* endNode = &GetLocations_1425244a0(builder->path)[end];
    if (BSVirtualPathingNode_IsVirtualTeleportDoorNode(endNode))
    {
        PathData_1425244a0* path = builder->path;
        VirtualNode_1425244a0* locations = GetLocations_1425244a0(path);
        PathNode_1425244a0* lastNode;
        if (path->base.size == 0)
            lastNode = 0;
        else
            lastNode = &static_cast<PathNode_1425244a0*>(path->allocator.data)[path->base.size - 1];
        BSPathingNode_SetActionAtNode(lastNode, &locations[end].action);
    }
    return true;
}
}   // namespace f4m_1425244a0

// @f4 0x142524640
// BSPathBuilder::BuildPathToNavMeshSearchStart   bspathbuilder.cpp:973
namespace f4m_142524650 {
struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
    bool IsStartNode() const { return (status & 2) != 0; }
};
struct PathPoint {
    PathingLocation location;
    uint64_t links;
};
struct PointList {
    void* state;
    uint32_t capacity;
    union {
        PathPoint* heap;
        PathPoint inlinePoints[2];
    } storage;
    uint32_t size;
    uint32_t pathFlags;
    int splitIndex;

    PathingLocation& At(uint32_t index) {
        return (capacity & 0x80000000u ? storage.inlinePoints : storage.heap)[index].location;
    }
};
struct PathingRequest {
    char settings[0xdc];
    uint8_t traversalFlags;
};
struct PathingLog;
struct SearchNodes;
struct SearchContext;
struct NavmeshManager;
struct FindTriangleForLocationTraversableFilter {
    void* methods;
    float minimum, maximum;
    uint8_t flags;
};
struct StartNodeSearch {
    char state[0x38];
    PathingRequest* request;
    PointList* path;
    void* searchData;
    bool skipPrevious;
    PathingLog* Log() const;
};

void BSPathingLocation_ctor(PathingLocation*);
void BSPathingLocation_dtor(PathingLocation*);
PathingLocation* BSPathingLocation_ctor_2(PathingLocation*, const PathingLocation*);
bool BSPathBuilder_FindEntryPoint(StartNodeSearch*, PathingLocation&, PathingLocation&, PathingLocation&);
void BSTArray_Add_3(SearchNodes*, PathingLocation*);
void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter*, uint8_t, float, float);
bool BSPathingLocation_ResolveNavMeshInfo(PathingLocation*, FindTriangleForLocationTraversableFilter&);
bool BSPathingLocation_HasNavMeshData(PathingLocation*);
bool BSPathingLocation_IsTraversable(PathingLocation*, uint8_t);
PathingLog* BSPathingRequest_GetPathBuilderTracker(const PathingRequest*);
PathingLog* BSTSingletonImplicit_QInstance();
void IPathBuilderTracker_Warning(PathingLog*, const char*, ...);
void IPathBuilderTracker_Error(PathingLog*, const char*, ...);
extern NavmeshManager* DAT_1458ceb18;
int BSPathing_FindClosestEdges(NavmeshManager*, PathingLocation&, uint8_t, int, SearchContext*);
int BSPathBuilder_BuildPathToValidNavMeshTriangle(StartNodeSearch*, PathingLocation&, SearchNodes*, bool, SearchContext*);
inline PathingLog* StartNodeSearch::Log() const {
    return request ? BSPathingRequest_GetPathBuilderTracker(request) : BSTSingletonImplicit_QInstance();
}
inline void AppendLocation(SearchNodes* nodes, const PathingLocation& location) {
    PathingLocation copy;
    BSTArray_Add_3(nodes, BSPathingLocation_ctor_2(&copy, &location));
}

// src: reasoned from the search diagnostics and the traversal filter used for the start location.
int FindStartTriangle(StartNodeSearch& search, int index, SearchNodes* nodes, SearchContext* context) {
    PathingLocation& point = search.path->At(index);
    if (index != 0 && !search.skipPrevious) {
        PathingLocation& previous = search.path->At(index - 1);
        if (index > search.path->splitIndex) {
            if (!previous.IsStartNode())
                goto checkCurrent;
        } else if (point.IsStartNode()) {
            goto checkCurrent;
        }
        PathingLocation start;
        BSPathingLocation_ctor(&start);
        if (BSPathBuilder_FindEntryPoint(&search, previous, point, start)) {
            AppendLocation(nodes, start);
            BSPathingLocation_dtor(&start);
            return 1;
        }
        BSPathingLocation_dtor(&start);
    }
checkCurrent:
    if (point.IsStartNode()) {
        FindTriangleForLocationTraversableFilter filter;
        FindTriangleForLocationTraversableFilter_ctor(&filter, search.request->traversalFlags, 0.0f, 64.0f);
        if (BSPathingLocation_ResolveNavMeshInfo(&point, filter)) {
            if (!BSPathingLocation_HasNavMeshData(&point) || !BSPathingLocation_IsTraversable(&point, search.request->traversalFlags)) {
                IPathBuilderTracker_Warning(search.Log(), "Start node isn't on the navmesh");
                switch (BSPathing_FindClosestEdges(DAT_1458ceb18, point, search.request->traversalFlags, 10, context)) {
                case 1: break;
                case 2: return BSPathBuilder_BuildPathToValidNavMeshTriangle(&search, point, nodes, true, context);
                default: return 2;
                }
            }
            AppendLocation(nodes, point);
            return 1;
        }
    } else {
        IPathBuilderTracker_Error(search.Log(), "Could not find a valid start triangle for the search");
    }
    return 2;
}
}   // namespace f4m_142524650

// @f4 0x142525190
// BSPathBuilder::GetStartLocation   bspathbuilder.cpp:2286
namespace f4m_1425251a0 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class MovementMessage;
class ScrapHeap;
class MovementLog;
template<class T> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};
template<class T, unsigned N> class BSTSmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T* heap;
        T storage[N];
    };
public:
    BSTArrayBase count;
    const T& operator[](unsigned i) const { return (local ? storage : heap)[i]; }
};
class BSPathingSolution {
public:
    unsigned refCount;
    BSTSmallArray<BSVirtualPathingNode,2> VirtualPathingNodes;
    unsigned FindNodeIndex(const BSVirtualPathingNode* node) const {
        for (unsigned i=0; i<VirtualPathingNodes.count.size; ++i)
            if (&VirtualPathingNodes[i] == node)
                return i;
        return ~0u;
    }
};
MovementLog* BSPathingRequest_GetPathBuilderTracker(BSPathingRequest*);
MovementLog* BSTSingletonImplicit_QInstance();
void IPathBuilderTracker_Message(MovementLog*, const char*, ...);
unsigned BSPathingSolution_GetVirtualPathingNodeIndex(BSPathingSolution*, const BSVirtualPathingNode*);
class BSPathBuilder;
bool BSPathBuilder_FindEntryPoint(BSPathBuilder*, BSVirtualPathingNode*, BSVirtualPathingNode*, BSPathingLocation*);
bool BSPathBuilder_FindClosestOpenEdge(BSPathBuilder*, BSVirtualPathingNode*, BSVirtualPathingNode*, BSPathingLocation*, bool);
extern const char DAT_143031fe0[], DAT_143032060[], DAT_1430320d0[];

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;

    MovementLog* GetLog() const { return spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_QInstance(); }
    bool GetStartLocation(BSVirtualPathingNode* apPrevNode, BSVirtualPathingNode* apCurrentNode, BSPathingLocation* apRetPathingLocation);
};

// src: PC_PDB_2019 0x1425251a0
bool BSPathBuilder::GetStartLocation(BSVirtualPathingNode* apPrevNode, BSVirtualPathingNode* apCurrentNode, BSPathingLocation* apRetPathingLocation) {
    if (apPrevNode) {
        if (apPrevNode->Location.uiClientData & 1) {
            IPathBuilderTracker_Message(GetLog(), DAT_143031fe0, spSolution->FindNodeIndex(apPrevNode),
                          spSolution->FindNodeIndex(apCurrentNode), spSolution->FindNodeIndex(apPrevNode));
            if (BSPathBuilder_FindEntryPoint(this, apPrevNode, apCurrentNode, apRetPathingLocation))
                goto found;
        }
        if (!(apPrevNode->Location.uiClientData & 2))
            goto tryCurrent;
        {
            BSPathingSolution* solution = spSolution;
            MovementLog* log = GetLog();
            IPathBuilderTracker_Message(log, DAT_143032060, BSPathingSolution_GetVirtualPathingNodeIndex(solution, apCurrentNode), BSPathingSolution_GetVirtualPathingNodeIndex(solution, apPrevNode));
            if (!BSPathBuilder_FindClosestOpenEdge(this, apCurrentNode, apPrevNode, apRetPathingLocation, true))
                goto tryCurrent;
        }
    found:
        return true;
    }
tryCurrent:
    if (apCurrentNode->Location.uiClientData & 2) {
        IPathBuilderTracker_Message(GetLog(), DAT_1430320d0, spSolution->FindNodeIndex(apCurrentNode));
        return BSPathBuilder_FindClosestOpenEdge(this, apCurrentNode, apCurrentNode, apRetPathingLocation, true);
    }
    return false;
}
}   // namespace f4m_1425251a0

// @f4 0x1425253e0
// BSPathBuilder::GetEndLocation   bspathbuilder.cpp:2334
namespace f4m_1425253f0 {
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
};
template <class T, unsigned N> struct NodeArrayStorage {
  unsigned capacity;
  union {
    T *heap;
    T local[N];
  };
  const T &operator[](unsigned i) const {
    return (capacity >> 31 ? local : heap)[i];
  }
};
struct BSPathingSolution {
  unsigned references;
  struct NodeArray : NodeArrayStorage<BSVirtualPathingNode, 2>, BSTArrayBase {
  } VirtualPathingNodes;
  unsigned indexOf(const BSVirtualPathingNode *node) const {
    for (unsigned i = 0; i < VirtualPathingNodes.size; ++i)
      if (&VirtualPathingNodes[i] == node)
        return i;
    return ~0u;
  }
};
class BSPathingRequest;
struct PathLog;
extern PathLog *BSPathingRequest_GetPathBuilderTracker(BSPathingRequest *);
extern PathLog *BSTSingletonImplicit_QInstance();
extern void IPathBuilderTracker_Message(PathLog *, const char *, ...);
extern unsigned BSPathingSolution_GetVirtualPathingNodeIndex(BSPathingSolution *, BSVirtualPathingNode *);
class BSPathBuilder {
  void *interfaceTable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  void *pScrapHeap;
  bool bPathUpdate;

  PathLog *log() const {
    return spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_QInstance();
  }
  bool BSPathBuilder_FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &);
  bool BSPathBuilder_FindClosestOpenEdge(BSVirtualPathingNode *, const NiPoint3 &,
                     BSPathingLocation *, bool);
  bool GetEndLocation(BSVirtualPathingNode *, BSVirtualPathingNode *,
                      BSPathingLocation *);
};

// src: PC_PDB_2019 0x1425253f0
bool BSPathBuilder::GetEndLocation(BSVirtualPathingNode *apCurrentNode,
                                   BSVirtualPathingNode *apNextNode,
                                   BSPathingLocation *apRetPathingLocation) {
  bool success = false;
  if (apNextNode) {
    if (apNextNode->Location.uiClientData & 1) {
      IPathBuilderTracker_Message(
          log(),
          "VirtualNode %u has no location, Attempting to Find an exit point "
          "from Virtual Node %u to the NavMesh of Virtual Node %u",
          spSolution->indexOf(apNextNode), spSolution->indexOf(apCurrentNode),
          spSolution->indexOf(apNextNode));
      success = BSPathBuilder_FindExitPoint(apCurrentNode, apNextNode, *apRetPathingLocation);
    }
    if (!success && (apNextNode->Location.uiClientData & 2)) {
      BSPathingSolution *solution = spSolution;
      PathLog *logger = log();
      IPathBuilderTracker_Message(logger,
                    "VirtualNode %u has no location, Attempting to use the "
                    "location of VirtualNode %u to find closest open edge",
                    BSPathingSolution_GetVirtualPathingNodeIndex(solution, apCurrentNode),
                    BSPathingSolution_GetVirtualPathingNodeIndex(solution, apNextNode));
      success = BSPathBuilder_FindClosestOpenEdge(apCurrentNode, apNextNode->Location.Location,
                              apRetPathingLocation, false);
    }
    if (success)
      return true;
  }
  if (apCurrentNode->Location.uiClientData & 2) {
    IPathBuilderTracker_Message(
        log(),
        "VirtualNode %u has actual location data, Finding closest open edge",
        spSolution->indexOf(apCurrentNode));
    return BSPathBuilder_FindClosestOpenEdge(apCurrentNode, apCurrentNode->Location.Location,
                         apRetPathingLocation, false);
  }
  return false;
}
}   // namespace f4m_1425253f0

// @f4 0x142526ef0
// BSPathBuilder::TryBuildStraightPath   bspathbuilder.cpp:2146
namespace f4m_142526f00 {
// Vtables of the line of sight filter interface and of the triangle flag adapter.  src: RTTI
extern const unsigned char DAT_142d32b08[];
extern const unsigned char DAT_143031ea0[];
// The pathing singleton.  src: PDB 1.10.155
extern void* DAT_1458ceb18;

struct CheckLineOfSightFilter_vtbl;
struct CheckLineOfSightFilter {
    CheckLineOfSightFilter_vtbl* __vftable;
};

struct BSNavmeshFlagFilters;
struct BSPathingLocation;

// Adapts the triangle flag filters of a request for the line of sight test.  src: PDB 1.10.155
struct CheckLineOfSightTriangleFlagFiltersAdapter : CheckLineOfSightFilter {
    const BSNavmeshFlagFilters* rFlagFilters;
};

// Block state of a small inline array.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BufferValue {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

// The inline storage of a small array, overlaid by the block state.  src: PDB 1.10.155
union BSTArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    uint8_t BufferSpaceExtension[0x48];
};

// The block of a small inline array.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator {
    BSTArrayExtendedBuffer ExtendedBuffer;
};

// A forced or forbidden navmesh flag with the cost of every outcome.  src: PDB 1.10.155
struct FlagCosts {
    uint32_t uiFlag;
    float fHasFlagCost;
    float fDoesntHaveFlagCost;
    float fChangedFlagCost;
};

// The inline four-entry flag cost array of a filter set.  src: PDB 1.10.155
struct FlagCostsArray : BSTSmallArrayHeapAllocator, BSTArrayBase {
};

// The navmesh flags a search must have and must not have.  src: PDB 1.10.155
struct BSNavmeshFlagFilters {
    FlagCostsArray FlagCostsA;
    uint32_t uiMustHaveFlags;
    uint32_t uiCantHaveFlags;
};

// One intrusive smart pointer, only read here.  src: PDB 1.10.155
struct BSTSmartPointerValue {
    void* pPtr;
};

// Builds and validates paths on the navmesh.  src: PDB 1.10.155
struct BSPathBuilder {
    char pad_00[0x38];
    BSTSmartPointerValue spRequest;
    BSTSmartPointerValue spSolution;

    bool TryBuildStraightPath(BSPathingLocation* aStartLocation, BSPathingLocation* aGoalLocation);
};

// Array count constructor and destructor.  src: BSTArray.h
void BSTArrayBase_ctor(BSTArrayBase* apCount);
void BSTArrayBase_dtor(BSTArrayBase* apCount);

// Frees the block of a small array allocator.  src: PDB 1.10.155
void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* apCore);

// Fills the flag filters from the current request.  src: PDB 1.10.155
void CreateFilters_f(BSTSmartPointerValue* apRequest, BSNavmeshFlagFilters* apFilters);

// Builds a straight path between two locations.  src: PDB 1.10.155
bool BSPathing_BuildStraightPath(void* apPathing, void* apStart, void* apGoal, void* apRequest,
                   CheckLineOfSightFilter* apFilter, void* apSolution);

// Tries a straight line between the start and the goal, filtered by the request's flags.  src: PDB 1.10.155
bool BSPathBuilder::TryBuildStraightPath(BSPathingLocation* aStartLocation, BSPathingLocation* aGoalLocation)
{
    CheckLineOfSightTriangleFlagFiltersAdapter triangleFlagsAdapter;
    BSNavmeshFlagFilters flagFilters;
    BSTSmallArrayHeapAllocatorCore* pCore;
    bool result;

    pCore = &flagFilters.FlagCostsA.ExtendedBuffer.Core;
    pCore->uiAllocSize = 0;
    pCore->uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(&flagFilters.FlagCostsA);
    flagFilters.uiMustHaveFlags = 0;
    flagFilters.uiCantHaveFlags = 0;
    CreateFilters_f(&this->spRequest, &flagFilters);
    triangleFlagsAdapter.__vftable = (CheckLineOfSightFilter_vtbl*)DAT_143031ea0;
    triangleFlagsAdapter.rFlagFilters = &flagFilters;
    result = BSPathing_BuildStraightPath(DAT_1458ceb18, aStartLocation, aGoalLocation, this->spRequest.pPtr,
                           &triangleFlagsAdapter, this->spSolution.pPtr);
    triangleFlagsAdapter.__vftable = (CheckLineOfSightFilter_vtbl*)DAT_142d32b08;
    if (pCore->uiUsingInternalBuffer != 0 || pCore->Buffer.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pCore);
        flagFilters.FlagCostsA.size = 0;
    }
    BSTArrayBase_dtor(&flagFilters.FlagCostsA);
    return result;
}
}   // namespace f4m_142526f00

// @f4 0x142527570
// BSPathBuilder::RunPathSmoother   bspathbuilder.cpp:2271
namespace f4m_142527580 {
struct NavigationQuery;
struct NavigationMesh;
struct PathSmoother;
struct TrianglePath;
struct PathEndpoints;
struct PathOptions;
struct SmoothedPath;
struct PathSegments;

struct PreferredTriangles
{
    virtual ~PreferredTriangles();
    long referenceCount;
};

struct RayCastSettings
{
    uint32_t flags;
    PreferredTriangles* preferredTriangles;
    bool useWater;
    bool restrictToPreferred;

    void Release()
    {
        PreferredTriangles* triangles = preferredTriangles;
        if (triangles && !_InterlockedDecrement(&triangles->referenceCount))
            delete triangles;
    }
};

struct PreferredTriangleRayCast
{
    const void* dispatch;
    RayCastSettings settings;
};

struct PathSmoothingJob
{
    uint64_t pathSearchState[7];
    NavigationQuery* query;
    NavigationMesh* mesh;

    NavigationQuery* Query() const { return query; }
    NavigationMesh* Mesh() const { return mesh; }

    bool BSPathBuilder_RunPathSmoother(const TrianglePath* path, const PathEndpoints* endpoints, const PathOptions* options,
                       SmoothedPath* result, PathSegments* segments);
};

extern PathSmoother* DAT_1458ceb18;
void BSPathingRequest_GetSmoothingParameters(NavigationQuery* query, RayCastSettings* settings);
PreferredTriangleRayCast* PathSmootherRayCastUsePreferredTris_ctor(PreferredTriangleRayCast* rayCast, const RayCastSettings* settings);
void PathSmootherRayCastUsePreferredTris_dtor(PreferredTriangleRayCast* rayCast);
bool BSPathing_PiecewiseSmoothPath(PathSmoother* smoother, NavigationQuery* query, NavigationMesh* mesh,
                   PreferredTriangleRayCast* rayCast, const TrianglePath* path, const PathEndpoints* endpoints,
                   const PathOptions* options, SmoothedPath* result, PathSegments* segments);

bool PathSmoothingJob::BSPathBuilder_RunPathSmoother(const TrianglePath* path, const PathEndpoints* endpoints, const PathOptions* options,
                                    SmoothedPath* result, PathSegments* segments)
{
    RayCastSettings settings;
    settings.preferredTriangles = 0;
    BSPathingRequest_GetSmoothingParameters(Query(), &settings);

    PreferredTriangleRayCast rayCast;
    PathSmootherRayCastUsePreferredTris_ctor(&rayCast, &settings);
    const bool success = BSPathing_PiecewiseSmoothPath(DAT_1458ceb18, Query(), Mesh(), &rayCast, path, endpoints, options, result, segments);
    PathSmootherRayCastUsePreferredTris_dtor(&rayCast);
    settings.Release();
    return success;
}
}   // namespace f4m_142527580

// @f4 0x142527650
// BSPathBuilder::ValidateCurvatureOrClearTangentAtNode   bspathbuilder.cpp:2928
#pragma push_macro("NIPOINT3_ZERO")
namespace f4m_142527660 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
#define NIPOINT3_ZERO (*reinterpret_cast<const NiPoint3 *>(&NiPoint3_ZERO))
extern const float NiPoint3_ZERO[3];

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A &operator=(const NiPoint3A &p) {
    _mm_store_ps(&x, p.Get());
    return *this;
  }
  __m128 Get() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return NiPoint3A(_mm_sub_ps(Get(), p.Get()));
  }
  NiPoint3A operator-() const {
    return NiPoint3A(_mm_sub_ps(_mm_setzero_ps(), Get()));
  }
  float Dot(const NiPoint3A &p) const {
    __m128 m = _mm_mul_ps(Get(), p.Get());
    __m128 t = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    m = _mm_add_ss(m, t);
    return _mm_cvtss_f32(m);
  }
  float SqrLength() const { return Dot(*this); }
};

extern float fSmallVectorSqrLengthS;

struct BSPathingNode {
  char location[0x38];
  NiPoint3 kTangent;
  char pad[0x48 - 0x44];
};

class BSPathingSolution {
public:
  bool FindPointOnPath(float afCurrentParameter, float afDist, bool abForward,
                       float &arfNewSplineT, NiPoint3A &arNewPoint,
                       float afTolerance) const;
  bool ComputeLocationFromParameter(float afCurrentSplineParameter,
                                    NiPoint3A &arOutLoc) const;
  bool FindTangentOnPath(float afCurrentParameter,
                         NiPoint3 &arReturnTangent) const;
  char pad[0x90];
  BSPathingNode *pNodes;
  unsigned uiCapacity;
  unsigned uiPad;
  unsigned uiSize;
  BSPathingNode *GetNode(unsigned i) { return &pNodes[i]; }
};

class BSPathBuilder {
public:
  bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution &arPath,
                                             unsigned aNodeToCheckC,
                                             float aRadiusC);
};

// src: PC_PDB_2019 0x142527660
bool BSPathBuilder::ValidateCurvatureOrClearTangentAtNode(
    BSPathingSolution &arPath, unsigned aNodeToCheckC, float aRadiusC) {
  bool bForward = aNodeToCheckC != arPath.uiSize - 1;
  float unusedParameter = 0;
  NiPoint3A radiusAwayPoint(NIPOINT3_ZERO);
  NiPoint3A parameterLocation(NIPOINT3_ZERO);
  NiPoint3A parameterTangent(NIPOINT3_ZERO);
  float fParameter = (float)aNodeToCheckC;
  if (arPath.FindPointOnPath(fParameter, aRadiusC, bForward, unusedParameter,
                             radiusAwayPoint, 1.0f) &&
      arPath.ComputeLocationFromParameter(fParameter, parameterLocation) &&
      arPath.FindTangentOnPath(fParameter, parameterTangent)) {
    NiPoint3A dir = radiusAwayPoint - parameterLocation;
    if (!bForward)
      dir = -dir;
    if (dir.SqrLength() > fSmallVectorSqrLengthS &&
        parameterTangent.SqrLength() > fSmallVectorSqrLengthS &&
        !(parameterTangent.Dot(dir) >= 0)) {
      BSPathingNode *pNode = arPath.GetNode(aNodeToCheckC);
      if (pNode)
        pNode->kTangent = NIPOINT3_ZERO;
      return false;
    }
  }
  return true;
}
}   // namespace f4m_142527660
#pragma pop_macro("NIPOINT3_ZERO")

// @f4 0x142527830
// `anonymous namespace'::AddLoadedPathMeshes   bspathbuilder.cpp:1626
namespace f4m_142527840 {
class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142527840Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
void BSCRC32_GenerateCRC(uint32_t& auiCRC, uint32_t auiKey, uint32_t auiSeed);

// One navmesh of the pathing graph.  src: PC_PDB_2019 BSNavmeshInfo
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
};

// A BSScrapArray<const BSNavmeshInfo*>.  src: PC_PDB_2019 BSScrapArray
class Unknown142527840InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const BSNavmeshInfo* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<const BSNavmeshInfo* const*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const BSNavmeshInfo* const& item)
    {
        Unknown142527840Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const BSNavmeshInfo*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            const BSNavmeshInfo** slot = static_cast<const BSNavmeshInfo**>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
struct Unknown142527840Location {
    float x;
    float y;
    float z;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 BSVirtualPathingNode
struct BSVirtualPathingNode {
    Unknown142527840Location Location;
    void* spActionAtNode;
};

// A BSTSmallArray<BSVirtualPathingNode, 2>.
class Unknown142527840NodeArray {
public:
    const BSVirtualPathingNode& operator[](uint32_t auiIndex) const
    {
        const BSVirtualPathingNode* pNodes;
        if (uiCapacityAndFlag & 0x80000000) {
            pNodes = reinterpret_cast<const BSVirtualPathingNode*>(&LocalNodes);
        } else {
            pNodes = pHeapNodes;
        }
        return pNodes[auiIndex];
    }

    uint32_t uiCapacityAndFlag;
    union {
        BSVirtualPathingNode* pHeapNodes;
        BSVirtualPathingNode LocalNodes[2];
    };
    BSTArrayBase kBase;
};

// A path being built.  src: PC_PDB_2019 BSPathingSolution (VirtualPathingNodes, a BSTSmallArray<BSVirtualPathingNode,2>, at 0x08)
class BSPathingSolution {
public:
    uint32_t uiRefCount;
    Unknown142527840NodeArray VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
};

class BSNavmesh;

// One slot of the loaded-navmesh table.
struct Unknown142527840Entry {
    uint32_t uiKey;
    BSNavmesh* spValue;
    Unknown142527840Entry* pNext;
};

// A BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >.  src: PC_PDB_2019 BSTScrapHashMap
class Unknown142527840Map {
public:
    bool Contains(uint32_t auiKey) const
    {
        uint32_t uiHash;
        BSCRC32_GenerateCRC(uiHash, auiKey, 0);
        bool bFound = false;
        if (pEntries) {
            const Unknown142527840Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        bFound = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const Unknown142527840Entry* pSentinel;
    void* pAllocator;
    Unknown142527840Entry* pEntries;
};

// Adds the loaded navmeshes of the path's loaded nodes to arOutAllowedMeshesA, once each.
// src: PC_PDB_2019 0x142527840 (`anonymous namespace'::AddLoadedPathMeshes)
void AddLoadedPathMeshes_f(Unknown142527840InfoArray& arOutAllowedMeshesA, const BSPathingSolution& arPathSoFar, uint32_t auiFirstLoadedVirtualNode, uint32_t auiLastLoadedVirtualNode, const Unknown142527840Map& aspLoadedNavmeshes)
{
    for (uint32_t i = auiFirstLoadedVirtualNode; i <= auiLastLoadedVirtualNode; ++i) {
        const BSNavmeshInfo* pInfo = arPathSoFar.VirtualPathingNodes[i].Location.pNavMesh;
        if (aspLoadedNavmeshes.Contains(pInfo->NavMeshID)) {
            if (arOutAllowedMeshesA.GetItemIndex(pInfo) == (uint32_t)-1) {
                arOutAllowedMeshesA.Add(pInfo);
            }
        }
    }
}
}   // namespace f4m_142527840

// @f4 0x1425279c0
// `anonymous namespace'::AddConnectedPreferredMeshes   bspathbuilder.cpp:1641
namespace f4m_1425279d0 {
struct vc0 {
    virtual float s0();
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_145a05f90[];
extern unsigned char DAT_145a060e0[];
void BSCRC32_GenerateCRC(__int64, int, int);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
__int64 BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
__int64 BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint(__int64, __int64, __int64, float, __int64);
void AddUnique(__int64, __int64);

__int64 AddConnectedPreferredMeshes_f(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1008;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1047;
    __int64 v1049;
    float v1057;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    float v1067;
    unsigned int v1081;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    unsigned int v1086;
    __int64 v1087;
    unsigned int v1088;
    __int64 v1102;
    unsigned int v1103;
    __int64 v1104;
    int v_lh1;
    __int64 v1105;
    __int64 v1106;
    __int64 v1107;
    __int64 v1108;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1126;
    __int64 v1140;
    __int64 t18;
    __int64 t19;
    __int64 t25;
    v1008 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a1)) + 58));
    if ((unsigned short)*(unsigned short*)((char*)((__int64)(a1)) + 88) < (unsigned short)(v1008)) {
        v1013 = (unsigned int)((unsigned int)0);
        v1014 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1013);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1013);
        *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1013));
        BSTArrayBase_ctor((__int64)(v1014));
        v1028 = (__int64)((__int64)DAT_142c49db8);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1028);
        v1029 = (__int64)((__int64)&lframe + (__int64)16);
        v1030 = (unsigned int)((unsigned int)(v1013) + (unsigned int)8);
        v1031 = (unsigned int)((unsigned int)(v1013) + (unsigned int)32);
        v1032 = (__int64)((__int64)&lframe);
        v1033 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1029);
        BSTArrayBase_InitialReserve((__int64)(v1033), (__int64)(v1032), (int)((int)(v1031)), (int)((int)(v1030)));
        v1047 = (__int64)((__int64)(*(__int64*)DAT_145a060e0));
        (*(__int64*)((char*)(v1047)));
        v1049 = (__int64)((__int64)(*(__int64*)DAT_145a05f90));
        v1057 = (float)((vc0*)(v1047))->s0();
        v1063 = (__int64)((__int64)&lframe + (__int64)16);
        v1064 = (__int64)(a2);
        v1065 = (__int64)(a1);
        v1066 = (__int64)(v1049);
        v1067 = (float)(v1057);
        BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint((__int64)(v1066), (__int64)(v1065), (__int64)(v1064), (float)(v1067), (__int64)(v1063));
        v1081 = (unsigned int)((unsigned int)(v1013));
        if ((unsigned int)*(int*)((char*)((__int64)&lframe) + 40) > (unsigned int)(v1013)) {
            do {
                v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                v1083 = (unsigned int)(v1081);
                v1084 = (unsigned int)((unsigned int)0);
                v1085 = (__int64)(*(__int64*)((char*)(v1082) + (v1083)*8));
                v1086 = (unsigned int)(*(int*)((char*)(v1085)));
                v1087 = (__int64)((__int64)&v_lh1);
                v1088 = (unsigned int)(v1086);
                BSCRC32_GenerateCRC((__int64)(v1087), (int)((int)(v1088)), (int)((int)(v1084)));
                v1102 = (__int64)(*(__int64*)((char*)(a3) + 40));
                if (v1102 != (__int64)0) {
                    v1103 = (unsigned int)(*(int*)((char*)(a3) + 12));
                    v1104 = (unsigned int)(v_lh1);
                    v1105 = (unsigned int)(v1103 - (unsigned int)1);
                    v1106 = (__int64)(v1105 & v1104);
                    t18 = (__int64)(v1106 << (int)1);
                    v1107 = (__int64)(v1106 + t18);
                    t19 = (__int64)(v1107 << (int)3);
                    v1108 = (__int64)(v1102 + t19);
                    if (v1108 != (__int64)0) {
                        if ((__int64)*(__int64*)((char*)(v1108) + 16) != v1013) {
                            L142527ae0:;
                            if ((int)*(int*)((char*)(v1108)) != (int)(v1086)) {
                                v1108 = (__int64)(*(__int64*)((char*)(v1108) + 16));
                                if (v1108 == (__int64)0) goto L142527b06;
                                if (v1108 != (__int64)*(__int64*)((char*)(a3) + 24)) goto L142527ae0;
                                goto L142527b06;
                            }
                            v1109 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                            v1110 = (__int64)(a0);
                            t25 = (__int64)(v1083 << (int)3);
                            v1111 = (__int64)(v1109 + t25);
                            AddUnique((__int64)(v1110), (__int64)(v1111));
                        }
                    }
                }
                L142527b06:;
                v1081 = (unsigned int)(v1081 + (unsigned int)1);
            } while (v1081 < (unsigned int)*(int*)((char*)((__int64)&lframe) + 40));
        }
        if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1013) {
            v1126 = (__int64)((__int64)&lframe + (__int64)16);
            BSScrapArrayAllocator_Deallocate((__int64)(v1126));
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1013));
        }
        v1140 = (__int64)((__int64)&lframe + (__int64)40);
        v1008 = (__int64)BSTArrayBase_dtor((__int64)(v1140));
    }
    return (__int64)(v1008);
}
}   // namespace f4m_1425279d0

// @f4 0x142527da0
// `anonymous namespace'::SetAllowedNavmeshArray   bspathbuilder.cpp:1745
namespace f4m_142527db0 {
extern uint32_t DAT_1438a6c80;
void AddLoadedPathMeshes_f(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
void AddConnectedPreferredMeshes_f(uint64_t, uint64_t, uint64_t, uint64_t);
void UseAllLoadedNavmeshes(uint64_t, uint64_t);

void SetAllowedNavmeshArray_f(short arg1,int64_t arg2,uint64_t arg3,uint32_t arg4, uint64_t arg5,uint32_t arg6,uint64_t arg7,uint64_t arg8)
{
  uint32_t value1;
  int64_t value2;
  int64_t value3;
  
  if (arg1 == 0) {
    AddLoadedPathMeshes_f((uint64_t)(arg2), (uint64_t)(arg3), (uint32_t)(arg4), (uint32_t)(arg6), (uint64_t)(arg8));
    value1 = *(uint32_t *)(arg2 + 0x18);
    if (value1 == 0) {
      UseAllLoadedNavmeshes((uint64_t)(arg2), (uint64_t)(arg8));
      return;
    }
    if (value1 <= DAT_1438a6c80) {
      value2 = **(int64_t **)(arg2 + 8);
      value3 = (*(int64_t **)(arg2 + 8))[value1 - 1];
      if ((value2 != 0) && (value3 != 0)) {
        AddConnectedPreferredMeshes_f((uint64_t)(arg2), (uint64_t)(value2), (uint64_t)(arg5), (uint64_t)(arg8));
        AddConnectedPreferredMeshes_f((uint64_t)(arg2), (uint64_t)(value3), (uint64_t)(arg7), (uint64_t)(arg8));
      }
    }
  }
  else if (arg1 == 1) {
    UseAllLoadedNavmeshes((uint64_t)(arg2), (uint64_t)(arg8));
    return;
  }
  return;
}
}   // namespace f4m_142527db0

// @f4 0x142527e70
// `anonymous namespace'::MakePathFromNodeCenters   bspathbuilder.cpp:1787
namespace f4m_142527e80 {
struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    uint32_t m18;
};

struct Object2
{
    uint8_t pad0[0x90];
    unsigned char m90;
};

struct Entry
{
    void* m0;
    uint32_t pad8[0x8];
    uint8_t m10[0x10];
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void* BSTArray_Add_2(void*, void*, void*);
void* BSPathingLocation_ctor_2(void*, void*);
void* BSPathingLocation_ctor_3(void*, void*, void*);
void* BSPathingLocation_dtor(void*);
void* BSNavmesh_QNavmeshInfo(void*);

void MakePathFromNodeCenters_f(Object* arNodes, Object2* arPathSoFar)
{
    unsigned char loc[48];
    unsigned char tmp2[48];
    StackObj20 point;
    uint32_t i = 0;
    if ((&arNodes->m18)[0] > i)
    {
        uint8_t* pathBase = (uint8_t*)arPathSoFar + 0x90;
        do
        {
            void* entries = arNodes->m8;
            uint64_t offset = (uint64_t)i << 5;
            BSPathingLocation_ctor_3(loc, (uint8_t*)entries + 0x10 + offset, (BSNavmesh_QNavmeshInfo(*(void**)((uint8_t*)entries + offset))));
            point.m0 = NiPoint3_ZERO;
            point.m4 = DAT_145c08da4;
            point.m8 = DAT_145c08da8;
            void* copy = BSPathingLocation_ctor_2(tmp2, loc);
            BSTArray_Add_2(pathBase, copy, &point);
            BSPathingLocation_dtor(loc);
        } while (++i < arNodes->m18);
    }
}
}   // namespace f4m_142527e80

// @f4 0x142527f50
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::Add<BSPathingLocation>   bstarray.inl:629
namespace f4m_142527f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern uint8_t DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern float NiPoint3_ZERO;
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor_2(void*, void*);
void BSPathingLocation_dtor(void*);
void BSPathingNode_ctor(void*, void*, const float&);

int BSTArray_Add_3(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[48];
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = DAT_142c496c8;
    if (result != -1)
    {
        void* result2 = BSPathingLocation_ctor_2(tmp2, apArg2);
        uint64_t offset = (uint64_t)result * 9;
        if (((uint8_t*)apArg1->m8 + offset * 8) != 0)
        {
            BSPathingNode_ctor((uint8_t*)apArg1->m8 + offset * 8, result2, NiPoint3_ZERO);
        }
        BSPathingLocation_dtor(result2);
    }
    BSPathingLocation_dtor(apArg2);
    return result;
}
}   // namespace f4m_142527f60

// @f4 0x142528000
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::ConstructItems<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData const &>   bstarray.inl:1352
namespace f4m_142528010 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

namespace BSPathBuilderMeander {
struct NodeData {
    unsigned nodeIndex;
    NiPoint3 position;
};
}
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A aP0);
};

template<> template<>
// src: PC_PDB_2019 0x142528010
void BSTArray<BSPathBuilderMeander::NodeData, BSScrapArrayAllocator>::ConstructItems<const BSPathBuilderMeander::NodeData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BSPathBuilderMeander::NodeData& aP0)
{
    typedef BSPathBuilderMeander::NodeData Item;
    Item* next = static_cast<Item*>(pData) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace f4m_142528010

// @f4 0x142528190
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::ConstructItems<BSPathingLocation>   bstarray.inl:1352
namespace f4m_1425281a0 {
extern uint8_t NiPoint3_ZERO[];
extern void BSPathingLocation_dtor(uint64_t);
extern void BSPathingNode_ctor(uint64_t, uint64_t, uint64_t);

void BSTArray_ConstructItems(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8) + (argument2 & 0xffffffff) * 0x48;
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != 0) {
        BSPathingNode_ctor((uint64_t)(value1), (uint64_t)(argument4), (uint64_t)(NiPoint3_ZERO));
      }
      value1 = value1 + 0x48;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  BSPathingLocation_dtor((uint64_t)(argument4));
  return;
}
}   // namespace f4m_1425281a0

// @f4 0x1425281f0
// Find<bool,ArrayEqualFunctor<bool,bool>,BSScrapArrayAllocator,bool>   bstarrayalg.h:197
namespace f4m_142528200 {
struct FUN_142528200_Struct {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
};

extern "C" uint32_t Find_f(FUN_142528200_Struct* self, uint8_t* value, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* data = self->data;
            uint8_t v = *value;
            if (data[i] == v) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_142528200

// @f4 0x142528240
// Find<bool,BSScrapArrayAllocator,bool>   bstarrayalg.h:215
namespace f4m_142528250 {
struct Array_142528250 {
    void* unused0;
    uint8_t* data;
    void* unused10;
    uint32_t count;
};

// Returns the index of the first byte from `start` on that equals the key byte, or -1.
int Find_2(const Array_142528250* array, const uint8_t* key, uint32_t start)
{
    int found = -1;
    for (uint32_t i = start; i < array->count && found == -1; ++i) {
        if (array->data[i] == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_142528250

// @f4 0x142528290
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:342
namespace f4m_1425282a0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1425282a0

// @f4 0x1425282f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:962
namespace f4m_142528300 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_142528300
{
    virtual ~SharedObject_142528300();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_142528300
{
    uint64_t unk00;                  // 0x00
    SharedObject_142528300* value;   // 0x08
    MapEntry_142528300* next;        // 0x10
};

// src: reasoned name
struct HashMap_142528300
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_142528300* buckets;     // 0x20
};

typedef void (*EntryCallback_142528300)(MapEntry_142528300* entry, SharedObject_142528300** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable(HashMap_142528300* map, EntryCallback_142528300 callback, bool freeBuckets)
{
    MapEntry_142528300* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    SharedObject_142528300* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_142528300

// @f4 0x1425283b0
// AutoRegisterPathBuilderFactory<BSPathingRequest,`anonymous namespace'::PathBuilderBSPathingRequest>::AutoRegisterPathBuilderFactory<BSPathingRequest,`anonymous namespace'::PathBuilderBSPathingRequest>   bspathfind.h:553
namespace f4m_1425283c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" bool BSTScatterTableKernel_SetAt(void* table, void* buckets, uint32_t hash, const uint32_t* key, void** subject, uint8_t* result);
extern "C" void BSTScatterTableBase_Rehash(void* table);

// The class virtual table installed by the factory.  src: RTTI (class key)
extern "C" uint8_t DAT_143031360[];

// The path builder registry: a header, then the counted table whose bucket block sits at 0x618.  src: reasoned name
struct PathRegistry {
    char pad00[0x618];
    void* buckets;  // 0x618
};

// The factory object registered by this constructor.  src: reasoned name
struct PathBuilderFactory {
    void* vtable;  // 0x00
};

// Registers the factory for the given class id, growing the table until it accepts it.  src: reasoned name
PathBuilderFactory* PathBuilderFactory_Init(PathBuilderFactory* self, uint32_t classId)
{
    *(void**)self = DAT_143031360;
    void* subject = self;
    __declspec(align(8)) uint32_t hash;
    // one-byte out flag of the table insert; only its address is passed
    uint8_t result;
    uint32_t key = classId;

    PathRegistry* registry = (PathRegistry*)((char*)BSTSingletonImplicit_QInstance_2() + 8);

    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t h = hash;

    while (!BSTScatterTableKernel_SetAt(registry, registry->buckets, h, &classId, &subject, &result))
        BSTScatterTableBase_Rehash(registry);

    return self;
}
}   // namespace f4m_1425283c0

// @f4 0x142528470
// BSScrapArray<int>::BSScrapArray<int>   bsscraparray.inl:48
namespace f4m_142528480 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142528480

// @f4 0x142528490
// BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData>::BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData>   bsscraparray.inl:23
namespace f4m_1425284a0 {
struct InitializedOwner1425284a0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1425284a0* BSScrapArray_ctor_2(InitializedOwner1425284a0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1425284a0

// @f4 0x1425284c0
// BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData>::BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData>   bsscraparray.inl:23
namespace f4m_1425284d0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_3(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1425284d0

// @f4 0x1425284f0
// BSScrapArray<BSPathBuilder::VirtualNodeSegment>::BSScrapArray<BSPathBuilder::VirtualNodeSegment>   bsscraparray.inl:48
namespace f4m_142528500 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor_4(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_142528500

// @f4 0x142528510
// BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings>::BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings>   bsscraparray.inl:23
namespace f4m_142528520 {
struct InitializedOwner142528520 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142528520* BSScrapArray_ctor_5(InitializedOwner142528520* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142528520

// @f4 0x142528540
// BSScrapArray<bool>::BSScrapArray<bool>   bsscraparray.inl:48
namespace f4m_142528550 {
void BSTArray_ctor_3(void* apThis);

void* BSScrapArray_ctor_6(void* apThis)
{
	BSTArray_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_142528550

// @f4 0x142528560
// BSTArray<int,BSScrapArrayAllocator>::BSTArray<int,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142528570 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _142528570_Functor {
    void* vtbl;
    void* target;
};

struct _142528570_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _142528570_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_142528570_Arr* __fastcall _142528570_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _142528570_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 4)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_142528570

// @f4 0x1425285f0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142528600 {
struct InitializedOwner142528600 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142528600* BSTArray_ctor_4(InitializedOwner142528600* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142528600

// @f4 0x142528620
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>::BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142528630 {
struct InitializedOwner142528630 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142528630* BSTArray_ctor_5(InitializedOwner142528630* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142528630

// @f4 0x142528650
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142528660 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _142528660_Functor {
    void* vtbl;
    void* target;
};

struct _142528660_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _142528660_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_142528660_Arr* __fastcall _142528660_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _142528660_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 12)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_142528660

// @f4 0x1425286e0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>::BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1425286f0 {
struct InitializedOwner1425286f0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1425286f0* BSTArray_ctor_6(InitializedOwner1425286f0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1425286f0

// @f4 0x142528710
// BSTArray<bool,BSScrapArrayAllocator>::BSTArray<bool,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142528720 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _142528720_Functor {
    void* vtbl;
    void* target;
};

struct _142528720_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _142528720_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_142528720_Arr* __fastcall _142528720_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _142528720_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 1)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_142528720

// @f4 0x1425287a0
// BSTDefaultScrapScatterTable<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScrapScatterTable<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCo   bstscraphashmap.h:63
namespace f4m_1425287b0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1425287b0

// @f4 0x1425287c0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefC   bsthashmap.h:153
namespace f4m_1425287d0 {
struct WrappedMemberOwner;
void BSTScatterTableBase_ctor(void* member);

struct WrappedMemberOwner
{
    void* unk00;
    void* member;

    WrappedMemberOwner* BSTHashMapBase_ctor();
};

// Initializes the member at +8 and returns the object; real name unknown.
WrappedMemberOwner* WrappedMemberOwner::BSTHashMapBase_ctor()
{
    BSTScatterTableBase_ctor(&member);
    return this;
}
}   // namespace f4m_1425287d0

// @f4 0x1425287e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:1012
namespace f4m_1425287f0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438a6c90;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1425287f0 {
    uint64_t payload[2];
    ScrapEntry_1425287f0* next;
};

struct ScrapStorage_1425287f0 {
    ScrapHeap* heap;
    ScrapEntry_1425287f0* entries;

    ScrapStorage_1425287f0() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1425287f0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1425287f0 storage;

    void ClearEntries() {
        ScrapEntry_1425287f0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_1425287f0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1425287f0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1425287f0::ScrapTable_1425287f0(uint32_t initialSize)
    : capacity(CalcPow2Cap_1425287f0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438a6c90),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1425287f0*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1425287f0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1425287f0

// @f4 0x142528920
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatter   bstscraphashmap.h:32
namespace f4m_142528930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142528930

// @f4 0x142528960
// BSTScrapHashMap<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >   bstscraphashmap.h:83
namespace f4m_142528970 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_142528970

// @f4 0x1425289e0
// `BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData::NodeLocationData
namespace f4m_1425289f0 {
void BSPathingLocation_ctor(void* apThis);

void* f_41_NodeLocationData_ctor(void* apThis)
{
	BSPathingLocation_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1425289f0

// @f4 0x142528a10
// BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData>::~BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData>
namespace f4m_142528a20 {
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
}   // namespace f4m_142528a20

// @f4 0x142528a40
// BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData>::~BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData>
namespace f4m_142528a50 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor_2(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_142528a50

// @f4 0x142528aa0
// BSScrapArray<BSPathBuilder::VirtualNodeSegment>::~BSScrapArray<BSPathBuilder::VirtualNodeSegment>
namespace f4m_142528ab0 {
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
}   // namespace f4m_142528ab0

// @f4 0x142528ad0
// BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings>::~BSScrapArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings>
namespace f4m_142528ae0 {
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
}   // namespace f4m_142528ae0

// @f4 0x142528b00
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::~BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142528b10 {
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
}   // namespace f4m_142528b10

// @f4 0x142528b30
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>::~BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142528b40 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor_2(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_142528b40

// @f4 0x142528b90
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::~BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142528ba0 {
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
}   // namespace f4m_142528ba0

// @f4 0x142528bc0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>::~BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142528bd0 {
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
}   // namespace f4m_142528bd0

// @f4 0x142528c10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:1024
namespace f4m_142528c20 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_142528c20
{
    virtual ~SharedObject_142528c20();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_142528c20
{
    uint64_t unk00;                  // 0x00
    SharedObject_142528c20* value;   // 0x08
    MapEntry_142528c20* next;        // 0x10
};

// src: reasoned name
struct HashMap_142528c20
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_142528c20* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSTScatterTableKernel_NoOpFunctor(MapEntry_142528c20* entry, SharedObject_142528c20** value);

void BSTScatterTableBase_dtor(HashMap_142528c20* map)
{
    MapEntry_142528c20* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    SharedObject_142528c20* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_142528c20

// @f4 0x142528df0
// AutoRegisterPathBuilderFactory<BSPathingRequest,`anonymous namespace'::PathBuilderBSPathingRequest>::`scalar deleting destructor'
namespace f4m_142528e00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142528e00

// @f4 0x142528e40
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142528e50 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* BSTScatterTableEntry_scalar_deleting_destructor(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142528e50

// @f4 0x142528ec0
// BSPathBuilder::`scalar deleting destructor'
namespace f4m_142528ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathBuilder_dtor(void*, int);

void* BSPathBuilder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathBuilder_dtor(apArg1, apArg2);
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
}   // namespace f4m_142528ed0

// @f4 0x142528f20
// `anonymous namespace'::CheckLineOfSightTriangleFlagFiltersAdapter::`scalar deleting destructor'
namespace f4m_142528f30 {
// The event sink's virtual table.
extern const void* const DAT_142d32b08[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* CheckLineOfSightTriangleFlagFiltersAdapter_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d32b08;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142528f30

// @f4 0x142528f70
// `BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData::`scalar deleting destructor'
namespace f4m_142528f80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* f_41_NodeLocationData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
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
}   // namespace f4m_142528f80

// @f4 0x142528fd0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_142528fe0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_4();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add_4()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_142528fe0

// @f4 0x142529010
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_142529020 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap::Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData*>(data)[index]) BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData(item);
    }
    return index;
}
}   // namespace f4m_142529020

// @f4 0x142529090
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1425290a0 {
// BSPathBuilder::VirtualNodeSegment
struct BSPathBuilder_VirtualNodeSegment {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>
struct BSPathBuilder_VirtualNodeSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_VirtualNodeSegment& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_VirtualNodeSegmentArrayScrap::Add(const BSPathBuilder_VirtualNodeSegment& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_VirtualNodeSegment));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_VirtualNodeSegment*>(data)[index]) BSPathBuilder_VirtualNodeSegment(item);
    }
    return index;
}
}   // namespace f4m_1425290a0

// @f4 0x142529110
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_142529120 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap::Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings*>(data)[index]) BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings(item);
    }
    return index;
}
}   // namespace f4m_142529120

// @f4 0x142529190
// BSTArray<bool,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1425291a0 {
class ScrapHeap;

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(bool&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BoolArrayScrap::Add(bool&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(bool));
    new (&static_cast<bool*>(data)[index]) bool(static_cast<bool&&>(item));
    return index;
}
}   // namespace f4m_1425291a0

// @f4 0x1425291f0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142529200 {
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData;  // `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData) */);
}
}   // namespace f4m_142529200

// @f4 0x142529230
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142529240 {
struct BSPathBuilder_VirtualNodeSegment;  // BSPathBuilder::VirtualNodeSegment
class ScrapHeap;

// BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>
struct BSPathBuilder_VirtualNodeSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_VirtualNodeSegmentArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSPathBuilder::VirtualNodeSegment) */);
}
}   // namespace f4m_142529240

// @f4 0x142529270
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142529280 {
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings;  // `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings) */);
}
}   // namespace f4m_142529280

// @f4 0x142529330
// AutoRegisterPathBuilderFactory<BSPathingRequest,`anonymous namespace'::PathBuilderBSPathingRequest>::BuildPath   bspathfind.h:563
namespace f4m_142529340 {
class Request_142529340
{
public:
    virtual ~Request_142529340();
    virtual uint32_t GetType();
    volatile long references;       // 0x08
};

struct HeapPath_142529340
{
    volatile long references;
};

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();
void BSPathingSolution_dtor(HeapPath_142529340*) throw();
uint32_t BSPathingRequest_GetClassType() throw();

struct Inner_142529340
{
    char pad00[8];
};

bool PathBuilderBSPathingRequest_BuildPath(Inner_142529340* inner, Request_142529340** request, HeapPath_142529340** path);

struct Factory_142529340
{
    char pad00[8];
    Inner_142529340 inner;       // 0x08

    bool AutoRegisterPathBuilderFactory_BuildPath(Request_142529340** request, HeapPath_142529340** path);
};

bool Factory_142529340::AutoRegisterPathBuilderFactory_BuildPath(Request_142529340** request, HeapPath_142529340** path)
{
    bool result;
    if (*request && (*request)->GetType() == BSPathingRequest_GetClassType())
    {
        Request_142529340* object = *request;
        Request_142529340* temp = object;
        if (object)
            _InterlockedIncrement(&object->references);
        result = PathBuilderBSPathingRequest_BuildPath(&inner, &temp, path);
        if (object && _InterlockedDecrement(&object->references) == 0)
            delete object;
    }
    else
        result = false;
    HeapPath_142529340* heap = *path;
    if (heap && _InterlockedDecrement(&heap->references) == 0)
    {
        BSPathingSolution_dtor(heap);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(heap, false);
    }
    return result;
}
}   // namespace f4m_142529340

// @f4 0x142529410
// `anonymous namespace'::PathBuilderBSPathingRequest::BuildPath   bspathbuilder.cpp:181
namespace f4m_142529420 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();

struct HeapPath_142529420
{
    volatile long references;
};
void BSPathingSolution_dtor(HeapPath_142529420*) throw();

class Request_142529420
{
public:
    virtual void* Delete(uint32_t flags) throw();
    volatile long references;       // 0x08
};

struct Location_142529420
{
    char pad[0x30];
};
void BSPathingLocation_dtor(Location_142529420*) throw();

class BSPathBuilder
{
public:
    virtual ~BSPathBuilder() throw();
    Location_142529420 location;    // 0x08
    Request_142529420* request;     // 0x38
    HeapPath_142529420* solution;   // 0x40
};

BSPathBuilder::~BSPathBuilder() throw()
{
    HeapPath_142529420* heap = solution;
    if (heap && _InterlockedDecrement(&heap->references) == 0)
    {
        BSPathingSolution_dtor(heap);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(heap, false);
    }
    Request_142529420* r = request;
    if (r && _InterlockedDecrement(&r->references) == 0)
        r->Delete(1);
    BSPathingLocation_dtor(&location);
}

void BSPathBuilder_ctor(void* self) throw();
bool BSPathBuilder_BuildPath(void* self) throw();

bool PathBuilderBSPathingRequest_BuildPath()
{
    uint64_t storage[0x60 / 8];
    BSPathBuilder_ctor(storage);
    bool result = BSPathBuilder_BuildPath(storage);
    ((BSPathBuilder*)storage)->BSPathBuilder::~BSPathBuilder();
    return result;
}
}   // namespace f4m_142529420

// @f4 0x1425294d0
// `anonymous namespace'::CheckLineOfSightTriangleFlagFiltersAdapter::CanCrossEdge   bspathbuilder.cpp:2115
namespace f4m_1425294e0 {
struct Element
{
    uint8_t unknown000[0x14];
    uint8_t flags;
    uint8_t unknown015[3];
};

struct Container
{
    uint8_t unknown000[0x28];
    Element* elements;
};

struct Reference
{
    Container* container;
    uint16_t index;
};

struct Filter
{
    uint8_t unknown000[0x50];
    uint32_t required;
    uint32_t forbidden;
};

struct Object
{
    uint8_t unknown000[8];
    Filter* filter;
};

bool CheckLineOfSightTriangleFlagFiltersAdapter_CanCrossEdge(Object* object, Reference* source, Reference* target)
{
    Element* targetElement = &target->container->elements[target->index];
    Element* sourceElement = &source->container->elements[source->index];
    if (sourceElement != NULL && targetElement != NULL)
    {
        Filter* filter = object->filter;
        uint8_t flags = targetElement->flags;
        if ((filter->forbidden & flags) == 0)
        {
            if ((filter->required & flags) == filter->required)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1425294e0

// @f4 0x142529520
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142529530 {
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
}   // namespace f4m_142529530

// @f4 0x142529550
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142529560 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_142529560

// @f4 0x1425295c0
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1425295d0 {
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
}   // namespace f4m_1425295d0

// @f4 0x1425295f0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::WaveSettings,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142529600 {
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
}   // namespace f4m_142529600

// @f4 0x142529620
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142529630 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData (64 bytes)
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData {
    // `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData::NodeLocationData  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_ctor();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData* item = &static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSPathingLocation_ctor();
        }
        ++item;
    }
}
}   // namespace f4m_142529630

// @f4 0x142529680
// BSNavmeshInfo::ContainsAdjacentMesh   bsnavmeshinfo.h:292
namespace f4m_142529690 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmeshInfo {
public:
    bool ContainsAdjacentMesh(uint32_t meshID) const;

private:
    uint32_t GetAdjacentMesh(uint16_t index) const
    {
        uint32_t adjacentMesh = 0;
        if (index < staticAdjacentCount) {
            if (staticAdjacentMeshes)
                adjacentMesh = staticAdjacentMeshes[index];
        } else {
            const uint16_t dynamicIndex = static_cast<uint16_t>(index - staticAdjacentCount);
            if (dynamicIndex < dynamicAdjacentMeshes.size)
                adjacentMesh = dynamicAdjacentMeshes[dynamicIndex];
        }
        return adjacentMesh;
    }

    char beforeAdjacentMeshes[0x18];
    uint32_t* staticAdjacentMeshes;
    BSTArray<uint32_t> dynamicAdjacentMeshes;
    char beforeStaticAdjacentCount[0x3a - 0x38];
    uint16_t staticAdjacentCount;
};

// src: PC_PDB_2019 0x142529690
bool BSNavmeshInfo::ContainsAdjacentMesh(uint32_t meshID) const
{
    const uint16_t count = static_cast<uint16_t>(staticAdjacentCount + dynamicAdjacentMeshes.size);
    bool adjacent = false;
    for (uint16_t index = 0; !adjacent && index < count; ++index)
        adjacent = GetAdjacentMesh(index) == meshID;
    return adjacent;
}
}   // namespace f4m_142529690

// @f4 0x142529710
// `anonymous namespace'::CreateFilters   bspathbuilder.cpp:59
namespace f4m_142529720 {
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocal;
    union { void* heap; uint64_t local[Bytes / 8]; };
    void* data() { return capacityAndLocal & 0x80000000u ? local : heap; }
};
struct FlagCost { unsigned int flag; float distance, time, cost; };
struct CostArray : BSTSmallArrayHeapAllocator<64>, BSTArrayBase {

};
struct Filters { CostArray costs; uint32_t required, excluded; };
struct Request {
    char requestData[0xdc];
    unsigned char movementFlags;
    bool BSPathingRequest_GetLargeCreature() const;
};
void CreateFilters_f(Request* const& request, Filters& filters) {
    const unsigned char flags = request->movementFlags;
    bool noWater = !(flags & 2) && !(flags & 4) && !(flags & 8);
    bool noLand = !(flags & 1);
    if (noLand)
        filters.required |= 4;
    if (noWater)
        filters.excluded |= 4;
    if (!noLand && !noWater)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > allocator(&filters.costs);
        uint32_t index = filters.costs.AddUninitialized(allocator, filters.costs.capacityAndLocal & 0x7fffffff, sizeof(FlagCost));
        FlagCost& entry = static_cast<FlagCost*>(filters.costs.data())[index];
        entry.flag = 4;
        entry.distance = 1.0f;
        entry.time = 1.0f;
        entry.cost = 1.0f;
    }
    if (request->BSPathingRequest_GetLargeCreature())
        filters.excluded |= 1;
    if (!(request->movementFlags & 8))
        filters.excluded |= 0x10;
}
}   // namespace f4m_142529720

// @f4 0x142529830
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142529840 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData (64 bytes)
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData {
    // `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData::~NodeLocationData  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData* item = &static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace f4m_142529840

// @f4 0x1425298f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:301
namespace f4m_142529900 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142529900

// @f4 0x142529a50
// BSPathingSolution::GetVirtualPathingNodeIndex   bspathingsolution.h:483
namespace f4m_142529a60 {
struct CollectionEntry
{
    uint64_t descriptorData[7];
};

struct EntryCollection
{
    const void* dispatch;
    uint32_t capacity : 31;
    uint32_t usesInlineStorage : 1;
    union
    {
        CollectionEntry* allocated;
        CollectionEntry inlineEntries[2];
    } storage;
    uint32_t count;

    uint32_t BSPathingSolution_GetVirtualPathingNodeIndex(const CollectionEntry* entry) const;
};

uint32_t EntryCollection::BSPathingSolution_GetVirtualPathingNodeIndex(const CollectionEntry* entry) const
{
    for (uint32_t index = 0; index < count; ++index)
    {
        const CollectionEntry* entries = usesInlineStorage ? storage.inlineEntries : storage.allocated;
        if (&entries[index] == entry)
            return index;
    }
    return uint32_t(-1);
}
}   // namespace f4m_142529a60

// @f4 0x142529aa0
// BSVirtualPathingNode::HasActualLocation   bsvirtualpathingnode.h:142
namespace f4m_142529ab0 {
struct Object_142529ab0
{
    uint32_t BSVirtualPathingNode_HasActualLocation() const;

    uint8_t unk00[0x2B];
    uint8_t unkBits : 1; // 0x2B
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_142529ab0::BSVirtualPathingNode_HasActualLocation() const
{
    return flag;
}
}   // namespace f4m_142529ab0

// @f4 0x142529ab0
// BSVirtualPathingNode::HasNavMesh   bsvirtualpathingnode.h:135
namespace f4m_142529ac0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt2BBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[43]) & 0x1;
}
}   // namespace f4m_142529ac0

// @f4 0x142529ac0
// BSNavmeshInfo::HasPrefferedConnections   bsnavmeshinfo.h:157
namespace f4m_142529ad0 {
// Answers whether the 16-bit count at offset 0x58 is below the 16-bit limit at offset 0x3A.
bool BSNavmeshInfo_HasPrefferedConnections(const void* object)
{
    const char* bytes = static_cast<const char*>(object);
    return *reinterpret_cast<const unsigned short*>(bytes + 0x58) < *reinterpret_cast<const unsigned short*>(bytes + 0x3A);
}
}   // namespace f4m_142529ad0

// @f4 0x142529ad0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:215
namespace f4m_142529ae0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_142529ae0

// @f4 0x142529af0
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142529b00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace f4m_142529b00

// @f4 0x142529b30
// BSTArray<int,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142529b40 {
class BSScrapArrayAllocator
{
public:
    void *data;
    uint64_t capacity;
    void *heap;
};

struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InitialReserve(BSTArrayBase *base, BSTArrayBase::IAllocatorFunctor *allocator, uint32_t capacity, uint32_t itemSize);

void BSTArray_InitialSetup(ScrapArray *array, uint32_t capacity, uint32_t size)
{
    array->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    if (BSTArrayBase_InitialReserve(&array->base, &allocator, capacity > size ? capacity : size, 4) && size)
        array->base.size = size;
}
}   // namespace f4m_142529b40

// @f4 0x142529b90
// BSTArray<BSPathBuilder::VirtualNodeSegment,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142529ba0 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayForCByteEntries_142529ba0(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_142529ba0

// @f4 0x142529bf0
// BSTArray<bool,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142529c00 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor1ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x1) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_142529c00

// @f4 0x142529c50
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_142529c60 {
struct Elem_142529c60
{
    uint32_t a, b, c, d;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Elem_142529c60* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_142529c60 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ScrapArray_142529c60* array, uint32_t index, const Elem_142529c60* item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    void* data = array->data;
    uint32_t cap = array->capacity;
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, cap, index, sizeof(Elem_142529c60));
    if (ok) {
        new (array->data + index) Elem_142529c60(*item);
    }
    return ok;
}
}   // namespace f4m_142529c60

// @f4 0x142529ce0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_142529cf0 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_142529cf0

// @f4 0x142529d20
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142529d30 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_142529d30

// @f4 0x142529d50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:148
namespace f4m_142529d60 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142529d60

// @f4 0x142529d60
// BSPathingRequest::QActorAttributes   bspathingrequest.h:268
namespace f4m_142529d70 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_QActorAttributes(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_142529d70

// @f4 0x142529d70
// BSPathingRequest::QAllowUnattachedCell   bspathingrequest.h:116
namespace f4m_142529d80 {
// An object with packed flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    uint32_t BSPathingRequest_QAllowUnattachedCell() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::BSPathingRequest_QAllowUnattachedCell() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_142529d80

// @f4 0x142529d80
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefC   bsthashmap.h:216
namespace f4m_142529d90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_142529d90

// @f4 0x142529d90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:360
namespace f4m_142529da0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_142529da0

// @f4 0x142529df0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:1138
namespace f4m_142529e00 {
struct HashEntry_142529e00
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry_142529e00* next;        // 0x10: null when the slot is empty
};

struct HashTable_142529e00
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_142529e00* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_142529e00* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_142529e00* Find_142529e00(HashTable_142529e00* table, HashEntry_142529e00* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_142529e00* result = 0;
    if (entries)
    {
        HashEntry_142529e00* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl(HashTable_142529e00* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_142529e00* entry = Find_142529e00(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_142529e00

// @f4 0x142529ec0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`5'::NodeData,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_142529ed0 {
void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_142529ed0

// @f4 0x142529f30
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_142529f40 {
void BSPathingLocation_dtor(void* item);  // destroys one 0x38-byte item

struct Item_142529f40 {
    char bytes[0x38];
};

struct Array_142529f40 {
    Item_142529f40* data;
    void* unused8;
    uint32_t count;
};

// Removes the last 0x38-byte item of the array: destroys it with BSPathingLocation_dtor, then lowers the count.
void BSTArray_RemoveLast(Array_142529f40* array)
{
    BSPathingLocation_dtor(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace f4m_142529f40

// @f4 0x142529fd0
// BSTArray<`BSPathBuilder::ApplyMeanderSettings'::`41'::NodeLocationData,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_142529fe0 {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems(void*, uint32_t, uint32_t);
void __fastcall BSPathingLocation_dtor(void*);
}

struct ArrElem {
    uint8_t data[0x40];
    __forceinline ~ArrElem() {
        BSPathingLocation_dtor(this);
    }
};

struct ArrAlloc {
    void* scrapHeap;
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x142529fe0
    bool BSTArray_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_142529fe0

// @f4 0x142b3b8d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3b8e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3b8e0

// @f4 0x142b3b8f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3b900 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3b900

// @f4 0x142b3b910
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderBSPathingRequest''   bspathbuilder.cpp:188
namespace f4m_142b3b920 {
extern char DAT_146594950;
int BSPathingRequest_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void destroy_autoRegisterPathBuilderBSPathingRequest();
int atexit_f(void (*apFunc)());

void init_autoRegisterPathBuilderBSPathingRequest()
{
	AutoRegisterPathBuilderFactory_ctor(&DAT_146594950, BSPathingRequest_GetClassType());
	atexit_f(destroy_autoRegisterPathBuilderBSPathingRequest);
}
}   // namespace f4m_142b3b920

// @f4 0x142b3b940
// `anonymous namespace'::`dynamic initializer for 'bCreateDebugInfo''   bspathbuilder.cpp:40
namespace f4m_142b3b950 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6c30;   // INISetting "bCreateDebugInfo:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bCreateDebugInfo();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCreateDebugInfo:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bCreateDebugInfo:Pathfinding" (the key of the setting at DAT_1438a6c30)
void InitINISetting_bCreateDebugInfo_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6c30);
    etMemContextS = uiSaved;
    atexit_f(destroy_bCreateDebugInfo);
}
}   // namespace f4m_142b3b950

// @f4 0x142b3b9a0
// `anonymous namespace'::`dynamic initializer for 'bUseRayCasts''   bspathbuilder.cpp:41
namespace f4m_142b3b9b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6c48;   // INISetting "bUseRayCasts:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseRayCasts();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRayCasts:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseRayCasts:Pathfinding" (the key of the setting at DAT_1438a6c48)
void InitINISetting_bUseRayCasts_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6c48);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseRayCasts);
}
}   // namespace f4m_142b3b9b0

// @f4 0x142b3ba00
// `anonymous namespace'::`dynamic initializer for 'bUseStraightLineCheckFirst''   bspathbuilder.cpp:39
namespace f4m_142b3ba10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6c18;   // INISetting "bUseStraightLineCheckFirst:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseStraightLineCheckFirst();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseStraightLineCheckFirst:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseStraightLineCheckFirst:Pathfinding" (the key of the setting at DAT_1438a6c18)
void InitINISetting_bUseStraightLineCheckFirst_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6c18);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseStraightLineCheckFirst);
}
}   // namespace f4m_142b3ba10

// @f4 0x142b3ba60
// `anonymous namespace'::`dynamic initializer for 'bUseTangentSmoothingSC''   bspathbuilder.cpp:42
namespace f4m_142b3ba70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6c60;   // INISetting "bUseTangentSmoothing:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseTangentSmoothingSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTangentSmoothing:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTangentSmoothing:Pathfinding" (the key of the setting at DAT_1438a6c60)
void InitINISetting_bUseTangentSmoothing_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6c60);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseTangentSmoothingSC);
}
}   // namespace f4m_142b3ba70

// @f4 0x142b3bac0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3bad0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3bad0

// @f4 0x142b3bae0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3baf0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3baf0

// @f4 0x142b3bb00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3bb10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3bb10

// @f4 0x142b3bb20
// `anonymous namespace'::`dynamic initializer for 'uSmallNavmeshInfoPathSC''   bspathbuilder.cpp:43
namespace f4m_142b3bb30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6c78;   // INISetting "uiSmallNavmeshInfoPathSC:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uSmallNavmeshInfoPathSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiSmallNavmeshInfoPathSC:Pathfinding": registers it with the INISettingCollection.
// src: STRING "uiSmallNavmeshInfoPathSC:Pathfinding" (the key of the setting at DAT_1438a6c78)
void InitINISetting_uiSmallNavmeshInfoPathSC_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6c78);
    etMemContextS = uiSaved;
    atexit_f(destroy_uSmallNavmeshInfoPathSC);
}
}   // namespace f4m_142b3bb30

// @f4 0x142c02ce0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderBSPathingRequest''
namespace f4m_142c02cf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_146594950;

void destroy_autoRegisterPathBuilderBSPathingRequest()
{
    DAT_146594950 = &DAT_142c69d00;
}
}   // namespace f4m_142c02cf0

// @f4 0x142c02cf0
// `anonymous namespace'::`dynamic atexit destructor for 'bCreateDebugInfo''
namespace f4m_142c02d00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6c30;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bCreateDebugInfo:Pathfinding" (the key of the setting at DAT_1438a6c30)
void DestroyINISetting_bCreateDebugInfo_Pathfinding()
{
	DAT_1438a6c30 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6c30));
	Setting_dtor(&DAT_1438a6c30);
}
}   // namespace f4m_142c02d00

// @f4 0x142c02d30
// `anonymous namespace'::`dynamic atexit destructor for 'bUseRayCasts''
namespace f4m_142c02d40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6c48;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseRayCasts:Pathfinding" (the key of the setting at DAT_1438a6c48)
void DestroyINISetting_bUseRayCasts_Pathfinding()
{
	DAT_1438a6c48 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6c48));
	Setting_dtor(&DAT_1438a6c48);
}
}   // namespace f4m_142c02d40

// @f4 0x142c02d70
// `anonymous namespace'::`dynamic atexit destructor for 'bUseStraightLineCheckFirst''
namespace f4m_142c02d80 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6c18;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseStraightLineCheckFirst:Pathfinding" (the key of the setting at DAT_1438a6c18)
void DestroyINISetting_bUseStraightLineCheckFirst_Pathfinding()
{
	DAT_1438a6c18 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6c18));
	Setting_dtor(&DAT_1438a6c18);
}
}   // namespace f4m_142c02d80

// @f4 0x142c02db0
// `anonymous namespace'::`dynamic atexit destructor for 'bUseTangentSmoothingSC''
namespace f4m_142c02dc0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6c60;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseTangentSmoothing:Pathfinding" (the key of the setting at DAT_1438a6c60)
void DestroyINISetting_bUseTangentSmoothing_Pathfinding()
{
	DAT_1438a6c60 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6c60));
	Setting_dtor(&DAT_1438a6c60);
}
}   // namespace f4m_142c02dc0

// @f4 0x142c02df0
// `anonymous namespace'::`dynamic atexit destructor for 'uSmallNavmeshInfoPathSC''
namespace f4m_142c02e00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6c78;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uiSmallNavmeshInfoPathSC:Pathfinding" (the key of the setting at DAT_1438a6c78)
void DestroyINISetting_uiSmallNavmeshInfoPathSC_Pathfinding()
{
	DAT_1438a6c78 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6c78));
	Setting_dtor(&DAT_1438a6c78);
}
}   // namespace f4m_142c02e00
