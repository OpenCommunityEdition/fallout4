#include "f4_common.h"
namespace Umbra { class OutOfMemoryException {}; }
#include <string.h>
#include <math.h>
#include <stddef.h>
#include <new>

// @f4 0x1428ee5d0
// ?makeTopLevel@RuntimeTomeGenerator@Umbra@@AEAA_NAEAV?$RuntimeSpatialSubdivision@VAllocator@Umbra@@@2@@Z
namespace f4m_1428ee5e0 {
namespace Umbra {
using ::Umbra::OutOfMemoryException;
class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* name) = 0;
    virtual void deallocate(void* storage) = 0;
};
static inline void* allocateMemory(Allocator* allocator, size_t bytes) {
    void* memory = allocator->allocate(bytes, 0);
    if (!memory)
        throw OutOfMemoryException();
    return memory;
}
extern Allocator* Umbra_getAllocator();

struct Vector3 {
    float x, y, z;
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class T> static inline const T& minValue(const T& a, const T& b) { return a <= b ? a : b; }
template<class T> static inline const T& maxValue(const T& a, const T& b) { return a >= b ? a : b; }

static __forceinline Vector3 minVector(const Vector3& a, const Vector3& b) {
    return Vector3(minValue(a.x, b.x), minValue(a.y, b.y), minValue(a.z, b.z));
}

static __forceinline Vector3 maxVector(const Vector3& a, const Vector3& b) {
    return Vector3(maxValue(a.x, b.x), maxValue(a.y, b.y), maxValue(a.z, b.z));
}

struct AABB {
    Vector3 low, high;
    __forceinline void grow(const AABB& box) {
        low = minVector(low, box.low);
        high = maxVector(high, box.high);
    }
    bool isValid() const {
        return high.x >= low.x && high.y >= low.y && high.z >= low.z;
    }
};

struct AllocationHeader {
    int count;
    char alignment[12];
};

template<class T> class Array {
public:
    Allocator* allocator;
    T* data;
    int capacity, count;
    bool resize(int size);

    void reset(Allocator* owner) {
        allocator = owner;
        if (!allocator)
            allocator = Umbra_getAllocator();
        if (capacity < 0) {
            AllocationHeader* header = static_cast<AllocationHeader*>(allocator->allocate(sizeof(AllocationHeader), 0));
            if (!header)
                throw OutOfMemoryException();
            header->count = 0;
            T* replacement = reinterpret_cast<T*>(header + 1);
            capacity = 0;
            if (replacement) {
                if (data) {
                    Allocator* storageAllocator = allocator;
                    AllocationHeader* block = reinterpret_cast<AllocationHeader*>(data) - 1;
                    storageAllocator->deallocate(block);
                }
                data = replacement;
            }
        }
        count = 0;
    }
};

template<class Owner> class RuntimeSpatialSubdivision {
public:
    struct Node { unsigned kind; int payload; };
    struct KDSplit { unsigned kind; float plane; };
    struct Constructor {
        RuntimeSpatialSubdivision* tree;
        Constructor* parent;
        int index;
        Constructor() : tree(0), parent(0), index(0) {}
    };
    Owner* context;
    Array<Node> nodes;
    Array<KDSplit> splits;
    int highest;
    void initialize(Allocator* allocator, Constructor& root) {
        highest = -1;
        nodes.reset(allocator);
        splits.reset(allocator);
        RuntimeSpatialSubdivision* tree = this;
        int old = nodes.count;
        if (old < 1) {
            if (!nodes.resize(1))
                tree = 0;
            else {
                int count = nodes.count;
                Node* base = nodes.data;
                memset(base + old, 0, (count - old) * sizeof(unsigned));
            }
        }
        root.tree = tree;
        root.parent = 0;
        root.index = 0;
    }
};

class ImpTome {
    char header[0x14];
public:
    AABB bounds;
};

class RuntimeTomeGenerator {
    Allocator* allocator;
    char inputConfiguration[0x50];
    const ImpTome** tomes;
    int numTomes;
    char inputArrays[0x1c];
    AABB bounds, generatedBounds;
    char generationState[0x1b8];
    int error;
    typedef RuntimeSpatialSubdivision<Allocator> Tree;
    bool Umbra_RuntimeTomeGenerator_constructTopLevel(Tree::Constructor&, const AABB&, int* entries, int count, unsigned faces);
    bool makeTopLevel(Tree& tree);
};

// src: PDB 1.10.155
bool RuntimeTomeGenerator::makeTopLevel(Tree& tree) {
    int* entries = 0;
    try {
        for (int i = 0; i < numTomes; ++i) {
            AABB box = tomes[i]->bounds;
            generatedBounds.grow(box);
        }
        if (bounds.isValid()) {
            bounds.low.x = floorf(bounds.low.x);
            bounds.low.y = floorf(bounds.low.y);
            bounds.low.z = floorf(bounds.low.z);
            bounds.high.x = ceilf(bounds.high.x);
            bounds.high.y = ceilf(bounds.high.y);
            bounds.high.z = ceilf(bounds.high.z);
            generatedBounds.grow(bounds);
        }
        Tree::Constructor root;
        tree.initialize(allocator, root);
        Allocator* owner = allocator;
        entries = static_cast<int*>(allocateMemory(owner, sizeof(int) * numTomes));
        int count = 0;
        for (int i = 0; i < numTomes; ++i)
            entries[count++] = i;
        bool built = Umbra_RuntimeTomeGenerator_constructTopLevel(root, generatedBounds, entries, count, 63);
        allocator->deallocate(entries);
        if (!built) {
            if (!error)
                error = 5;
            return false;
        }
    } catch (OutOfMemoryException) {
        if (entries)
            allocator->deallocate(entries);
        throw;
    }
    return true;
}
}
}   // namespace f4m_1428ee5e0

