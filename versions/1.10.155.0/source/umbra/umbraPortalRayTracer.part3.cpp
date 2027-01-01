#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <emmintrin.h>
#include <string.h>
#include <intrin.h>
#include <float.h>

// @f4 0x142906080
// ??0CellGraphTraversal@Umbra@@QEAA@PEAVQueryContext@1@AEBVVector3@1@PEAI@Z
namespace f4m_142906090 {
namespace Umbra
{
    // src: PDB 1.10.155
    class Vector3
    {
    public:
        float x;
        float y;
        float z;
    };

    // src: reasoned name for a nullable offset in the query data.
    struct CellArrayOffset
    {
        void* resolve(void* base) const
        {
            if (offset == 0)
                return 0;
            return reinterpret_cast<char*>(base) + offset;
        }

        uint32_t offset;
    };

    // src: reasoned names for the query data and mapper state.
    struct QueryContextBase
    {
        uint64_t unknown000;
        uint64_t unknown008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        uint64_t unknown080;
        CellArrayOffset cellArrayOffset;
        unsigned int unknown08c;
        unsigned int cellCount;
    };

    struct QueryContextData
    {
        QueryContextBase* base;
    };

    struct ContextCounter
    {
        unsigned int allocate()
        {
            return count++;
        }

        uint32_t unknown000;
        int count;
    };

    class QueryContext
    {
    public:
        QueryContextData* data;
        ContextCounter counter008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        ContextCounter counter050;
    };

    struct MappedCounterRef
    {
        MappedCounterRef(ContextCounter* from) : counter(from), savedCount(from->allocate()) {}
        ~MappedCounterRef();

        ContextCounter* counter;
        int savedCount;
        uint32_t unknown008;
    };

    struct ArrayMapper
    {
        ArrayMapper(QueryContext* contextValue, size_t elementSize)
            : source(&contextValue->counter008), ref(&contextValue->counter050)
        {
            Umbra_ArrayMapper_init(elementSize, 0x200);
        }
        ArrayMapper(QueryContext* contextValue, size_t elementSize, CellArrayOffset offsetValue,
                    unsigned int countValue, QueryContextBase* base)
            : source(&contextValue->counter008), ref(&contextValue->counter050)
        {
            Umbra_ArrayMapper_init(elementSize, 0x200);
            // Q14: Resolve the offset before updating the array view.
            void* mappedData = offsetValue.resolve(base);
            elementCount = countValue;
            data = mappedData;
        }
        ~ArrayMapper();

    private:
        void Umbra_ArrayMapper_init(size_t elementSize, size_t blockSize); // init

    public:
        ContextCounter* source;
        void* data;
        uint64_t unknown010;
        MappedCounterRef ref;
        unsigned int unknown028;
        uint32_t unknown02c;
        uint32_t unknown030;
        unsigned int elementCount;
    };

    // src: reasoned name for the initial minimum and maximum coordinates.
    struct Bounds
    {
        Vector3 minimum;
        Vector3 maximum;
    };

#pragma pack(push, 4)
    // src: reasoned name for this group of traversal fields.
    struct MappedCellState
    {
        void* unknown170;
        void* unknown178;
        unsigned int unknown180;
    };

    // src: reasoned name for this group of traversal fields.
    struct TraversalQueue
    {
        void* unknown190;
        void* unknown198;
        void* unknown1a0;
        void* unknown1a8;
        unsigned int unknown1b0;
    };

#pragma pack(pop)

    // src: reasoned name for this group of traversal fields.
    struct TraversalStack
    {
        void* unknown1d0;
        void* unknown1d8;
        void* unknown1e0;
    };

    // src: reasoned name for this group of traversal fields.
    struct TraversalBuffer
    {
        void* unknown1f8;
        void* unknown200;
    };

    // src: PDB 1.10.155
    struct CellGraphTraversal
    {
        CellGraphTraversal(QueryContext* context, const Vector3& origin, unsigned int* indices);

        QueryContext* context;
        Vector3 origin;
        Bounds bounds;
        uint32_t unknown02c;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        uint64_t unknown080;
        uint64_t unknown088;
        uint64_t unknown090;
        uint64_t unknown098;
        uint64_t unknown0a0;
        uint64_t unknown0a8;
        ArrayMapper cellOffsets;
        ArrayMapper cells;
        ArrayMapper portals;
        uint64_t unknown158;
        uint64_t unknown160;
        uint64_t unknown168;
        MappedCellState cellState;
        uint32_t unknown184;
        uint64_t unknown188;
        TraversalQueue queue;
        uint32_t unknown1b4;
        unsigned int* indices;
        int unknown1c0;
        uint32_t unknown1c4;
        int unknown1c8;
        uint32_t unknown1cc;
        TraversalStack stack;
        uint64_t unknown1e8;
        uint64_t unknown1f0;
        TraversalBuffer buffer;
        uint64_t unknown208;
        void* unknown210;
        void* unknown218;
    };

