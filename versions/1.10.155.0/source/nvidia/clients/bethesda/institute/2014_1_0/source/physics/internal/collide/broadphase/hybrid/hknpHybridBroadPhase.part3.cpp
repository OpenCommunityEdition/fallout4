#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkAabb16.h"

// @f4 0x14178a1c0
// hknpHybridBroadPhase::hknpHybridBroadPhase   hknphybridbroadphase.cpp:255
namespace f4m_14178a1d0 {
struct hkAabb16;
template<class Key,class Index,class Volume> class hknpHybridAabbTree {
    char treeStorage[88];
public:
    hknpHybridAabbTree(int maxObjectsPerLeaf);
    static void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    static void operator delete(void* tree,hk_size_t n) { hkMemoryRouter::getInstance().heap().blockFree(tree,int(n)); }
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer { unsigned m_collideWithLayerMask; hkBool m_isVolatile; };
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(unsigned char) const = 0;
};
class hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;
public:
    __forceinline hkBitField(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        int words = (numBits + 31) >> 5;
        m_words.setSize(words);
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }
};
class hknpHybridBroadPhase {
    typedef hknpHybridAabbTree<unsigned,unsigned,hkAabb16> Tree;
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned m_minDirtyBodiesBit, m_maxDirtyBodiesBit;
    void* m_taskContext;
public:
    virtual ~hknpHybridBroadPhase();
    hknpHybridBroadPhase(int maxNumBodies,const hknpBroadPhaseConfig* broadPhaseConfig);
};

// src: PC_PDB_2019 0x14178a1d0
hknpHybridBroadPhase::hknpHybridBroadPhase(int maxNumBodies, const hknpBroadPhaseConfig* broadPhaseConfig)
    : m_dirtyBodies(maxNumBodies), m_minDirtyBodiesBit(~0u), m_maxDirtyBodiesBit(0), m_taskContext(0) {
    m_broadPhaseConfig = broadPhaseConfig;
    m_numLayers = broadPhaseConfig->getNumLayers();
    for (unsigned char i=0; i<m_numLayers; ++i) {
        const hknpBroadPhaseConfig::Layer& layer = broadPhaseConfig->getLayer(i);
        m_trees[i] = new Tree(29);
        m_isTreeVolatile[i] = layer.m_isVolatile;
        m_isTreeDirty[i] = false;
    }
    for (unsigned char i=(unsigned char)m_numLayers; i<8; ++i) m_trees[i]=0;
    for (unsigned char i=0; i<m_numLayers; ++i) {
        const hknpBroadPhaseConfig::Layer& layerA = broadPhaseConfig->getLayer(i);
        for (unsigned char j=i; j<m_numLayers; ++j) {
            const hknpBroadPhaseConfig::Layer& layerB = broadPhaseConfig->getLayer(j);
            if ((layerA.m_collideWithLayerMask & (1u<<j)) || (layerB.m_collideWithLayerMask & (1u<<i))) {
                m_collideTreePairs.pushBack(i);
                m_collideTreePairs.pushBack(j);
            }
        }
    }
}
}   // namespace f4m_14178a1d0

// @f4 0x14178a500
// hknpHybridBroadPhase::~hknpHybridBroadPhase   hknphybridbroadphase.cpp:295
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14178a510 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A bit array.  src: modding community (Havok headers)
class hkBitField {
public:
    hkArray<unsigned int> m_words;    // +00
    int m_numBits;                    // +10
};
// A box with 16-bit integer corners.  src: modding community (Buffout 4 PDB); layout src: reasoned
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
// A bounding volume tree of one broad phase layer.  src: PC_PDB_2019 (class name)
template <class KEY, class VALUE, class AABB>
class hknpHybridAabbTree {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpHybridAabbTree)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpHybridAabbTree();
    unsigned char pad00[0x58];
};
// The scratch state of the broad phase tasks.  src: PC_PDB_2019 (class name)
class hknpHybridBroadPhaseTaskContext {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpHybridBroadPhaseTaskContext)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpHybridBroadPhaseTaskContext();
    unsigned char pad00[0x100];
};
class hknpBroadPhaseConfig : public hkReferencedObject {
};
// The base of broad phases.  src: modding community (Buffout 4 PDB)
class hknpBroadPhase {
public:
    virtual ~hknpBroadPhase() {}
};
// A broad phase made of one tree per layer.  src: PC_PDB_2019 0x14178a510 (class, field names and types)
class hknpHybridBroadPhase : public hknpBroadPhase {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpHybridBroadPhase();

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                     // +08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];        // +10
    hkBool m_isTreeVolatile[8];                                                  // +50
    hkBool m_isTreeDirty[8];                                                     // +58
    int m_numLayers;                                                             // +60
    hkArray<int> m_collideTreePairs;                                             // +68
    hkBitField m_dirtyBodies;                                                    // +78
    unsigned int m_minDirtyBodiesBit;                                            // +90
    unsigned int m_maxDirtyBodiesBit;                                            // +94
    hknpHybridBroadPhaseTaskContext* m_taskContext;                              // +98
};

// Frees the tree of each layer and the task state.  src: PC_PDB_2019 0x14178a510
hknpHybridBroadPhase::~hknpHybridBroadPhase()
{
    for (int i = 0; i < m_numLayers; i++) {
        delete m_trees[i];
    }
    delete m_taskContext;
}
}   // namespace f4m_14178a510
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14178a690
// hknpHybridBroadPhase::checkConsistency   hknphybridbroadphase.cpp:497
namespace f4m_14178a6a0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
struct hkAabb16 {
    unsigned short m_min[3], m_key, m_max[3], m_key1;
    unsigned getKey() const { return m_key | (unsigned(m_key1) << 16); }
};
template <class Key, class Index, class Volume> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Volume m_volume;
        Index m_leafData, m_parent;
        int m_totalNumberOfLeafs;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Volume m_aabbs[31];
    };
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeList;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    const Node *getRootNode() const {
        return m_rootNodeIdx == 0x7fffffff ? 0 : &m_nodes[m_rootNodeIdx];
    }
    static void collectLeaves(const Node *,const hknpHybridAabbTree *,hkArray<const Node *> &);
};
typedef hknpHybridAabbTree<unsigned,unsigned,hkAabb16> HybridTree;
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
class hknpHybridBroadPhase {
    virtual ~hknpHybridBroadPhase();
    const void *m_broadPhaseConfig;
    HybridTree *m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
  public:
    void checkConsistency();
};
// src: PC_PDB_2019 0x14178a6a0
void hknpHybridBroadPhase::checkConsistency() {
    hkMonitorStream::getInstance().timer("TtCheckBroadPhaseConsistency");
    hkArray<hknpBodyId> bodies[8];
    for (unsigned char layer = 0; layer < m_numLayers; ++layer) {
        hkArray<const HybridTree::Node *> leaves;
        HybridTree::collectLeaves(m_trees[layer]->getRootNode(),m_trees[layer],leaves);
        for (int i = 0; i < leaves.getSize(); ++i) {
            const HybridTree::LeafData &leafData = m_trees[layer]->m_leafDatas[leaves[i]->m_leafData];
            for (int j = 0; j < leafData.m_numAabbs; ++j) {
                hknpBodyId bid(leafData.m_aabbs[j].getKey());
                bodies[layer].pushBack(bid);
            }
        }
    }
    for (unsigned char layerA = 0; layerA < m_numLayers; ++layerA)
        for (unsigned char layerB = layerA + 1; layerB < m_numLayers; ++layerB) {
            // The pairwise consistency checks compile out in this build.
        }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_14178a6a0

// @f4 0x14178a9e0
// hknpHybridBroadPhase::addBodies   hknphybridbroadphase.cpp:308
namespace f4m_14178a9f0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
  explicit hknpBodyId(unsigned v) : m_value(v) {}
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
struct Tree;
class BroadPhaseConfig {
public:
    virtual ~BroadPhaseConfig();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void getLayers(const hknpBodyId*, int, hknpBody*, unsigned char*);
};
extern void hknpHybridBroadPhaseUtils_addBody(Tree*, hknpBodyId, hknpBody*);
extern void hknpHybridBroadPhaseUtils_addBodyBatch(Tree*, unsigned char, const hknpBodyId*, int, hknpBody*);
class hknpHybridBroadPhase {
    BroadPhaseConfig* m_broadPhaseConfig;
    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
public:
    virtual void addBodies(const hknpBodyId* ids, int numBodies, hknpBody* bodies);
};
// src: PC_PDB_2019 0x14178a9f0
void hknpHybridBroadPhase::addBodies(const hknpBodyId* ids, int numBodies, hknpBody* bodies) {
    hkLocalArray<unsigned char> layerIds(numBodies);
    layerIds.setSize(numBodies);
    m_broadPhaseConfig->getLayers(ids, numBodies, bodies, layerIds.begin());
    if (numBodies == 1) {
        unsigned char treeIdx = layerIds[0];
        hknpBody& body = bodies[ids[0].m_value];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIdx) << 29);
        hknpHybridBroadPhaseUtils_addBody(m_trees[treeIdx], ids[0], bodies);
        m_isTreeDirty[treeIdx] = true;
    } else {
        hkLocalArray<hknpBodyId> bodyIds(numBodies);
        for (unsigned char layer = 0; layer < m_numLayers; ++layer) {
            for (int i = 0; i < numBodies; ++i)
                if (layerIds[i] == layer) bodyIds.pushBackUnchecked(ids[i]);
            if (bodyIds.getSize()) {
                hknpHybridBroadPhaseUtils_addBodyBatch(m_trees[layer], layer, bodyIds.begin(), bodyIds.getSize(), bodies);
                m_isTreeDirty[layer] = true;
                bodyIds.clear();
            }
        }
    }
}
}   // namespace f4m_14178a9f0