// @f4 0x1428eeb00
// ?matchBorder@BorderMatcher@Umbra@@AEAAXHAEBV?$RectBase@VVector2i@Umbra@@H@2@@Z
namespace f4m_1428eeb10 {
static inline const float &lowerLimit(const float &v, const float &limit) {
  return limit >= v ? limit : v;
}
static inline const float &upperLimit(const float &v, const float &limit) {
  return v >= limit ? limit : v;
}
template <class T> static inline const T &lesser(const T &a, const T &b) {
  return a > b ? b : a;
}
template <class T> static inline const T &greater(const T &a, const T &b) {
  return a < b ? b : a;
}

struct Int2 {
  int coord[2];
  static Int2 minOf(const Int2 &a, const Int2 &b) {
    return Int2(lesser(a.coord[0], b.coord[0]), lesser(a.coord[1], b.coord[1]));
  }
  static Int2 maxOf(const Int2 &a, const Int2 &b) {
    return Int2(greater(a.coord[0], b.coord[0]),
                greater(a.coord[1], b.coord[1]));
  }
  Int2() {}
  Int2(const Int2 &other) {
    coord[0] = other.coord[0];
    coord[1] = other.coord[1];
  }
  Int2(int x, int y) {
    coord[0] = x;
    coord[1] = y;
  }
};
struct Rect {
  Int2 min, max;
  Rect &operator=(const Rect &other) {
    min = other.min;
    max = other.max;
    return *this;
  }
  void include(const Rect &other) {
    min = Int2::minOf(min, other.min);
    max = Int2::maxOf(max, other.max);
  }
};
struct Vec3 {
  float coord[3];
  Vec3 operator-(const Vec3 &other) const {
    Vec3 result = {{coord[0] - other.coord[0], coord[1] - other.coord[1],
                    coord[2] - other.coord[2]}};
    return result;
  }
};
struct Bounds {
  Vec3 min, max;
};
struct Portal {
  unsigned face, depth;
  Rect rect;
  int next;
};
template <class T> struct Buffer {
  void *allocator;
  T *entries;
  int capacity, size;
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  unsigned type(int index) const {
    return static_cast<unsigned>(
        (nodes[(static_cast<ptrdiff_t>(index * 2)) >> 5] >>
         ((index & 15) * 2)) &
        3);
  }
  float split(int index) const {
    return reinterpret_cast<const float *>(splitBase + splitOffset)[index];
  }
};
int Umbra_KDTree_rank(const SplitTree *, int);
bool Umbra_Array_pushBack(Buffer<Portal> *, const Portal &);

struct PortalBuilder {
  Buffer<Portal> *portals;
  Buffer<int> *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty;
  int planeAxis;
  int projection[3];
  int leafIndex(int leaf) const {
    int offset = leaf * bitWidth;
    const unsigned *data = leafBits;
    unsigned word = static_cast<unsigned>(offset >> 5);
    int shift = offset & 31;
    // The variable shift uses the low five count bits on x64. At a word
    // boundary the field mask discards the entire high contribution.
    unsigned high = data[word + 1] << (32 - shift);
    high &= ~((1u << (31 - shift)) - 1);
    return ((data[word] >> shift) | high) & ((1u << bitWidth) - 1);
  }
};
void Umbra_BorderMatcher_matchBorder(PortalBuilder *builder, int index, const Rect &rect) {
  int type = builder->tree->type(index);

  Rect lower, upper;
  if (type == 3) {
    int leaf = builder->leafIndex(index - Umbra_KDTree_rank(builder->tree, index));
    if (leaf == builder->empty)
      return;
    Rect rectangle = rect;
    Vec3 extent = builder->bounds.max - builder->bounds.min;
    int axis = (builder->face >> 1) & 3;
    float value = (builder->face & 1)
                      ? builder->bounds.max.coord[builder->face >> 1]
                      : builder->bounds.min.coord[builder->face >> 1];
    float t = (value - builder->bounds.min.coord[axis]) / extent.coord[axis];
    unsigned depth =
        static_cast<int>(upperLimit(lowerLimit(t, 0.0f), 1.0f) * 65535.0f) |
        0xffff0000u;
    unsigned key = (static_cast<unsigned>(builder->face) << 29) | 0x13ffffffu;
    const int head = builder->heads->entries[leaf];
    int found = head;
    while (found) {
      Portal &p = builder->portals->entries[static_cast<ptrdiff_t>(found) - 1];
      if (p.depth == depth && p.face == key) {
        rectangle.include(builder->portals->entries[found - 1].rect);
        break;
      }
      found = p.next;
    }
    if (found) {
      builder->portals->entries[found - 1].rect = rectangle;
    } else {
      Portal proposal;
      proposal.face = key;
      proposal.depth = depth;
      proposal.rect = rectangle;
      proposal.next = head;
      Umbra_Array_pushBack(builder->portals, proposal);
      builder->heads->entries[leaf] = builder->portals->size;
    }
  } else {
    const int right = 2 * Umbra_KDTree_rank(builder->tree, index);
    const int left = right - 1;
    int axis = builder->projection[type];
    int split;
    if (index < builder->tree->splitCount) {
      Vec3 extent = builder->bounds.max - builder->bounds.min;
      float fraction =
          (builder->tree->split(index) - builder->bounds.min.coord[type]) /
          extent.coord[type];
      split = static_cast<int>(fraction * 65535.0f);
    } else {
      split = (rect.min.coord[axis] + rect.max.coord[axis]) / 2;
    }
    lower = rect;
    lower.max.coord[axis] = split;
    upper = rect;
    upper.min.coord[axis] = split;
    Umbra_BorderMatcher_matchBorder(builder, left, lower);
    Umbra_BorderMatcher_matchBorder(builder, right, upper);
  }
}
}   // namespace f4m_1428eeb10

