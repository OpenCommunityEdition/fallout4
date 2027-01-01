#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14290a120
// ??$getIntMinMax@VVector4i@Umbra@@@Portal@Umbra@@QEBAXAEAVVector4i@1@0@Z
namespace f4m_14290a130 {
struct Node_14290a130
{
    uint32_t bits;              // 0x00 (split axis * 2 in bits 29..31)
    uint32_t split : 16;        // 0x04
    uint32_t extra : 16;
    uint16_t lo1;               // 0x08
    uint16_t hi1;               // 0x0a
    uint16_t lo2;               // 0x0c
    uint16_t hi2;               // 0x0e
};

void Umbra_Portal_getIntMinMax(const Node_14290a130* node, int* hi, int* lo)
{
    int axis = (int)((node->bits >> 29) & 6) / 2;
    hi[axis] = lo[axis] = node->split;
    int axis1 = (1 << axis) & 3;
    hi[axis1] = node->hi1;
    lo[axis1] = node->lo1;
    int axis2 = (1 << axis1) & 3;
    hi[axis2] = node->hi2;
    lo[axis2] = node->lo2;
}
}   // namespace f4m_14290a130

// @f4 0x14290a1b0
// ??$getMinMax@VVector4@Umbra@@@Portal@Umbra@@QEBAXAEBVVector3@1@0MAEAVVector4@1@1@Z
namespace f4m_14290a1c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Packed blend weights for a compressed pair of transforms (reasoned name).
struct PackedBlendWeights {
    uint32_t header;     // top bits select the first axis
    uint16_t baseWeight;
    uint16_t pad6;
    uint32_t weightsLow;
    uint32_t weightsHigh;
};

extern __m128 Umbra_g_intScale;
extern float DAT_142c48d60;

// Blends two float triples with packed weights, writing the two offset results.
void Umbra_Portal_getMinMax(const PackedBlendWeights* packed, const float* from, const float* to, float offset,
                   float* outMinus, float* outPlus)
{
    __declspec(align(16)) float cleared[4];
    _mm_store_ps(cleared, _mm_setzero_ps());
    const float step = offset;
    int a = (int)(packed->header >> 29 & 6) >> 1;
    _mm_store_ss(&offset, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed->baseWeight)), Umbra_g_intScale));
    __m128 w = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(packed->weightsHigh & 0xffff, packed->weightsHigh >> 16, packed->weightsLow & 0xffff, packed->weightsLow >> 16)), Umbra_g_intScale);
    const float one = DAT_142c48d60;
    float base = offset;
    float r = (one - base) * from[a] + base * to[a];
    outPlus[a] = r;
    outMinus[a] = r;

    int b = (a + 1) % 3;
    int c = (b + 1) % 3;
    int idx = a;
    for (int k = 0; k < 2; k++) {
        idx = (idx + 1) % 3;
        float lo = w.m128_f32[2 * k];
        float hi = w.m128_f32[2 * k + 1];
        outMinus[idx] = (one - lo) * from[idx] + lo * to[idx] - step;
        outPlus[idx] = (one - hi) * from[idx] + hi * to[idx] + step;
    }
}
}   // namespace f4m_14290a1c0

// @f4 0x14290b430
// ??0?$ConnectTraversal@UClusterPathNode@Umbra@@@Umbra@@QEAA@PEAVQueryContext@1@H@Z
namespace f4m_14290b440 {
struct StandInContext {
    uint8_t pad0[8];
    uint8_t allocator[0x2c];
    uint32_t status;
};

struct StandInSlot {
    int32_t key;
    int32_t value;
};

struct StandInTable {
    void* allocator;
    uint32_t* bits;
    uint32_t* bitsHalf;
    int32_t count;
    int32_t used;
    uint8_t pad[0x1f60 - 0x20];
    StandInSlot slots[2000];
};

uint32_t* Umbra_StackAlloc_allocate(void* allocator, size_t size, size_t align);

// src: reasoned
StandInTable* Umbra_ConnectTraversal_ctor(StandInTable* self, StandInContext* ctx, int32_t count) {
    self->count = count;
    self->allocator = ctx->allocator;
    self->used = 0;
    StandInSlot* p = self->slots;
    for (int32_t i = 1999; i >= 0; i--) {
        p->key = -1;
        p->value = 0;
        p++;
    }
    int32_t words = ((count + 31) >> 5) * 2;
    uint32_t* block = Umbra_StackAlloc_allocate(self->allocator, (size_t)words * 4 + 0x10, 0);
    block[0] = words;
    self->bits = block + 4;
    if (self->bits == 0) {
        ctx->status = 2;
    } else {
        self->bitsHalf = self->bits + ((count + 31) >> 5);
        memset(self->bits, 0, (size_t)((self->count + 31) >> 5) * 8);
    }
    return self;
}
}   // namespace f4m_14290b440