    CellGraphTraversal::CellGraphTraversal(QueryContext* queryContext, const Vector3& originValue, unsigned int* indices)
        : context(queryContext), origin(originValue), bounds(),
          cellOffsets(queryContext, 4, queryContext->data->base->cellArrayOffset, queryContext->data->base->cellCount + 1,
                     queryContext->data->base),
          cells(queryContext, 0x24), portals(queryContext, 8), cellState(), queue(),
          indices(indices), unknown1c0(-1), unknown1c8(-1), stack(), buffer()
    {
        unknown210 = 0;
        unknown218 = 0;
    }
}
}   // namespace f4m_142906090

// @f4 0x142906240
// ??0PortalRayTracer@Umbra@@QEAA@PEAVQueryContext@1@AEBVVector3@1@PEBVImpObjectDistanceParams@1@PEAVTransformer@1@@Z
namespace f4m_142906250 {
namespace Umbra {
class Vector3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float elements[3];
  };
  float &operator[](int i) { return elements[i]; }
  Vector3() : x(0), y(0), z(0) {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &p) : x(p.x), y(p.y), z(p.z) {}
  Vector3 operator-(const Vector3 &p) const {
    return Vector3(x - p.x, y - p.y, z - p.z);
  }
  Vector3 operator*(float k) const { return Vector3(x * k, y * k, z * k); }
};
struct Bounds {
  Vector3 minimum, maximum;
  __forceinline Vector3 corner(int i) const {
    return Vector3(i & 1 ? maximum.x : minimum.x, i & 2 ? maximum.y : minimum.y,
                   i & 4 ? maximum.z : minimum.z);
  }
};
class StackAlloc {
public:
  char storage[40];
};
struct DataPtr {
  unsigned offset;
  const void *getAddr(const void *base) const {
    if (!offset)
      return 0;
    return static_cast<const char *>(base) + offset;
  }
};
class DataArray {
public:
  const void *base;
  DataPtr ptr;
  int stride, count;
  DataArray(const void *b, DataPtr o, int s, int n)
      : base(b), ptr(o), stride(s), count(n) {}
  const void *pointer() const { return ptr.getAddr(base); }
};

class Block {
public:
  char header[0x14];
  Bounds bounds;
  char metadata[0x14];
  int objectCount;
  DataPtr boundsOffset, distancesOffset;
  char arrays[0x3c];
  unsigned cellStarts;
  int portalCount, tileCount;
  DataArray objectBounds() const {
    return DataArray(this, boundsOffset, 24, objectCount);
  }
  DataArray objectDistances() const {
    return DataArray(this, distancesOffset, 32, objectCount);
  }
  int cellCount() const {
    if (!cellStarts)
      return 0;
    const int *starts = reinterpret_cast<const int *>(
        reinterpret_cast<const char *>(this) + cellStarts);
    return starts[tileCount];
  }
};
class QueryState {
public:
  Block *root;
};
struct TagManager {
  int first, next;
};
struct Tag {
  TagManager *manager;
  int id;
  Tag(TagManager *mgr) : manager(mgr) {
    int v = mgr->next;
    mgr->next = v + 1;
    id = v;
  }
  ~Tag() {
    if (manager)
      manager->next = id;
  }
};
class QueryContext {
public:
  QueryState *state;
  StackAlloc allocator;
  int flags, error;
  char queryState[24];
  TagManager tags;
};
class ArrayMapper;
extern void Umbra_ArrayMapper_init(ArrayMapper *, size_t, size_t);
class ArrayMapper {
public:
  StackAlloc *allocator;
  const void *data, *cache;
  Tag tag;
  char readerState[12];
  int count;
  __forceinline ArrayMapper(QueryContext *ctx, const DataArray &array,
                            size_t pageSize)
      : allocator(&ctx->allocator), tag(&ctx->tags) {
    Umbra_ArrayMapper_init(this, array.stride, pageSize);
    const int elementCount = array.count;
    const void *start = array.pointer();
    count = elementCount;
    data = start;
  }
};
extern void *Umbra_QueryContext_allocWorkMem(QueryContext *, size_t, bool);

