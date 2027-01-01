#include "f4_common.h"
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include <new>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <string.h>
#include "BSTArray.h"
#include "hkAabb16.h"
#include "BSTArray_inst.h"

// @f4 0x140255660
// NVFlex::CollisionGeometryCache::Add   collisiongeometrycache.cpp:51
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140255670 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};
static_assert(sizeof(hknpBodyId) == 4, "body handle");

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.value(), 0);
        return hash;
    }
};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template<class Entry> struct BSTScatterTableHeapAllocator {
    Entry* entries;
};
template<class K, class V, class Storage, class Hash, class Alloc, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::HashPolicy HashPolicy;
    struct NoOpPreviousValueFunctor {};

    template<class Functor> bool SetAt(Entry*, unsigned int, const Key&, const Value&, Functor&);

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry;
        bool ok = Find(key, entry);
        if (ok) value = entry->value;
        return ok;
    }
    bool Find(const Key& key, const Entry*& result) const {
        const unsigned int hash = HashPolicy::Hash(key);
        result = 0;
        if (allocator.entries) {
            const Entry* entry = &allocator.entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result != 0;
    }

    unsigned int unknown00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned int minimumSize;
    typename Traits::Allocator allocator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void Set(const Key& key, const Value& value, unsigned int hash) {
        NoOpPreviousValueFunctor ignore;
        while (!SetAt(allocator.entries, hash, key, value, ignore))
            Rehash();
    }
private:
    void Rehash();
};

union FlexCollisionGeometry
{
    uint8_t unknown000[0x10];
};

namespace NVFlex {

namespace timer {
class CPU;
}

template <class T>
class Timer
{
public:
    Timer(const char* name);
    ~Timer();

    const char* name;
    double enterTime;
    bool myTimerOff;
};

// src: PC_PDB_2019 0x14026ad90
class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int count, unsigned int itemSize);
    bool Reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo
{
    unsigned int ng;
    unsigned int ns;
    unsigned int g0;
    unsigned int s0;
    unsigned int idx;
    hknpBodyId bodyId;
    bool keepInCache;
    bool isStatic;
};

struct Quaternion { float x, y, z, w; };
struct Triangle;

}   // namespace NVFlex

// BSTArray_inst.h omits the iterators, indexing and SetSize needed here.
// Reuse the kit allocator and base, with the operations used by Add.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct ConstIterator
    {
        ConstIterator(const T* value) : element(value) {}

        const T* element;

        const T& operator*() const { return *element; }
        ConstIterator& operator++() { ++element; return *this; }
        bool operator!=(const ConstIterator& other) const { return element != other.element; }
    };

    unsigned int QSize() const { return size; }
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(Allocator::QBuffer()); }

    ConstIterator begin() const { return ConstIterator(QSize() == 0 ? 0 : QBuffer()); }
    ConstIterator end() const { return ConstIterator(QSize() == 0 ? 0 : QBuffer() + QSize()); }

    T& operator[](unsigned int index) { return QBuffer()[index]; }

    bool SetSize(unsigned int count);
    void Clear() { if (QBuffer()) size = 0; }
    // Q14: Model the inlined SetSize paths separately from the calls above.
    // The zero case clears the live range before committing the new count.
    bool Resize(unsigned int newSize)
    {
        if (newSize == 0)
        {
            if (QBuffer() != 0)
                size = 0;
        }
        else if (newSize != size)
        {
            if (newSize > Allocator::QAllocSize())
            {
                bool result = Allocator::QAllocSize() == 0
                    ? Allocator::Allocate(newSize, sizeof(T))
                    : Allocator::Reallocate(newSize, size, 0, 0, sizeof(T));
                if (!result)
                    return false;
            }
            if (newSize > size)
            {
                T* items = QBuffer();
                for (unsigned int i = size; i < newSize; ++i)
                    new (&items[i]) T;
            }
            else
            {
                T* items = QBuffer();
                for (unsigned int i = newSize; i < size; ++i)
                    items[i].~T();
            }
        }
        size = newSize;
        return true;
    }
};