// @f4 0x14290b590
// ??0PathFinder@Umbra@@QEAA@AEAVQueryContext@1@@Z
namespace f4m_14290b5a0 {
// src: Shared symbol for the end of the scene data.
class Block1428a4310 {
public:
    unsigned GetEnd() const;
};

namespace Umbra {

// src: Shared StackAlloc::allocate symbol.
struct StackAlloc {
    void* allocate(size_t bytes, const char* description);

    void* buffer;
    size_t capacity;
    size_t used;
    void* overflowAllocator;
    void* overflowBlocks;
};

// src: Reasoned name for the scene block accessed by the query.
struct SceneData {
    const Block1428a4310* block;
};

// src: Reasoned name for the state that issues mapper tags.
struct TagState {
    unsigned firstTag;
    unsigned nextTag;

    unsigned acquire()
    {
        unsigned tag = nextTag;
        nextTag = tag + 1;
        return tag;
    }
};

// src: Shared QueryContext symbols and the allocator, error and tag fields.
struct QueryContext {
    enum Error {
        OutOfMemory = 2
    };

    unsigned endIndex() const
    {
        const SceneData* data = scene;
        const Block1428a4310* block = data->block;
        return block->GetEnd();
    }

    const SceneData* scene;
    StackAlloc allocator;
    unsigned queryFlags;
    Error error;
    void* queryState;
    void* mappedTile;
    void* statistics;
    TagState tags;
};

// src: Reasoned name for the mapper allocation's allocator binding.
struct MapperAllocator {
    explicit MapperAllocator(StackAlloc& stack) : allocator(&stack) {}

    StackAlloc* allocator;
};

// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(TagState* counter) : tags(counter), tag(tags->acquire()) {}
    ~MapperIndex();

    TagState* tags;
    unsigned tag;
};

// src: Shared ArrayMapper::fetch and ArrayMapper destructor symbols.
struct ArrayMapper : MapperAllocator {
    ArrayMapper(QueryContext& context, int elementSize, int capacity)
        : MapperAllocator(context.allocator), index(&context.tags)
    {
        Umbra_ArrayMapper_init(elementSize, capacity);
    }

    ~ArrayMapper();

    void Umbra_ArrayMapper_init(int elementSize, int capacity);

    void* mappedData;
    const void* sourceData;
    MapperIndex index;
    int capacity;
    int mappedIndex;
    int mappedCount;
};

// src: Reasoned name for the map initialized from the scene's end index.
struct TraversalMap_FUN_14290b440 {
    TraversalMap_FUN_14290b440(QueryContext& context, unsigned count);
    ~TraversalMap_FUN_14290b440();

    QueryContext* context;
    void* entries;
    void* allocatedEntries;
    int entryCount;
    unsigned inlineEntries[6000];
};

typedef TraversalMap_FUN_14290b440 TraversalMap;

// src: Reasoned name for the aligned header preceding the allocated indices.
struct IndexAllocation {
    int count;
    unsigned capacity;
    void* owner;
};

// src: Reasoned name for the query's mappers and traversal index storage.
class TraversalStorage {
public:
    TraversalStorage(QueryContext& context);

private:
    QueryContext* context;
    ArrayMapper records;
    ArrayMapper links;
    ArrayMapper bounds;
    ArrayMapper metadata;
    TraversalMap map;
    uint16_t* indices;
    uint16_t endIndex;
    uint16_t lastIndex;
};

TraversalStorage::TraversalStorage(QueryContext& context)
    : context(&context),
      records(context, 20, 512),
      links(context, 8, 512),
      bounds(context, 16, 512),
      metadata(context, 16, 512),
      map(context, context.endIndex() + 2)
{
    int count = map.entryCount;
    if (count < 0xffff) {
        QueryContext* query = this->context;
        if (query->error != QueryContext::OutOfMemory) {
            StackAlloc& allocator = query->allocator;
            size_t bytes = sizeof(IndexAllocation) + sizeof(uint16_t) * count;
            IndexAllocation* allocation = static_cast<IndexAllocation*>(allocator.allocate(bytes, nullptr));
            allocation->count = count;
            indices = reinterpret_cast<uint16_t*>(allocation + 1);
            if (!indices) {
                query = this->context;
            } else {
                int entryCount = map.entryCount;
                endIndex = static_cast<uint16_t>(entryCount - 1);
                lastIndex = static_cast<uint16_t>(entryCount - 2);
                return;
            }
        }
        query->error = QueryContext::OutOfMemory;
    }
}

}  // namespace Umbra
}   // namespace f4m_14290b5a0