struct Clip {
  float z, w;
  __forceinline Clip(float z, float w) : z(z), w(w) {}
};
class Matrix4x4;
extern void Umbra_Matrix4x4_ident(Matrix4x4 *);
extern Matrix4x4 &Umbra_Matrix4x4_invert(Matrix4x4 *, const Matrix4x4 &);
class Matrix4x4 {
public:
  float m[16];
  __forceinline Matrix4x4 &invert() { return Umbra_Matrix4x4_invert(this, *this); }
  Matrix4x4() { Umbra_Matrix4x4_ident(this); }
  __forceinline Matrix4x4 &operator=(const Matrix4x4 &other) {
    for (int i = 0; i < 16; ++i)
      m[i] = other.m[i];
    return *this;
  }
  __forceinline float dot(int i, const Vector3 &p) const {
    return m[4 * i + 0] * p.x + m[4 * i + 1] * p.y + m[4 * i + 2] * p.z +
           m[4 * i + 3];
  }
  __forceinline Vector3 project(const Vector3 &p) const {
    float w = dot(3, p);
    Vector3 v(dot(0, p), dot(1, p), dot(2, p));
    v.x /= w;
    v.y /= w;
    v.z /= w;
    return v;
  }
};
class Transformer {
public:
  Matrix4x4 worldToClip;
  char frustum[0x520];
  bool hasFarPlane;
};
class ImpObjectDistanceParams {
public:
  Vector3 reference;
  float distanceScale;
  bool useReference;
  float minContribution;
};
struct CacheEntry {
  int key;
  int index;
  const void *data;
};
struct RaySteps {
  Vector3 right, left;
};
struct RayData {

  Vector3 extent;
  float limit;
  RayData() : limit(0) {}
};
static __forceinline const float &larger(const float &a, const float &b) {
  return a >= b ? a : b;
}

class PortalRayTracer {
public:
  QueryContext *context;
  Vector3 position;
  Transformer *transformer;
  Matrix4x4 clipToWorld;
  unsigned *visited;
  __declspec(align(16)) RaySteps steps;
  struct __declspec(align(16)) Plane {
    float x, y, z, w;
    Plane() : x(0), y(0), z(0), w(0) {}
  } nearPlane, farPlane, leftPlane, rightPlane;
  RayData ray;
  RaySteps slope;
  __declspec(align(16)) float farDepth;
  __m128 distanceScaleSq;
  struct VisibilityCache {
    float minContribution;
    CacheEntry cache[256];
    __forceinline VisibilityCache() {
      int remaining = 255;
      CacheEntry *entry = cache;
      while (remaining >= 0) {
        entry++->key = -1;
        --remaining;
      }
    }
  } visibility;
  ArrayMapper objectBounds, objectDistances;
  PortalRayTracer(QueryContext *, const Vector3 &,
                  const ImpObjectDistanceParams *, Transformer *);
};
// src: PDB 1.10.155 0x142906250
PortalRayTracer::PortalRayTracer(QueryContext *ctx, const Vector3 &camera,
                                 const ImpObjectDistanceParams *params,
                                 Transformer *transform)
    : context(ctx), position(camera), transformer(transform), steps(),
      nearPlane(), farPlane(), leftPlane(), rightPlane(), ray(), slope(),
      objectBounds(ctx, ctx->state->root->objectBounds(), 512),
      objectDistances(ctx, ctx->state->root->objectDistances(), 512) {
  int cells = ctx->state->root->cellCount();
  visited = static_cast<unsigned *>(
      Umbra_QueryContext_allocWorkMem(context, sizeof(unsigned) * ((cells + 31) >> 5), false));
  float scale =
      (!params || params->distanceScale <= 0.f) ? 1.f : params->distanceScale;
  distanceScaleSq = _mm_set1_ps(scale * scale);
  visibility.minContribution = !params ? 0.f : params->minContribution;
  farDepth = 1.f;
  if (transformer) {
    clipToWorld = transformer->worldToClip;
    clipToWorld.invert();
    if (!transformer->hasFarPlane) {
      const Bounds bounds = ctx->state->root->bounds;
      farDepth = 0.f;
      for (int i = 0; i < 8; ++i) {
        Vector3 p = bounds.corner(i);
        Clip clip(transformer->worldToClip.dot(2, p),
                  transformer->worldToClip.dot(3, p));
        if (clip.z >= 0.f)
          farDepth = larger(farDepth, clip.z / clip.w);
      }
      if (farDepth == 0.f)
        farDepth = 0.99f;
    }
    Vector3 center = clipToWorld.project(Vector3(0.f, 0.f, farDepth));
    Vector3 right = clipToWorld.project(Vector3(1.f, 1.f, farDepth));
    Vector3 left = clipToWorld.project(Vector3(-1.f, 1.f, farDepth));
    const Vector3 rightDelta = right - center;
    const Vector3 leftDelta = left - center;
    steps.right = rightDelta * (1.f / 64.f);
    steps.left = leftDelta * (1.f / 64.f);
    for (int i = 0; i < 3; ++i)
      ray.extent[i] = larger(fabsf(steps.right[i]), fabsf(steps.left[i]));
  }
}
} // namespace Umbra
}   // namespace f4m_142906250