namespace NVFlex {
typedef BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage> BodyEntry;
typedef BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BodyEntry>, 8> BodyTraits;

struct BodyMap {
    uint64_t unknown00;
    BSTScatterTableBase<BodyTraits> table;
};
static_assert(sizeof(BodyMap) == 0x30, "body map");
static_assert(sizeof(CollisionObjectInfo) == 0x1c, "collision record");

// Destruction helper for an occupied body-map entry.
void BSTScatterTableKernel_NoOpFunctor(hknpBodyId*, unsigned int*);

class CollisionGeometryCache {
public:
    void Add(const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd);
private:
    BSTArray<CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;
    BodyMap objectMap;
    unsigned char meshMaps[0xa8 - 0x48]; // meshMap and meshUsage are unused here.
    BSTArray<Triangle, PinnedArrayAllocator> triangleIndices;
    BSTArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
    BSTArray<int, PinnedArrayAllocator> shapeFlags;
    BSTArray<int, PinnedArrayAllocator> shapeOffsets;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMaxs;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapeRotations;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x140255670
void CollisionGeometryCache::Add(const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd)
{
    static_assert(sizeof(CollisionGeometryCache) == 0x1b8, "cache");
    static_assert(offsetof(CollisionGeometryCache, objectMap) == 0x18, "object map");
    static_assert(offsetof(CollisionGeometryCache, shapeGeometries) == 0xd8, "geometries");
    static_assert(offsetof(CollisionGeometryCache, shapeOffsets) == 0x108, "offsets");
    static_assert(offsetof(CollisionObjectInfo, keepInCache) == 0x18, "retention flag");

    // The two longer phase labels contain the original doubled "Add".
    Timer<timer::CPU> t("NVFlex::CollisionGeometryCache::Add");
    unsigned int numTrimmed = 0;

    {
        Timer<timer::CPU> t2("NVFlex::CollisionGeometryCache::AddAdd::Mark As Keep");
        for (hknpBodyId bodyId : bodiesToAdd)
        {
            unsigned int index;
            if (objectMap.table.GetAt(bodyId, index))
                objectInfoArray[index].keepInCache = true;
        }
    }

    unsigned int numGeometries = shapeGeometries.QSize();
    unsigned int numShapes = shapeFlags.QSize();
    unsigned int numObjects = objectInfoArray.QSize();

    {
        Timer<timer::CPU> t2("Add::Trim");
        // Q14: The explicit positive test preserves the initial count loads.
        while (numObjects > 0)
        {
            unsigned int i = numObjects - 1;
            const CollisionObjectInfo& tail = objectInfoArray[i];
            if (tail.keepInCache)
            {
                numGeometries = tail.g0 + tail.ng;
                numShapes = tail.s0 + tail.ns;
                objectInfoArray.SetSize(numObjects);
                shapeGeometries.SetSize(numGeometries);
                shapeFlags.SetSize(numShapes);
                shapeOffsets.SetSize(numShapes);
                shapeAabbMins.SetSize(numShapes);
                shapeAabbMaxs.SetSize(numShapes);
                shapePositions.SetSize(numShapes);
                shapeRotations.SetSize(numShapes);
                shapePrevPositions.SetSize(numShapes);
                shapePrevRotations.SetSize(numShapes);
                break;
            }
            ++numTrimmed;
            numObjects = i;
        }
        if (!numObjects)
        {
            numGeometries = 0;
            numShapes = 0;
            objectInfoArray.Clear();
            shapeGeometries.Clear();
            shapeFlags.Clear();
            shapeOffsets.Clear();
            shapeAabbMins.Clear();
            shapeAabbMaxs.Clear();
            shapePositions.Clear();
            shapeRotations.Clear();
            shapePrevPositions.Clear();
            shapePrevRotations.Clear();
        }
    }

    unsigned int numRemoved = 0;
    unsigned int geometryShift = 0;
    unsigned int shapeShift = 0;
    {
        Timer<timer::CPU> t2("Add::Compact");
        unsigned int compactIndex = 0;
        while (compactIndex < numObjects - numRemoved)
        {
            CollisionObjectInfo& first = objectInfoArray[compactIndex + numRemoved];
            if (!first.keepInCache)
            {
                // Trimming left a retained object at the end, so a gap always
                // precedes a nonempty run. Move that run as a single block.
                unsigned int gapIndex = compactIndex + numRemoved;
                unsigned int geometryBegin = first.g0 - geometryShift;
                unsigned int shapeBegin = first.s0 - shapeShift;
                unsigned int nextGeometry = 0;
                unsigned int nextShape = 0;
                unsigned int firstKeptIndex = gapIndex + 1;
                for (; firstKeptIndex < numObjects; ++firstKeptIndex) {
                    const CollisionObjectInfo& next = objectInfoArray[firstKeptIndex];
                    if (next.keepInCache == true) {
                        nextGeometry = next.g0;
                        nextShape = next.s0;
                        break;
                    }
                }
                // Q14: Keep these cumulative adjustments in this order for MSVC 2012.
                geometryShift = nextGeometry - geometryBegin;
                numRemoved = firstKeptIndex - compactIndex;
                shapeShift = nextShape - shapeBegin;
                unsigned int lastIndex = firstKeptIndex;
                for (; lastIndex < numObjects && objectInfoArray[lastIndex].keepInCache; ++lastIndex)
                {
                    objectInfoArray[lastIndex].keepInCache = false;
                    objectInfoArray[lastIndex].idx -= numRemoved;
                    unsigned int entryShapeCount = objectInfoArray[lastIndex].ns;
                    unsigned int entryShapeBegin = objectInfoArray[lastIndex].s0;
                    for (unsigned int shapeIndex = 0; shapeIndex < entryShapeCount; ++shapeIndex)
                        shapeOffsets[entryShapeBegin + shapeIndex] -= geometryShift;
                    objectInfoArray[lastIndex].g0 -= geometryShift;
                    objectInfoArray[lastIndex].s0 -= shapeShift;
                }
                unsigned int numMoved = lastIndex - firstKeptIndex;
                unsigned int geometryCount = objectInfoArray[lastIndex - 1].g0
                    - objectInfoArray[firstKeptIndex].g0 + objectInfoArray[lastIndex - 1].ng;
                unsigned int shapeCount = objectInfoArray[lastIndex - 1].s0
                    - objectInfoArray[firstKeptIndex].s0 + objectInfoArray[lastIndex - 1].ns;
                if (numMoved != 0)
                    memmove_s(&objectInfoArray[compactIndex], numMoved * sizeof(CollisionObjectInfo),
                              &objectInfoArray[firstKeptIndex], numMoved * sizeof(CollisionObjectInfo));
                if (geometryCount != 0)
                    memmove_s(&shapeGeometries[geometryBegin], geometryCount * sizeof(FlexCollisionGeometry),
                              &shapeGeometries[nextGeometry], geometryCount * sizeof(FlexCollisionGeometry));
                if (shapeCount != 0)
                {
                    memmove_s(&shapeFlags[shapeBegin], shapeCount * sizeof(int),
                              &shapeFlags[nextShape], shapeCount * sizeof(int));
                    memmove_s(&shapeOffsets[shapeBegin], shapeCount * sizeof(int),
                              &shapeOffsets[nextShape], shapeCount * sizeof(int));
                    memmove_s(&shapeAabbMins[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapeAabbMins[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapeAabbMaxs[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapeAabbMaxs[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapePositions[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapePositions[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapeRotations[shapeBegin], shapeCount * sizeof(Quaternion),
                              &shapeRotations[nextShape], shapeCount * sizeof(Quaternion));
                    memmove_s(&shapePrevPositions[shapeBegin], shapeCount * sizeof(NiPoint4),
                              &shapePrevPositions[nextShape], shapeCount * sizeof(NiPoint4));
                    memmove_s(&shapePrevRotations[shapeBegin], shapeCount * sizeof(Quaternion),
                              &shapePrevRotations[nextShape], shapeCount * sizeof(Quaternion));
                }
                compactIndex = lastIndex - numRemoved;
            }
            else
            {
                first.keepInCache = false;
                ++compactIndex;
            }
        }
    }

    if (numRemoved != 0)
    {
        // Q14: Subtract the object count last so its result supplies the zero test.
        numShapes -= shapeShift;
        numGeometries -= geometryShift;
        numObjects -= numRemoved;
        objectInfoArray.Resize(numObjects);
        shapeGeometries.Resize(numGeometries);
        shapeFlags.Resize(numShapes);
        shapeOffsets.Resize(numShapes);
        shapeAabbMins.Resize(numShapes);
        shapeAabbMaxs.Resize(numShapes);
        shapePositions.Resize(numShapes);
        shapeRotations.SetSize(numShapes);
        shapePrevPositions.Resize(numShapes);
        shapePrevRotations.SetSize(numShapes);
    }

    if (numRemoved != 0 || numTrimmed != 0)
    {
        Timer<timer::CPU> t2("NVFlex::CollisionGeometryCache::AddAdd::RebuildObjectMap");
        BSTScatterTableBase<BodyTraits>& table = objectMap.table;
        BodyEntry* entry = table.allocator.entries;
        if (entry) {
            unsigned int count = table.capacity;
            while (count) {
                --count;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor(&entry->key, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else table.capacity = 0;
        table.freeCount = table.capacity;
        table.lastFree = table.capacity;
        // Q14: The map takes its value by reference. A separate copy lets
        // the compiler keep the loop counter in a register across SetAt.
        for (unsigned int i = 0, index = 0; i < objectInfoArray.QSize(); index = ++i) {
            const hknpBodyId& key = objectInfoArray[i].bodyId;
            table.Set(key, index, BodyTraits::HashPolicy::Hash(key));
        }
    }
}
} // namespace NVFlex
}   // namespace f4m_140255670
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1402567e0
// NVFlex::CollisionGeometryCache::GetCollisionGeometries   collisiongeometrycache.cpp:239
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402567f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};
static_assert(sizeof(hknpBodyId) == 4, "body handle");

class hknpShape;

// src: PC_PDB_2019 0x1414dc300
struct hknpCollisionFlags : public hkFlags<void, int> {};
// src: PC_PDB_2019 0x14175a0d0
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {};
// src: PC_PDB_2019 0x1414b15c0
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> {};

// src: PC_PDB_2019 0x1414b8e70
class hknpBody {
public:
    enum Flags { kStatic = 1 };
    enum SpuFlagsEnum : unsigned char;
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_qualityId; // hknpBodyQualityId occupies one byte.
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned __int64 m_userData;
};
static_assert(offsetof(hknpBody, m_flags) == 0x40, "collision flags");
static_assert(offsetof(hknpBody, m_shape) == 0x48, "shape pointer");

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBSWorld {
public:
    void hknpBSWorld_markForRead() const; // Begin the read scope.
    void hknpBSWorld_unmarkForRead() const; // unmarkForRead
    void hknpBSWorld_unmarkForWrite() const; // unmarkForWrite

    const hknpBody& getBody(hknpBodyId id) const {
        struct ScopedRead {
            hknpThreadSafetyCheck& check;
            explicit ScopedRead(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
            ~ScopedRead() { check.releaseReadAccess(); }
        } lock(threadCheck);
        const hknpBody& result = bodies[static_cast<int>(id.value())];
        return result;
    }

    // Partial view of the world storage used by the inlined body lookup.
    unsigned char worldData[32];
    const hknpBody* bodies;
    unsigned char simulationData[1640];
    mutable hknpThreadSafetyCheck threadCheck;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class ScopedWorldAccess {
public:
    enum Mode { kRead, kWrite, kNone };

    explicit ScopedWorldAccess(const hknpBSWorld* inWorld) : world(inWorld), mode(kRead) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world->hknpBSWorld_markForRead();
        } else {
            world = 0;
            mode = kNone;
        }
    }

    ~ScopedWorldAccess() {
        if (world) {
            if (mode == kRead)
                world->hknpBSWorld_unmarkForRead();
            else
                world->hknpBSWorld_unmarkForWrite();
        }
    }
private:
    const hknpBSWorld* world;
    Mode mode;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.value(), 0);
        return hash;
    }
};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template<class Entry> struct BSTScatterTableHeapAllocator {
    Entry* entries;
};
template<class K, class V, class Storage, class Hash, class Alloc, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::HashPolicy HashPolicy;
    struct NoOpPreviousValueFunctor {};

    template<class Functor> bool SetAt(Entry*, unsigned int, const Key&, const Value&, Functor&);

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry;
        bool ok = Find(key, entry);
        if (ok) value = entry->value;
        return ok;
    }
    bool Find(const Key& key, const Entry*& result) const {
        const unsigned int hash = HashPolicy::Hash(key);
        result = 0;
        if (allocator.entries) {
            const Entry* entry = &allocator.entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result != 0;
    }

    unsigned int unknown00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned int minimumSize;
    typename Traits::Allocator allocator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void Set(const Key& key, const Value& value, unsigned int hash) {
        NoOpPreviousValueFunctor ignore;
        while (!SetAt(allocator.entries, hash, key, value, ignore))
            Rehash();
    }
private:
    void Rehash();
};

union FlexCollisionGeometry;
struct NiPoint3;
struct NiPoint4;

namespace NVFlex {
struct Quaternion;
struct Triangle;

namespace timer { class CPU; }
template<class T> class Timer {
public:
    explicit Timer(const char*);
    ~Timer();
private:
    const char* name;
    double start;
    bool profiling;
};

const hknpBSWorld* getHavokWorld();

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo {
    unsigned int ng;
    unsigned int ns;
    unsigned int g0;
    unsigned int s0;
    unsigned int idx;
    hknpBodyId bodyId;
    bool keepInCache;
    bool isStatic;
};
static_assert(__alignof(CollisionObjectInfo) == 4, "collision alignment");
static_assert(offsetof(CollisionObjectInfo, ng) == 0, "ng");
static_assert(offsetof(CollisionObjectInfo, ns) == 4, "ns");
static_assert(offsetof(CollisionObjectInfo, g0) == 8, "g0");
static_assert(offsetof(CollisionObjectInfo, s0) == 12, "s0");
static_assert(offsetof(CollisionObjectInfo, idx) == 16, "idx");
static_assert(offsetof(CollisionObjectInfo, bodyId) == 20, "bodyId");
static_assert(offsetof(CollisionObjectInfo, keepInCache) == 24, "keepInCache");
static_assert(offsetof(CollisionObjectInfo, isStatic) == 25, "isStatic");

typedef BSTScatterTableEntry<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage> BodyEntry;
typedef BSTScatterTableTraits<hknpBodyId, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BodyEntry>, 8> BodyTraits;

// src: PC_PDB_2019 0x14026ad90
class PinnedArrayAllocator {
public:
    void* pBuffer;
    unsigned int uiAllocSize;
};
static_assert(sizeof(PinnedArrayAllocator) == 16, "pinned buffer");
static_assert(offsetof(PinnedArrayAllocator, uiAllocSize) == 8, "capacity");
struct BodyMap {
    uint64_t unknown00;
    BSTScatterTableBase<BodyTraits> table;
};
static_assert(sizeof(BodyMap) == 0x30, "body map");
static_assert(sizeof(CollisionObjectInfo) == 0x1c, "collision record");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
static_assert(offsetof(hknpBody, m_timAngle) == 0x73, "angular motion");
static_assert(offsetof(hknpBody, m_maxTimDistance) == 0x74, "linear motion");
static_assert(offsetof(hknpBSWorld, threadCheck) == 0x690, "read check");
class CollisionGeometryCache {
public:
    void GetCollisionGeometry(const hknpShape&, float, const hkTransformf&, float, bool, CollisionObjectInfo&);
    void GetCollisionGeometries(float flexRadius, const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd);

private:
    BSTArray<CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;
    BodyMap objectMap;
    unsigned char meshMaps[0xa8 - 0x48]; // meshMap and meshUsage are unused here.
    BSTArray<Triangle, PinnedArrayAllocator> triangleIndices;
    BSTArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
    BSTArray<int, PinnedArrayAllocator> shapeFlags;
    BSTArray<int, PinnedArrayAllocator> shapeOffsets;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMaxs;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapeRotations;
    BSTArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
    BSTArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x1402567f0
void CollisionGeometryCache::GetCollisionGeometries(float flexRadius,
    const BSTArray<hknpBodyId, BSTArrayHeapAllocator>& bodiesToAdd)
{
    static_assert(sizeof(CollisionGeometryCache) == 0x1b8, "cache");
    static_assert(offsetof(CollisionGeometryCache, objectMap) == 0x18, "object map");
    static_assert(offsetof(CollisionGeometryCache, shapeGeometries) == 0xd8, "geometry");
    static_assert(offsetof(CollisionGeometryCache, shapeFlags) == 0xf0, "flags");
    static_assert(offsetof(CollisionGeometryCache, updateCounter) == 0x1b0, "update counter");
    Timer<timer::CPU> t("NVFlex::CollisionGeometryCache::GetCollisionGeometries");
    const hknpBSWorld* world = getHavokWorld();
    if (!world)
        return;

    for (ptrdiff_t i = 0, count = bodiesToAdd.size; i < count; ++i) {
        hknpBodyId current = static_cast<const hknpBodyId*>(bodiesToAdd.QBuffer())[i];
        // Q14: Keep the by-reference insertion key separate from the body lookup value.
        const hknpBodyId aBodyId = current;
        ScopedWorldAccess access(world);
        const hknpBody& body = world->getBody(current);

        unsigned int infoIdx;
        const bool found = objectMap.table.GetAt(current, infoIdx);
        bool cached;
        CollisionObjectInfo* object;

        bool skipProcess = false;
        if (found) {
            cached = true;
            object = static_cast<CollisionObjectInfo*>(objectInfoArray.QBuffer()) + infoIdx;
            const bool moved = body.m_timAngle > 0 || body.m_maxTimDistance > 0;
            skipProcess = object->isStatic || !moved;
        } else {
            cached = false;
            unsigned int position;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&objectInfoArray);
                position = objectInfoArray.AddUninitialized(allocator,
                    objectInfoArray.QAllocSize(), sizeof(CollisionObjectInfo));
            }
            const unsigned int keyIndex = position;
            // Begin the record lifetime in the uninitialized array slot.
            CollisionObjectInfo* slot = static_cast<CollisionObjectInfo*>(objectInfoArray.QBuffer()) + keyIndex;
            object = new (slot) CollisionObjectInfo;

            // Q14: The two field references and assignment order preserve the MSVC 2012 schedule.
            // The keepInCache reference writes a separate field never accessed through record.
            bool& keepInCache = object->keepInCache;
            {
                CollisionObjectInfo* __restrict record = object;
                unsigned int& geometryCount = record->ng;
                record->bodyId = current;
                record->idx = position;
                record->g0 = shapeGeometries.size;
                geometryCount = 0;
                record->s0 = shapeFlags.size;
                keepInCache = false;
                record->isStatic = body.m_flags.anyIsSet(hknpBody::kStatic) != 0;
            }

            const unsigned int hash = BodyTraits::HashPolicy::Hash(current);
            objectMap.table.Set(aBodyId, keyIndex, hash);
        }

        if (!skipProcess) {
            object->ns = 0;
            hkTransformf trans(body.m_transform);
            GetCollisionGeometry(*body.m_shape, flexRadius, trans, 1.0f, cached, *object);
        }
    }
}

} // namespace NVFlex
}   // namespace f4m_1402567f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