// @f4 0x14290b730
// ??0RegionFinder@Umbra@@QEAA@PEAVQueryContext@1@HAEBVVector3@1@M_N@Z
namespace f4m_14290b740 {
class Block1428a4310 {
public:
    unsigned int GetEnd() const;
};

namespace Umbra {

class Vector3 {
public:
    float x, y, z;
};

class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class StackAlloc {
public:
    void* allocate(size_t size, const char* info);
    void deallocate(void* ptr);

    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

class TagManager {
public:
    int acquire() { return nextTag++; }

    int firstTag;
    int nextTag;
};

class ImpTome : public Block1428a4310 {
public:
    DataArray getClusters() const
    {
        return DataArray(this, clusterOffset, 20, clusterCount);
    }

    DataArray getPortals() const
    {
        return DataArray(this, portalOffset, 16, GetEnd());
    }

    int getClusterCount() const { return clusterCount; }

    unsigned char pad_0000[0x7c];
    int clusterCount;
    Offset clusterOffset;
    Offset portalOffset;
};

class ExternalTome {
public:
    unsigned char pad_0000[0x14];
    Offset clusterOffset;
    Offset portalOffset;
};

class MappedTome {
public:
    DataArray getExternalClusters() const
    {
        if (getExternal() && getExternal()->clusterOffset) {
            // Q14: Read the local count and collection base before taking the offset.
            int count = tome->clusterCount;
            const void* base = collectionBase;
            return DataArray(base, external->clusterOffset, 8, count);
        }
        return DataArray();
    }

    DataArray getExternalPortals() const
    {
        if (!external)
            return DataArray();
        DataArray array;
        array.base = collectionBase;
        array.offset = external->portalOffset;
        array.elementSize = 16;
        array.count = portalCount - tome->GetEnd();
        return array;
    }

    const ExternalTome* getExternal() const { return external; }

    int index;
    const ExternalTome* external;
    const ImpTome* tome;
    const void* collectionBase;
    int clusterStart;
    int portalStart;
    int portalCount;
};

class QueryState {
public:
    const ImpTome* root;
    unsigned char pad_0008[0xa8];
    MappedTome mapped;
};

class QueryContext {
public:
    enum ErrorCode { OUT_OF_MEMORY = 2 };

    const ImpTome* getRoot() const { return state->root; }
    QueryState* getState() const { return state; }
    StackAlloc* getAllocator() { return &allocator; }
    const MappedTome& getMappedTome() const { return state->mapped; }

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    unsigned char pad_004c[4];
    TagManager tags;
};

class MapperTag {
public:
    MapperTag(TagManager* pool) : manager(pool), tag(pool->acquire()) {}
    ~MapperTag() { if (manager) manager->nextTag = tag; }

    TagManager* manager;
    int tag;
};

class ArrayMapper;
void Umbra_ArrayMapper_init(ArrayMapper* mapper, size_t stride, size_t bytes);

class ArrayMapper {
public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t bytes)
        : allocator(&context->allocator), tag(&context->tags)
    {
        Umbra_ArrayMapper_init(this, array.elementSize, bytes);
        setData(array);
    }

    ~ArrayMapper();

    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    StackAlloc* allocator;
    const unsigned char* data;
    void* buffer;
    MapperTag tag;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

class ConnectTraversal;
ConnectTraversal* Umbra_ConnectTraversal_ctor(ConnectTraversal* traversal, QueryContext& context, int nodes);

class ConnectTraversal {
public:
    ConnectTraversal(QueryContext& context, int nodes) { Umbra_ConnectTraversal_ctor(this, context, nodes); }
    ~ConnectTraversal()
    {
        if (visited)
            allocator->deallocate(visited - 4);
    }

    StackAlloc* allocator;
    unsigned int* visited;
    unsigned int* closed;
    int nodeCount;
    unsigned char pad_001c[0x5dc4];
};

class PathDistanceFinder {
public:
    PathDistanceFinder(QueryContext* query, int cluster, const Vector3& position, float distance, bool useCosts);

    // The caller supplies storage for the count prefix followed by the array.
    // Q14: Test the resulting array pointer after initializing the prefix.
    template<class T>
    static T* initArray(void* block, int count)
    {
        int* header = static_cast<int*>(block);
        *header = count;
        return reinterpret_cast<T*>(header + 4);
    }

    static int words(int bits) { return (bits + 31) >> 5; }