// @f4 0x142906b30
// ??1CellGraphTraversal@Umbra@@QEAA@XZ
namespace f4m_142906b40 {
namespace Umbra
{
class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class CellGraphTraversal
{
public:
    ~CellGraphTraversal();

private:
    unsigned char m_header[0xb0];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x142906b40 (Umbra::CellGraphTraversal::~CellGraphTraversal)
CellGraphTraversal::~CellGraphTraversal()
{
}
}
}   // namespace f4m_142906b40

// @f4 0x142906b80
// ??1PortalRayTracer@Umbra@@QEAA@XZ
namespace f4m_142906b90 {
namespace Umbra
{
class StackAlloc
{
public:
    void deallocate(void* memory);

private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class QueryContext
{
public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

private:
    void* m_state;
    StackAlloc m_allocator;
};

class PortalRayTracer
{
public:
    ~PortalRayTracer();

private:
    QueryContext* m_query;
    unsigned char m_pad8[0x58];
    void* m_buffer;
    unsigned char m_pad68[0x1128 - 0x68];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
};

// src: PDB 1.10.155 0x142906b90 (Umbra::PortalRayTracer::~PortalRayTracer)
PortalRayTracer::~PortalRayTracer()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace f4m_142906b90

// @f4 0x142906be0
// ?cellBounds@CellGraphTraversal@Umbra@@QEAAXAEAVVector3@2@0AEBUPortalNode@2@@Z
namespace f4m_142906bf0 {
namespace Umbra
{
    class Vector3
    {
    public:
        Vector3()
        {
            v[0] = v[1] = v[2] = 0.0f;
        }

        float v[3];
    };

    class AABB
    {
    public:
        AABB(const Vector3& mn, const Vector3& mx)
        {
            m_mn = mn;
            m_mx = mx;
        }

        Vector3 m_mn;
        Vector3 m_mx;
    };

    class PackedAABB
    {
    public:
        uint16_t m_min[3];
        uint16_t m_max[3];

        void Umbra_PackedAABB_unpack(const AABB& aabb, Vector3& outMin, Vector3& outMax) const;
    };

    class TileCell
    {
    public:
        uint32_t m_unk00;
        uint32_t m_unk04;
        uint32_t m_unk08;
        uint32_t m_unk0c;
        uint32_t m_unk10;
        uint32_t m_unk14;
        PackedAABB m_bounds;
    };

    class Cell
    {
    public:
        int32_t m_tileIndex;
        int32_t m_cellIndex;
    };

    class ImpTile
    {
    public:
        Vector3 m_boundsMin;
        Vector3 m_boundsMax;
        uint32_t m_treeNodeCount;
        uint32_t m_treeDataOffset;
        uint32_t m_unk20;
        uint32_t m_unk24;
        uint32_t m_unk28;
        uint32_t m_unk2c;
        uint32_t m_unk30;
        uint32_t m_unk34;
        uint32_t m_cellsOffset;

        __forceinline void getCellBounds(Vector3& outMin, Vector3& outMax, int cellIndex) const
        {
            const TileCell* cells =
                reinterpret_cast<const TileCell*>(reinterpret_cast<const uint8_t*>(this) + m_cellsOffset);
            TileCell entry = cells[cellIndex];
            entry.m_bounds.Umbra_PackedAABB_unpack(AABB(m_boundsMin, m_boundsMax), outMin, outMax);
        }
    };

    class CellGraphTraversal
    {
    public:
        uint64_t m_unk00;
        uint64_t m_unk08;
        uint64_t m_unk10;
        uint64_t m_unk18;
        uint64_t m_unk20;
        uint64_t m_unk28;
        uint64_t m_unk30;
        uint64_t m_unk38;
        uint64_t m_unk40;
        uint64_t m_unk48;
        uint64_t m_unk50;
        uint64_t m_unk58;
        uint64_t m_unk60;
        uint64_t m_unk68;
        uint64_t m_unk70;
        uint64_t m_unk78;
        uint64_t m_unk80;
        uint64_t m_unk88;
        uint64_t m_unk90;
        uint64_t m_unk98;
        uint64_t m_unkA0;
        uint64_t m_unkA8;
        uint64_t m_unkB0;
        uint64_t m_unkB8;
        uint64_t m_unkC0;
        uint64_t m_unkC8;
        uint64_t m_unkD0;
        uint64_t m_unkD8;
        uint64_t m_unkE0;
        uint64_t m_unkE8;
        uint64_t m_unkF0;
        uint64_t m_unkF8;
        uint64_t m_unk100;
        uint64_t m_unk108;
        uint64_t m_unk110;
        uint64_t m_unk118;
        uint64_t m_unk120;
        uint64_t m_unk128;
        uint64_t m_unk130;
        uint64_t m_unk138;
        uint64_t m_unk140;
        uint64_t m_unk148;
        uint64_t m_unk150;
        uint64_t m_unk158;
        uint64_t m_unk160;
        uint64_t m_unk168;
        uint64_t m_unk170;
        uint64_t m_unk178;
        uint64_t m_unk180;
        uint64_t m_unk188;
        uint64_t m_unk190;
        uint64_t m_unk198;
        uint64_t m_unk1A0;
        uint64_t m_unk1A8;
        uint64_t m_unk1B0;
        uint64_t m_unk1B8;
        uint64_t m_unk1C0;
        uint64_t m_unk1C8;
        uint64_t m_unk1D0;
        uint64_t m_unk1D8;
        uint64_t m_unk1E0;
        uint64_t m_unk1E8;
        uint64_t m_unk1F0;
        const ImpTile* m_tile;

