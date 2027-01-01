#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <math.h>
#include <float.h>
#include <locale>

// @f4 0x142557b40
// GroundPathRayValidator::GroundPathRayValidator   bspathingnodegenerator.cpp:506
namespace f4m_142557b50 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};

struct Source
{
	char pad00[0x88];
	unsigned int u88;
};

extern void* DAT_1430361f8[];

Object* GroundPathRayValidator_ctor(Object* apThis, Source* apOther)
{
	apThis->pVtable = DAT_1430361f8;
	apThis->u8 = apOther->u88;
	return apThis;
}
}   // namespace f4m_142557b50

// @f4 0x142557b60
// GroundPathRayValidator::ValidateZDelta   bspathingnodegenerator.cpp:517
namespace f4m_142557b70 {
extern float DAT_1438ad1b0;  // default maximum Z step

struct BSPathSmootherPOV
{
	uint32_t eType;  // 00
	float x;         // 04
	float y;         // 08
	float z;         // 0C
};

class GroundPathRayValidator
{
public:
	virtual bool ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV);

	float fMaxZStep;  // 08
};

// src: PC_PDB_2019 0x142557b70
bool GroundPathRayValidator::ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV)
{
	const float dx = arThisPOV.x - arParentPOV.x;
	const float dy = arThisPOV.y - arParentPOV.y;
	const float dz = arThisPOV.z - arParentPOV.z;
	const float horiz = dy * dy + dx * dx;
	const float dzSq = dz * dz;
	const float step = (arThisPOV.eType == 3) ? fMaxZStep : DAT_1438ad1b0;
	const float slope = horiz * 2.0f * 2.0f;
	const float stepSq = step * step;
	const float allowed = (stepSq > slope) ? stepSq : slope;
	return allowed >= dzSq;
}
}   // namespace f4m_142557b70

// @f4 0x142557c00
// WaterPathRayValidator::WaterPathRayValidator   bspathingnodegenerator.cpp:551
namespace f4m_142557c10 {
struct DispatchObject142557c10 { const void* dispatch; };
extern const char DAT_143036218[];

DispatchObject142557c10* WaterPathRayValidator_ctor(DispatchObject142557c10* self)
{
    self->dispatch = DAT_143036218;
    return self;
}
}   // namespace f4m_142557c10

// @f4 0x142557c20
// WaterPathRayValidator::ValidateZDelta   bspathingnodegenerator.cpp:563
namespace f4m_142557c30 {
class WaterPathRayValidator;

bool WaterPathRayValidator_ValidateZDelta(const WaterPathRayValidator*)
{
    return true;
}
}   // namespace f4m_142557c30

// @f4 0x142557c30
// WaterPathRayValidator::ValidateCastResult   bspathingnodegenerator.cpp:574
namespace f4m_142557c40 {
class WaterPathRayValidator;

bool WaterPathRayValidator_ValidateCastResult(const WaterPathRayValidator*)
{
    return true;
}
}   // namespace f4m_142557c40

// @f4 0x142557c40
// PathSmootherAddNodeForLargeZDeltaFunctor::PathSmootherAddNodeForLargeZDeltaFunctor   bspathingnodegenerator.cpp:254
namespace f4m_142557c50 {
// Allocator half of the object's array: the heap it draws from, then its block and capacity.
struct ScrapAllocator142557c50
{
    ScrapAllocator142557c50() : heap(0), data(0), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

extern float DAT_1438ad198;   // scale applied to the stored rate

extern const void* const DAT_142c49db8[];   // vtable of the allocator functor for this allocator type

// The array's allocator functor: the functor vtable for this allocator type and the allocator it serves.
struct ScrapFunctor142557c50
{
    ScrapFunctor142557c50(ScrapAllocator142557c50* allocator) : vtbl(DAT_142c49db8), allocator(allocator) {}

    const void* const* vtbl;
    ScrapAllocator142557c50* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* array, ScrapFunctor142557c50& allocator, uint32_t capacity, uint32_t itemSize);

// An array of 0x28-byte entries reserved for 0x20 of them, followed by the construction arguments.
struct Object142557c50
{
    Object142557c50(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag);

    ScrapAllocator142557c50 allocator;   // +0x00
    BSTArrayBase array;                  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    float unk38;
    uint8_t unk3c;
    float unk40;
    void* unk48;
};

// src: reasoned name unknown; kept as the placeholder.
// Builds the array, reserves room for 0x20 entries, then stores the arguments (the rate scaled by a constant).
Object142557c50::Object142557c50(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag)
{
    BSTArrayBase_ctor(&array);
    ScrapFunctor142557c50 functor(&allocator);
    BSTArrayBase_InitialReserve(&array, functor, 0x20, 0x28);
    unk20 = first;
    unk28 = second;
    unk30 = third;
    unk38 = value;
    unk3c = flag;
    unk40 = DAT_1438ad198 * rate;
    unk48 = owner;
}
}   // namespace f4m_142557c50

// @f4 0x142557d10
// PathSmootherAddNodeForLargeZDeltaFunctor::operator()   bspathingnodegenerator.cpp:263
namespace f4m_142557d20 {
struct Position_142557d20
{
    float x, y, z;
};

struct Element_142557d20
{
    Element_142557d20(void* t, uint16_t i, uint32_t c, float x, float y, float z) : target(t), id(i), count(c) { pos.x = x; pos.y = y; pos.z = z; }
    Element_142557d20(const Element_142557d20& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position_142557d20 pos;     // 0x18
};

typedef Element_142557d20 Request_142557d20;

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_142557d20* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_142557d20 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool PathSmootherAddNodeForLargeZDeltaFunctor_op_call(const Request_142557d20* request);
};

void BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const Position_142557d20* pos, float* z);

bool ScrapArray_142557d20::PathSmootherAddNodeForLargeZDeltaFunctor_op_call(const Request_142557d20* request)
{
    const Position_142557d20* pp = &request->pos;
    Element_142557d20 element(request->target, request->id, request->count, pp->x, pp->y, pp->z);
    BSNavmesh_ComputeTriangleZForLocation(element.target, element.id, pp, &element.pos.z);
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Element_142557d20));
    if (index != 0xffffffff)
        new (data + index) Element_142557d20(element);
    return true;
}
}   // namespace f4m_142557d20