// @f4 0x1428f2160
// ?pushBack@?$Array@UGeneratorTile@RuntimeTomeGenerator@Umbra@@@Umbra@@QEAA_NAEBUGeneratorTile@RuntimeTomeGenerator@2@@Z
namespace f4m_1428f2170 {
struct ValueRecord48_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RecordArray_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t count;
};

bool Umbra_Array_update(RecordArray_1428f2170* array, int32_t newCount, uint8_t flag, int32_t extra, uint8_t init);

bool Umbra_Array_pushBack_2(RecordArray_1428f2170* array, const ValueRecord48_1428f2170* value)
{
    int32_t index = array->count;
    Umbra_Array_update(array, index + 1, 1, 0, 0);
    ValueRecord48_1428f2170* slot = (ValueRecord48_1428f2170*)((char*)0 + 0);
    slot = reinterpret_cast<ValueRecord48_1428f2170*>(array->unk08) + index;
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    slot->unk10 = value->unk10;
    slot->unk18 = value->unk18;
    slot->unk20 = value->unk20;
    slot->unk28 = value->unk28;
    return true;
}
}   // namespace f4m_1428f2170

// @f4 0x1428f25d0
// ?rehash@?$Hash@HH@Umbra@@AEAA_N_K@Z
namespace f4m_1428f25e0 {
namespace Umbra
{

class OutOfMemoryException // src: PDB 1.10.155
{
};

class MemoryAllocator // src: reasoned (Umbra::Allocator)
{
public:
    virtual ~MemoryAllocator();
    virtual void* allocate(unsigned __int64 size, unsigned int alignment);
    virtual void deallocate(void* memory);
};

// Umbra::Hash<int, int>  // src: PDB 1.10.155
class Hash
{
public:
    struct Entry
    {
        int next;          // 0x00
        unsigned int hash; // 0x04
        int value;         // 0x08
    };