    ArrayMapper clusters;
    ArrayMapper externalClusters;
    ArrayMapper portals;
    ArrayMapper externalPortals;
    QueryContext* context;
    ConnectTraversal traversal;
    int startCluster;
    Vector3 startPosition;
    int sourceNode;
    float maxDistance;
    unsigned int* visited;
    bool usePortalCosts;
};

static_assert(sizeof(ArrayMapper) == 0x38, "Tome array mapper size");
static_assert(sizeof(ConnectTraversal) == 0x5de0, "Portal traversal size");

// src: reasoned from QueryExt::queryConnectedRegion and its path-distance branch
PathDistanceFinder::PathDistanceFinder(QueryContext* query, int cluster,
                                       const Vector3& position, float distance, bool useCosts)
    : clusters(query, query->getMappedTome().tome->getClusters(), 512),
      externalClusters(query, query->getMappedTome().getExternalClusters(), 512),
      portals(query, query->getMappedTome().tome->getPortals(), 512),
      externalPortals(query, query->getMappedTome().getExternalPortals(), 512),
      context(query),
      traversal(*query, query->getRoot()->GetEnd() + 1),
      startCluster(cluster),
      startPosition(position),
      maxDistance(distance),
      visited(0),
      usePortalCosts(useCosts)
{
    // Propagate failure from the traversal before allocating the cluster bitset.
    if (context->error != QueryContext::OUT_OF_MEMORY) {
        sourceNode = traversal.nodeCount - 1;
        // Q14: Pass the word count separately from the allocation size.
        visited = initArray<unsigned int>(
            query->getAllocator()->allocate(
                sizeof(unsigned int) * words(context->getState()->root->getClusterCount()) + 16, 0),
            words(context->getState()->root->getClusterCount()));
        if (!visited) {
            context->error = QueryContext::OUT_OF_MEMORY;
            return;
        }
        memset(visited, 0, words(context->state->root->clusterCount) * sizeof(unsigned int));
    } else {
        context->error = QueryContext::OUT_OF_MEMORY;
    }
}

} // namespace Umbra
}   // namespace f4m_14290b740

// @f4 0x14290ba70
// ??1?$ConnectTraversal@UClusterPathNode@Umbra@@@Umbra@@QEAA@XZ
namespace f4m_14290ba80 {
struct Object_14290ba80 {
    void* owner;  // 00
    char* data;   // 08
};
void Umbra_StackAlloc_deallocate(void* owner, void* block);

// Frees the data's block (16 bytes before it) through the owner, if there is data.
void Umbra_ConnectTraversal_dtor(Object_14290ba80* object)
{
    char* data = object->data;
    if (data) {
        Umbra_StackAlloc_deallocate(object->owner, data - 0x10);
    }
}
}   // namespace f4m_14290ba80

// @f4 0x14290ba90
// ??1?$StaticHeap@MUClusterPathNode@Umbra@@$0HNA@@Umbra@@QEAA@XZ
namespace f4m_14290baa0 {
// Does nothing (an empty override or callback).
void Umbra_StaticHeap_dtor()
{
}
}   // namespace f4m_14290baa0

// @f4 0x14290baa0
// ??1PathFinder@Umbra@@QEAA@XZ
namespace f4m_14290bab0 {
namespace Umbra {

struct StackAlloc {
    void deallocate(void* ptr);  // src: PDB 1.10.155
};

struct ArrayMapper {
    char data[0x38];
    ~ArrayMapper();  // src: PDB 1.10.155
};

struct OwnedBuffer {
    StackAlloc* alloc;
    void* data;

    ~OwnedBuffer()
    {
        if (data)
            alloc->deallocate(static_cast<char*>(data) - 0x10);
    }
};

struct PathFinder {
    struct Context {
        char pad[8];
        StackAlloc alloc;
    }* context;                 // 0x00
    ArrayMapper map0;            // 0x08
    ArrayMapper map1;            // 0x40
    ArrayMapper map2;            // 0x78
    ArrayMapper map3;            // 0xb0
    OwnedBuffer buffer;         // 0xe8
    char pad0f8[0x5dd0];        // 0xf8
    void* remoteData;           // 0x5ec8

    ~PathFinder();              // src: PDB 1.10.155 Umbra::PathFinder::~PathFinder
};

} // namespace Umbra

Umbra::PathFinder::~PathFinder()
{
    if (remoteData)
        context->alloc.deallocate(static_cast<char*>(remoteData) - 0x10);
}
}   // namespace f4m_14290bab0

// @f4 0x14290bb20
// ??1RegionFinder@Umbra@@QEAA@XZ
namespace f4m_14290bb30 {
void Umbra_StackAlloc_deallocate(void* allocator, void* ptr);
void Umbra_ArrayMapper_dtor(void* mapper);

struct StackAlloc_14290bb30
{
    uint64_t unk00;                     
};

struct AllocWrapper_14290bb30
{
    uint64_t unk00;                     
    StackAlloc_14290bb30 allocator;     
};

struct ArrayMapper_14290bb30
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    ~ArrayMapper_14290bb30() { Umbra_ArrayMapper_dtor(this); }
};

// One block taken from an allocator.
struct AllocatedBlock_14290bb30
{
    StackAlloc_14290bb30* allocator;
    void* ptr;