// @f4 0x142557df0
// PathSmootherAddNodeForLargeZDeltaFunctor::GenerateLocationsAndTangents   bspathingnodegenerator.cpp:274
namespace f4m_142557e00 {
class ScrapHeap;
class NiPoint3;
class BSPathingNode;
struct BSFastNavmeshEdgeLocation;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& value);
    uint32_t Add(const T& value);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<BSFastNavmeshEdgeLocation> EdgeLocations;
typedef BSScrapArray<BSPathingNode> PathNodes;

// Both callees append nodes with scaled tangents. Only the first also
// consults the heights of the triangles between the endpoints.
extern "C" bool GenerateFloatingLocationsAndTangents_f(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);
extern "C" bool GenerateLocationsAndTangents_f(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    bool GenerateLocationsAndTangents();

    EdgeLocations locations;
    const BSFastNavmeshEdgeLocation& start;
    const BSFastNavmeshEdgeLocation& end;
    const NiPoint3& tangent;
    float tangentScale;
    bool checkTriangleHeights;
    float maxDeviation;
    PathNodes& nodes;
};

// src: PC_PDB_2019 0x142557e00
bool PathSmootherAddNodeForLargeZDeltaFunctor::GenerateLocationsAndTangents()
{
    bool generated = locations.size != 0;
    if (generated) {
        locations.Insert(0, start);
        locations.Add(end);
        if (checkTriangleHeights)
            generated = GenerateFloatingLocationsAndTangents_f(locations, nodes, tangent, maxDeviation, tangentScale);
        else
            generated = GenerateLocationsAndTangents_f(locations, nodes, tangent, maxDeviation, tangentScale);
    }
    return generated;
}
}   // namespace f4m_142557e00

// @f4 0x142557e60
// PathSmootherAddNodeForWaterPath::PathSmootherAddNodeForWaterPath   bspathingnodegenerator.cpp:324
namespace f4m_142557e70 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor.
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

bool BSTArrayBase_InitialReserve(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    explicit BSScrapArray(uint32_t aiInitialReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(&base, functor, aiInitialReserve, sizeof(T));
    }

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

class BSPathingNode
{
public:
    char data[0x28];
};

struct BSFastNavmeshEdgeLocation
{
    uint64_t handle[3];
    NiPoint3 Location;      // 0x18
};

extern const float DAT_1438ad198;

class PathSmootherAddNodeForWaterPath
{
public:
    PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight);

    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;  // 0x00
    const BSFastNavmeshEdgeLocation& rStart;                // 0x20
    const BSFastNavmeshEdgeLocation& rEnd;                  // 0x28
    const NiPoint3& rUnitDelta;                             // 0x30
    float fActorRadius;                                     // 0x38
    float fMaxDistanceFromNavmesh;                          // 0x3c
    const NiPoint3& rPointOnPlane;                          // 0x40
    const NiPoint3& rPlaneNormal;                           // 0x48
    BSScrapArray<BSPathingNode>& rOutNodes;                 // 0x50
};

// src: PC_PDB_2019 0x142557e70
PathSmootherAddNodeForWaterPath::PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight)
    : Intersections(32)
    , rStart(arStart)
    , rEnd(arEnd)
    , rUnitDelta(arUnitDelta)
    , fActorRadius(afActorRadius)
    , fMaxDistanceFromNavmesh(DAT_1438ad198 * afActorHeight)
    , rPointOnPlane(arPointOnPlane)
    , rPlaneNormal(arPlaneNormal)
    , rOutNodes(arOutNodes)
{
}
}   // namespace f4m_142557e70

// @f4 0x142558000
// PathSmootherAddNodeForWaterPath::GenerateLocationsAndTangents   bspathingnodegenerator.cpp:346
namespace f4m_142558010 {
struct BSFastNavmeshEdgeLocation;
struct NiPoint3;
struct BSPathingNode;

struct PathSmootherAddNodeForWaterPath {
    void* pIntersections;                              // +0x00
    uint32_t nIntersections;                           // +0x08
    uint32_t nIntersectionsCapacity;                   // +0x0c
    void* pAllocator;                                  // +0x10
    uint32_t nCount;                                   // +0x18
    uint32_t nUnk1c;                                   // +0x1c
    const BSFastNavmeshEdgeLocation* rStart;           // +0x20
    const BSFastNavmeshEdgeLocation* rEnd;             // +0x28
    const NiPoint3* rUnitDelta;                        // +0x30
    float fActorRadius;                                // +0x38
    float fMaxDistanceFromNavmesh;                     // +0x3c
    const NiPoint3* rPointOnPlane;                     // +0x40
    const NiPoint3* rPlaneNormal;                      // +0x48
    void* rOutNodes;                                   // +0x50

    bool GenerateLocationsAndTangents();
};

bool BSTArray_Insert(void* array, unsigned int index, const BSFastNavmeshEdgeLocation& element);
unsigned int BSTArray_Add(void* array, const BSFastNavmeshEdgeLocation& element);
bool GenerateLocationsAndTangents_f(PathSmootherAddNodeForWaterPath* owner, void* outNodes, const NiPoint3* unitDelta, float maxDist, float actorRadius);

// src: PC_PDB_2019 0x142558010
bool PathSmootherAddNodeForWaterPath::GenerateLocationsAndTangents()
{
    bool bResult = (nCount != 0);
    if (bResult) {
        BSTArray_Insert(this, 0, *rStart);
        BSTArray_Add(this, *rEnd);
        bResult = GenerateLocationsAndTangents_f(this, rOutNodes, rUnitDelta, fMaxDistanceFromNavmesh, fActorRadius);
    }
    return bResult;
}
}   // namespace f4m_142558010

// @f4 0x142558080
// IPathingNodeGenerator::AddPathingNode   bspathingnodegenerator.cpp:675
namespace f4m_142558090 {
// IPathingNodeGenerator_AddPathingNode: IPathingNodeGenerator, virtual function slot 1: adds a node for the given
// position to the generator's output; always succeeds.

struct PathPoint
{
    float x;
    float y;
    float z;
};

struct PathNodeData
{
    PathNodeData* BSPathingLocation_ctor();