// @f4 0x14178d170
// hknpHybridBroadPhase::queryPoint   hknphybridbroadphase.cpp:751
namespace f4m_14178d180 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const char DAT_142c86dc0[]; // TtQueryPoint
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
        bool (*isLayerEnabled)(const hknpCollisionFilter *, int, hkUint8);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};

extern const hkVector4f DAT_143828470, DAT_142c5b760;
class hknpWorld {
  public:
    char m_worldState[0x200];
    void *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    void *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const void *m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = DAT_142c5b760;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector {
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
struct hknpShapeQueryInterface {
    static __forceinline void queryPoint(hknpCollisionQueryContext *context, const hknpPointQuery &query,
                                         const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData,
                                         const hknpShapeQueryInfo &targetShapeInfo,
                                         hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer(DAT_142c86dc0);
        hknpShapeQueryInfo info(targetShapeInfo);
        info.m_shapeConvexRadius = targetShape->m_convexRadius;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              hkSimdFloat32::fromFloat(query.m_maxDistance));
        targetShape->vtable->queryPoint(targetShape, context, query, targetShapeFilterData, info, collector);
        monitor.timer(DAT_142c630d0);
    }
};
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    PointQueryVisitor(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                      const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector)
        : m_queryTriangle(0.0f), m_targetTriangle(0.0f), m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()), m_query(&query), m_bodies(bodies),
          m_collector(collector), m_intSpaceUtil(&intSpaceUtil) {
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
    }
    void setMaxDistance(hkSimdFloat32Parameter distance) { m_maxDistSquared.setMul(distance, distance); }
    __forceinline hkSimdFloat32 distanceToNode(const hkAabb &box, const hkVector4f &point,
                                               const hkVector4f &radius) const {
        hkVector4f lo, hi, closest;
        lo.setSub(box.m_min, radius);
        hi.setAdd(box.m_max, radius);
        closest.setMin(hi, point);
        closest.setMax(lo, closest);
        hkVector4f delta;
        delta.setSub(closest, point);
        hkVector4f squared;
        squared.setMul(delta, delta);
        const hkSimdFloat32 x = squared.getComponent<0>();
        const hkSimdFloat32 y = squared.getComponent<1>();
        const hkSimdFloat32 z = squared.getComponent<2>();
        return x + y + z;
    }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point);
};
__forceinline void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        hkVector4f squared;
        squared.setMul(closest, closest);
        if (!squared.horizontalAdd<3>().isLessEqual(m_maxDistSquared))
            continue;
        const hknpBody &body = m_bodies[(unsigned(packed.m_key1) << 16) | packed.m_key];
        if (m_query->m_filter &&
            !m_query->m_filter->vtable->isCollisionEnabled(m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape, targetShapeFilterData);
        hknpShapeQueryInterface::queryPoint(&m_queryContext, *m_query, targetShape, targetShapeFilterData,
                                            targetShapeInfo, m_collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}

__forceinline void PointQueryVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point) {
    const hkVector4f radius = DAT_143828470;
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int *children = node.m_children;
            const int left = children[0];
            const hkArray<BroadPhaseTree::Node> &nodes = tree->m_nodeManager.m_nodes;
            const BroadPhaseTree::Node &leftNode = nodes[left];
            const BroadPhaseTree::Node &rightNode = nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = distanceToNode(leftBox, point, radius);
            const hkSimdFloat32 rightDist = distanceToNode(rightBox, point, radius);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}


class hknpHybridBroadPhaseUtils {
  public:
    static __forceinline void queryPoint(const BroadPhaseTree *, unsigned, const hknpPointQuery &, const hknpBody *,
                           const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};
__forceinline void hknpHybridBroadPhaseUtils::queryPoint(const BroadPhaseTree *tree, unsigned rootIdx,
                                           const hknpPointQuery &query, const hknpBody *bodies,
                                           const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                           hknpCollisionQueryCollector *collector) {
    hkSimdFloat32 maxDistance;
    maxDistance.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    PointQueryVisitor visitor(query, bodies, world, intSpaceUtil, collector);
    visitor.setMaxDistance(maxDistance);
    visitor.traverse(tree, rootIdx, intSpaceUtil, query.m_point);
}

class hknpHybridBroadPhase {
    const void *m_broadPhaseConfig;
    BroadPhaseTree *m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
  public:
    virtual void queryPoint(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                            const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) const;
};

// src: PC_PDB_2019 0x14178d180
void hknpHybridBroadPhase::queryPoint(const hknpPointQuery &query, const hknpBody *bodies,
                                     const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                     hknpCollisionQueryCollector *collector) const {
    for (hkUint8 layer = 0; layer < m_numLayers; ++layer) {
        if (query.m_filter && !query.m_filter->vtable->isLayerEnabled(query.m_filter, 4, layer))
            continue;
        const BroadPhaseTree *tree = m_trees[layer];
        hknpHybridBroadPhaseUtils::queryPoint(tree, tree->m_rootNodeIdx, query, bodies, world, intSpaceUtil, collector);
    }
}
}   // namespace f4m_14178d180

// @f4 0x14178e370
// hknpHybridBroadPhase::updateDirtyBodies   hknphybridbroadphase.cpp:396
namespace f4m_14178e380 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream's thread-local slot

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hkAabb16
{
    hkUint16 m_min[3], m_key;
    hkUint16 m_max[3], m_key1;
};