        // src: reasoned (Umbra::CellGraphTraversal::cellBounds; sits immediately after ~CellGraphTraversal 0x142906b40 and ~PortalRayTracer 0x142906b90 in alphabetical order, unpacking cell bounds from m_tile via Umbra_PackedAABB_unpack)
        void cellBounds(Vector3& outMin, Vector3& outMax, const Cell& cell) const;
    };

    void CellGraphTraversal::cellBounds(Vector3& outMin, Vector3& outMax, const Cell& cell) const
    {
        m_tile->getCellBounds(outMin, outMax, cell.m_cellIndex);
    }
}
}   // namespace f4m_142906bf0

// @f4 0x142906cc0
// ?clear@DepthBuffer@Umbra@@QEAAXXZ
namespace f4m_142906cd0 {
extern "C" void* memset(void* dest, int value, size_t count);

struct FUN_142906cd0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
    uint32_t unk10;
};

extern "C" void Umbra_DepthBuffer_clear(FUN_142906cd0_Struct* self)
{
    uint8_t* begin = self->unk08;
    uint8_t* end = begin + 0x4000;
    if (begin < end) {
        size_t count = ((static_cast<uint64_t>(end - begin) - 1) & 0xFFFFFFFFFFFFFC00ULL) + 0x400;
        memset(begin, 0, count);
    }
    self->unk10 = 0;
}
}   // namespace f4m_142906cd0

// @f4 0x1429079f0
// ?getBounds@Umbra@@YAXAEBVVector3@1@0AEAUPortalBounds@1@@Z
namespace f4m_142907a00 {
extern "C" __declspec(align(16)) const float DAT_1430a0900[4];

// src: PDB 1.10.155
struct UmbraVector3 { float x, y, z; };
// src: PDB 1.10.155
struct UmbraPortalBounds { __m128 plane[6]; };

// src: PDB 1.10.155  (Umbra::getBounds)
void Umbra_getBounds(const UmbraVector3& from, const UmbraVector3& to, UmbraPortalBounds& bounds)
{
    __m128 v;
    v.m128_u32[3] = 0x3f800000;
    v.m128_f32[0] = from.x;
    v.m128_f32[1] = from.y;
    v.m128_f32[2] = from.z;
    __m128 start = v;

    v.m128_u32[3] = 0x3f800000;
    v.m128_f32[0] = to.x;
    v.m128_f32[1] = to.y;
    v.m128_f32[2] = to.z;
    __m128 end = v;

    __m128 delta = _mm_mul_ps(_mm_sub_ps(end, start), *(__m128*)DAT_1430a0900);

    bounds.plane[3] = _mm_shuffle_ps(delta, delta, 0);
    bounds.plane[4] = _mm_shuffle_ps(delta, delta, 0x55);
    bounds.plane[5] = _mm_shuffle_ps(delta, delta, 0xaa);
    bounds.plane[0] = _mm_shuffle_ps(start, start, 0);
    bounds.plane[1] = _mm_shuffle_ps(start, start, 0x55);
    bounds.plane[2] = _mm_shuffle_ps(start, start, 0xaa);
}
}   // namespace f4m_142907a00

// @f4 0x142907aa0
// ?getCellBounds@ImpTile@Umbra@@QEBAXAEAVVector3@2@0H@Z
namespace f4m_142907ab0 {
struct Object;

struct Object
{
    float m0;
    float m4;
    float m8;
    float m10;
    float mc;
    float m14;
    uint8_t pad18[0x20];
    int m38;
};

struct StackObj50
{
    int m0;
    int m4;
    int m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float m10;
    float mc;
    float m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
};

void Umbra_PackedAABB_unpack(void*, void*, void*, void*);

struct StackPair1_142907ab0
{
    StackObj20 tmp;
    StackObj50 tmp2;
};

void Umbra_ImpTile_getCellBounds(Object* __restrict apArg1, void* apArg2, void* apArg3, int apArg4)
{
    StackPair1_142907ab0 pair1;
    void* __restrict value = (uint8_t*)apArg1 + ((unsigned __int64)(unsigned int)apArg1->m38);
    float value2 = apArg1->m4;
    pair1.tmp.m0 = apArg1->m0;
    float value3 = apArg1->m8;
    pair1.tmp.m4 = value2;
    float value4 = apArg1->m10;
    int value5 = ((int*)value)[(__int64)apArg4 * 9];
    pair1.tmp.m18 = value5;
    pair1.tmp.m8 = value3;
    pair1.tmp.m1c = ((int*)value)[(__int64)apArg4 * 9 + 1];
    int value7 = ((unsigned int*)value)[(__int64)apArg4 * 9 + 2];
    float value6 = apArg1->mc;
    pair1.tmp.m10 = value4;
    pair1.tmp.m20 = value7;
    pair1.tmp.m14 = apArg1->m14;
    pair1.tmp.mc = value6;
    pair1.tmp.m24 = (((int*)value)[(__int64)apArg4 * 9 + 3]);
    pair1.tmp.m28 = ((int*)value)[(__int64)apArg4 * 9 + 4];
    pair1.tmp.m2c = ((int*)value)[(__int64)apArg4 * 9 + 5];
    pair1.tmp2.m0 = ((int*)value)[(__int64)apArg4 * 9 + 6];
    pair1.tmp2.m4 = ((int*)value)[(__int64)apArg4 * 9 + 7];
    pair1.tmp2.m8 = ((int*)value)[(__int64)apArg4 * 9 + 8];
    Umbra_PackedAABB_unpack(&pair1.tmp2, &pair1.tmp, apArg2, apArg3);
}
}   // namespace f4m_142907ab0

// @f4 0x1429080f0
// ?intersectAABB@PortalRayTracer@Umbra@@AEAA_NVVector3@2@0AEAM1AEBV32@@Z
namespace f4m_142908100 {
struct RayPoint {
    float x, y, z;