    unsigned char data[0x30];
};

struct PathNodeSink
{
    void BSTArray_Add_2(PathNodeData* a_node, PathPoint* a_position);
};

class IPathingNodeGenerator
{
public:
    virtual void Unk_00();
    virtual bool IPathingNodeGenerator_AddPathingNode(void* a_unused, const PathPoint* a_position);

    PathNodeSink* sink;
};

bool IPathingNodeGenerator::IPathingNodeGenerator_AddPathingNode(void* a_unused, const PathPoint* a_position)
{
    PathPoint position;
    position.x = a_position->x;
    position.y = a_position->y;
    position.z = a_position->z;
    PathNodeData node;
    sink->BSTArray_Add_2(node.BSPathingLocation_ctor(), &position);
    return true;
}
}   // namespace f4m_142558090

// @f4 0x142558100
// GenerateNodeForArcParameters::GenerateNodeForArcParameters   bspathingnodegenerator.cpp:652
namespace f4m_142558110 {
struct Object;

struct Object
{
	float f0;
	unsigned int u4;
	float f8;
	float fc;
};

extern float fminThresholdAngleC_f;
extern float fmaxThresholdAngleC_f;
extern float fstepAngleC_f;

Object* GenerateNodeForArcParameters_ctor(Object* apThis)
{
	float v0 = fminThresholdAngleC_f;
	float v1 = fmaxThresholdAngleC_f;
	apThis->u4 = 0x42480000;
	apThis->f0 = v0;
	float v2 = fstepAngleC_f;
	apThis->f8 = v1;
	apThis->fc = v2;
	return apThis;
}
}   // namespace f4m_142558110

// @f4 0x142558140
// GroundPathPathingNodeGenerator::GroundPathPathingNodeGenerator   bspathingnodegenerator.cpp:694
namespace f4m_142558150 {
extern "C" void* DAT_143036260;

struct GroundPathPathingNodeGenerator_142558150 {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
};

struct Source_142558150 {
    uint8_t unk00[0xc0];
    uint32_t unkC0;
    uint32_t unkC4;
    uint8_t unkC8[0x14];
    uint8_t unkDC;
};

extern "C" GroundPathPathingNodeGenerator_142558150* GroundPathPathingNodeGenerator_ctor(GroundPathPathingNodeGenerator_142558150* self, Source_142558150* src, void* a3, void* a4)
{
    self->unk08 = a4;
    self->unk10 = a3;
    self->vtable = &DAT_143036260;
    self->unk18 = src->unkC0;
    self->unk1c = src->unkC4;
    self->unk20 = static_cast<uint8_t>((src->unkDC >> 3) & 1);
    return self;
}
}   // namespace f4m_142558150

// @f4 0x142558180
// GroundPathPathingNodeGenerator::GenerateNodesForArc   bspathingnodegenerator.cpp:705
namespace f4m_142558190 {
struct A;
struct B;
struct C;
struct D;
struct Inner;
struct Extra;

// src: reasoned name
struct Tag {};

// src: reasoned name
struct Context {
    void* unknown000;
    Inner* inner;
    Extra* extra;
};

// Captured by reference.  src: reasoned name
struct Pack {
    Inner* inner;
    Tag* tag;
};

void GenerateNodesForArc_f(A* a, B* b, C* c, D* d, Extra* extra, Pack* pack);

// Runs the worker with the context's parts captured.
void GroundPathPathingNodeGenerator_GenerateNodesForArc(Context* context, A* a, B* b, C* c, D* d)
{
    Tag tag;
    Pack pack = { context->inner, &tag };
    GenerateNodesForArc_f(a, b, c, d, context->extra, &pack);
}
}   // namespace f4m_142558190

// @f4 0x1425583e0
// WaterPathPathingNodeGenerator::WaterPathPathingNodeGenerator   bspathingnodegenerator.cpp:746
namespace f4m_1425583f0 {
struct Object;
struct Arg1;
struct Arg3;
struct Arg4;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

struct Arg1
{
	char pad00[0xc0];
	unsigned int uc0;
	unsigned int uc4;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg4
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_143036288[];

Object* WaterPathPathingNodeGenerator_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned __int64 auiArg5)
{
	apThis->u10 = auiArg2;
	apThis->u8 = auiArg5;
	apThis->pVtable = DAT_143036288;
	apThis->u18 = apArg1->uc0;
	apThis->u1c = apArg1->uc4;
	apThis->u20 = apArg3->u0;
	apThis->u24 = apArg3->u4;
	apThis->u28 = apArg3->u8;
	apThis->u2c = apArg4->u0;
	apThis->u30 = apArg4->u4;
	apThis->u34 = apArg4->u8;
	return apThis;
}
}   // namespace f4m_1425583f0

// @f4 0x142558450
// WaterPathPathingNodeGenerator::AddPathingNode   bspathingnodegenerator.cpp:755
namespace f4m_142558460 {
struct BSFastNavmeshEdgeLocation;
struct GenerateNodeForArcParameters;
class BSNavmeshInfo;

// src: PC_PDB_2019 0x142488f30
class BSPathingLocation {
public:
    explicit BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();

private:
    // src: reasoned from the location and navmesh queries
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned short locationFlags;
    const BSNavmeshInfo* navmeshInfo;
    uint64_t unresolved18;
    uint64_t unresolved20;
    uint64_t unresolved28;
};

// src: PC_PDB_2019 0x1424cace0
class BSPathingNode {
public:
    ~BSPathingNode();

private:
    // src: reasoned from the constructor arguments and element stride
    BSPathingLocation location;
    NiPoint3 tangent;
    uint32_t unresolved3C;
    uint64_t unresolved40;
};

// src: PC_PDB_2019 0x142558de0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::QBuffer())[index];
    }

    void RemoveLast()
    {
        (*this)[size - 1].~T();
        --size;
    }
};

// src: PC_PDB_2019 0x142558de0
// Q14: The by-value tangent uses an indirect argument with a separate copy.
uint32_t BSTArray_Add_2(BSTArray<BSPathingNode, BSScrapArrayAllocator>* nodes,
                       BSPathingLocation location, const NiPoint3& tangent);

// src: RTTI
struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) = 0;

    // src: reasoned from the array used to append generated nodes
    BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
};

struct WaterPathPathingNodeGenerator : IPathingNodeGenerator {
    bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) override;

    const GenerateNodeForArcParameters& rArcParameters;
    float fActorRadius;
    float fActorHeight;
    NiPoint3 PlaneOrigin;
    NiPoint3 PlaneNormal;
};