    ~AllocatedBlock_14290bb30()
    {
        if (ptr != 0)
            Umbra_StackAlloc_deallocate(allocator, (uint8_t*)ptr - 0x10);
    }
};

struct Object_14290bb30 : ArrayMapper_14290bb30
{
    ArrayMapper_14290bb30 mapper1;
    ArrayMapper_14290bb30 mapper2;
    ArrayMapper_14290bb30 mapper3;
    AllocWrapper_14290bb30* allocWrapper;
    AllocatedBlock_14290bb30 block2;
    uint8_t unk00f8[0x5de8];
    void* ptr1;

    ~Object_14290bb30();
};


Object_14290bb30::~Object_14290bb30()
{
    if (ptr1 != 0)
        Umbra_StackAlloc_deallocate(&allocWrapper->allocator,(uint8_t*)ptr1 - 0x10);
}
}   // namespace f4m_14290bb30

// @f4 0x14290bcc0
// ?decreaseKey@?$StaticHeap@MUClusterPathNode@Umbra@@$0HNA@@Umbra@@QEAA_NAEBMAEBUClusterPathNode@2@@Z
namespace f4m_14290bcd0 {
// Umbra_StaticHeap_decreaseKey: no name in the executable. It sits among the Umbra occlusion library's path code
// (Umbra::ImpPath::pushNode follows), and is the decrease-key step of a fixed-size binary min-heap:
// it finds the entry for a node, lowers its cost and sifts it up.

struct UmbraHeapEntry
{
	int iNode;
	int iData;
};

struct UmbraNodeHeap
{
	enum
	{
		MAX_ENTRIES = 2000,
	};

	int iCount;                               // 0000
	float afCost[MAX_ENTRIES];                // 0004
	UmbraHeapEntry aEntries[MAX_ENTRIES];     // 1F44
};

bool Umbra_StaticHeap_decreaseKey(UmbraNodeHeap* apHeap, const float& arCost, const UmbraHeapEntry& arEntry)
{
	for (int i = 0; i < apHeap->iCount; ++i)
	{
		if (apHeap->aEntries[i].iNode == arEntry.iNode)
		{
			if (arCost >= apHeap->afCost[i])
				return false;
			apHeap->afCost[i] = arCost;

			while (i > 0)
			{
				int iParent = ((i + 1) >> 1) - 1;
				if (arCost >= apHeap->afCost[iParent])
					break;
				apHeap->afCost[i] = apHeap->afCost[iParent];
				apHeap->aEntries[i] = apHeap->aEntries[iParent];
				i = iParent;
			}
			apHeap->afCost[i] = arCost;
			apHeap->aEntries[i] = arEntry;
			return true;
		}
	}
	return false;
}
}   // namespace f4m_14290bcd0

// @f4 0x14290df50
// ?getGateBounds@ImpTome@Umbra@@QEBAXAEBVPortal@2@AEBVVector3@2@AEAV42@2@Z
namespace f4m_14290df60 {
namespace Umbra {

struct Vector3 {
    float v[3];

    Vector3() {}
    Vector3(float x, float y, float z) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
    }

    Vector3 operator-(const Vector3& b) const {
        return Vector3(v[0] - b.v[0], v[1] - b.v[1], v[2] - b.v[2]);
    }

    Vector3 operator+(const Vector3& b) const {
        return Vector3(v[0] + b.v[0], v[1] + b.v[1], v[2] + b.v[2]);
    }
};

struct Portal {
    char pad_C[0xC];
    unsigned int m_gateField;
};

struct ImpTome {
    char pad_70[0x70];
    int m_portalInfoOffset;
};

} // namespace Umbra

// src: PDB 1.10.155
// Umbra::ImpTome::getGateBounds(Umbra::Portal const &,Umbra::Vector3 const &,Umbra::Vector3 &,Umbra::Vector3 &)
void Umbra_ImpTome_getGateBounds(Umbra::ImpTome const* pImpTome, Umbra::Portal const& pPortal, Umbra::Vector3 const& pCenter, Umbra::Vector3& pBoundsMin, Umbra::Vector3& pBoundsMax)
{
    unsigned int n = pPortal.m_gateField >> 12;
    __int64 scaled = (__int64)n + (__int64)n + (__int64)n;
    pImpTome = (Umbra::ImpTome const*)((char const*)pImpTome + (unsigned int)pImpTome->m_portalInfoOffset);
    
    __int64 boundsData[3];
    boundsData[0] = *(__int64 const*)((char const*)pImpTome + scaled * 4);
    boundsData[1] = *(__int64 const*)((char const*)pImpTome + scaled * 4 + 8);
    boundsData[2] = *(__int64 const*)((char const*)pImpTome + scaled * 4 + 0x10);
    
    Umbra::Vector3 const* pBounds = (Umbra::Vector3 const*)boundsData;
    pBoundsMin = pBounds[0] - pCenter;
    pBoundsMax = pBounds[1] + pCenter;
}
}   // namespace f4m_14290df60

