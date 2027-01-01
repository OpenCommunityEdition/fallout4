#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "havok_base.h"

// @f4 0x141916900
// hkLocalArray<hkAabb16>::hkLocalArray<hkAabb16>   hklocalarray.h:35
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141916910 {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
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
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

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
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        m_size = n;
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }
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
// The allocator for short-lived containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
// src: modding community (Buffout 4 PDB)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
// The allocator for debug containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
// src: modding community (Buffout 4 PDB)
struct hkContainerDebugAllocator {
    static hkMemoryAllocator& get() { return hkContainerDebugAllocator_s_alloc; }
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
class hkDataClassImpl;
// What a data class says about one member.  src: modding community (Buffout 4 PDB); field names src: reasoned
struct hkDataClass_MemberInfo {
    HK_FORCE_INLINE hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;               // +00
    const hkDataClassImpl* m_owner;   // +08
    void* m_type;                     // +10
    const void* m_valuePtr;           // +18
};
// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    T* m_localMemory;
    int m_initialCapacity;
};
struct hknpConstraintIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// A mass and inertia at a place.  src: modding community (Buffout 4 PDB); layout src: reasoned
class hkMassElement {
public:
    unsigned char pad00[0x50];
};
// A box with 16-bit integer corners.  src: modding community (Buffout 4 PDB); layout src: reasoned
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

template hkLocalArray<hkAabb16>::hkLocalArray(int capacity);
}   // namespace f4m_141916910
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141916df0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::~hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>   hknphybridaabbtree.cpp:83
namespace f4m_141916e00 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocatorInstance : public hkMemoryAllocator
{
};
extern hkContainerHeapAllocatorInstance hkContainerHeapAllocator_s_alloc;   // container heap allocator

inline hkMemoryAllocator& ContainerHeapAllocator() { return hkContainerHeapAllocator_s_alloc; }

template <typename T>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = (int)0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            ContainerHeapAllocator().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkAabb16;

template <typename KEY, typename VALUE, typename AABB>
class hknpHybridAabbTree
{
public:
    struct NodeManager
    {
        ~NodeManager();
        void* m_nodes;
        int m_size;
        int m_capacityAndFlags;
        unsigned int m_firstFree;
        unsigned int m_numFree;
        void* m_nodeCache;
    };

    struct LeafData
    {
        unsigned char m_data[0x200];
    };

    ~hknpHybridAabbTree();
    void clear();

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<unsigned int> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PC_PDB_2019 0x141916e00
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::~hknpHybridAabbTree()
{
    clear();
}
}   // namespace f4m_141916e00

// @f4 0x141917800
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::buildInternal   hknphybridaabbtree.cpp:227
namespace f4m_141917810 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// hkAabb16::setExtents
void hkAabb16_setExtents(hkAabb16* result, const hkAabb16* aabbs, int count);

namespace hkAlgorithm {
    template<class T> class less {};
    template<class T, class L> void quickSortRecursive(T* array, int low, int high, L comparer);
    // src: PC_PDB_2019 0x141797aa0
    template<class T, class L> inline void quickSort(T* array, int count, L comparer) {
        if (count > 1) quickSortRecursive(array, 0, count - 1, comparer);
    }
}

static inline void getBoxCenter(const hkAabb16& box, unsigned int* center) {
    center[0] = (box.m_max[0] >> 1) + (box.m_min[0] >> 1);
    center[1] = (box.m_max[1] >> 1) + (box.m_min[1] >> 1);
    center[2] = (box.m_max[2] >> 1) + (box.m_min[2] >> 1);
}
static inline void getBoxExtent(const hkAabb16& box, unsigned int* extent) {
    for (int k = 0; k < 3; ++k) extent[k] = box.m_max[k] - box.m_min[k];
}
static inline void expandCenterBounds(hkAabb16& box, const unsigned int* point) {
    for (int k = 0; k < 3; ++k) {
        const unsigned short value = static_cast<unsigned short>(point[k]);
        box.m_max[k] = box.m_max[k] > value ? box.m_max[k] : value;
    }
    for (uint32_t k = 0; k < 3; ++k) {
        const unsigned short value = static_cast<unsigned short>(point[k]);
        box.m_min[k] = box.m_min[k] < value ? box.m_min[k] : value;
    }
}

// src: PC_PDB_2019 OptimizeStruct<unsigned int,unsigned int,hkAabb16>
static inline void emptyCenterBounds(hkAabb16& box) {
    box.m_min[0] = box.m_min[1] = box.m_min[2] = 0xffff;
    box.m_key = 0;
    box.m_max[0] = box.m_max[1] = box.m_max[2] = 0;
    box.m_key1 = 0;
}