class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

class hkBitField
{
public:
    void assignAll(int value)
    {
        const int fill = value ? -1 : 0;
        hkString::memSet4(m_words.begin(), fill, m_words.getSize());
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    void updateDirtyBodies(hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    void* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// `anonymous namespace'::hknpHybridBroadPhaseInternals::assignBodiesToTrees
void hknpHybridBroadPhaseInternals_assignBodiesToTrees(hknpHybridBroadPhase* broadPhase, hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);

namespace {

template<int Capacity>
struct DirtyBodyDispatcher
{
    DirtyBodyDispatcher(hknpHybridBroadPhase* broadPhase, hknpBody* bodies)
        : m_broadPhase(broadPhase), m_bodies(bodies)
    {
    }

    ~DirtyBodyDispatcher()
    {
        if (m_bodyIds.getSize())
        {
            hknpHybridBroadPhaseInternals_assignBodiesToTrees(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
        }
    }

    void onBitSet(int index)
    {
        if (m_bodies[index].m_broadPhaseId + 1u != 0)
        {
            hknpBodyId id;
            id.m_value = index;
            m_bodyIds.pushBackUnchecked(id);
            if (m_bodyIds.getSize() == Capacity)
            {
                hknpHybridBroadPhaseInternals_assignBodiesToTrees(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
                m_bodyIds.clear();
            }
        }
    }

    hknpHybridBroadPhase* m_broadPhase;
    hknpBody* m_bodies;
    hkInplaceArray<hknpBodyId, Capacity> m_bodyIds;
    hkUint8 m_layerIndices[Capacity];
};

struct hkBitFieldEx
{
    template<class Collector>
    static __forceinline void forEach(const hkBitField& bitField, int firstBit, int lastBit, Collector& collector)
    {
        firstBit = hkMath::max2(firstBit, 0);
        lastBit = hkMath::min2(lastBit, bitField.m_numBits - 1);
        if (lastBit < firstBit)
            return;
        const int firstWordIndex = firstBit >> 5;
        const int lastWordIndex = lastBit >> 5;
        const int numWords = lastWordIndex - firstWordIndex + 1;
        const hkUint32* word = bitField.m_words.begin() + firstWordIndex;
        for (int i = 0; i < numWords; ++i, ++word)
        {
            hkUint32 mask = ~0u;
            while (*word & mask)
            {
                int bitIndex = hkMath::countTrailingZeros(*word & mask);
                mask &= (~0u << bitIndex) << 1;
                bitIndex += (firstWordIndex + i) << 5;
                collector.onBitSet(bitIndex);
            }
        }
    }
};

}

// src: PC_PDB_2019 0x14178e380
void hknpHybridBroadPhase::updateDirtyBodies(hknpBody* bodies)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtUpdateDirtyBodies";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    {
        DirtyBodyDispatcher<256> dispatcher(this, bodies);
        hkBitFieldEx::forEach(m_dirtyBodies, m_minDirtyBodiesBit, m_maxDirtyBodiesBit, dispatcher);
    }

    m_dirtyBodies.assignAll(0);
    m_minDirtyBodiesBit = 0xffffffff;
    m_maxDirtyBodiesBit = 0;

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_14178e380

// @f4 0x1417904b0
// hknpHybridBroadPhaseUtils::build   hknphybridbroadphaseutils.cxx:555
namespace f4m_1417904c0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
template <class T, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    Volume m_volume;
    Index m_leafData;
    int m_sibling, m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Volume m_aabbs[31];
  };
  hkArray<Node> m_nodes;
  hkArray<Index> m_freeList;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
  void build(Volume *, T *, int);
  static void collectLeaves(Index, const hknpHybridAabbTree *,
                            hkArray<Index> &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
class hknpHybridBroadPhaseUtils {
public:
  static void build(Tree *, hknpBody *, hknpBodyId *, int);
};

// src: PC_PDB_2019 0x1417904c0
void hknpHybridBroadPhaseUtils::build(Tree *tree, hknpBody *bodies,
                                      hknpBodyId *ids, int numObjects) {
  hkAabb16 *volumes = hkAllocateStack<hkAabb16>(numObjects);
  for (int i = 0; i < numObjects; ++i)
    volumes[i] = bodies[ids[i].m_value].getAabb();
  tree->build(volumes, reinterpret_cast<unsigned *>(ids), numObjects);
  hkDeallocateStack(volumes, numObjects);
  hkLocalArray<unsigned> leafIdx(numObjects);
  Tree::collectLeaves(tree->m_rootNodeIdx, tree, leafIdx);
  for (int iLeaf = 0; iLeaf < leafIdx.getSize(); ++iLeaf) {
    const unsigned dataIndex = tree->m_nodes[leafIdx[iLeaf]].m_leafData;
    for (int ib = 0; ib < tree->m_leafDatas[dataIndex].m_numAabbs; ++ib) {
      const hkUlong bIdx = tree->m_leafDatas[dataIndex].m_aabbs[ib].getKey();
      hknpBody &body = bodies[bIdx];
      body.m_broadPhaseId = (body.m_broadPhaseId & 0xe0000000) | leafIdx[iLeaf];
    }
  }
}
}   // namespace f4m_1417904c0

// @f4 0x141790970
// hknpHybridBroadPhaseUtils::addBodyBatch   hknphybridbroadphaseutils.cxx:937
namespace f4m_141790980 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    hkUint16 m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};
template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Bounds m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        };
        struct NodeLeafType {
            Index m_leafArrayIdx;
            unsigned m_leafFlg;
        };
        union {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    Node *getRootNodeNonZero() { return &m_nodeManager.m_nodes[m_rootNodeIdx]; }
    static unsigned queryClosestLeaf(const Node *, const hknpHybridAabbTree *, unsigned *const, unsigned);
    int fixupVolume(Node *);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

  public:
    T *begin() { return m_data; }
    T &operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
    ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
    unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &, const T &) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less> inline void quickSort(T *data, int size, Less less) {
    if (size > 1)
        quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) { quickSort(data, size, less<T>()); }
} // namespace hkAlgorithm
static inline void getCenter(const hkAabb16 &box, unsigned *center) {
    for (int axis = 0; axis < 3; ++axis)
        center[axis] = (box.m_min[axis] >> 1) + (box.m_max[axis] >> 1);
}
class hknpHybridBroadPhaseUtils {
    static void insertToLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *, unsigned);

  public:
    static void addBody(BroadPhaseTree *, hknpBodyId, hknpBody *);
    static void addBodyBatch(BroadPhaseTree *, unsigned char, const hknpBodyId *, int, hknpBody *);
};