    RayPoint() {}
    RayPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    RayPoint operator-(const RayPoint &p) const { return RayPoint(x - p.x, y - p.y, z - p.z); }
    RayPoint operator*(const RayPoint &p) const {
        RayPoint v(x, y, z);
        v.z *= p.z;
        v.y *= p.y;
        v.x *= p.x;
        return v;
    }
    RayPoint operator*(float f) const {
        RayPoint v;
        v.y = y * f;
        v.x = x * f;
        v.z = z * f;
        return v;
    }
    float dot(const RayPoint &p) const { return x * p.x + y * p.y + z * p.z; }
    void operator-=(const RayPoint &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
    }
    void operator+=(const RayPoint &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
struct RayView {
    unsigned char cameraState[0x4a0];
    RayPoint origin;
};
struct RayQuery {
    unsigned char queryState[0x18];
    const RayView *view;
    unsigned char traversalState[0xb0];
    RayPoint expansion;
    unsigned char projectionState[0x10];
    RayPoint inverseDirection;
    float expansionScale;
};
static const float &lesser(const float &a, const float &b) { return a <= b ? a : b; }
static const float &greater(const float &a, const float &b) { return a >= b ? a : b; }

bool Umbra_PortalRayTracer_intersectAABB(const RayQuery *query, RayPoint &lower, RayPoint &upper, float &entry,
                   float &exitDistance, const RayPoint &direction) {
    RayPoint corner;
    corner.x = direction.x < 0 ? lower.x : upper.x;
    corner.y = direction.y < 0 ? lower.y : upper.y;
    corner.z = direction.z < 0 ? lower.z : upper.z;
    RayPoint origin = query->view->origin;
    float distance = direction.dot(corner - origin) * query->expansionScale;
    RayPoint padding = query->expansion * greater(distance, 0.0f);
    lower -= padding;
    upper += padding;
    const RayPoint inv = query->inverseDirection;
    RayPoint t0 = lower - origin;
    t0.x *= inv.x;
    t0.y *= inv.y;
    t0.z *= inv.z;
    RayPoint t1 = (upper - origin) * inv;
    RayPoint nearBound(lesser(t0.x, t1.x), lesser(t0.y, t1.y), lesser(t0.z, t1.z));
    RayPoint farBound(greater(t0.x, t1.x), greater(t0.y, t1.y), greater(t0.z, t1.z));
    float first = entry;
    float last = FLT_MAX;
    first = greater(first, nearBound.x);
    last = lesser(last, farBound.x);
    first = greater(first, nearBound.y);
    last = lesser(last, farBound.y);
    first = greater(first, nearBound.z);
    last = lesser(last, farBound.z);
    entry = first;
    exitDistance = last;
    return first <= last;
}
}   // namespace f4m_142908100

// @f4 0x1429084a0
// ?next@?$PortalIteratorT@$00@Umbra@@QEAAAEBVPortal@2@XZ
namespace f4m_1429084b0 {
struct Elem { char data[16]; };

struct __declspec(align(8)) RelPtr {
    unsigned int off;
    unsigned int pad;
};

struct __declspec(align(8)) Count {
    int n;
};

struct Block {
    char* base;
    RelPtr rel;
    Count cnt;
    Block() : base(0) { rel.off = 0; rel.pad = 0; cnt.n = 0; }
    char* get() const { if (rel.off == 0) return 0; return base + rel.off; }
};

struct Iter {
    void* vt;
    Elem* cur;
    int remaining;
    Block next;
    bool started;