static __forceinline int splitInto2(const hkAabb16* volumes, int* idxArray, int startIdx, int numObjs,
                             int axis, unsigned int mid, hkAabb16* childCSpace) {
    int split = startIdx;
    hkLong i = startIdx;
    hkLong j = startIdx + numObjs - 1;
    do {
        unsigned int low[3];
        getBoxCenter(volumes[idxArray[i]], low);
        while (low[axis] <= mid) {
            ++i;
            ++split;
            expandCenterBounds(childCSpace[0], low);
            getBoxCenter(volumes[idxArray[i]], low);
        }
        unsigned int high[3];
        getBoxCenter(volumes[idxArray[j]], high);
        while (high[axis] > mid) {
            --j;
            expandCenterBounds(childCSpace[1], high);
            getBoxCenter(volumes[idxArray[j]], high);
        }
        if (i >= j) break;
        const int previous = idxArray[i];
        idxArray[i] = idxArray[j];
        idxArray[j] = previous;
        expandCenterBounds(childCSpace[0], high);
        expandCenterBounds(childCSpace[1], low);
        ++i;
        --j;
        ++split;
    } while (i <= j);
    return split;
}

template<class K, class D, class A>
struct __declspec(align(16)) OptimizeStruct {
    A m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    K m_internalNodeIdx;
    int m_childIdx;
};

static __forceinline void setKey(hkAabb16& box, unsigned int value) {
    box.m_key = static_cast<unsigned short>(value);
    box.m_key1 = static_cast<unsigned short>(value >> 16);
}

template<class K, class D, class A>
class hknpHybridAabbTree {
public:
    struct __declspec(align(16)) Node {
        struct NodeDataType { K m_childIdx[2u]; };
        struct NodeLeafType { K m_leafArrayIdx; K m_leafFlg; };
        A m_volume;
        union { NodeDataType m_nodeData; NodeLeafType m_leafData; };
        int m_totalNumberOfLeafs;
        __forceinline void setChild(int child, K idx) { m_nodeData.m_childIdx[child] = idx; }
        __forceinline void setLeafData(K idx) { m_leafData.m_leafArrayIdx = idx; m_leafData.m_leafFlg = 0x7fffffff; }
    };
    class NodeManager {
    public:
        Node* newNode(K& index);
        __forceinline Node& getNode(K idx) { return m_nodes[idx]; }
        hkArray<Node> m_nodes;
        hkArray<K> m_freeList;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) A m_aabbs[31];
        void clear() { m_numAabbs = 0; m_age = 0; }
        __forceinline void calcLeafAabb(A& box) const { hkAabb16_setExtents(&box, m_aabbs, m_numAabbs); }
        __forceinline void addFooter() {
            for (int footer = 0; footer < 2; ++footer) {
                A& end = m_aabbs[m_numAabbs + footer];
                end.m_min[0] = 0xffff; end.m_min[1] = end.m_min[2] = 0x7fff;
                end.m_max[0] = end.m_max[1] = end.m_max[2] = 0;
            }
        }
    };
    typedef OptimizeStruct<K,D,A> Entry;
    static void quickSortAabbs(A* aabbs, int count) {
        hkAlgorithm::quickSort(aabbs, count, hkAlgorithm::less<A>());
    }
    __forceinline int allocateLeafDataIdx() {
        ++m_numLeaves;
        if (!m_freeLeafDataIdx.isEmpty()) {
            const int index = m_freeLeafDataIdx.back();
            m_freeLeafDataIdx.popBack();
            m_leafDatas[index].clear();
            return index;
        }
        const int index = m_leafDatas.getSize();
        m_leafDatas.expandOne();
        m_leafDatas[index].clear();
        return index;
    }
private:
    int buildInternal(K rootIdx, A& rootSpace, A* volumes, D* userDatas, int* idxArray, int numObjects);
    NodeManager m_nodeManager;
    K m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<K> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned int, uint32_t, hkAabb16> HybridTree;
static_assert(sizeof(HybridTree) == 88, "tree layout");
static_assert(sizeof(HybridTree::Node) == 32, "node layout");
static_assert(sizeof(HybridTree::LeafData) == 512, "leaf layout");
static_assert(sizeof(HybridTree::Entry) == 32, "stack entry layout");