// @f4 0x14290e050
// ?getMemoryRequirement@PathFinder@Umbra@@SA_KPEBVImpTome@2@@Z
namespace f4m_14290e060 {
struct AllocBuffer_14290e060 {
    uint64_t limit;
    void* data;
};

extern "C" uint32_t Umbra_ImpTome_getNumClusterPortals();
extern "C" void Umbra_StatsAlloc_allocate(AllocBuffer_14290e060* buffer, size_t size, bool flag);

// src: PC_PDB_2019 0x14290e060
void* Umbra_PathFinder_getMemoryRequirement()
{
    AllocBuffer_14290e060 buffer;
    int count = (int)Umbra_ImpTome_getNumClusterPortals() + 2;
    buffer.limit = 0x7fffffff;
    buffer.data = nullptr;
    Umbra_StatsAlloc_allocate(&buffer, 0x44, false);
    Umbra_StatsAlloc_allocate(&buffer, 0x5ed8, false);
    Umbra_StatsAlloc_allocate(&buffer, (size_t)(((count + 0x1f) >> 5) * 2) * 4 + 0x10, false);
    Umbra_StatsAlloc_allocate(&buffer, 0x690, false);
    Umbra_StatsAlloc_allocate(&buffer, (size_t)count * 2 + 0x10, false);
    return buffer.data;
}
}   // namespace f4m_14290e060

// @f4 0x14290e180
// ?init@?$PortalIteratorT@$00@Umbra@@QEAAHAEBVMappedTome@2@AEAVClusterNode@2@AEAVExtClusterNode@2@@Z
namespace f4m_14290e190 {
struct PortalHeader {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t count;
    uint32_t offset;
};

struct PortalTable {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint32_t field80;
    uint32_t clusterOffset;
};

struct MappedTome {
    uint64_t field00;
    PortalHeader* header;
    PortalTable* table;
    const uint8_t* base;

    const uint8_t* getClusterPortals(uint32_t index) const {
        uint32_t offset = index * 16 + table->clusterOffset;
        if (offset == 0)
            return 0;
        return reinterpret_cast<const uint8_t*>(table) + offset;
    }
};

struct ClusterNode {
    uint32_t index;
    uint32_t count;
};

struct ExtClusterNode {
    uint32_t index;
    uint32_t count;
};

struct ExtPortalStream {
    const uint8_t* base;
    uint32_t offset;
    uint32_t stride;
    uint32_t count;

    ExtPortalStream() {}
    ExtPortalStream(const uint8_t* b, uint32_t off, uint32_t str, uint32_t cnt)
        : base(b), offset(off), stride(str), count(cnt) {}
};

struct PortalIterator {
    uint64_t field00;
    const uint8_t* entry;
    uint32_t count;
    uint32_t field14;
    ExtPortalStream extStream;
    uint8_t done;

    void setPortals(const uint8_t* ptr, uint32_t cnt) {
        entry = ptr;
        count = ptr ? cnt : 0;
        _mm_prefetch(reinterpret_cast<const char*>(ptr), _MM_HINT_T0);
    }

    uint32_t Umbra_PortalIteratorT_init(MappedTome& tome, ClusterNode& cluster, ExtClusterNode& ext);
};

uint32_t PortalIterator::Umbra_PortalIteratorT_init(MappedTome& tome, ClusterNode& cluster, ExtClusterNode& ext)
{
    extStream.count = 0;
    done = 0;

    PortalHeader* header = tome.header;
    if (header != 0 && header->count != 0) {
        extStream = ExtPortalStream(tome.base, ext.index * 16 + header->offset, 16, ext.count);
    }

    uint32_t clusterCount = cluster.count;
    const uint8_t* portals = tome.getClusterPortals(cluster.index);
    setPortals(portals, clusterCount);
    return extStream.count + count;
}
}   // namespace f4m_14290e190

// @f4 0x14290eb80
// ?normalizeAndGetLength@Vector3@Umbra@@QEAAAEAV12@AEAM@Z
namespace f4m_14290eb90 {
// A three-component vector.  src: reasoned name
struct Vector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The unit scale used when normalising.  src: reasoned name
extern "C" float DAT_142c48d60;

// Normalises the vector in place and reports its original length.
// src: reasoned name
Vector3* NormalizeVector(Vector3* vector, float* length)
{
    float len = sqrtf(vector->m_x * vector->m_x + vector->m_y * vector->m_y +
                      vector->m_z * vector->m_z);
    *length = len;

    if (len != 0.0f) {
        float scale = DAT_142c48d60 / len;
        vector->m_x *= scale;
        vector->m_y *= scale;
        vector->m_z *= scale;
    }

    return vector;
}
}   // namespace f4m_14290eb90

