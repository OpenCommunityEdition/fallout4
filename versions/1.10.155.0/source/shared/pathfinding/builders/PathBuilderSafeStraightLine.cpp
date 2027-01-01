#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1407a6620
// PathBuilderSafeStraightLine::BuildPathToSafeStraightLine   pathbuildersafestraightline.cpp:44
namespace f4m_1407a6630 {
// src: PC_PDB_2019 0x1407a6630
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
    void operator*=(float scale) { x *= scale; y *= scale; z *= scale; }
};
struct Triangle {
    unsigned short vertex[3], edge[3];
    float height;
    unsigned int flags, cover;
};
struct BSNavmeshInfo;
struct BSNavmesh {
    virtual ~BSNavmesh();
    long refCount;
    NiPoint3* vertices;
    unsigned vertexCapacity, vertexAllocator, vertexCount;
    Triangle* triangles;
    BSNavmeshInfo* BSNavmesh_QNavmeshInfo();
};
struct MeshPointer {
    BSNavmesh* mesh;
    MeshPointer() : mesh(0) {}
    void Release() {
        BSNavmesh* held = mesh;
        if (held && (_InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0)) delete held;
    }
};
struct Filter { void* vtable; float minimum, maximum; unsigned char flags; };
Filter* FindTriangleForLocationTraversableFilter_ctor(Filter*, unsigned char, float, float);
struct Location {
    NiPoint3 position;
    BSNavmeshInfo* info;
    void* cell;
    void* space;
    unsigned short triangle;
    bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle(Filter&);
    bool BSPathingLocation_GetNavMeshAndTriangle(MeshPointer&, unsigned short&) const;
};
struct Request {
    void* vtable;
    long refCount;
    Location start;
    NiPoint3 startOffset;
    unsigned startFlags;
    void* startData;
    Location goal;
    NiPoint3 goalOffset, extents;
    float radius, height;
    void* actor;
    void* agent;
    void* pathingData;
    NiPoint3 heading;
    unsigned movement;
    float speed, tolerance;
    unsigned short restrictions, mode;
    unsigned char traversal;
};
struct TriLocation {
    BSNavmesh* mesh;
    unsigned short triangle;
    NiPoint3 position;
    void* context;
};
class BSScrapArrayAllocator { public: void* heap; void* data; unsigned capacity; };

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ReserveFunctor;
void BSTArrayBase_ctor(unsigned*);
void BSTArrayBase_dtor(unsigned*);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*);
bool BSTArrayBase_InitialReserve(unsigned*, const ReserveFunctor&, unsigned, unsigned);
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {

    ScrapArray() { heap = 0; data = 0; capacity = 0; BSTArrayBase_ctor(&size); }
    void Reserve(unsigned elementSize) {
        size = 0;
        BSTArrayBase_InitialReserve(&size, ReserveFunctor(this), 32, elementSize);
    }
    void Clear() {
        if (data) { BSScrapArrayAllocator_Deallocate(this); size = 0; }
        BSTArrayBase_dtor(&size);
    }
};
struct Lock {};
void ExpiredNavmeshesAutoReadLock_ctor(Lock*);
void ExpiredNavmeshesAutoReadLock_dtor(Lock*);
// Storage for the NavMeshSearchSLPoint object constructed and destroyed by the search routines.
typedef std::aligned_storage<0x200, 8>::type Search;
void NavMeshSearchSLPoint_ctor(Search*, const Request&, const ScrapArray&, const ScrapArray&);
void NavMeshSearchSLPoint_dtor(Search*);
bool NavMeshSearchSLPoint_BuildPathToSafeStraightLine(Search*, TriLocation&, TriLocation&, ScrapArray&, ScrapArray&);
struct VirtualNodes { unsigned BSTArray_Add(NiPoint3, const BSNavmeshInfo*); };
struct Solution {
    void* base;
    VirtualNodes nodes;
    void BSPathingSolution_SetLoadedVirtualNodeIndices(int,int);
    void AddNode(const NiPoint3& point, BSNavmesh* mesh) {
        const BSNavmeshInfo* info = mesh->BSNavmesh_QNavmeshInfo();
        nodes.BSTArray_Add(point, info);
    }
};
struct Pathing {
    virtual ~Pathing();
    virtual void Update();
    virtual void Clear();
    virtual void GetLoadedMeshes(ScrapArray&);
    bool BSPathing_PiecewiseSmoothPath(Request&, Solution&, const NiPoint3&, const NiPoint3&, const ScrapArray&, const ScrapArray&);
};
extern Pathing* DAT_1458ceb18;