// src: PC_PDB_2019 0x141917810
template<>
int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::buildInternal(
    uint32_t rootIdx, hkAabb16& rootSpace, hkAabb16* volumes,
    unsigned int* userDatas, int* idxArray, int numObjects) {
    hkInplaceArrayAligned16<Entry,64> leafStack(0);
    {
        hkInplaceArrayAligned16<Entry,64> stack(0);
        Entry& initial = *stack.expandByUnchecked(1);
        // Both box arrays and rootSpace use aligned 16-byte Havok storage.
        reinterpret_cast<hkIntVector&>(initial.m_centerSpace) = reinterpret_cast<const hkIntVector&>(rootSpace);
        initial.m_leafStartIdx = 0;
        initial.m_numLeaves = numObjects;
        initial.m_internalNodeIdx = rootIdx;
        while (!stack.isEmpty()) {
            const Entry os = stack[stack.getSize() - 1];
            stack.popBack();
            if (os.m_numLeaves < m_numObjPerLeaf) {
                leafStack.pushBack(os);
                continue;
            }
            __declspec(align(16)) hkAabb16 childCSpace[2];
            emptyCenterBounds(childCSpace[0]);
            emptyCenterBounds(childCSpace[1]);
            unsigned int center[3], extent[3];
            getBoxCenter(os.m_centerSpace, center);
            getBoxExtent(os.m_centerSpace, extent);
            int axis = extent[0] < extent[1] ? 1 : 0;
            if (extent[axis] < extent[2]) axis = 2;

            const unsigned int mid = center[axis];
            int split;
            if (extent[axis] > 1) {
                split = splitInto2(volumes, idxArray, os.m_leafStartIdx, os.m_numLeaves, axis, mid, childCSpace);
            } else {
                childCSpace[0] = os.m_centerSpace;
                childCSpace[1] = os.m_centerSpace;
                split = os.m_leafStartIdx + (os.m_numLeaves >> 1);
            }
            int numChildren[2];
            numChildren[0] = split - os.m_leafStartIdx;
            numChildren[1] = os.m_numLeaves - numChildren[0];
            const int& leafLimit = m_numObjPerLeaf;
            Entry childOs[2];
            {
                unsigned int firstIdx;
                m_nodeManager.newNode(firstIdx);
                childOs[0].m_internalNodeIdx = firstIdx;
                childOs[0].m_numLeaves = numChildren[0];
                m_nodeManager.getNode(os.m_internalNodeIdx).setChild(0, firstIdx);
            }
            childOs[0].m_leafStartIdx = os.m_leafStartIdx;
            unsigned int secondIdx;
            m_nodeManager.newNode(secondIdx);
            childOs[1].m_leafStartIdx = os.m_leafStartIdx + numChildren[0];
            childOs[1].m_internalNodeIdx = secondIdx;
            m_nodeManager.getNode(os.m_internalNodeIdx).setChild(1, secondIdx);
            childOs[1].m_numLeaves = numChildren[1];
            childOs[1].m_centerSpace = childCSpace[1];
            if (childOs[1].m_numLeaves < leafLimit) leafStack.pushBack(childOs[1]);
            else stack.pushBack(childOs[1]);
            childOs[0].m_centerSpace = childCSpace[0];
            if (childOs[0].m_numLeaves < leafLimit) leafStack.pushBack(childOs[0]);
            else stack.pushBack(childOs[0]);
        }
    }
    const int numLeaves = leafStack.getSize();
    for (int istack = 0; istack < leafStack.getSize(); istack++) {
        const Entry& leafOs = leafStack[istack];
        const int thisLeafIdx = allocateLeafDataIdx();
        m_nodeManager.getNode(leafOs.m_internalNodeIdx).setLeafData(thisLeafIdx);
        LeafData& leafData = m_leafDatas[thisLeafIdx];

        leafData.m_numAabbs = leafOs.m_numLeaves;
        const int idxStart = leafOs.m_leafStartIdx;
        int* ids = idxArray + idxStart;
        for (int i = 0; i < leafData.m_numAabbs; ++i) {
            const int id = ids[i];
            reinterpret_cast<hkIntVector&>(leafData.m_aabbs[i]) = reinterpret_cast<const hkIntVector&>(volumes[id]);
            setKey(leafData.m_aabbs[i], userDatas[id]);
        }
        leafData.calcLeafAabb(m_nodeManager.getNode(leafOs.m_internalNodeIdx).m_volume);
        leafData.addFooter();
        quickSortAabbs(leafData.m_aabbs, leafData.m_numAabbs);
    }
    return numLeaves;
}
}   // namespace f4m_141917810