    Elem* Next();
};

// src: reasoned name (pops next 16-byte element from a chunked block iterator)
Elem* Iter::Next()
{
    if (remaining == 0) {
        started = true;
        char* p = next.get();
        remaining = 0;
        remaining = p ? next.cnt.n : 0;
        cur = (Elem*)p;
        _mm_prefetch((const char*)p, _MM_HINT_T0);
        next = Block();
    }
    Elem* r = cur;
    --remaining;
    cur = r + 1;
    _mm_prefetch((const char*)cur, _MM_HINT_T0);
    return r;
}
}   // namespace f4m_1429084b0

// @f4 0x142908520
// ?next@BitStreamReader@Umbra@@QEAAIH@Z
namespace f4m_142908530 {
// Umbra bit-stream reader (stand-in for the library's reader object; the unit's neighbours are
// Umbra::Iter and the Tome decoders): 197 bytes at 0x142908530, an out-of-line copy of an inline
// member (nothing references it). Layout: +0x00 the 32-bit words, +0x08 bits left, +0x0c bit position.
class UmbraBitStreamReader_142908530
{
public:
    const unsigned int* mWords;        // +0x00
    int mBitsRemaining;                // +0x08
    int mBitPosition;                  // +0x0c

    unsigned int Umbra_BitStreamReader_next(int count);
};

// Reads `count` bits at the current bit position (little endian inside the word stream) and
// advances the position by `count`.
unsigned int UmbraBitStreamReader_142908530::Umbra_BitStreamReader_next(int count)
{
    // Q14: the words pointer is a local assigned in each arm (one load before the branch), and the
    // arms declare word index and bit offset in opposite orders, which keeps index and offset in
    // the arms as two hoisted copies of the bit position.
    const unsigned int* data;
    unsigned int value;

    if (count < 32) {
        data = mWords;
        unsigned int index = mBitPosition >> 5;
        unsigned int offset = mBitPosition & 31;
        unsigned int high = data[index + 1] << (32 - offset) & ~((1 << (31 - offset)) - 1);
        unsigned int low = data[index] >> offset;
        value = (high | low) & ((1 << count) - 1);
    } else {
        data = mWords;
        int offset = mBitPosition & 31;
        unsigned int index = mBitPosition >> 5;
        // Q14: the `-(offset) >> 31` term is all ones for a non-zero bit offset and zero for a
        // word-aligned position, where the `<< 32` leaves the next word unchanged.
        unsigned int high = data[index + 1] << (32 - offset) & ~((1 << (32 - offset)) - 1) & (unsigned int)(-offset >> 31);
        unsigned int low = data[index] >> offset;
        value = high | low;
    }

    mBitsRemaining -= count;
    mBitPosition += count;
    return value;
}
}   // namespace f4m_142908530

// @f4 0x1429085f0
// ?next@RangeIterator@Umbra@@QEAAIXZ
namespace f4m_142908600 {
// src: reasoned names from the word buffer and bit cursor.
struct PackedWordReader
{
    const uint32_t* words;
    int bitsRemaining;
    int bitPosition;

    static inline uint32_t ShortField(const uint32_t* data, int position, int width)
    {
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const int offset = position & 31;
        const uint32_t lower = data[index] >> offset;
        const uint32_t upper = data[index + 1] << (32 - offset);
        return (lower | (upper & ~((1 << (31 - offset)) - 1))) & ((1 << width) - 1);
    }

    static inline uint32_t FullWord(const uint32_t* data, int position)
    {
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const int offset = position & 31;
        const uint32_t lower = data[index] >> offset;
        const uint32_t upper = data[index + 1] << (32 - offset);
        return lower | ((upper & ~((1 << (32 - offset)) - 1))
                        & static_cast<uint32_t>(-offset >> 31));
    }