namespace {

// src: PC_PDB_2019 0x14255a6a0
struct WaterNodeAndTangentModifyFunctor {
    WaterNodeAndTangentModifyFunctor(const NiPoint3& origin, const NiPoint3& normal)
        : planeOrigin(origin), planeNormal(normal)
    {
    }

    const NiPoint3& planeOrigin;
    const NiPoint3& planeNormal;

    bool operator()(BSPathingNode& node) const;

    bool ModifyLast(const IPathingNodeGenerator& generator) const
    {
        auto& nodes = *generator.pNodes;
        const uint32_t nodeCount = nodes.size;
        BSPathingNode* const nodeData = static_cast<BSPathingNode*>(nodes.QBuffer());
        return (*this)(nodeData[nodeCount - 1]);
    }
};

}  // namespace

// src: PC_PDB_2019 0x142558460
bool WaterPathPathingNodeGenerator::AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent)
{
    {
        NiPoint3 tangent = { arTangent.x, arTangent.y, arTangent.z };
        BSTArray_Add_2(pNodes, BSPathingLocation(arLocation), tangent);
    }

    // Q14: Apply the modifier to the last node after both plane references are set.
    const bool modified = WaterNodeAndTangentModifyFunctor(PlaneOrigin, PlaneNormal).ModifyLast(*this);
    if (!modified) {
        pNodes->RemoveLast();
    }
    return modified;
}
}   // namespace f4m_142558460

// @f4 0x142558510
// WaterPathPathingNodeGenerator::GenerateNodesForArc   bspathingnodegenerator.cpp:777
namespace f4m_142558520 {
uint64_t GenerateNodesForArc_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void WaterPathPathingNodeGenerator_GenerateNodesForArc(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = arg1 + 0x20;
    localState1.value2 = arg1 + 0x2c;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState2.value1 = value3;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    GenerateNodesForArc_2(arg2, arg3, arg4, arg5, value6, reinterpret_cast<uintptr_t>(&localState2));
    return;
}
}   // namespace f4m_142558520

// @f4 0x142558780
// `anonymous namespace'::FindArcMidPoint   bspathingnodegenerator.cpp:50
namespace f4m_142558790 {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

class BSNavmesh;
struct BSFastNavmeshEdgeLocation;

struct AngleSinCos
{
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos(float afAngle) : fCos(cosf(afAngle)), fSin(sinf(afAngle)) {}
    AngleSinCos() : fCos(0.0f), fSin(0.0f) {}

    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    AngleSinCos operator+(const AngleSinCos& arOther) const
    {
        return AngleSinCos(fCos * arOther.fCos - fSin * arOther.fSin, fCos * arOther.fSin + fSin * arOther.fCos);
    }

    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}
    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}
    AngleSinCosArc() : Start(), End(), Dir(AD_NONE) {}

    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        POV_TYPE_INVALID = -1,
        POV_TYPE_LEFT_VERTEX = 0,
        POV_TYPE_RIGHT_VERTEX = 1,
        POV_TYPE_START = 2,
        POV_TYPE_GOAL = 3,
        POV_TYPE_AVOIDNODE = 4,
        POV_TYPE_AVOIDNODE_ACTOR = 5,
        POV_TYPE_NAVMESH_START_EDGE_HELPER = 6,
        POV_TYPE_NAVMESH_GOAL_EDGE_HELPER = 7,
        POV_TYPE_AVOIDNODE_START_HELPER = 8,
        POV_TYPE_AVOIDNODE_GOAL_HELPER = 9
    };

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

namespace BSPathSmootherRayCast
{
    bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arArcStartLocation, const Sphere& arSphere,
                                       const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arOutLocation);
}

namespace
{
    // src: PC_PDB_2019 0x142558790
    bool FindArcMidPoint(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc,
                         const BSFastNavmeshEdgeLocation& arArcStartLocation, AngleSinCos& arOutMidPointAngle,
                         BSFastNavmeshEdgeLocation& arOutMidPointLocation)
    {
        float fAngleLength = arArc.GetAngleLength();
        arOutMidPointAngle = arArc.Start + (arArc.Dir == AD_CCW ? AngleSinCos(fAngleLength * 0.5f) : AngleSinCos(fAngleLength * -0.5f));
        AngleSinCosArc midPointArc(arArc.Start, arOutMidPointAngle, arArc.Dir);
        return BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(arArcStartLocation, arPOV.SphereData, midPointArc, arOutMidPointLocation);
    }
}
}   // namespace f4m_142558790