// @f4 0x141918300
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::checkDuplicationOfStoredKeys   hknphybridaabbtree.cpp:1029
namespace f4m_141918310 {
struct hkAabb16
{
    unsigned __int16 m_key;
    unsigned __int16 m_pad02;
    unsigned __int16 m_pad04;
    unsigned __int16 m_pad06;
    unsigned __int16 m_pad08;
    unsigned __int16 m_pad0a;
    unsigned __int16 m_pad0c;
    unsigned __int16 m_pad0e;
};

template <class T, class U, class V>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        unsigned char pad00[0x10];
        int m_childIdx0;
        unsigned char pad14[0xc];
    };

    struct __declspec(align(16)) LeafData
    {
        int m_numAabbs;
        unsigned char pad04[0x12];
        hkAabb16 m_aabbs[30];
    };

    struct NodeManager
    {
        Node* m_nodes;
        unsigned char pad08[0x18];
    };

    NodeManager m_nodeManager;            // 0x00
    unsigned int m_rootNodeIdx;           // 0x20
    int m_numLeaves;                      // 0x24
    int m_numObjects;                     // 0x28
    unsigned char pad2c[4];               // 0x2c
    LeafData* m_leafDatasData;            // 0x30
    unsigned char pad38[0x28];            // 0x38

    static void collectLeaves(unsigned int rootNodeIdx, const hknpHybridAabbTree* tree, hkArray<unsigned int>& leaves);
    void checkDuplicationOfStoredKeys();
};

// src: PC_PDB_2019 0x141918310
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::checkDuplicationOfStoredKeys()
{
    hkArray<unsigned int> leafIdx;

    collectLeaves(m_rootNodeIdx, this, leafIdx);

    hkArray<unsigned int> keys;

    for (int i = 0; i < leafIdx.getSize(); ++i)
    {
        const Node& node = m_nodeManager.m_nodes[static_cast<int>(leafIdx[i])];
        LeafData* leafData = &m_leafDatasData[node.m_childIdx0];

        for (int j = 0; j < leafData->m_numAabbs; ++j)
        {
            const unsigned __int16* key = &leafData->m_aabbs[j].m_key;
            unsigned int kt = (static_cast<unsigned int>(key[4]) << 16) | key[0];
            keys.pushBack(kt);
        }
    }
}
}   // namespace f4m_141918310