// src: PC_PDB_2019 0x141790980
void hknpHybridBroadPhaseUtils::addBodyBatch(BroadPhaseTree *tree, unsigned char treeIndex, const hknpBodyId *idx,
                                             int numIdx, hknpBody *bodies) {
    if (tree->m_rootNodeIdx == 0x7fffffff) {
        hknpBody &body = bodies[idx[numIdx - 1].value()];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
        addBody(tree, idx[numIdx - 1], bodies);
        if (!--numIdx)
            return;
    }
    tree->m_numObjects += numIdx;
    {
        hkLocalBuffer<unsigned> closestNodesIdx(numIdx);
        hkLocalBuffer<TreeSortData> sortDatas(numIdx);
        for (int i = 0; i < numIdx; ++i) {
            hknpBody &body = bodies[idx[i].value()];
            unsigned center[3];
            getCenter(body.m_aabb, center);
            body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
            closestNodesIdx[i] = BroadPhaseTree::queryClosestLeaf(tree->getRootNodeNonZero(), tree, center, ~0u);
        }
        for (int i = 0; i < numIdx; ++i) {
            sortDatas[i].m_key = closestNodesIdx[i];
            sortDatas[i].m_userData = i;
        }
        hkAlgorithm::quickSort(sortDatas.begin(), numIdx);
        unsigned currentLeafIdx = ~0u;
        int iStart = -1;
        for (int i = 0; i < numIdx; ++i) {
            const int iBody = sortDatas[i].m_userData;
            if (closestNodesIdx[iBody] != currentLeafIdx) {
                if (currentLeafIdx != ~0u) {
                    int size = i - iStart;
                    hkLocalBuffer<hknpBodyId> ids(size);
                    for (int iIdx = 0; iIdx < size; ++iIdx)
                        ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
                    insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
                }
                iStart = i;
                currentLeafIdx = closestNodesIdx[iBody];
            }
        }
        int size = numIdx - iStart;
        hkLocalBuffer<hknpBodyId> ids(size);
        for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
        insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
    }
    tree->fixupVolume(tree->getRootNodeNonZero());
}
}   // namespace f4m_141790980

// @f4 0x141790e90
// hknpHybridBroadPhaseUtils::removeBodyBatch   hknphybridbroadphaseutils.cxx:1024
namespace f4m_141790ea0 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hkAabb16;
template <class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
  unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
} // namespace hkAlgorithm
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *,
                             unsigned);

public:
  static void removeBodyBatch(BroadPhaseTree *, const hknpBodyId *, int,
                              hknpBody *);
};

// src: PC_PDB_2019 0x141790ea0
void hknpHybridBroadPhaseUtils::removeBodyBatch(BroadPhaseTree *tree,
                                                const hknpBodyId *idx,
                                                int numIdx, hknpBody *bodies) {
  if (!numIdx)
    return;
  int numSortData = 0;
  hkLocalBuffer<TreeSortData> sortDatas(numIdx);
  for (int i = 0; i < numIdx; ++i) {
    unsigned broadPhaseId = bodies[idx[i].value()].m_broadPhaseId;
    if (broadPhaseId != ~0u) {
      sortDatas[numSortData].m_key = broadPhaseId & 0x1fffffff;
      sortDatas[numSortData++].m_userData = i;
    }
  }
  if (numSortData) {
    hkAlgorithm::quickSort(sortDatas.begin(), numSortData);
    unsigned currentLeafidx = ~0u;
    int iStart = -1;
    for (int i = 0; i < numSortData; ++i) {
      if (sortDatas[i].m_key != currentLeafidx) {
        if (currentLeafidx != ~0u) {
          int size = i - iStart;
          hkLocalBuffer<hknpBodyId> ids(size);
          for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
          removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
        }
        currentLeafidx = sortDatas[i].m_key;
        iStart = i;
      }
    }
    int size = numSortData - iStart;
    hkLocalBuffer<hknpBodyId> ids(size);
    for (int iIdx = 0; iIdx < size; ++iIdx)
      ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
    removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
  }
}
}   // namespace f4m_141790ea0

// @f4 0x1417930f0
// hknpHybridBroadPhaseUtils::buildInternal   hknphybridbroadphaseutils.cxx:1189
namespace f4m_141793100 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};