// @f4 0x142558880
// `anonymous namespace'::GenerateLocationsAndTangents   bspathingnodegenerator.cpp:133
namespace f4m_142558890 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmesh;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float BSNavmeshMath_DistanceFromLine(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *BSPathingLocation_ctor(PathingLocation *, const NavLocation &);
extern void BSTArray_Add_2(Waypoints *, PathingLocation *, const NiPoint3 &);

bool GenerateLocationsAndTangents_f(const PathSequence &path, Waypoints *out,
                   const NiPoint3 &direction, float tolerance, float scale) {
  bool valid = path.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < path.steps.size) {
      bool split = false;
      const NavLocation &a = path.steps[start];
      const NavLocation &b = path.steps[end];
      for (unsigned i = start + 1; i < end && !split; ++i) {
        split = BSNavmeshMath_DistanceFromLine(path.steps[i].position, a.position, b.position) >= tolerance;
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = direction * scale;
        BSTArray_Add_2(out, BSPathingLocation_ctor(&location, path.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace f4m_142558890

// @f4 0x142558ad0
// `anonymous namespace'::GenerateFloatingLocationsAndTangents   bspathingnodegenerator.cpp:183
namespace f4m_142558ae0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned references;
  PathArray<NiPoint3> vertices;
  PathArray<BSNavmeshTriangle> triangles;
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
  const BSNavmeshTriangle *face() const {
    return mesh ? &mesh->triangles[triangle] : 0;
  }
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float BSNavmeshMath_DistanceFromLine(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *BSPathingLocation_ctor(PathingLocation *, const NavLocation &);
extern void BSTArray_Add_2(Waypoints *, PathingLocation *, const NiPoint3 &);

bool GenerateFloatingLocationsAndTangents_f(const PathSequence &path, Waypoints *out,
                   const NiPoint3 &direction, float tolerance, float scale) {
  bool valid = path.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < path.steps.size) {
      bool split = false;
      const NavLocation &a = path.steps[start], &b = path.steps[end];
      const BSNavmeshTriangle *first = a.face(), *last = b.face();
      float startHeight = first ? first->height : FLT_MAX;
      float endHeight = last ? last->height : FLT_MAX;
      float height = startHeight > endHeight ? startHeight : endHeight;
      for (unsigned i = start + 1; i < end && !split; ++i) {
        const NavLocation &mid = path.steps[i];
        const BSNavmeshTriangle *face = mid.face();
        split =
            BSNavmeshMath_DistanceFromLine(mid.position, a.position, b.position) >= tolerance ||
            (face && height > face->height);
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = direction * scale;
        BSTArray_Add_2(out, BSPathingLocation_ctor(&location, path.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace f4m_142558ae0

// @f4 0x142558dd0
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::Add<BSPathingLocation,NiPoint3>   bstarray.inl:641
namespace f4m_142558de0 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern "C" int BSTArrayBase_AddUninitialized(void*, void*, int, int);
extern "C" void* BSPathingLocation_ctor_2(void*, void*);
extern "C" void* BSPathingLocation_dtor(void*);
extern "C" void* BSPathingNode_ctor(void*, void*, void*);

int BSTArray_Add_2(Object* apArg1, void* apArg2, Object2* apArg3, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = DAT_142c496c8;
    void* value8 = apArg3;
    if (result != -1)
    {
        float value3 = apArg3->m4;
        tmp3.m0 = apArg3->m0;
        float value4 = apArg3->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = BSPathingLocation_ctor_2(tmp2, apArg2);
        void* entry = (uint8_t*)apArg1->m8 + (uint64_t)result * 72;
        if (entry != 0)
        {
            BSPathingNode_ctor(entry, result2, &tmp3);
        }
        BSPathingLocation_dtor(result2);
        value8 = result2;
    }
    BSPathingLocation_dtor(apArg2);
    return result;
}
}   // namespace f4m_142558de0

// @f4 0x1425598e0
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeLocation const &>   bstarray.inl:1352
namespace f4m_1425598f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& rhs)
        : pNavMesh(rhs.pNavMesh), usTriangle(rhs.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned, unsigned, P);
};

template<> template<>
// src: PC_PDB_2019 0x1425598f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<const BSFastNavmeshEdgeLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshEdgeLocation& aP0) {
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0);
}
}   // namespace f4m_1425598f0

// @f4 0x142559a60
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::ConstructItems<BSPathingLocation,NiPoint3>   bstarray.inl:1366
namespace f4m_142559a70 {
struct Elem_142559a70
{
    char data[0x48];
};

struct Source_142559a70;
struct Extra_142559a70;

void BSPathingNode_ctor(Elem_142559a70* element, Source_142559a70* source, Extra_142559a70* extra);
void BSPathingLocation_dtor(Source_142559a70* source);

struct Container_142559a70
{
    char pad[8];
    Elem_142559a70* elements;   // 0x08

    void BSTArray_ConstructItems(uint32_t index, uint32_t count, Source_142559a70* source, Extra_142559a70* extra);
};

void Container_142559a70::BSTArray_ConstructItems(uint32_t index, uint32_t count, Source_142559a70* source, Extra_142559a70* extra)
{
    Elem_142559a70* p = &elements[index];
    if (count != 0)
    {
        uint64_t i = count;
        do
        {
            if (p)
                BSPathingNode_ctor(p, source, extra);
            ++p;
            --i;
        } while (i != 0);
    }
    BSPathingLocation_dtor(source);
}
}   // namespace f4m_142559a70

// @f4 0x142559c30
// `anonymous namespace'::GenerateNodesForArc<`anonymous namespace'::NodeAndTangentFunctor<`anonymous namespace'::WaterNodeAndTangentModifyFunctor> >   bspathingnodegenerator.cpp:597
namespace f4m_142559c40 {
// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04
};

// src: PC_PDB_2019 (enum key)
enum ANGLE_DIRECTION
{
};

// src: PC_PDB_2019 (layout); GetAngleLength 0x1424d5350
struct AngleSinCosArc
{
    float GetAngleLength() const;

    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10
};

// src: PC_PDB_2019 (layout)
struct Sphere
{
    NiPoint3 Center;    // 00
    float fRadius;      // 0c
};

// src: PC_PDB_2019 (layout up to the sphere; the edge handle, cost factor and avoid node are not used here)
struct BSPathSmootherPOV
{
    int eType;              // 00
    Sphere SphereData;      // 04
};

// src: PC_PDB_2019 (class key, 0x28 bytes; its members are not read here)
struct BSFastNavmeshEdgeLocation
{
    uint64_t uiData[5];
};

// src: PC_PDB_2019 (layout)
struct GenerateNodeForArcParameters
{
    float fMinThresholdAngle;   // 00
    float fMinThresholdRadius;  // 04
    float fMaxThresholdAngle;   // 08
    float fStepAngle;           // 0c
};

// src: PC_PDB_2019 (anonymous-namespace NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>; its operator() is 0x14255a570)
class NodeAndTangentFunctor
{
public:
    bool NodeAndTangentFunctor_op_call(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const;
};

// src: PC_PDB_2019 anonymous-namespace FindArcMidPoint and IterateOverArc<NodeAndTangentFunctor<...> > (addresses only: the
// anonymous namespace names cannot be spelled here)
bool FindArcMidPoint_f(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, AngleSinCos& arMidPointAngle, BSFastNavmeshEdgeLocation& arMidPointLocation);
bool IterateOverArc_f(NodeAndTangentFunctor& arFunctor, const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle);

// src: PC_PDB_2019 0x142559c40 (anonymous-namespace GenerateNodesForArc<NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> >)
bool GenerateNodesForArc_2(const AngleSinCosArc& arArc, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const BSFastNavmeshEdgeLocation& arExitLocation, const GenerateNodeForArcParameters& arParameters,
                   NodeAndTangentFunctor& arNodeAndTangentFunctor)
{
    const float fAngleLength = arArc.GetAngleLength();
    bool bResult;
    // Q14: the radius test spelled !(threshold >= radius) gives the game's comiss threshold, radius / jb
    if ((fAngleLength > arParameters.fMinThresholdAngle && !(arParameters.fMinThresholdRadius >= arPOV.SphereData.fRadius))
        || fAngleLength > arParameters.fMaxThresholdAngle)
    {
        bResult = IterateOverArc_f(arNodeAndTangentFunctor, arPOV, arArc, arEntryLocation, arExitLocation, arParameters.fStepAngle);
    }
    else
    {
        AngleSinCos midPointAngle;
        BSFastNavmeshEdgeLocation midPointLocation;
        bResult = FindArcMidPoint_f(arPOV, arArc, arEntryLocation, midPointAngle, midPointLocation);
        if (bResult)
            arNodeAndTangentFunctor.NodeAndTangentFunctor_op_call(midPointAngle, arArc.Dir, arPOV, midPointLocation);
    }
    return bResult;
}
}   // namespace f4m_142559c40

// @f4 0x142559d10
// `anonymous namespace'::GenerateNodesForSegment<PathSmootherAddNodeForLargeZDeltaFunctor>   bspathingnodegenerator.cpp:631
namespace f4m_142559d20 {
struct BSFastNavmeshEdgeHandle {
    uint64_t navmesh;
    uint64_t edgeData;
    uint64_t extraData;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    uint32_t pad24;
};

class FindMatchingEdgeFunctorUseHandles {
};

struct BSPathingNode;

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    bool Insert(uint32_t index, const T& item);
};

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> Intersections;
    const BSFastNavmeshEdgeLocation& rStart;
    const BSFastNavmeshEdgeLocation& rEnd;
    const NiPoint3& rUnitDelta;
    float fActorRadius;
    bool bCanFloat;
    float fMaxDistanceFromNavmesh;
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& rOutNodes;
};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& exitLoc, const NiPoint3& entryPos)
        : exitLocation(&exitLoc), entryPosition(&entryPos) {}

    template <class FindFunctor, class AddFunctor>
    bool Cast(FindFunctor& findFunctor, AddFunctor& addFunctor, BSFastNavmeshEdgeLocation& ignoreLoc);

    const BSFastNavmeshEdgeLocation* exitLocation;
    const NiPoint3* entryPosition;
};

bool GenerateLocationsAndTangents_f(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool GenerateFloatingLocationsAndTangents_f(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool GenerateNodesForSegment_f(
    const BSFastNavmeshEdgeLocation& arExitLocation,
    const BSFastNavmeshEdgeLocation& arEntryLocation,
    PathSmootherAddNodeForLargeZDeltaFunctor& arAddNodeFunctor)
{
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast rayCast(arExitLocation, arEntryLocation.Location);
    BSFastNavmeshEdgeLocation ignoreLoc;
    rayCast.Cast(findMatchingEdgeFunctor, arAddNodeFunctor, ignoreLoc);

    bool hasIntersections = arAddNodeFunctor.Intersections.size != 0;
    if (hasIntersections) {
        arAddNodeFunctor.Intersections.Insert(0, arAddNodeFunctor.rStart);
        arAddNodeFunctor.Intersections.Add(arAddNodeFunctor.rEnd);
        if (arAddNodeFunctor.bCanFloat) {
            hasIntersections = GenerateFloatingLocationsAndTangents_f(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        } else {
            hasIntersections = GenerateLocationsAndTangents_f(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        }
    }
    return hasIntersections;
}
}   // namespace f4m_142559d20

// @f4 0x142559da0
// `anonymous namespace'::GenerateNodesForSegment<PathSmootherAddNodeForWaterPath>   bspathingnodegenerator.cpp:631
namespace f4m_142559db0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    float m38;
    float m3c;
    uint8_t pad40[0x10];
    void* m50;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern "C" void* GenerateLocationsAndTangents_f(void*, void*, void*, float, float);
extern "C" void* BSNavmeshRaycast_Cast(void*, void*, void*, void*);
extern "C" void* BSTArray_Add(void*, void*);
extern "C" void* BSTArray_Insert(void*, int, void*);

void GenerateNodesForSegment_2(void* apArg1, Object* apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    __int64 tmp3;
    tmp.m0 = apArg1;
    tmp.m8 = &apArg2->m18;
    BSNavmeshRaycast_Cast(&tmp, &tmp3, apArg3, tmp2);
    bool notEmpty = apArg3->m18 != 0;
    if (notEmpty & notEmpty)
    {
        BSTArray_Insert(apArg3, 0, apArg3->m20);
        BSTArray_Add(apArg3, apArg3->m28);
        GenerateLocationsAndTangents_f(apArg3, apArg3->m50, apArg3->m30, apArg3->m3c, apArg3->m38);
    }
}
}   // namespace f4m_142559db0

// @f4 0x14255a160
// `anonymous namespace'::IterateOverArc<`anonymous namespace'::NodeAndTangentFunctor<`anonymous namespace'::WaterNodeAndTangentModifyFunctor> >   bspathingnodegenerator.cpp:71
namespace f4m_14255a170 {
// src: PC_PDB_2019 0x14255a170
enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

struct AngleSinCos
{
    float cosAngle;
    float sinAngle;

    AngleSinCos(float cosine, float sine) : cosAngle(cosine), sinAngle(sine) {}

    AngleSinCos(const AngleSinCos& other) : cosAngle(other.cosAngle), sinAngle(other.sinAngle) {}

    AngleSinCos& operator=(const AngleSinCos& other)
    {
        cosAngle = other.cosAngle;
        sinAngle = other.sinAngle;
        return *this;
    }

    AngleSinCos() {}

    AngleSinCos operator+(const AngleSinCos& step) const
    {
        AngleSinCos result;
        result.cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        result.sinAngle = cosAngle * step.sinAngle + sinAngle * step.cosAngle;
        return result;
    }

    void Advance(const AngleSinCos& step)
    {
        const float oldCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle = oldCosine * step.sinAngle + sinAngle * step.cosAngle;
    }

    void Rotate(const AngleSinCos& step)
    {
        const float originalCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle *= step.cosAngle;
        sinAngle += originalCosine * step.sinAngle;
    }
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;


    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION direction)
        : Start(start), End(end), Dir(direction)
    {
    }

    float GetAngleLength() const;
};

// src: reasoned names for the edge handle and its position
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle
{
    const void* navmesh;
    unsigned short triangleIndex;
    __declspec(align(8)) unsigned int edgeIndex;

    BSFastNavmeshEdgeHandle() {}

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other)
        : navmesh(other.navmesh), triangleIndex(other.triangleIndex), edgeIndex(other.edgeIndex)
    {
    }

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        navmesh = other.navmesh;
        triangleIndex = other.triangleIndex;
        edgeIndex = other.edgeIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};

struct Sphere
{
    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x14255a170
struct BSPathSmootherPOV
{
    enum POV_TYPE : int;

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

namespace BSPathSmootherRayCast
{
bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& location,
                                 const Sphere& sphere, const AngleSinCosArc& arc,
                                 BSFastNavmeshEdgeLocation& result);
}

namespace
{
struct WaterNodeAndTangentModifyFunctor;

template <class ModifyFunctor>
struct NodeAndTangentFunctor;
}

typedef NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> WaterNodeAndTangentFunctor;
void NodeAndTangentFunctor_op_call(WaterNodeAndTangentFunctor& functor, const AngleSinCos& angle,
                   ANGLE_DIRECTION direction, const BSPathSmootherPOV& pov,
                   const BSFastNavmeshEdgeLocation& location);

namespace
{
// src: PC_PDB_2019 0x14255a170
template <class Functor>
bool IterateOverArc(Functor& arFunctor, const BSPathSmootherPOV& arPOV,
                    const AngleSinCosArc& arArc,
                    const BSFastNavmeshEdgeLocation& arEntryLocation,
                    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle)
{
    bool success = true;
    NodeAndTangentFunctor_op_call(arFunctor, arArc.Start, arArc.Dir, arPOV, arEntryLocation);
    float angleLength = arArc.GetAngleLength();
    if (angleLength > afStepAngle)
    {
        unsigned int stepCount = static_cast<unsigned int>(angleLength / afStepAngle);
        float stepAngle = arArc.Dir == COUNTERCLOCKWISE
                              ? angleLength / static_cast<float>(stepCount + 1)
                              : -(angleLength / static_cast<float>(stepCount + 1));
        float cosine = cosf(stepAngle);
        AngleSinCos step(cosine, sinf(stepAngle));
        BSFastNavmeshEdgeLocation currentLocation = arEntryLocation;
        AngleSinCosArc currentArc(arArc.Start, arArc.Start + step, arArc.Dir);
        for (unsigned int index = 0; index < stepCount && success; ++index)
        {
            BSFastNavmeshEdgeLocation newNodeLocation;
            success = BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(
                currentLocation, arPOV.SphereData, currentArc, newNodeLocation);
            if (success)
            {
                NodeAndTangentFunctor_op_call(arFunctor, currentArc.End, arArc.Dir, arPOV, newNodeLocation);
                currentArc.Start.Rotate(step);
                currentLocation = newNodeLocation;
            }
            currentArc.End.Advance(step);
        }
    }
    if (success)
        NodeAndTangentFunctor_op_call(arFunctor, arArc.End, arArc.Dir, arPOV, arExitLocation);
    return success;
}

template bool IterateOverArc(WaterNodeAndTangentFunctor&, const BSPathSmootherPOV&,
                             const AngleSinCosArc&, const BSFastNavmeshEdgeLocation&,
                             const BSFastNavmeshEdgeLocation&, float);
}
}   // namespace f4m_14255a170

// @f4 0x14255a440
// PathSmootherAddNodeForWaterPath::~PathSmootherAddNodeForWaterPath
namespace f4m_14255a450 {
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

    void PathSmootherAddNodeForWaterPath_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::PathSmootherAddNodeForWaterPath_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14255a450

// @f4 0x14255a560
// `anonymous namespace'::NodeAndTangentFunctor<`anonymous namespace'::WaterNodeAndTangentModifyFunctor>::operator()   bspathingnodegenerator.cpp:386
namespace f4m_14255a570 {
extern "C" const float DAT_145c08da8;

struct BSFastNavmeshEdgeHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
    __declspec(align(8)) uint32_t uiEdgeIndex;

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arHandle)
        : pNavmesh(arHandle.pNavmesh), usTriangleIndex(arHandle.usTriangleIndex),
          uiEdgeIndex(arHandle.uiEdgeIndex)
    {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshEdgeHandle(arLocation)
    {
        Location.x = arLocation.Location.x;
        Location.y = arLocation.Location.y;
        Location.z = arLocation.Location.z;
    }
};

struct BSPathSmootherPOV
{
    enum POV_TYPE { SpherePOV };

    POV_TYPE eType;
    struct Sphere
    {
        NiPoint3 Center;
        float fRadius;
    } SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

struct AngleSinCos
{
    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& arLocation);

private:
    uint64_t storage[6];
};

class BSPathingNode
{
public:
    ~BSPathingNode();

private:
    uint64_t storage[9];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);

    unsigned int GetSize() const { return this->size; }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }

    T& Last()
    {
        const unsigned int count = this->size;
        T* pItems = static_cast<T*>(this->data);
        return pItems[count - 1];
    }

    void RemoveLast()
    {
        (*this)[GetSize() - 1].~T();
        --this->size;
    }
};

namespace
{
    struct WaterNodeAndTangentModifyFunctor
    {
        bool operator()(BSPathingNode& arNode) const;
    };

    template <class T>
    struct NodeAndTangentFunctor
    {
        bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
                        const BSPathSmootherPOV& arPOV,
                        const BSFastNavmeshEdgeLocation& arLocation) const;

        BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
        const T* pModify;
    };

    struct Tangent
    {
        const NiPoint3& vector;

        operator NiPoint3() const
        {
            NiPoint3 point = { vector.x, vector.y, vector.z };
            return point;
        }
    };

    // src: PC_PDB_2019 0x14255a570
    template <>
    bool NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>::operator()(
        const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
        const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
    {
        BSFastNavmeshEdgeLocation newNodeLocation = arLocation;
        NiPoint3 tangent;
        tangent.z = DAT_145c08da8;
        tangent.x = arAngle.fSin;
        tangent.y = arAngle.fCos;
        if (aeDir == COUNTERCLOCKWISE)
            tangent.x = -tangent.x;
        else
            tangent.y = -tangent.y;

        const float scale = arPOV.SphereData.fRadius * 3.0f;
        tangent.x *= scale;
        tangent.y *= scale;
        tangent.z *= scale;

        const Tangent scaled = { tangent };
        pNodes->Add<BSPathingLocation, NiPoint3>(BSPathingLocation(newNodeLocation), scaled);
        const bool result = (*pModify)(pNodes->Last());
        if (!result)
            pNodes->RemoveLast();
        return result;
    }
}
}   // namespace f4m_14255a570