// @f4 0x141918ab0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::collectNodes   hknphybridaabbtree.cpp:930
namespace f4m_141918ac0 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    void pushBack(T e) {
        if (m_size == (m_capacityAndFlags & CAPACITY_MASK)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(this), this, sizeof(T));
        }
        m_data[m_size] = e;
        ++m_size;
    }

    T popBack() {
        T val = m_data[m_size - 1];
        --m_size;
        return val;
    }

    int getSize() const {
        return m_size;
    }

    bool isEmpty() const {
        return m_size == 0;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray() {}
    ~hkArray() {
        this->m_size = 0;
        int cap = this->m_capacityAndFlags;
        if ((cap & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerHeapAllocator::get(this).bufFree(this->m_data, (cap & hkArrayBase<T>::CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
    }
};

template <class T, int N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray() {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

template <class KeyType, class DataType, class AabbType>
class hknpHybridAabbTree {
public:
    struct Node {
        AabbType m_aabb;
        unsigned int m_children[2];
        uint64_t m_data;

        bool isLeaf() const {
            return m_children[1] == 0x7fffffffu;
        }
    };

    struct NodeManager {
        Node* m_nodes;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
    };

    const Node& getNode(int idx) const {
        return m_nodeManager.m_nodes[idx];
    }

    static void collectNodes(
        unsigned int rootIdx,
        const hknpHybridAabbTree<KeyType, DataType, AabbType>* tree,
        hkArray<unsigned int, hkContainerHeapAllocator>* internals,
        hkArray<unsigned int, hkContainerHeapAllocator>* leaves);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<uint64_t, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PC_PDB_2019 0x141918ac0
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectNodes(
    unsigned int rootIdx,
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    hkArray<unsigned int, hkContainerHeapAllocator>* internals,
    hkArray<unsigned int, hkContainerHeapAllocator>* leaves) {
    if (rootIdx == 0x7fffffffu) {
        return;
    }

    hkInplaceArray<unsigned int, 128> stack;
    stack.pushBack(rootIdx);

    do {
        unsigned int nodeIdx = stack.popBack();
        const Node& node = tree->getNode(static_cast<int>(nodeIdx));
        if (node.isLeaf()) {
            if (leaves) {
                leaves->pushBack(nodeIdx);
            }
        } else {
            stack.pushBack(node.m_children[0]);
            stack.pushBack(node.m_children[1]);
            if (internals) {
                internals->pushBack(nodeIdx);
            }
        }
    } while (!stack.isEmpty());
}
}   // namespace f4m_141918ac0

// @f4 0x141918ca0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::collectNodes   hknphybridaabbtree.cpp:899
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141918cb0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_3

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_max[3];
};

template <typename NodeIdx, typename LeafIdx, typename Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        Aabb m_aabb;
        unsigned int m_pad;
        int m_children[2];
        unsigned int m_pad2[2];
        bool isLeaf() const { return m_children[1] == 0x7fffffff; }
    };

    struct NodeManager
    {
        Node* m_nodes;
        unsigned int m_rest[6];
        Node* getNode(int i) const { return m_nodes + i; }
    };

    static void collectNodes(const Node* root, const hknpHybridAabbTree* tree,
                             hkArray<const Node*, hkContainerHeapAllocator>* internals,
                             hkArray<const Node*, hkContainerHeapAllocator>* leaves);

    NodeManager m_nodeManager;
};

// src: PC_PDB_2019 0x141918cb0
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectNodes(
    const Node* root, const hknpHybridAabbTree* tree,
    hkArray<const Node*, hkContainerHeapAllocator>* internals,
    hkArray<const Node*, hkContainerHeapAllocator>* leaves)
{
    if (!root)
        return;
    hkInplaceArray<const Node*, 128> stack;
    stack.pushBackUnchecked(root);
    do
    {
        const Node* node = stack.back();
        stack.popBack();
        if (node->isLeaf())
        {
            if (leaves)
                leaves->pushBack(node);
        }
        else
        {
            stack.pushBack(tree->m_nodeManager.getNode(node->m_children[0]));
            stack.pushBack(tree->m_nodeManager.getNode(node->m_children[1]));
            if (internals)
                internals->pushBack(node);
        }
    } while (stack.getSize());
}
}   // namespace f4m_141918cb0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141919470
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::queryAabbBatch   hknphybridaabbtree.cpp:445
namespace f4m_141919480 {
// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
	enum { INVALID_IDX = 0x7fffffff };

	struct __declspec(align(8)) Node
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
	};

	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		__declspec(align(16)) AabbType m_aabbs[31];
	};

	struct KeyPair
	{
		KeyType m_a;
		ValueType m_b;
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
	};

	const Node* getNode(int idx) const { return &m_nodeManager.m_nodes[idx]; }
	const Node* getChild(const Node* node, int i) const { return getNode(node->getChildIdx(i)); }

	// True when the two quantized boxes do not overlap (any sign bit of the 16-bit differences set).
	static bool disjoint(const hkAabb16& a, const hkAabb16& b)
	{
		unsigned int diff = (a.m_max[2] - b.m_min[2]) | (*(const unsigned int*)b.m_max - *(const unsigned int*)a.m_min) |
			(b.m_max[2] - a.m_min[2]) | (*(const unsigned int*)a.m_max - *(const unsigned int*)b.m_min);
		return (diff & 0x80008000) != 0;
	}

	static int queryLeafWithVolumeBatch(const hknpHybridAabbTree* tree, const LeafData* leaf, const AabbType* aabbs,
		const unsigned int* userDatas, const int* idx, int numIdx, KeyPair* hitArray, int hitCapacity);

	static int queryAabbBatch(const hknpHybridAabbTree* tree, const Node* root, const AabbType* aabbs,
		const unsigned int* userDatas, int numAabbs, KeyPair* hitArray, int hitCapacity);

	NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};