bool PathBuilderSafeStraightLine_BuildPathToSafeStraightLine(Request* const& request, Solution* const& solution) {
    bool result = false;
    Filter filter;
    FindTriangleForLocationTraversableFilter_ctor(&filter, request->traversal, 0.0f, 64.0f);
    if (request->start.BSPathingLocation_ResolveToClosestNavmeshAndTriangle(filter)) {
        MeshPointer startMesh;
        unsigned short startTriangle = 0xffff;
        if (request->start.BSPathingLocation_GetNavMeshAndTriangle(startMesh, startTriangle)) {
            TriLocation start;
            start.mesh = startMesh.mesh;
            start.triangle = startTriangle;
            NiPoint3 startPosition(request->start.position);
            if (request->goal.BSPathingLocation_ResolveToClosestNavmeshAndTriangle(filter)) {
                MeshPointer goalMesh;
                unsigned short goalTriangle = 0xffff;
                if (request->goal.BSPathingLocation_GetNavMeshAndTriangle(goalMesh, goalTriangle)) {
                    TriLocation goal;
                    goal.mesh = goalMesh.mesh;
                    goal.triangle = goalTriangle;
                    Lock lock;
                    ExpiredNavmeshesAutoReadLock_ctor(&lock);
                    {
                        ScrapArray loaded;
                        DAT_1458ceb18->GetLoadedMeshes(loaded);
                        ScrapArray ignored;
                        Search search;
                        NavMeshSearchSLPoint_ctor(&search, *request, loaded, ignored);
                        {
                            ScrapArray nodes;
                            nodes.Reserve(sizeof(TriLocation));
                            ScrapArray links;
                            links.Reserve(24);
                            if (NavMeshSearchSLPoint_BuildPathToSafeStraightLine(&search, start, goal, nodes, links)) {
                                TriLocation end = static_cast<TriLocation*>(nodes.data)[nodes.size - 1];
                                const Triangle& tri = end.mesh->triangles[end.triangle];
                                NiPoint3 endPosition(end.mesh->vertices[tri.vertex[0]]);
                                endPosition += end.mesh->vertices[tri.vertex[1]];
                                endPosition += end.mesh->vertices[tri.vertex[2]];
                                endPosition *= 0.333333f;
                                solution->AddNode(startPosition, start.mesh);
                                solution->AddNode(endPosition, end.mesh);
                                solution->BSPathingSolution_SetLoadedVirtualNodeIndices(0, 1);
                                result = DAT_1458ceb18->BSPathing_PiecewiseSmoothPath(*request, *solution, startPosition, endPosition, nodes, links);
                            }
                            links.Clear();
                            nodes.Clear();
                        }
                        NavMeshSearchSLPoint_dtor(&search);
                        ignored.Clear();
                        loaded.Clear();
                    }
                    ExpiredNavmeshesAutoReadLock_dtor(&lock);
                }
                goalMesh.Release();
            }
        }
        startMesh.Release();
    }
    return result;
}
}   // namespace f4m_1407a6630

// @f4 0x1407a6b00
// AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine,PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine,PathBuilderSa   bspathfind.h:553
namespace f4m_1407a6b10 {
class PathingRequestSafeStraightLine;
class PathBuilderSafeStraightLine
{
public:
    class PathBuilderSafeStraightLinePath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a6b10

// @f4 0x1407a6bf0
// AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine,PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::`scalar deleting destructor'
namespace f4m_1407a6c00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407a6c00

// @f4 0x142a66fb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a66fc0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a66fc0

// @f4 0x142a66fd0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a66fe0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a66fe0

// @f4 0x142a66ff0
// PathBuilderSafeStraightLine::`dynamic initializer for 'autoRegisterPathBuilderSafeStraightLinePath''   pathbuildersafestraightline.cpp:35
namespace f4m_142a67000 {
extern char PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath;
int PathingRequestSafeStraightLine_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderSafeStraightLine_destroy_autoRegisterPathBuilderSafeStraightLinePath();
int atexit_f(void (*apFunc)());

void PathBuilderSafeStraightLine_init_autoRegisterPathBuilderSafeStraightLinePath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath, PathingRequestSafeStraightLine_GetClassType());
	atexit_f(PathBuilderSafeStraightLine_destroy_autoRegisterPathBuilderSafeStraightLinePath);
}
}   // namespace f4m_142a67000

// @f4 0x142a67020
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a67030 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a67030

// @f4 0x142a67040
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a67050 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a67050

// @f4 0x142a67060
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a67070 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a67070

// @f4 0x142bbe800
// PathBuilderSafeStraightLine::`dynamic atexit destructor for 'autoRegisterPathBuilderSafeStraightLinePath''
namespace f4m_142bbe810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath;

void PathBuilderSafeStraightLine_destroy_autoRegisterPathBuilderSafeStraightLinePath()
{
    PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe810