// @f4 0x14255a7b0
// GroundPathPathingNodeGenerator::`scalar deleting destructor'
namespace f4m_14255a7c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* GroundPathPathingNodeGenerator_scalar_deleting_destructor(unsigned int flags);
};

void* IPathingNodeGenerator::GroundPathPathingNodeGenerator_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a7c0

// @f4 0x14255a800
// GroundPathRayValidator::`scalar deleting destructor'
namespace f4m_14255a810 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* GroundPathRayValidator_scalar_deleting_destructor(unsigned int flags);
};

void* ISmoothingRayValidator::GroundPathRayValidator_scalar_deleting_destructor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a810

// @f4 0x14255a850
// IPathingNodeGenerator::`scalar deleting destructor'
namespace f4m_14255a860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* IPathingNodeGenerator_scalar_deleting_destructor(unsigned int flags);
};

void* IPathingNodeGenerator::IPathingNodeGenerator_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a860

// @f4 0x14255a8a0
// ISmoothingRayValidator::`scalar deleting destructor'
namespace f4m_14255a8b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* ISmoothingRayValidator_scalar_deleting_destructor(unsigned int flags);
};

void* ISmoothingRayValidator::ISmoothingRayValidator_scalar_deleting_destructor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a8b0

// @f4 0x14255a8f0
// WaterPathPathingNodeGenerator::`scalar deleting destructor'
namespace f4m_14255a900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* WaterPathPathingNodeGenerator_scalar_deleting_destructor(unsigned int flags);
};