template<class Key, class Index, class Volume> class hknpHybridAabbTree {
  public:
    struct Node {
        __declspec(align(16)) Volume m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        } m_nodeData;
        int m_totalNumberOfLeafs;

        __forceinline void setChild(int side, Index index) {
            m_nodeData.m_childIdx[side] = index;
        }
    };
    struct LeafData;
    class NodeManager {
      public:
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
        Node *newNode(Index &newNodeIdx);
        __forceinline Node &getNode(int index) { return m_nodes[index]; }
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;

struct ObjectSet {
    __declspec(align(16)) hkAabb16 centerSpace;
    int startIdx, numObjects;
    unsigned nodeIdx;
};

class hknpHybridBroadPhaseUtils {
  public:
    static void buildLeaf(Tree *, unsigned, hknpBody *, hknpBodyId *, int);
    static void buildInternal(Tree *, unsigned, hkAabb16 &, hknpBody *, hknpBodyId *, int);
};

struct CenterBounds {
    unsigned max[3], min[3];

    __forceinline CenterBounds() {
        max[0] = max[1] = max[2] = 0;
        min[0] = min[1] = min[2] = ~0u;
    }

    __forceinline void includePoint(const unsigned (&center)[3]) {
        max[0] = hkMath::max2(max[0], center[0]);
        max[1] = hkMath::max2(max[1], center[1]);
        max[2] = hkMath::max2(max[2], center[2]);
        min[0] = hkMath::min2(min[0], center[0]);
        min[1] = hkMath::min2(min[1], center[1]);
        min[2] = hkMath::min2(min[2], center[2]);
    }

    __forceinline void setToAabb16(hkAabb16 &bounds) const {
        bounds.m_max[0] = static_cast<unsigned short>(max[0] >> 1);
        bounds.m_max[1] = static_cast<unsigned short>(max[1] >> 1);
        bounds.m_max[2] = static_cast<unsigned short>(max[2] >> 1);
        bounds.m_min[0] = static_cast<unsigned short>(min[0] >> 1);
        bounds.m_min[1] = static_cast<unsigned short>(min[1] >> 1);
        bounds.m_min[2] = static_cast<unsigned short>(min[2] >> 1);
    }
};

static __forceinline void getCenter2(const hkAabb16 &box, unsigned (&center)[3]) {
    center[0] = box.m_min[0] + box.m_max[0];
    center[1] = box.m_min[1] + box.m_max[1];
    center[2] = box.m_min[2] + box.m_max[2];
}

static __forceinline void splitInto2(hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *tree, const hkAabb16 &centerSpace,
                hknpBody *bodies, hknpBodyId *ids, int leafStartIdx, int numLeaves, hkAabb16 &leftCSpace,
                hkAabb16 &rightCSpace, int &numChildrenLeft, int &numChildrenRight) {
    CenterBounds left, right;
    unsigned extentV[3];
    extentV[0] = centerSpace.m_max[0] - centerSpace.m_min[0];
    extentV[1] = centerSpace.m_max[1] - centerSpace.m_min[1];
    extentV[2] = centerSpace.m_max[2] - centerSpace.m_min[2];
    int majorAxis = extentV[0] < extentV[1] ? 1 : 0;
    if (extentV[majorAxis] < extentV[2])
        majorAxis = 2;
    unsigned center2 = centerSpace.m_min[majorAxis] + centerSpace.m_max[majorAxis];
    int l;
    if (extentV[majorAxis] > 1) {
        l = leafStartIdx;
        int r = leafStartIdx + numLeaves - 1;
        do {
            unsigned centerL[3], centerR[3];
            while (l < r) {
                getCenter2(bodies[static_cast<int>(ids[l].m_value)].m_aabb, centerL);
                if (centerL[majorAxis] > center2)
                    break;
                ++l;
                left.includePoint(centerL);
            }
            while (r > l) {
                getCenter2(bodies[static_cast<int>(ids[r].m_value)].m_aabb, centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                --r;
                right.includePoint(centerR);
            }
            if (l >= r)
                break;
            hkMath::swap(ids[l], ids[r]);
            left.includePoint(centerR);
            right.includePoint(centerL);
            ++l;
            --r;
        } while (l <= r);
        left.setToAabb16(leftCSpace);
        right.setToAabb16(rightCSpace);
    } else {
        leftCSpace = centerSpace;
        rightCSpace = centerSpace;
        l = leafStartIdx + (numLeaves >> 1);
    }
    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

// src: PC_PDB_2019 0x141793100
void hknpHybridBroadPhaseUtils::buildInternal(Tree *tree, unsigned rootIdx, hkAabb16 &rootSpace,
                                              hknpBody *bodies, hknpBodyId *ids, int numObjects) {
    hkInplaceArrayAligned16<ObjectSet, 64, hkContainerTempAllocator> leafStack;
    {
        hkInplaceArrayAligned16<ObjectSet, 64, hkContainerTempAllocator> stack;
        ObjectSet *root = stack.expandByUnchecked(1);
        const __m128 bounds = _mm_load_ps(reinterpret_cast<const float *>(rootSpace.m_min));
        _mm_store_si128(reinterpret_cast<__m128i *>(&root->centerSpace), _mm_castps_si128(bounds));
        root->startIdx = 0;
        root->numObjects = numObjects;
        root->nodeIdx = rootIdx;

        do {
            ObjectSet os = stack.back();
            stack.popBack();
            if (os.numObjects < tree->m_numObjPerLeaf) {
                leafStack.pushBack(os);
                continue;
            }

            ObjectSet childOs[2];
            __declspec(align(16)) hkAabb16 childCSpace[2];
            int numChildren[2];
            splitInto2(tree, os.centerSpace, bodies, ids, os.startIdx, os.numObjects,
                       childCSpace[0], childCSpace[1], numChildren[0], numChildren[1]);

            unsigned leftIdx, rightIdx;
            tree->m_nodeManager.newNode(leftIdx);
            childOs[0].nodeIdx = leftIdx;
            childOs[0].numObjects = numChildren[0];
            tree->m_nodeManager.getNode(os.nodeIdx).setChild(0, childOs[0].nodeIdx);
            childOs[0].centerSpace = childCSpace[0];
            childOs[0].startIdx = os.startIdx;
            tree->m_nodeManager.newNode(rightIdx);
            childOs[1].centerSpace = childCSpace[1];
            childOs[1].startIdx = os.startIdx + numChildren[0];
            childOs[1].nodeIdx = rightIdx;
            tree->m_nodeManager.getNode(os.nodeIdx).setChild(1, childOs[1].nodeIdx);
            childOs[1].numObjects = numChildren[1];
            if (childOs[1].numObjects < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[1]);
            else
                stack.pushBack(childOs[1]);
            if (childOs[0].numObjects < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[0]);
            else
                stack.pushBack(childOs[0]);
        } while (!stack.isEmpty());
    }
    for (int istack = 0; istack < leafStack.getSize(); ++istack) {
        const ObjectSet &os = leafStack[istack];
        buildLeaf(tree, os.nodeIdx, bodies, ids + os.startIdx, os.numObjects);
    }
}
}   // namespace f4m_141793100

// @f4 0x141794c30
// hknpHybridBroadPhaseUtils::cleanupLeaf   hknphybridbroadphaseutils.cxx:783
namespace f4m_141794c40 {
// Quantized 16-bit AABB.  // src: PDB 1.10.155
struct __declspec(align(16)) hkAabb16
{
	union
	{
		struct
		{
			hkUint16 m_min[3];
			hkUint16 m_key;
			hkUint16 m_max[3];
			hkUint16 m_key1;
		};
		__m128i m_quad;
	};

	void setEmpty()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
		m_key = 0;
		m_key1 = 0;
	}
};

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
	enum { INVALID_IDX = 0x7fffffff };

	struct Node
	{
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};

		AabbType m_volume;
		union
		{
			NodeDataType m_nodeData;
			NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;

		bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
		unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
		void setChild(int i, unsigned int idx) { m_nodeData.m_childIdx[i] = idx; }
	};

	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		AabbType m_aabbs[31];
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

		void removeAt(unsigned int idx);
	};

	Node* getNode(int idx) { return &m_nodeManager.m_nodes[idx]; }
	Node* getRootNode() { return m_rootNodeIdx == INVALID_IDX ? 0 : getNode(m_rootNodeIdx); }
	Node* getChild(const Node* node, int i) { return getNode(node->getChildIdx(i)); }

	void deallocateLeafDataIdx(unsigned int idx)
	{
		m_freeLeafDataIdx.pushBack(idx);
		m_numLeaves--;
	}

	NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
	typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
	static void cleanupLeaf(Tree* tree, unsigned int leafIndex);
};

// Removes a leaf from the hybrid tree: frees its leaf data, then collapses its parent into the remaining child.
// src: PC_PDB_2019 0x141794c40
void hknpHybridBroadPhaseUtils::cleanupLeaf(Tree* tree, unsigned int leafIndex)
{
	Tree::Node* targetNode = tree->getNode(leafIndex);
	Tree::LeafData* leafData = &tree->m_leafDatas[targetNode->m_leafData.m_leafArrayIdx];

	hkAabb16 removeAabb = targetNode->m_volume;
	unsigned int centerX = (removeAabb.m_max[0] >> 1) + (removeAabb.m_min[0] >> 1);
	unsigned int centerY = (removeAabb.m_max[1] >> 1) + (removeAabb.m_min[1] >> 1);
	unsigned int centerZ = (removeAabb.m_max[2] >> 1) + (removeAabb.m_min[2] >> 1);

	// Walk down to the leaf, recording the path.
	hkInplaceArray<Tree::Node*, 32> traversalStack;
	Tree::Node* traverseNode = tree->getRootNode();
	traversalStack.pushBack(traverseNode);
	Tree::Node* previousNode = 0;
	while (traverseNode != targetNode)
	{
		if (traverseNode->isLeaf())
		{
			traversalStack.popBack();
		}
		else
		{
			Tree::Node* child0 = tree->getChild(traverseNode, 0);
			Tree::Node* child1 = tree->getChild(traverseNode, 1);
			if (previousNode != child0 && previousNode != child1)
			{
				if (child1 && centerX >= child1->m_volume.m_min[0] && centerY >= child1->m_volume.m_min[1] &&
					centerZ >= child1->m_volume.m_min[2])
				{
					traversalStack.pushBack(child1);
				}
				if (child0 && centerX <= child0->m_volume.m_max[0] && centerY <= child0->m_volume.m_max[1] &&
					centerZ <= child0->m_volume.m_max[2])
				{
					traversalStack.pushBack(child0);
				}
			}
			if (traverseNode == traversalStack.back())
			{
				traversalStack.popBack();
			}
		}
		previousNode = traverseNode;
		traverseNode = traversalStack.back();
	}

	leafData->m_numAabbs = 0;
	tree->deallocateLeafDataIdx(targetNode->m_leafData.m_leafArrayIdx);

	// Find the leaf's parent and grandparent on the path.
	Tree::Node* leafParent = traverseNode;
	int i = 2;
	for (; i < 4; i++)
	{
		if (traversalStack.getSize() < i)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - i];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == traverseNode || tree->getChild(candidate, 1) == traverseNode))
		{
			leafParent = candidate;
			break;
		}
	}
	Tree::Node* leafGrandParent = leafParent;
	for (; i < 6; i++)
	{
		if (traversalStack.getSize() < i)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - i];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == leafParent || tree->getChild(candidate, 1) == leafParent))
		{
			leafGrandParent = candidate;
			break;
		}
	}

	if (traverseNode == tree->getRootNode())
	{
		tree->getNode(leafIndex)->m_volume.setEmpty();
		tree->m_nodeManager.removeAt(leafIndex);
		tree->m_rootNodeIdx = Tree::INVALID_IDX;
	}
	else
	{
		unsigned int remainingChildIndex = leafParent->getChildIdx(0);
		if (remainingChildIndex == leafIndex)
		{
			remainingChildIndex = leafParent->getChildIdx(1);
		}
		if (leafGrandParent == leafParent)
		{
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(tree->m_rootNodeIdx)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(tree->m_rootNodeIdx);
			tree->m_rootNodeIdx = remainingChildIndex;
		}
		else
		{
			int replaceBranch = tree->getChild(leafGrandParent, 0) != leafParent;
			unsigned int parentIndex = leafGrandParent->getChildIdx(replaceBranch);
			leafGrandParent->setChild(replaceBranch, remainingChildIndex);
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(parentIndex)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(parentIndex);
		}
	}
}
}   // namespace f4m_141794c40