    MemoryAllocator* m_allocator; // 0x00
    int* m_buckets;               // 0x08
    Entry* m_entries;             // 0x10
    int m_numUsed;                // 0x18
    int m_numSlots;               // 0x1c

    bool rehash(unsigned __int64 size);
};

} // namespace Umbra

bool Umbra::Hash::rehash(unsigned __int64 size) // src: PDB 1.10.155
{
    if (size == 0)
    {
        size = 2 * m_numSlots;
        if (size < 4)
            size = 4;
    }

    Umbra::Hash::Entry* newEntries = 0;
    int* newBuckets = 0;
    try
    {
        Umbra::MemoryAllocator* allocator = m_allocator;
        int* memory = (int*)allocator->allocate(12 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newEntries = (Umbra::Hash::Entry*)(memory + 4);

        memory = (int*)m_allocator->allocate(4 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newBuckets = memory + 4;

        size_t entryBytes = 12 * size;
        memset(newEntries, 0, entryBytes);
        memset(newBuckets, 0, 4 * size);

        for (int i = 0; i < (int)size; ++i)
        {
            newEntries[i].next = -1;
            newBuckets[i] = -1;
        }

        int copied = 0;
        if (m_numSlots != 0)
        {
            for (int slot = 0; slot < m_numSlots; ++slot)
            {
                int index = m_buckets[slot];
                if (index != -1)
                {
                    unsigned int mask = (unsigned int)size - 1;
                    do
                    {
                        unsigned int hash = m_entries[index].hash;
                        unsigned int bucket = (hash + (hash >> 10) + (hash >> 20) + (hash >> 5)) & mask;
                        newEntries[copied].hash = hash;
                        newEntries[copied].value = m_entries[index].value;
                        newEntries[copied].next = newBuckets[bucket];
                        newBuckets[bucket] = copied;
                        ++copied;
                        index = m_entries[index].next;
                    } while (index != -1);
                }
            }

            if (m_buckets)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldBuckets = m_buckets - 4;
                allocator->deallocate(oldBuckets);
            }
            if (m_entries)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldEntries = (int*)m_entries - 4;
                allocator->deallocate(oldEntries);
            }
        }

        for (int i = copied; i < (int)size; ++i)
            newEntries[i].next = i + 1;
        ((Umbra::Hash::Entry*)((unsigned char*)newEntries + entryBytes))[-1].next = -1;

        m_numUsed = copied;
        m_buckets = newBuckets;
        m_entries = newEntries;
        m_numSlots = (int)size;
    }
    catch (Umbra::OutOfMemoryException)
    {
        // Q14: Keep the allocator and allocation header in separate locals as above.
        if (newBuckets)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& bucketHeader = newBuckets - 4;
            allocator.deallocate(bucketHeader);
        }
        if (newEntries)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& entryHeader = (int*)newEntries - 4;
            allocator.deallocate(entryHeader);
        }
        throw;
    }

    return true;
}
}   // namespace f4m_1428f25e0