// @f4 0x14290ec10
// ?outputPath@PathFinder@Umbra@@AEAAXAEAVImpPath@2@MAEBVVector3@2@1@Z
namespace f4m_14290ec20 {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  float lengthSquared() const { return x * x + y * y + z * z; }
  float distance(const Vector3 &p) const {
    Vector3 delta = {x - p.x, y - p.y, z - p.z};
    return sqrtf(delta.lengthSquared());
  }
};
struct Portal {
  unsigned flags, depth, horizontal, vertical;
  Portal() : flags(0), depth(0), horizontal(0), vertical(0) {}
  static inline unsigned gateBit(unsigned flags) {
    return (static_cast<unsigned char>(flags >> 27) & 1);
  }
};
struct PortalRange {
  uint64_t packed;
  int first() const { return static_cast<int>(packed); }
  int count() const { return static_cast<int>(packed >> 32); }
};
struct Cluster {
  unsigned words[5];
  PortalRange portals() const {
    PortalRange range;
    memcpy(&range, words, sizeof(range));
    return range;
  }
};

struct ImpTome {
  unsigned version, checksum, byteSize, metadata[2];
  Vector3 minimum, maximum;
  unsigned spatialIndex[17];
  unsigned gateVertices, gateVertexCount, gateIndices;
  int numClusters;
  unsigned clusterOffset, portalOffset;
  unsigned objectTables[10];
  int numTomes, hasPortalStarts;
  unsigned portalStartsOffset;
  template <class T> const T *at(unsigned offset) const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + offset);
  }
  int portalCount() const;
  Vector3 Umbra_ImpTome_getClusterPortalCenter(const Portal &) const;
};
__forceinline int ImpTome::portalCount() const {
  if (hasPortalStarts)
    return at<int>(portalStartsOffset)[numTomes];
  const Cluster *array = at<Cluster>(clusterOffset);
  ptrdiff_t index = numClusters;
  Cluster last = *(array + index - 1);
  return last.portals().first() + last.portals().count();
}

struct TomeContext {
  unsigned indices[4], gateMap, externalClusters, externalPortals;
};
struct DataArray {
  const char *base;
  struct Layout {
    unsigned offset;
    int stride, count;
  } layout;
  DataArray() : base(0) {
    layout.offset = 0;
    layout.stride = sizeof(Portal);
    layout.count = 0;
  }
  const char *pointer() const {
    if (!layout.offset)
      return 0;
    return base + layout.offset;
  }
  DataArray(const DataArray &source) { *this = source; }
};
struct MappedTome {
  struct IndexPair {
    int index, slot;
    IndexPair() : index(-1) {}
  } location;
  const TomeContext *context;
  const ImpTome *tome;
  const char *externalBase;
  struct StartIndices {
    int cluster, portal;
  } start;
  struct Counts {
    int portal, tile;
  } count;
  DataArray portals() const {
    int count = tome->portalCount();
    DataArray array;
    array.base = reinterpret_cast<const char *>(tome);
    array.layout.offset = tome->portalOffset;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count;
    return array;
  }
  DataArray external() const {
    if (!context)
      return DataArray();
    DataArray array;
    array.base = externalBase;
    array.layout.offset = context->externalPortals;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count.portal - tome->portalCount();
    return array;
  }
  unsigned localPortal(unsigned id) const {
    if (context)
      id -= start.portal;
    return id;
  }
};
class QueryState {
public:
  char resources[32];
  float *gateCosts;
  bool useGateCosts;
  char runtime[0xb0 - 0x29];
  MappedTome defaultTome;
  int findTomeByClusterPortal(int);
};
struct QueryContext {
  QueryState *state;
};
struct PortalReader {
  const char *data;
  char cache[24];
  int stride;
  int cacheRange[2];
  int count;
  char mapping[8];
  void setArray(const DataArray &array) {
    const char *p = array.pointer();
    count = array.layout.count;
    data = p;
  }
  const Portal &get(ptrdiff_t index) const {
    return *reinterpret_cast<const Portal *>(data + index * stride);
  }
};
struct PathSearch {
  QueryContext *context;
  QueryState &queryState() const { return *context->state; }
  char state[0x78];
  PortalReader portals, external;
  char searchNodes[0x5ec8 - 0xf0];
  unsigned short *previous;
  unsigned short endNode, startNode;
};
struct PathNode {
  Vector3 pos;
  int portal;
  float distance;
  unsigned reserved[3];
};
struct Path {
  PathNode *nodes;
  int capacity, size;
  __forceinline void append(const Vector3 &p, int portal, float distance) {
    union AlignedRecord {
      PathNode node;
      __m128 lanes[2];
    };
    AlignedRecord temp = {{p, portal, distance, {0, 0, 0}}};
    if (size < capacity) {
      PathNode &dst = nodes[size];
      dst = temp.node;
    }
    ++size;
  }
};
extern void Umbra_QueryState_mapTome(QueryState *, MappedTome &, int);
extern float Umbra_QueryContext_getGateCost(QueryContext *, const Portal &);
}
using namespace Umbra;