// @f4 0x1417983d0
// hkLocalArray<hkRadixSort::SortData32>::hkLocalArray<hkRadixSort::SortData32>   hklocalarray.h:35
namespace f4m_1417983e0 {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkRadixSort
{
public:
    struct SortData32
    {
    public:
        int unk00;
        int unk04;
    };
};

// src: PC_PDB_2019 0x1417983e0
template <>
hkLocalArray<hkRadixSort::SortData32>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkRadixSort::SortData32>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace f4m_1417983e0

// @f4 0x141798ce0
// TraverseHelper<unsigned int,unsigned int,hkAabb16>::~TraverseHelper<unsigned int,unsigned int,hkAabb16>
namespace f4m_141798cf0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray()
	{
		clear();
		releaseMemory();
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

struct hkAabb16 { uint8_t raw[0x10]; };

template <class A, class B, class C>
struct TraverseHelper
{
	struct Entry { uint8_t raw[0x14]; };
	~TraverseHelper();
	hkArray<Entry, hkContainerTempAllocator> m_stack;           // 00
	uint8_t unk10[0x280];
	hkArray<unsigned __int64, hkContainerTempAllocator> m_pairs; // 290
};

// src: PC_PDB_2019 0x141798cf0
template <>
TraverseHelper<unsigned int, unsigned int, hkAabb16>::~TraverseHelper()
{
}
}   // namespace f4m_141798cf0

// @f4 0x1417995d0
// hkLocalArray<unsigned char>::~hkLocalArray<unsigned char>   hklocalarray.h:54
namespace f4m_1417995e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

template <class T>
class hkLocalArray;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
    template <class T>
    friend class hkLocalArray;

public:
    void* unk00;
    void* unk08;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1417995e0
template <>
hkLocalArray<unsigned char>::~hkLocalArray()
{
    // Local storage still in use: nothing on the heap to release.
    if (m_localMemory == m_data)
        m_size = 0;

    // Hand the stack block back to this thread's LIFO allocator.
    unsigned char* memory = m_localMemory;
    int numBytes = (m_initialCapacity * static_cast<int>(sizeof(unsigned char)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && memory + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != memory)
        lifo->m_cur = memory;
    else
        lifo->slowBlockFree(memory, alignedBytes);
}
}   // namespace f4m_1417995e0

// @f4 0x141799680
// hkLocalArray<hkRadixSort::SortData32>::~hkLocalArray<hkRadixSort::SortData32>   hklocalarray.h:54
namespace f4m_141799690 {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkRadixSort
{
public:
    struct SortData32
    {
    public:
        int unk00;
        int unk04;
    };
};

// src: PC_PDB_2019 0x141799690
template <>
hkLocalArray<hkRadixSort::SortData32>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141799690

// @f4 0x141799c90
// UpdateHelper::~UpdateHelper
namespace f4m_141799ca0 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerTempAllocator::s_alloc)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() { releaseMemory(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void releaseMemory()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkInplaceArray<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

// src: Havok (hkInplaceArrayAligned16<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArrayAligned16 : public hkArray<T, Allocator>
{
public:
    __declspec(align(16)) char m_storage[N * sizeof(T)];
};

// src: Havok (hkAabb16)
struct hkAabb16
{
    unsigned short m_min[3];   // 00
    unsigned short m_key;      // 06
    unsigned short m_max[3];   // 08
    unsigned short m_key1;     // 0e
};

// src: PC_PDB_2019 (UpdateHelper, hknpHybridBroadPhase.cpp)
class UpdateHelper
{
public:
    ~UpdateHelper();

    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;                        // 000
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;                  // 210
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;        // 620
};

// src: PC_PDB_2019 0x141799ca0
UpdateHelper::~UpdateHelper()
{
}
}   // namespace f4m_141799ca0

// @f4 0x14179aa70
// `anonymous namespace'::hknpHybridBroadPhaseInternals::assignBodiesToTrees   hknphybridbroadphase.cpp:84
namespace f4m_14179aa80 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
    };
    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char* name) {
        TimerCommand* entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->command = name;
            entry->time = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    hknpBodyId();
};
class hknpShape;
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer;
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(hkUint8) const = 0;
    virtual void getLayerIndices(const hknpBodyId*, int, hknpBody*, hkUint8*) const = 0;
};
template<class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void removeBodyBatch(BroadPhaseTree*, const hknpBodyId*, int, hknpBody*);
    static void addBodyBatch(BroadPhaseTree*, hkUint8, const hknpBodyId*, int, hknpBody*);
};
class hknpHybridBroadPhase {
public:
    virtual ~hknpHybridBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    BroadPhaseTree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
};
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase {
public:
    void assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);
};

// src: PC_PDB_2019 0x14179aa80
void hknpHybridBroadPhaseInternals::assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices,
                                                         int numIds, hknpBody* bodies) {
    hkMonitorStream::getInstance().timer("TtGetLayerIndices");
    m_broadPhaseConfig->getLayerIndices(ids, numIds, bodies, layerIndices);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkInplaceArray<hknpBodyId,64> bodiesToRemove[8];
    hkInplaceArray<hknpBodyId,64> bodiesToAdd[8];
    for (int i = 0; i < numIds; ++i) {
        unsigned prevTree = bodies[ids[i].m_value].m_broadPhaseId >> 29;
        int newTree = layerIndices[i];
        if (prevTree == newTree && m_isTreeVolatile[newTree])
            continue;
        bodiesToRemove[prevTree].pushBackUnchecked(ids[i]);
        bodiesToAdd[newTree].pushBackUnchecked(ids[i]);
        if (bodiesToRemove[prevTree].getSize() == 64 || bodiesToAdd[newTree].getSize() == 64) {
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToRemove[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToRemove[j].clear();
                }
            }
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToAdd[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToAdd[j].clear();
                }
            }
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToRemove[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToAdd[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
}
}   // namespace f4m_14179aa80

// @f4 0x14179c6e0
// `anonymous namespace'::hknpHybridBroadPhaseInternals::fullRebuild   hknphybridbroadphase.cpp:162
namespace f4m_14179c6f0 {
class hknpBody;
struct hknpBodyId {
    unsigned serialAndIndex;
};
struct HybridNode {
    unsigned short bounds[8];
    int leaf;
    unsigned links[3];
};
struct PackedBodyBounds {
    unsigned short min[4], max[4];
};
struct HybridLeaf {
    int count;
    unsigned header[3];
    PackedBodyBounds bounds[31];
};
struct HybridTree {
    HybridNode *nodes;
    char nodeStorage[24];
    unsigned root;
    int leafCount;
    char state[8];
    hkArray<HybridLeaf, hkContainerHeapAllocator> leaves;
    char leafStorage[16];
    int objectsPerLeaf;
};

template <class T> class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
    T *stackBuffer;
    int requested;

  public:
    explicit hkLocalArray(int size) : requested(size) {
        this->m_data = size ? hkAllocateStack<T>(size) : 0;
        this->m_capacityAndFlags = size | this->DONT_DEALLOCATE_FLAG;
        stackBuffer = this->m_data;
    }
    ~hkLocalArray() {
        if (stackBuffer == this->begin())
            this->clear();
        hkDeallocateStack(stackBuffer, requested);
    }
};
extern void hknpHybridAabbTree_collectLeaves(unsigned, void *, void *);
extern void hknpHybridBroadPhaseUtils_build(void *, hknpBody *, hknpBodyId *, int);

class hknpHybridBroadPhaseInternals {
    char base[16];
    HybridTree *layers[256];

  public:
    void fullRebuild(hknpBody *bodies, unsigned char layerIndex);
};

// src: PC_PDB_2019 0x14179c6f0
void hknpHybridBroadPhaseInternals::fullRebuild(hknpBody *bodies, unsigned char layerIndex) {
    HybridTree *tree = layers[layerIndex];
    hkLocalArray<unsigned> leafIndices(tree->leafCount);
    hknpHybridAabbTree_collectLeaves(tree->root, tree, &leafIndices);
    hkLocalArray<hknpBodyId> ids(tree->objectsPerLeaf * leafIndices.getSize());
    for (int i = 0; i < leafIndices.getSize(); ++i) {
        unsigned leaf = tree->nodes[static_cast<int>(leafIndices[i])].leaf;
        int j = 0;
        if (tree->leaves[static_cast<int>(leaf)].count <= 0) continue;
        do {
            const PackedBodyBounds &bounds = tree->leaves[leaf].bounds[j];
            hknpBodyId id = {(unsigned(bounds.max[3]) << 16) | bounds.min[3]};
            ids.pushBackUnchecked(id);
        } while (++j < tree->leaves[leaf].count);
    }
    hknpHybridBroadPhaseUtils_build(tree, bodies, ids.begin(), ids.getSize());
}
}   // namespace f4m_14179c6f0