// @f4 0x1428f28b0
// ?rehash@?$Hash@IH@Umbra@@AEAA_N_K@Z
namespace f4m_1428f28c0 {
namespace Umbra {
class Allocator;
}
class Umbra::Allocator {
public:
  virtual ~Allocator();
  virtual void *allocate(size_t, const char *) = 0;
  virtual void deallocate(void *) = 0;
};
namespace Umbra {
using ::Umbra::OutOfMemoryException;
template <class T> static T *allocateArray(Allocator *allocator, size_t count) {
  char *storage =
      static_cast<char *>(allocator->allocate(sizeof(T) * count + 16, 0));
  if (!storage)
    throw OutOfMemoryException();
  *reinterpret_cast<int *>(storage) = static_cast<int>(count);
  return reinterpret_cast<T *>(storage + 16);
}
template <class Key, class Value> class Hash {
  struct Entry {
    int next;
    Key key;
    Value value;
  };
  Allocator *m_allocator;
  int *m_hash;
  Entry *m_table;
  int m_firstFree;
  int m_size;
  template <class T> static void freeArray(Allocator *allocator, T *array) {
    char *base = reinterpret_cast<char *>(array) - 16;
    int count = *reinterpret_cast<int *>(base);
    for (int i = count; i > 0; --i)
      array[i - 1].~T();
    allocator->deallocate(base);
  }
  bool rehash(size_t);
};

// src: PC_PDB_2019 0x1428f28c0
template <> bool Hash<unsigned, int>::rehash(size_t newSize) {
  if (!newSize) {
    newSize = 2 * m_size;
    if (newSize < 4)
      newSize = 4;
  }
  Entry *table = 0;
  int *hash = 0;
  try {
    table = allocateArray<Entry>(m_allocator, newSize);
    hash = allocateArray<int>(m_allocator, newSize);
  } catch (OutOfMemoryException) {
    if (hash)
      freeArray(m_allocator, hash);
    if (table)
      freeArray(m_allocator, table);
    throw;
  }
  memset(table, 0, sizeof(Entry) * newSize);
  memset(hash, 0, sizeof(int) * newSize);
  for (int i = 0; i < static_cast<int>(newSize); ++i) {
    table[i].next = -1;
    hash[i] = -1;
  }
  int count = 0;
  if (m_size) {
    for (int i = 0; i < m_size; ++i) {
      for (int old = m_hash[i]; old != -1; old = m_table[old].next) {
        unsigned key = m_table[old].key;
        unsigned bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) &
                          (static_cast<unsigned>(newSize) - 1);
        table[count].key = m_table[old].key;
        table[count].value = m_table[old].value;
        table[count].next = hash[bucket];
        hash[bucket] = count++;
      }
    }
    if (m_hash)
      freeArray(m_allocator, m_hash);
    if (m_table)
      freeArray(m_allocator, m_table);
  }
  for (int i = count; i < static_cast<int>(newSize); ++i)
    table[i].next = i + 1;
  table[newSize - 1].next = -1;
  m_firstFree = count;
  m_hash = hash;
  m_table = table;
  m_size = static_cast<int>(newSize);
  return true;
}
} // namespace Umbra
}   // namespace f4m_1428f28c0