void Umbra_PathFinder_outputPath(PathSearch *search, Path &path, float scale, const Vector3 &start,
                   const Vector3 &end) {
  float distance = 0;
  Vector3 position = start;
  int node = search->endNode;
  path.append(start, -1, 0);
  MappedTome mapped = search->queryState().defaultTome;
  for (node = search->previous[node]; node != search->startNode; node = search->previous[node]) {
    int tome = search->queryState().findTomeByClusterPortal(node);
    if (tome != mapped.location.index) {
      Umbra_QueryState_mapTome(&search->queryState(), mapped, tome);
      search->portals.setArray(mapped.portals());
      search->external.setArray(mapped.external());
    }
    int local = mapped.localPortal(node);
    int internalCount = mapped.tome->portalCount();
    Portal portal;
    if (local >= internalCount)
      portal = search->external.get(ptrdiff_t(local) - mapped.tome->portalCount());
    else
      portal = search->portals.get(local);
    unsigned gateFlags = portal.flags;
    Vector3 center = mapped.tome->Umbra_ImpTome_getClusterPortalCenter(portal);
    distance += center.distance(position) * scale;
    if (Portal::gateBit(gateFlags) && search->queryState().gateCosts &&
        search->queryState().useGateCosts)
      distance += Umbra_QueryContext_getGateCost(search->context, portal);
    const Vector3 pathPosition = center;
    path.append(pathPosition, node, distance);
    position = pathPosition;
  }
  path.append(end, -1, distance + end.distance(position) * scale);
}
}   // namespace f4m_14290ec20

// @f4 0x14290f270
// ?pushNode@ImpPath@Umbra@@QEAA_NAEBVVector3@2@HM@Z
namespace f4m_14290f280 {
namespace Umbra
{
class Vector3
{
 public:
    float x;
    float y;
    float z;
};

class ImpPath
{
 public:
    struct __declspec(align(16)) Node
    {
        Node(const Vector3& p, int idx, float d) : pos(p), index(idx), distance(d), portal(0), tile(0), flags(0)
        {
        }

        Vector3 pos;
        int index;
        float distance;
        int portal;
        int tile;
        int flags;
    };

    bool pushNode(const Vector3& pos, int index, float distance);

 private:
    Node* m_nodes;
    int m_capacity;
    int m_numNodes;
};

// src: PDB 1.10.155 0x14290f280 (Umbra::ImpPath::pushNode)
bool ImpPath::pushNode(const Vector3& pos, int index, float distance)
{
    Node node(pos, index, distance);
    bool ok = m_numNodes < m_capacity;
    if (ok)
        memcpy(m_nodes + m_numNodes, &node, sizeof(node));
    m_numNodes++;
    return ok;
}
}
}   // namespace f4m_14290f280

// @f4 0x14290fbf0
// ?updateNode@?$ConnectTraversal@UClusterPathNode@Umbra@@@Umbra@@QEAA_NUClusterPathNode@2@M@Z
namespace f4m_14290fc00 {
// Umbra_ConnectTraversal_updateNode: pushes a node into a min-heap keyed by priority. A node already in the heap
// (tracked in a bitset) gets its priority updated instead. Returns true.

struct HeapNode
{
    int id;
    int extra;
};

struct NodeHeap
{
    bool Umbra_StaticHeap_decreaseKey(float* a_priority, HeapNode* a_node);

    int count;
    float priorities[0x7d0];
    HeapNode nodes[0x7d0];
};

struct OpenSet
{
    bool Umbra_ConnectTraversal_updateNode(HeapNode a_node, float a_priority);

    void* unk00;
    unsigned int* members;
    unsigned char pad10[0xc];
    NodeHeap heap;
};

bool OpenSet::Umbra_ConnectTraversal_updateNode(HeapNode a_node, float a_priority)
{
    long long word = a_node.id >> 5;
    unsigned int mask = 1u << (a_node.id & 0x1f);
    if (members[word] & mask) {
        return heap.Umbra_StaticHeap_decreaseKey(&a_priority, &a_node);
    }
    int index = heap.count++;
    while (index > 0) {
        int parent = ((index + 1) >> 1) - 1;
        float parentPriority = heap.priorities[parent];
        if (a_priority >= parentPriority) {
            break;
        }
        heap.priorities[index] = parentPriority;
        heap.nodes[index] = heap.nodes[parent];
        index = parent;
    }
    heap.priorities[index] = a_priority;
    heap.nodes[index] = a_node;
    members[word] |= mask;
    return true;
}
}   // namespace f4m_14290fc00