void* IPathingNodeGenerator::WaterPathPathingNodeGenerator_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a900

// @f4 0x14255a940
// WaterPathRayValidator::`scalar deleting destructor'
namespace f4m_14255a950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* WaterPathRayValidator_scalar_deleting_destructor(unsigned int flags);
};

void* ISmoothingRayValidator::WaterPathRayValidator_scalar_deleting_destructor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a950

// @f4 0x14255a990
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14255a9a0 {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& other) : BSFastNavmeshEdgeHandle(other), Location(other.Location) {}
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};
// src: PC_PDB_2019 0x14255a9a0
template <>
unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add(const BSFastNavmeshEdgeLocation& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSFastNavmeshEdgeLocation));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const BSFastNavmeshEdgeLocation&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace f4m_14255a9a0

// @f4 0x14255aa20
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_14255aa30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_Insert(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m18, &tmp, value2, value, apArg2, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
        sub->m20 = apArg3->m20;
    }
    return result;
}
}   // namespace f4m_14255aa30

// @f4 0x14255aad0
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_14255aae0 {
void BSPathingNode_dtor(void* item);  // destroys one 0x48-byte item

struct Item_14255aae0 {
    char bytes[0x48];
};

struct Array_14255aae0 {
    void* unused0;
    Item_14255aae0* data;
    void* unused10;
    uint32_t count;
};

// Removes the last 0x48-byte item of the array: destroys it with BSPathingNode_dtor, then lowers the count.
void BSTArray_RemoveLast(Array_14255aae0* array)
{
    BSPathingNode_dtor(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace f4m_14255aae0

// @f4 0x142b3ffe0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3fff0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3fff0

// @f4 0x142b40000
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40010 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b40010

// @f4 0x142b40020
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40030 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40030

// @f4 0x142b400b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b400c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b400c0

// @f4 0x142b400d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b400e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b400e0

// @f4 0x142b40160
// `anonymous namespace'::`dynamic initializer for 'fmaxThresholdAngleC''   bspathingnodegenerator.cpp:37
namespace f4m_142b40170 {
extern float DEG_TO_RAD;
extern float fmaxThresholdAngleC_f;

// Derives one global setting from another at startup.
void init_fmaxThresholdAngleC()
{
    fmaxThresholdAngleC_f = DEG_TO_RAD * 120.0f;
}
}   // namespace f4m_142b40170

// @f4 0x142b40180
// `anonymous namespace'::`dynamic initializer for 'fminThresholdAngleC''   bspathingnodegenerator.cpp:36
namespace f4m_142b40190 {
extern float DEG_TO_RAD;
extern float fminThresholdAngleC_f;

// Derives one global setting from another at startup.
void init_fminThresholdAngleC()
{
    fminThresholdAngleC_f = DEG_TO_RAD * 20.0f;
}
}   // namespace f4m_142b40190

// @f4 0x142b401a0
// `anonymous namespace'::`dynamic initializer for 'fstepAngleC''   bspathingnodegenerator.cpp:38
namespace f4m_142b401b0 {
extern float DEG_TO_RAD;
extern float fstepAngleC_f;

// Derives one global setting from another at startup.
void init_fstepAngleC()
{
    fstepAngleC_f = DEG_TO_RAD * 60.0f;
}
}   // namespace f4m_142b401b0

// @f4 0x142c03ef0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxDistanceFromNavmeshMultSC''
namespace f4m_142c03f00 {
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
extern void* DAT_1438ad190;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxDistanceFromNavmeshMult:Pathfinding" (the key of the setting at DAT_1438ad190)
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding()
{
	DAT_1438ad190 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ad190));
	Setting_dtor(&DAT_1438ad190);
}
}   // namespace f4m_142c03f00

// @f4 0x142c03f30
// `anonymous namespace'::`dynamic atexit destructor for 'fSmoothingStepHeight''
namespace f4m_142c03f40 {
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
extern void* DAT_1438ad1a8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSmoothingStepHeight:Pathfinding" (the key of the setting at DAT_1438ad1a8)
void DestroyINISetting_fSmoothingStepHeight_Pathfinding()
{
	DAT_1438ad1a8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ad1a8));
	Setting_dtor(&DAT_1438ad1a8);
}
}   // namespace f4m_142c03f40