// @f4 0x1428f2b90
// ?release@?$Array@H@Umbra@@AEAAXXZ
namespace f4m_1428f2ba0 {
struct BlockAllocator {
    virtual bool Allocate(uint32_t, uint32_t) = 0;
    virtual bool Reallocate(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
    virtual void Deallocate(void* block) = 0;
};
struct BlockHolder {
    BlockAllocator* allocator;
    void* block;
    uint64_t field10;
    void Umbra_Array_release();
};
void BlockHolder::Umbra_Array_release() {
    if (block) allocator->Deallocate((char*)block - 0x10);
    memset(&block, 0, sizeof(void*) + sizeof(uint64_t));
}
}   // namespace f4m_1428f2ba0

// @f4 0x1428f2bc0
// ?release@?$Array@I@Umbra@@AEAAXXZ
namespace f4m_1428f2bd0 {
// The managed block carries a 0x10-byte header before the data pointer handed out to callers.
struct IReleaseFunctor {
    virtual void allocate() = 0;
    virtual void reallocate() = 0;
    virtual void release(char* block) = 0;   // vtable slot +0x10
};

struct OwnedBlock {
    IReleaseFunctor* functor;   // +0x00
    char* data;                 // +0x08
    void* tail;                 // +0x10
};

// Umbra_Array_release_2: release the owned block if present, then clear both bookkeeping fields.
void Umbra_Array_release_2(OwnedBlock* self)
{
    if (self->data) {
        self->functor->release(self->data - 0x10);
    }
    memset(static_cast<char*>(static_cast<void*>(self)) + 8, 0, 16);
}
}   // namespace f4m_1428f2bd0

// @f4 0x1428f2bf0
// ?release@?$Array@PEAH@Umbra@@AEAAXXZ
namespace f4m_1428f2c00 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c00(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c00

// @f4 0x1428f2c20
// ?release@?$Array@UEmptyTile@RuntimeTomeGenerator@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2c30 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c30(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c30

// @f4 0x1428f2c50
// ?release@?$Array@UExternalPortal@RuntimeTomeGenerator@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2c60 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c60(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c60

// @f4 0x1428f2c80
// ?release@?$Array@UGeneratorTile@RuntimeTomeGenerator@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2c90 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c90(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c90

// @f4 0x1428f2cb0
// ?release@?$Array@UHeapBlock@RuntimeStructBuilder@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2cc0 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cc0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2cc0

// @f4 0x1428f2ce0
// ?release@?$Array@UKDSplit@?$RuntimeSpatialSubdivision@VAllocator@Umbra@@@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2cf0 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cf0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2cf0

// @f4 0x1428f2d10
// ?release@?$Array@UNode@?$RuntimeSpatialSubdivision@VAllocator@Umbra@@@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2d20 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d20(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2d20

// @f4 0x1428f2d40
// ?release@?$Array@VDataPtr@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2d50 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d50(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2d50

// @f4 0x1428f2d70
// ?release@?$Array@VPortal@Umbra@@@Umbra@@AEAAXXZ
namespace f4m_1428f2d80 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d80(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2d80

// @f4 0x1428f2dc0
// ?reserveHeap@RuntimeStructBuilder@Umbra@@QEAA_N_K0@Z
namespace f4m_1428f2dd0 {
struct Allocator
{
    virtual ~Allocator();
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct Page
{
    uint8_t* base;
    uint8_t* cursor;
    uint32_t capacity;

    uint32_t Remaining() const
    {
        return capacity - static_cast<uint32_t>(cursor - base);
    }
};

struct Pages
{
    uint64_t allocationState;
    Page* data;
    uint32_t capacity;
    int32_t count;

    bool Umbra_Array_pushBack_3(const Page& page);
};

struct Arena
{
    Allocator* allocator;
    uint8_t arenaState[0x84];
    bool available;
    bool fixedCapacity;
    Pages pages;

    bool Umbra_RuntimeStructBuilder_reserveHeap(size_t required, size_t growth);
};

static inline uint8_t* AllocatePage(Allocator* allocator, size_t size)
{
    uint8_t* raw = static_cast<uint8_t*>(allocator->Allocate(size + 0x14, 0));
    if (!raw)
        return 0;
    uintptr_t alignedAddress = (reinterpret_cast<uintptr_t>(raw) + 0x13) & ~uintptr_t(0xf);
    uint8_t* aligned = reinterpret_cast<uint8_t*>(alignedAddress);
    reinterpret_cast<uint32_t*>(aligned)[-1] = static_cast<uint32_t>(aligned - raw);
    return aligned;
}

bool Arena::Umbra_RuntimeStructBuilder_reserveHeap(size_t required, size_t growth)
{
    if (!pages.count || pages.data[pages.count - 1].Remaining() < required)
    {
        if (fixedCapacity)
            return false;
        if (required <= growth)
            required += growth;

        Page page;
        page.base = AllocatePage(allocator, required);
        if (!page.base)
            return false;
        page.cursor = page.base;
        page.capacity = static_cast<uint32_t>(required);
        if (!pages.Umbra_Array_pushBack_3(page))
            return false;
    }

    available = true;
    return true;
}
}   // namespace f4m_1428f2dd0