    __forceinline uint32_t ReadShortField(int width)
    {
        const int position = bitPosition;
        const uint32_t* data = words;
        const int offset = position & 31;
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const uint32_t lower = data[index];
        const uint32_t upper = data[index + 1];
        const uint32_t lowerBits = lower >> offset;
        const uint32_t upperMask = ~((1u << (31 - offset)) - 1);
        const uint32_t upperBits = (upper << (32 - offset)) & upperMask;

        // Q14: Preserve the cursor updates before applying the field width.
        bitsRemaining -= width;
        bitPosition += width;
        uint32_t field = upperBits | lowerBits;
        field &= (1u << width) - 1;
        return field;
    }

    __forceinline uint32_t ReadField(int width)
    {
        uint32_t field;
        if (width < 32) {
            field = ShortField(words, bitPosition, width);
        } else {
            field = FullWord(words, bitPosition);
        }
        bitsRemaining -= width;
        bitPosition += width;
        return field;
    }
};

// src: reasoned names from the packed run layout and iterator state.
struct PackedRunIterator
{
    PackedWordReader reader;
    int valueBitCount;
    int runBitCount;
    int valuesRemaining;
    uint32_t nextValue;
    uint32_t runRemaining;
    bool separateFields;
};

// src: reasoned name for advancing to the next value in a packed run.
uint32_t NextPackedRunValue(PackedRunIterator* runs)
{
    if (runs->runRemaining == 0) {
        if (!runs->separateFields) {
            const uint32_t fields = runs->reader.ReadShortField(runs->runBitCount + runs->valueBitCount);
            runs->nextValue = fields & ((1 << runs->valueBitCount) - 1);
            runs->runRemaining = fields >> runs->valueBitCount;
        } else {
            runs->nextValue = runs->reader.ReadField(runs->valueBitCount);
            runs->runRemaining = runs->reader.ReadField(runs->runBitCount);
        }
    }

    --runs->valuesRemaining;
    --runs->runRemaining;
    return runs->nextValue++;
}
}   // namespace f4m_142908600

// @f4 0x1429087e0
// ?nextNarrow@BitStreamReader@Umbra@@QEAAIH@Z
namespace f4m_1429087f0 {
struct BitStream
{
    uint32_t* words;
    uint32_t remainingBits;
    int32_t bitPos;

    uint32_t Umbra_BitStreamReader_nextNarrow(int32_t bitCount);
};

uint32_t BitStream::Umbra_BitStreamReader_nextNarrow(int32_t bitCount)
{
    int32_t pos = bitPos;
    const uint32_t* w = words;
    uint32_t wordIdx = static_cast<uint32_t>(pos >> 5);
    int32_t bitOffset = pos & 31;
    uint32_t lo = w[wordIdx] >> bitOffset;
    uint32_t hi = (w[wordIdx + 1] << (32 - bitOffset)) & ~((1u << (31 - bitOffset)) - 1u);
    remainingBits -= bitCount;
    bitPos = pos + bitCount;
    return (lo | hi) & ((1u << bitCount) - 1u);
}
}   // namespace f4m_1429087f0

// @f4 0x142908bc0
// ?setArray@RangeIterator@Umbra@@QEAAHAEBVDataArray@2@HHHH@Z
namespace f4m_142908bd0 {
struct Src_142908bd0
{
    uint8_t* data;      // 0x00
    uint32_t offset;    // 0x08
    uint32_t pad;       // 0x0c
    uint32_t words;     // 0x10
};

struct Dst_142908bd0
{
    uint8_t* ptr;       // 0x00
    uint32_t bitsLeft;  // 0x08
    uint32_t bitsUsed;  // 0x0c
    uint32_t a;         // 0x10
    uint32_t b;         // 0x14
    uint32_t d;         // 0x18
    uint32_t pad;       // 0x1c
    uint32_t zero;      // 0x20
    bool wide;          // 0x24

    void Umbra_RangeIterator_setArray(const Src_142908bd0* src, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
};

void Dst_142908bd0::Umbra_RangeIterator_setArray(const Src_142908bd0* src, uint32_t a_, uint32_t b_, uint32_t c, uint32_t d_)
{
    int n = a_ + b_;
    uint32_t used = n * c;
    uint32_t left = (src->words << 5) - used;
    if (left != 0)
    {
        ptr = src->data + src->offset;
        bitsLeft = left;
        bitsUsed = used;
    }
    a = a_;
    b = b_;
    zero = 0;
    wide = n > 31;
    d = d_;
}
}   // namespace f4m_142908bd0