// @f4 0x14179df00
// hknpHybridBroadPhaseUtils::queryAabb   hknphybridbroadphaseutils.cxx:1879
namespace f4m_14179df10 {
struct hkAabb16 {
    union {
        struct { unsigned short m_min[3], m_key, m_max[3], m_key1; };
        unsigned int m_packed[4];
    };
    bool overlaps(const hkAabb16 &other) const {
        unsigned int delta = (m_max[2] - other.m_min[2]) | (other.m_max[2] - m_min[2]) |
            (other.m_packed[2] - m_packed[0]) | (m_packed[2] - other.m_packed[0]);
        return !(delta & 0x80008000u);
    }
};
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpBody { hkTransformf m_transform; char m_properties[80]; };
struct hknpCollisionFilter : hkReferencedObject {
    virtual void filterBodyPairs();
    virtual void filterBodyPair();
    virtual bool isCollisionEnabled(int type, const hknpQueryFilterData& filterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(int type, unsigned char layer) const;
};
struct hknpBroadPhase {
    struct AabbQuery {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter *m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody *m_bodies;
    };
};
template<class Index, class Data, class Bounds>
class hknpHybridAabbTree {
public:
    struct Node { Bounds m_volume; int m_children[2]; int m_totalNumberOfLeafs; int m_parent; };
    struct LeafData { int m_numAabbs; unsigned m_age; unsigned m_reserved[2]; Bounds m_aabbs[31]; };
    struct NodeManager { hkArray<Node> m_nodes; hkArray<Index> m_freeNodes; } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void queryAabb(const hknpBroadPhase::AabbQuery &, const BroadPhaseTree *, unsigned, hkArray<hknpBodyId> &);
};

// src: PC_PDB_2019 0x14179df10
void hknpHybridBroadPhaseUtils::queryAabb(const hknpBroadPhase::AabbQuery &query, const BroadPhaseTree *tree,
        unsigned rootIdx, hkArray<hknpBodyId> &hits) {
    hkInplaceArray<int,128> leaves;
    if (tree->m_rootNodeIdx != 0x7fffffff) {
        int index = rootIdx;
        hkInplaceArray<int,128> stack;
        for (;;) {
            const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
            if (query.m_aabb16.overlaps(node.m_volume)) {
                if (node.m_children[1] != 0x7fffffff) {
                    int left = node.m_children[0];
                    index = node.m_children[1];
                    stack.pushBack(left);
                    continue;
                }
                leaves.pushBack(node.m_children[0]);
            }
            if (stack.getSize() == 0) break;
            index = stack.back();
            stack.popBack();
        }
    }
    for (int i = 0; i < leaves.getSize(); ++i) {
        const BroadPhaseTree::LeafData &leafData = tree->m_leafDatas[leaves[i]];
        const int count = leafData.m_numAabbs;
        for (int j = 0; j < count; ++j) {
            const hkAabb16 &aabb = leafData.m_aabbs[j];
            if (aabb.overlaps(query.m_aabb16)) {
                const unsigned bodyId = (unsigned(aabb.m_key1) << 16) | aabb.m_key;
                if (!query.m_collisionFilter || query.m_collisionFilter->isCollisionEnabled(5, query.m_filterData, query.m_bodies[bodyId]))
                    hits.pushBack(hknpBodyId(bodyId));
            }
        }
    }
}
}   // namespace f4m_14179df10

// @f4 0x14179e6d0
// hknpHybridBroadPhaseUtils::queryPoint   hknphybridbroadphaseutils.cxx:2058
namespace f4m_14179e6e0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const char DAT_142c86dc0[]; // TtQueryPoint
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};

extern const hkVector4f DAT_143828470, DAT_142c5b760;
class hknpWorld {
  public:
    char m_worldState[0x200];
    void *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    void *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext() : m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const void *m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = DAT_142c5b760;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector {
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
struct hknpShapeQueryInterface {
    static __forceinline void queryPoint(hknpCollisionQueryContext *context, const hknpPointQuery &query,
                                         const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData,
                                         const hknpShapeQueryInfo &targetShapeInfo,
                                         hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer(DAT_142c86dc0);
        hknpShapeQueryInfo info(targetShapeInfo);
        info.m_shapeConvexRadius = targetShape->m_convexRadius;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              hkSimdFloat32::fromFloat(query.m_maxDistance));
        targetShape->vtable->queryPoint(targetShape, context, query, targetShapeFilterData, info, collector);
        monitor.timer(DAT_142c630d0);
    }
};
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    PointQueryVisitor(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                      const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector)
        : m_queryTriangle(0.0f), m_targetTriangle(0.0f), m_query(&query), m_bodies(bodies),
          m_collector(collector), m_intSpaceUtil(&intSpaceUtil) {
        m_queryContext.m_queryTriangle = m_queryTriangle.getTriangle();
        m_queryContext.m_targetTriangle = m_targetTriangle.getTriangle();
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
    }
    void setMaxDistance(hkSimdFloat32Parameter distance) { m_maxDistSquared.setMul(distance, distance); }
    __forceinline hkSimdFloat32 distanceToNode(const hkAabb &box, const hkVector4f &point,
                                               const hkVector4f &radius) const {
        hkVector4f lo, hi, closest;
        lo.setSub(box.m_min, radius);
        hi.setAdd(box.m_max, radius);
        closest.setMin(hi, point);
        closest.setMax(lo, closest);
        closest.sub(point);
        return closest.lengthSquared<3>();
    }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point);
};
__forceinline void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        if (!closest.lengthSquared<3>().isLessEqual(m_maxDistSquared))
            continue;
        const hknpBody &body = m_bodies[(unsigned(packed.m_key1) << 16) | packed.m_key];
        if (m_query->m_filter &&
            !m_query->m_filter->vtable->isCollisionEnabled(m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape, targetShapeFilterData);
        hknpShapeQueryInterface::queryPoint(&m_queryContext, *m_query, targetShape, targetShapeFilterData,
                                            targetShapeInfo, m_collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}

__forceinline void PointQueryVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point) {
    const hkVector4f radius = DAT_143828470;
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int left = node.m_children[0];
            const BroadPhaseTree::Node &leftNode = tree->m_nodeManager.m_nodes[left];
            const BroadPhaseTree::Node &rightNode = tree->m_nodeManager.m_nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = distanceToNode(leftBox, point, radius);
            const hkSimdFloat32 rightDist = distanceToNode(rightBox, point, radius);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}