// Collects, for every leaf, the indices of the query boxes that overlap it, then tests each leaf's boxes against
// those queries and returns the number of hit pairs written.
// src: PC_PDB_2019 0x141919480
template <typename KeyType, typename ValueType, typename AabbType>
int hknpHybridAabbTree<KeyType, ValueType, AabbType>::queryAabbBatch(const hknpHybridAabbTree* tree, const Node* root,
	const AabbType* aabbs, const unsigned int* userDatas, int numAabbs, KeyPair* hitArray, int hitCapacity)
{
	if (tree->m_rootNodeIdx == INVALID_IDX)
	{
		return 0;
	}

	hkArray<hkArray<int> > queryBuffer;
	queryBuffer.setSize(tree->m_numLeaves);
	for (int i = 0; i < tree->m_numLeaves; i++)
	{
		queryBuffer[i].reserve(numAabbs);
	}

	hkInplaceArray<const Node*, 128> stack;
	for (int i = 0; i < numAabbs; i++)
	{
		const AabbType& aabb = aabbs[i];
		stack.clear();
		stack.pushBack(root);
		while (stack.getSize())
		{
			const Node* node = stack.back();
			stack.popBack();
			if (!disjoint(aabb, node->m_volume))
			{
				if (!node->isLeaf())
				{
					stack.pushBack(tree->getChild(node, 1));
					stack.pushBack(tree->getChild(node, 0));
				}
				else
				{
					queryBuffer[node->m_leafData.m_leafArrayIdx].pushBackUnchecked(i);
				}
			}
		}
	}

	int capacity = hitCapacity;
	KeyPair* currentPair = hitArray;
	int numHits = 0;
	for (int ileaf = 0; ileaf < tree->m_numLeaves; ileaf++)
	{
		const hkArray<int>& idx = queryBuffer[ileaf];
		if (idx.getSize())
		{
			int thisHits = queryLeafWithVolumeBatch(tree, &tree->m_leafDatas[ileaf], aabbs, userDatas, idx.begin(),
				idx.getSize(), currentPair, capacity);
			currentPair += thisHits;
			numHits += thisHits;
			capacity -= thisHits;
		}
	}
	return numHits;
}

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridAabbTreeU32;
template int hknpHybridAabbTreeU32::queryAabbBatch(const hknpHybridAabbTreeU32* tree, const hknpHybridAabbTreeU32::Node* root,
	const hkAabb16* aabbs, const unsigned int* userDatas, int numAabbs, hknpHybridAabbTreeU32::KeyPair* hitArray,
	int hitCapacity);
}   // namespace f4m_141919480

// @f4 0x141919990
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::queryClosestLeaf   hknphybridaabbtree.cpp:379
namespace f4m_1419199a0 {
// hknpHybridAabbTree::queryClosestLeaf: walks the tree with an explicit stack,
// keeps the leaf whose centre is nearest (squared) to the point, and returns
// its node index, or the invalid index when there is no root.
// The tree types follow the PDB's layouts.
// src: PC_PDB_2019 0x1419199a0

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (data members only; the centre method is written here)
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    void getCenter(unsigned int c[3]) const
    {
        c[0] = (m_max[0] >> 1) + (m_min[0] >> 1);
        c[1] = (m_max[1] >> 1) + (m_min[1] >> 1);
        c[2] = (m_max[2] >> 1) + (m_min[2] >> 1);
    }
};

// src: PDB 1.10.155 (class, the distance helper)
class hknpHybridAabbTreeUtil
{
public:
    template <class TAabb>
    static unsigned int distanceSquared2(const TAabb& aabb, unsigned int* point)
    {
        unsigned int c[3];
        aabb.getCenter(c);
        c[0] -= point[0];
        c[1] -= point[1];
        c[2] -= point[2];
        return c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
    }
};

// src: PDB 1.10.155 (template class, members, the node manager and accessors, the query)
template <class TKeyA, class TKeyB, class TAabb>
class hknpHybridAabbTree
{
public:
    static const unsigned int s_invalidIdx = 0x7fffffff;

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
        hkAabb16 m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        unsigned int m_gap1c;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == s_invalidIdx; }
        unsigned int getChildIdx(int childIdx) const { return m_nodeData.m_childIdx[childIdx]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        unsigned int m_gap8;
        unsigned int m_gapc;
        hkAabb16 m_aabbs[31];
    };

    class NodeManager
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        const Node* getNode(unsigned int nodeIdx) const { return &m_nodes[nodeIdx]; }
        Node* getNode(unsigned int nodeIdx) { return &m_nodes[nodeIdx]; }
    };

    Node* getNode(unsigned int nodeIdx) const { return const_cast<Node*>(m_nodeManager.getNode(nodeIdx)); }

    Node* getChild(const Node* node, int childIdx) const { return getNode(node->getChildIdx(childIdx)); }

    static unsigned int queryClosestLeaf(const Node* root, const hknpHybridAabbTree* tree, unsigned int* const point, unsigned int initialDistance2);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    unsigned int m_gap2c;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

