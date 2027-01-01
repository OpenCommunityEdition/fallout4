#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1418357c0
// hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>   hkarrayutil.inl:52
namespace f4m_1418357d0 {
template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hkGeometryUtils {
    struct Node {
        struct Triangle;
        struct Edge {
            Edge(Edge const& other);
            uint32_t m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<uint32_t, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

namespace hkTrait {
template <int V>
struct TraitBool {};
}

struct hkArrayUtil {
    template <typename T>
    static void constructWithArray(T* t, int n, T const* tcopy, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1418357d0
template <>
void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge* t, int n,
                                                                  hkGeometryUtils::Node::Edge const* tcopy,
                                                                  hkTrait::TraitBool<0> formal)
{
    for (int i = 0; i < n; ++i) {
        ::new (static_cast<void*>(&t[i])) hkGeometryUtils::Node::Edge(tcopy[i]);
    }
}
}   // namespace f4m_1418357d0

// @f4 0x1418367a0
// hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1418367b0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1418367b0
    hkArray& operator=(const hkArray& a)
    {
        const int oldSize = this->m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        this->_reserve(Allocator::get(this), newSize);
        hkArrayBase<T>::destruct(this->m_data + newSize, oldSize - newSize);
        hkArrayBase<T>::copy(this->m_data, a.m_data, copiedSize);
        hkArrayBase<T>::constructWithArray(this->m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        this->m_size = newSize;
        return *this;
    }
};

struct hkGeometryUtils
{
    struct Node
    {
        // Stand-in layout (not in the pack): two index words, two arrays, 16 bytes of plain data.
        struct Unk24
        {
            int unk00;
            int unk04;
            int unk08;
            int unk0c;
            int unk10;
            int unk14;
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            int unk00;
            int unk04;
            hkArray<Unk24, hkContainerHeapAllocator> unk08;
            hkArray<int, hkContainerHeapAllocator> unk18;
            void* unk28;
            void* unk30;
        };
    };
};

template hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>& hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::operator=(const hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>& a);
}   // namespace f4m_1418367b0

// @f4 0x141836c30
// hkArrayBase<hkGeometryUtils::Node::Edge>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836c40 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkGeometryUtils {
struct Node {
    struct Triangle { uint64_t a, b, c; };
    struct Edge {
        uint64_t m_key;                                            // 00
        hkArray<Triangle, hkContainerHeapAllocator> m_triangles;   // 08
        hkArray<int, hkContainerHeapAllocator> m_triangleIndices;  // 18
        uint64_t m_unk28, m_unk30;
    };
};
}
typedef hkGeometryUtils::Node::Edge GEdge;

// src: PC_PDB_2019 0x141836c40
template <>
void hkArrayBase<GEdge>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(GEdge));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141836c40

// @f4 0x1418372a0
// hkArrayBase<hkGeometryUtils::Node::Edge>::clear   hkarray.inl:90
namespace f4m_1418372b0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1418372b0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1418372b0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        // A 24-byte record (its type does not appear in this function's name).
        struct EdgeEntry
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
        };

        struct Edge
        {
            unsigned int                                m_a;
            unsigned int                                m_b;
            hkArray<EdgeEntry, hkContainerHeapAllocator> m_entries;
            hkArray<int, hkContainerHeapAllocator>       m_indices;
            uint64_t                                    unk28;
            uint64_t                                    unk30;
        };
    };
};

template void hkArrayBase<hkGeometryUtils::Node::Edge>::clear();
}   // namespace f4m_1418372b0

// @f4 0x1418377a0
// hkArrayBase<hkGeometryUtils::Node::Edge>::copyFromArray   hkarray.inl:137
namespace f4m_1418377b0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1418377b0
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkGeometryUtils
{
    struct Node
    {
        // Stand-in layout (not in the pack): two index words, two arrays, 16 bytes of plain data.
        struct Unk24
        {
            int unk00;
            int unk04;
            int unk08;
            int unk0c;
            int unk10;
            int unk14;
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            int unk00;
            int unk04;
            hkArray<Unk24, hkContainerHeapAllocator> unk08;
            hkArray<int, hkContainerHeapAllocator> unk18;
            void* unk28;
            void* unk30;
        };
    };
};

template hkArrayBase<hkGeometryUtils::Node::Edge>& hkArrayBase<hkGeometryUtils::Node::Edge>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkGeometryUtils::Node::Edge>& a, hkTrait::TraitBool<false>);
}   // namespace f4m_1418377b0