class hknpHybridBroadPhaseUtils {
  public:
    static void queryPoint(const BroadPhaseTree *, unsigned, const hknpPointQuery &, const hknpBody *,
                           const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x14179e6e0
void hknpHybridBroadPhaseUtils::queryPoint(const BroadPhaseTree *tree, unsigned rootIdx,
                                           const hknpPointQuery &query, const hknpBody *bodies,
                                           const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                           hknpCollisionQueryCollector *collector) {
    hkSimdFloat32 maxDistance;
    maxDistance.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    PointQueryVisitor visitor(query, bodies, world, intSpaceUtil, collector);
    visitor.setMaxDistance(maxDistance);
    visitor.traverse(tree, rootIdx, intSpaceUtil, query.m_point);
}
}   // namespace f4m_14179e6e0

// @f4 0x1417a06d0
// `anonymous namespace'::ShapeCastVisitor::visit   hknphybridbroadphaseutils.cxx:2250
namespace f4m_1417a06e0 {
// src: PC_PDB_2019 0x1417a06e0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (members and getKey only)
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    __forceinline void getKey(unsigned short& key) const { key = m_key; }
    __forceinline void getKey(unsigned int& key) const { key = (m_key1 << 16) | m_key; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (one static member)
class hkIntSpaceUtil
{
public:
    static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& aabbI, hkAabb& aabbOut)
    {
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (members and the two used methods)
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    __forceinline hkSimdFloat32 getFraction() const { return m_direction.getComponent<3>(); }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl (setOriginDirection)
__forceinline void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (fraction read only, as the game reads it at this call site)
__forceinline hkBool32 hkcdRayDirectionAabbIntersectReadOnly(hkVector4fParameter rayInvDirection, const hkAabb& aabb, const hkSimdFloat32& fraction)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp; dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar; dFar.setMax(dNearTemp, dFarTemp);
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    return nearMax.isLessEqual(farMin);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (a read-only fraction form of the ray-box intersection, written here)
__forceinline hkBool32 hkcdIntersectRayAabbReadOnly(const hkcdRay& ray, const hkAabb& aabb, const hkSimdFloat32& fraction)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersectReadOnly(ray.m_invDirection, relAabb, fraction);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    class TimerCommand
    {
    public:
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
        __forceinline void setTime() { m_time0 = (unsigned int)__rdtsc(); }
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;
class hknpTriangleShape;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    uint8_t unknown03c[4];
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo* source) { setFromInfo(*source); }

    void setFromInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hknpShape
{
public:
    uint8_t unknown000[0x14];
    float m_convexRadius;
    uint8_t unknown018[0x18];
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    hknpBodyId m_id;
    uint8_t unknown064[0xc];
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x16];
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the shape cast query: its members)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown078[8];
};

// src: PDB 1.10.155 (the dispatcher base: castShape)
class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline __forceinline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (castShape, the timed cast helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) // inlined at its call site, as in the game
    {
        hkMonitorStream* _timerStreamPtr129 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr129->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr129->getEnd());
            h->m_commandAndMonitor = "TtCastShape";
            h->setTime();
            _timerStreamPtr129->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(_timerStreamPtr129);

        hkTransformf queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);

        hknpShapeQueryInfo queryShapeInfoWithFullTransform(&queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;

        hknpShapeQueryInterface_setEOT(query.m_ray.getFraction(), &collector->m_earlyOutThreshold);

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfoWithFullTransform, &targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);
    }
};

// src: PDB 1.10.155 (the hybrid tree: the leaf data with its box count, age and boxes)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };
};

// src: PDB 1.10.155 (the in-place triangle shape: its size; the rest is a gap named by its offset)
struct hknpInplaceTriangleShape
{
    uint8_t unknown000[0xf0];
};

namespace
{
    // src: PDB 1.10.155 (the visitor: its members and visit)
    class ShapeCastVisitor
    {
    public:
        hkVector4f m_queryStartPoint;
        hkVector4f m_queryDirection;
        hkVector4f m_halfExtentInTreeSpace;
        hkSimdFloat32 m_hitFraction;
        hknpInplaceTriangleShape m_queryTriangle;
        hknpInplaceTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        hknpShapeCastQuery m_localQuery;
        const hkcdRay& m_rayInTreeSpace;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
        hknpShapeQueryInfo m_queryShapeInfo;

        void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData);
    };
}

void ShapeCastVisitor::visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData)
{
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;

    const int numAabbs = leafData.m_numAabbs; // Q14: the number of boxes in this leaf, kept for the bytes (the PDB lists no such local); 1568 B with it (exact), 1566 B without it with 264 bytes differing
    for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
    {
        const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

        hkAabb nodeAabbInTreeSpace;
        hkIntSpaceUtil::convertIntToFloatAabbIntSpace(aabb16, nodeAabbInTreeSpace);
        nodeAabbInTreeSpace.m_min.sub(m_halfExtentInTreeSpace);
        nodeAabbInTreeSpace.m_max.add(m_halfExtentInTreeSpace);

        if (!hkcdIntersectRayAabbReadOnly(m_rayInTreeSpace, nodeAabbInTreeSpace, m_collector->m_earlyOutThreshold))
        {
            continue;
        }

        unsigned int targetBodyId;
        aabb16.getKey(targetBodyId);
        const hknpBody* body = &m_bodies[targetBodyId];
        const hknpBody* queryBody = m_localQuery.m_body;

        if (queryBody && (body->m_id == queryBody->m_id))
        {
            continue;
        }

        if (m_localQuery.m_filter)
        {
            if (queryBody && !m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body->m_id))
            {
                continue;
            }
            if (!m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_localQuery.m_filterData, *body))
            {
                continue;
            }
        }

        hkVector4f queryStartTargetSpace;
        queryStartTargetSpace._setTransformedInversePos(body->m_transform, m_queryStartPoint);
        hkVector4f queryDirTargetSpace;
        queryDirTargetSpace._setRotatedInverseDir(body->m_transform.getRotation(), m_queryDirection);
        m_localQuery.m_ray.setOriginDirection(queryStartTargetSpace, queryDirTargetSpace, m_hitFraction);

        const hknpShape* targetShape = body->m_shape;
        targetShapeFilterData.setFromBody(*body);
        m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, body, targetShape, &targetShapeFilterData);

        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_body = body;
        targetShapeInfo.m_shapeToWorld = &body->m_transform;
        targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

        hknpShapeQueryInterface::castShape(&m_queryContext, m_localQuery, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector, m_startCollector);

        m_hitFraction = m_collector->m_earlyOutThreshold;
    }
}
}   // namespace f4m_1417a06e0