template <class TKeyA, class TKeyB, class TAabb>
unsigned int hknpHybridAabbTree<TKeyA, TKeyB, TAabb>::queryClosestLeaf(const Node* root, const hknpHybridAabbTree* tree, unsigned int* const point, unsigned int initialDistance2)
{
    unsigned int closestNodeIdx = s_invalidIdx;

    if (!root)
        return closestNodeIdx;

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int minDist2 = initialDistance2;

    stack.pushBack(tree->m_rootNodeIdx);

    while (!stack.isEmpty())
    {
        unsigned int nodeIdx = stack.back();
        const Node* node = tree->getNode(nodeIdx);
        stack.popBack();

        if (node->isLeaf())
        {
            unsigned int thisDist2 = hknpHybridAabbTreeUtil::distanceSquared2(node->m_volume, point);
            if (thisDist2 < minDist2)
            {
                minDist2 = thisDist2;
                closestNodeIdx = nodeIdx;
            }
        }
        else
        {
            unsigned int d0 = hknpHybridAabbTreeUtil::distanceSquared2(tree->getChild(node, 0)->m_volume, point);
            unsigned int d1 = hknpHybridAabbTreeUtil::distanceSquared2(tree->getChild(node, 1)->m_volume, point);
            if (d0 < d1)
            {
                if (d1 < minDist2)
                    stack.pushBack(node->getChildIdx(1));
                if (d0 < minDist2)
                    stack.pushBack(node->getChildIdx(0));
            }
            else
            {
                if (d1 < minDist2)
                    stack.pushBack(node->getChildIdx(0));
                if (d0 < minDist2)
                    stack.pushBack(node->getChildIdx(1));
            }
        }
    }

    return closestNodeIdx;
}

template unsigned int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::queryClosestLeaf(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node*, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>*, unsigned int* const, unsigned int);
}   // namespace f4m_1419199a0

// @f4 0x141919cf0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::queryLeafWithVolumeBatch   hknphybridaabbtree.cpp:513
namespace f4m_141919d00 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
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
  void setKey(unsigned key) {
    m_key = static_cast<unsigned short>(key);
    m_key1 = static_cast<unsigned short>(key >> 16);
  }
  void setEndMarker() {
    m_min[0] = 0xffff;
    m_min[1] = m_min[2] = 0x7fff;
    m_max[0] = m_max[1] = m_max[2] = 0;
  }
};
extern void hknpHybridAabbTree_quickSortAabbs(hkAabb16 *, int);
extern int hk1AxisSweepT_collide(const hkAabb16 *, int, const hkAabb16 *, int, void *,
                         int, int &);
template <class Data, class Key, class Box> class hknpHybridAabbTree {
public:
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Box m_aabbs[31];
  };
  struct KeyPair {
    Key m_keyA, m_keyB;
  };
  static int queryLeafWithVolumeBatch(const hknpHybridAabbTree *,
                                      const LeafData *, const Box *,
                                      const Data *, const int *, int, KeyPair *,
                                      int);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> HybridTree;

// src: PC_PDB_2019 0x141919d00
template <>
int HybridTree::queryLeafWithVolumeBatch(const HybridTree *tree,
                                         const LeafData *leafData,
                                         const hkAabb16 *volumeStart,
                                         const unsigned *userDataStart,
                                         const int *idxArray, int numIdx,
                                         KeyPair *hitArray, int hitCapacity) {
  hkLocalArray<hkAabb16> aabbSets(numIdx + 4);
  aabbSets.setSize(numIdx + 4);
  for (int i = 0; i < numIdx; ++i) {
    const int index = idxArray[i];
    aabbSets[i] = volumeStart[index];
    aabbSets[i].setKey(userDataStart[index]);
  }
  aabbSets[numIdx].setEndMarker();
  aabbSets[numIdx + 1].setEndMarker();
  aabbSets[numIdx + 2].setEndMarker();
  aabbSets[numIdx + 3].setEndMarker();
  hknpHybridAabbTree_quickSortAabbs(aabbSets.begin(), numIdx);
  int numPairsSkipped = 0;
  return hk1AxisSweepT_collide(leafData->m_aabbs, leafData->m_numAabbs,
                       aabbSets.begin(), numIdx, hitArray, hitCapacity,
                       numPairsSkipped);
}
}   // namespace f4m_141919d00

// @f4 0x14191a310
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::queryTreeCollision   hknphybridaabbtree.cpp:670
namespace f4m_14191a320 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE


// src: PC_PDB_2019 0x14191a320 Mathisto edec9b8
template<class Index, class Key, class Bounds> class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType { Index m_childIdx[2]; };
        struct NodeLeafType { Index m_leafArrayIdx, m_leafFlg; };
        __declspec(align(16)) Bounds m_volume;
        union { NodeDataType m_nodeData; NodeLeafType m_leafData; };
        int m_totalNumberOfLeafs;
        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }
    };
    struct NodeManager
    {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    };
    struct LeafData
    {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Bounds m_aabbs[31];
    };
    struct PtrPair
    {
        void* m_a;
        void* m_b;
        PtrPair() {}
        PtrPair(const Node* a, const Node* b) : m_a(const_cast<Node*>(a)), m_b(const_cast<Node*>(b)) {}
    };
    NodeManager m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;

    const Node* getRootNode() const
    {
        return m_rootNodeIdx == 0x7fffffff ? 0 : &m_nodeManager.m_nodes[int(m_rootNodeIdx)];
    }
    const Node* getChild(const Node* n, int side) const
    {
        const Node* child = &m_nodeManager.m_nodes[int(n->m_nodeData.m_childIdx[side])];
        hkMath::prefetch128(child);
        return child;
    }
    static __forceinline unsigned xy(const unsigned short* coord)
    {
        unsigned value;
        memcpy(&value,coord,sizeof(value));
        return value;
    }
    static __forceinline bool disjoint(const Bounds& a, const Bounds& b)
    {
        unsigned dz = (a.m_max[2]-b.m_min[2]) | (b.m_max[2]-a.m_min[2]);
        unsigned dxy = (xy(a.m_max)-xy(b.m_min)) | (xy(b.m_max)-xy(a.m_min));
        return ((dz | dxy) & 0x80008000u) != 0;
    }
    static void queryTreeCollision(const hknpHybridAabbTree* treeA, const hknpHybridAabbTree* treeB,
                                   hkArray<PtrPair>* __restrict leafPairsOut);
};
typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
static_assert(sizeof(Tree)==88 && sizeof(Tree::Node)==32 && sizeof(Tree::LeafData)==512,"Tree");
static_assert(sizeof(hkInplaceArray<Tree::PtrPair,128>)==2064,"Pair stack");

template<> void Tree::queryTreeCollision(const Tree* treeA, const Tree* treeB,
                                          hkArray<PtrPair>* __restrict leafPairsOut)
{
    const Node* rootA = treeA->getRootNode();
    const Node* rootB = treeB->getRootNode();
    if (!rootA || !rootB) return;
    if (rootA == rootB && rootA->isLeaf())
    {
        leafPairsOut->expandOne() = PtrPair(rootA,rootA);
        return;
    }

    int stackCapacity = 128;
    hkInplaceArray<PtrPair,128> stack(stackCapacity);
    int stackSize = 0;
    stack[stackSize++] = PtrPair(rootA,rootB);
    while (stackSize)
    {
        const PtrPair& pair = stack[--stackSize];
        const Node* pairA = static_cast<const Node*>(pair.m_a);
        const Node* pairB = static_cast<const Node*>(pair.m_b);
        while (!disjoint(pairA->m_volume,pairB->m_volume))
        {
            if (stackSize >= stackCapacity-3)
            {
                stackCapacity *= 2;
                stack.setSize(stackCapacity);
            }
            if (pairA == pairB)
            {
                for (;;)
                {
                    const Node* ca = treeA->getChild(pairA,0);
                    const Node* cb = treeA->getChild(pairA,1);
                    if (cb->isLeaf())
                        leafPairsOut->expandOne() = PtrPair(cb,cb);
                    else
                        stack[stackSize++] = PtrPair(cb,cb);
                    stack[stackSize++] = PtrPair(ca,cb);
                    if (ca->isLeaf())
                    {
                        leafPairsOut->expandOne() = PtrPair(ca,ca);
                        break;
                    }
                    pairA = ca;
                }
                break;
            }
            if (pairA->isLeaf())
            {
                if (pairB->isLeaf())
                {
                    leafPairsOut->expandOne() = PtrPair(pairA,pairB);
                    break;
                }
                const Node* cb0 = treeB->getChild(pairB,0);
                const Node* cb1 = treeB->getChild(pairB,1);
                stack[stackSize++] = PtrPair(pairA,cb0);
                pairB = cb1;
            }
            else if (pairB->isLeaf())
            {
                const Node* ca0 = treeA->getChild(pairA,0);
                const Node* ca1 = treeA->getChild(pairA,1);
                stack[stackSize++] = PtrPair(ca0,pairB);
                pairA = ca1;
            }
            else
            {
                const Node* ca0 = treeA->getChild(pairA,0);
                const Node* cb0 = treeB->getChild(pairB,0);
                const Node* ca1 = treeA->getChild(pairA,1);
                const Node* cb1 = treeB->getChild(pairB,1);
                stack[stackSize++] = PtrPair(ca1,cb1);
                stack[stackSize++] = PtrPair(ca0,cb1);
                stack[stackSize++] = PtrPair(ca1,cb0);
                pairA = ca0;
                pairB = cb0;
            }
        }
    }
}
}   // namespace f4m_14191a320
