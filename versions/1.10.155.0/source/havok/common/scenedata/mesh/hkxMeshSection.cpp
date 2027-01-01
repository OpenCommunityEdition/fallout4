#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <new>

// @f4 0x141a9a8d0
// hkxMeshSection::getNumTriangles   hkxmeshsection.cpp:39
namespace f4m_141a9a8e0 {
int hkxIndexBuffer_getNumTriangles(void* item);

struct ItemList_141a9a8e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
    uint32_t unk20;
};

int hkxMeshSection_getNumTriangles(ItemList_141a9a8e0* list)
{
    int total = 0;
    for (int i = 0; i < (int)list->unk20; ++i) {
        void** items = list->items;
        void* item = items[i];
        total += hkxIndexBuffer_getNumTriangles(item);
    }
    return total;
}
}   // namespace f4m_141a9a8e0

// @f4 0x141a9a930
// hkxMeshSection::getTriangleIndices   hkxmeshsection.cpp:54
namespace f4m_141a9a940 {
// src: PC_PDB_2019 (class names from callee symbols)
class hkxIndexBuffer
{
public:
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut);
};

class hkxMeshSection
{
public:
    void getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const;

    void* vtable;                    // 00 hkReferencedObject
    uint32_t memSizeAndFlags;        // 08 // src: modding community
    uint32_t referenceCount;         // 0C // src: modding community
    void* vertexBuffer;              // 10 // src: modding community
    hkxIndexBuffer** indexBuffers;   // 18 // src: modding community
    int numIndexBuffers;             // 20 // src: modding community
    int indexBuffersCapacityAndFlags; // 24 // src: modding community
};

// src: PC_PDB_2019 0x141a9a940
void hkxMeshSection::getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const
{
    unsigned int curBase = 0;
    for (int i = 0; i < numIndexBuffers; i++)
    {
        hkxIndexBuffer* indexBuffer = indexBuffers[i];
        unsigned int numTriangles = indexBuffer->getNumTriangles();
        if (triIndex < curBase + numTriangles)
        {
            indexBuffer->getTriangleIndices(triIndex - curBase, indexAOut, indexBOut, indexCOut);
            return;
        }
        curBase += numTriangles;
    }
}
}   // namespace f4m_141a9a940

// @f4 0x141a9a9e0
// hkxMeshSection::collectVertexPositions   hkxmeshsection.cpp:72
namespace f4m_141a9a9f0 {
// Havok scene-data types not supplied by the shared headers.
struct hkxVertexDescription
{
    struct ElementDecl
    {
        unsigned int m_byteOffset;
        unsigned short m_type;
        unsigned short m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        unsigned char m_reserved[3];
        void* m_channelID;
    };

    hkArrayBase<ElementDecl> m_decls;

    const ElementDecl* getElementDecl(unsigned short usage, int index) const
    {
        int numDecl = 0;
        for (int di = 0; di < m_decls.getSize(); ++di)
        {
            if (m_decls[di].m_usage == usage)
            {
                if (numDecl == index)
                    return &m_decls[di];
                ++numDecl;
            }
        }
        return 0;
    }
};

class hkxVertexBuffer
{
public:
    void* getVertexDataPtr(const hkxVertexDescription::ElementDecl& elem);
    const hkxVertexDescription& getVertexDesc() const { return m_desc; }
    int getNumVertices() const { return static_cast<int>(m_numVerts); }

    unsigned char m_padding[0x60];
    unsigned int m_numVerts;
    unsigned char m_padding2[0x14];
    hkxVertexDescription m_desc;
};

struct hkxMeshSection
{
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const;

    unsigned char m_padding[0x10];
    hkxVertexBuffer* m_vertexBuffer;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141a9a9f0
void hkxMeshSection::collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const
{
    hkxVertexBuffer* buffer = m_vertexBuffer;
    if (!buffer)
        return;

    const hkxVertexDescription::ElementDecl* positionDecl = buffer->getVertexDesc().getElementDecl(1, 0);
    int numVerts = buffer->getNumVertices();
    if (!positionDecl || numVerts <= 0)
        return;

    hkVector4f* vertexData = static_cast<hkVector4f*>(buffer->getVertexDataPtr(*positionDecl));
    int oldSize = verticesInOut.getSize();
    unsigned int byteStride = positionDecl->m_byteStride;
    int newSize = oldSize + numVerts;
    int capacity = verticesInOut.getCapacity();
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkResult result;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &verticesInOut, reserveSize, sizeof(hkVector4f));
        (void)result;
    }

    verticesInOut.setSizeUnchecked(newSize);
    for (int i = 0; i < numVerts; ++i)
    {
        verticesInOut[oldSize + i].load4(reinterpret_cast<const float*>(vertexData));
        vertexData = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(vertexData) + byteStride);
    }
}
}   // namespace f4m_141a9a9f0

// @f4 0x141a9af60
// hkRefPtr<hkxMaterial>::operator=   hkrefptr.inl:73
namespace f4m_141a9af70 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a9af70)

struct hkRefObj_141a9af70 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141a9af70*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141a9af70 {
    const hkRefObj_141a9af70* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_141a9af70& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141a9af70(hkRefPtr_141a9af70* a, const hkRefPtr_141a9af70& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_141a9af70

// @f4 0x141a9b000
// hkRefPtr<hkxVertexBuffer>::operator=   hkrefptr.inl:73
namespace f4m_141a9b010 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a9b010)

struct hkRefObj_141a9b010 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141a9b010*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141a9b010 {
    const hkRefObj_141a9b010* m_pntr;

    void hkRefPtr_op_assign_2(const hkRefPtr_141a9b010& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141a9b010(hkRefPtr_141a9b010* a, const hkRefPtr_141a9b010& b) {
    a->hkRefPtr_op_assign_2(b);
}
}   // namespace f4m_141a9b010

// @f4 0x141a9b150
// hkArrayBase<hkRefPtr<hkxIndexBuffer> >::_pushBack   hkarray.inl:274
namespace f4m_141a9b160 {
// src: PC_PDB_2019 0x141a9b160
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkxIndexBuffer : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkxIndexBuffer>>;
}   // namespace f4m_141a9b160

// @f4 0x141a9b1e0
// hkArrayBase<hkMeshBoneIndexMapping>::_reserve   hkarray.inl:76
namespace f4m_141a9b1f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a9b1f0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9b1f0
template <>
hkResult hkArrayBase<Elem_141a9b1f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a9b1f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a9b1f0

// @f4 0x141a9b230
// hkArrayBase<hkMeshBoneIndexMapping>::_setSize   hkarray.inl:310
namespace f4m_141a9b240 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a9b240
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMeshBoneIndexMapping
{
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

template void hkArrayBase<hkMeshBoneIndexMapping>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141a9b240

// @f4 0x141a9b330
// hkxVertexDescription::getElementDecl   hkxvertexdescription.inl:37
namespace f4m_141a9b340 {
// src: PC_PDB_2019 0x141a9b340
struct hkxVertexDescription {
  struct ElementDecl { char pad[6]; unsigned short m_usage; char pad2[16]; };
  ElementDecl* m_data;
  int m_size;
  int m_cap;
  ElementDecl* getElementDecl(unsigned short usage, int index);
};
hkxVertexDescription::ElementDecl* hkxVertexDescription::getElementDecl(unsigned short usage, int index)
{
  int found = 0;
  int i = 0;
  for (long long k = 0; k < m_size; i++, k++) {
    if (m_data[i].m_usage == usage) {
      if (found == index) return &m_data[i];
      found++;
    }
  }
  return 0;
}
}   // namespace f4m_141a9b340

// @f4 0x141a9b390
// hkxVertexDescription::getElementDecl   hkxvertexdescription.inl:62
namespace f4m_141a9b3a0 {
// src: Havok 2014.1.0 SDK, Common/SceneData/Mesh/hkxVertexDescription.h and hkxVertexDescription.inl,
// Common/Base/Container/Array/hkArray.h and hkArray.inl, Common/Base/Container/String/hkStringPtr.h,
// Common/Base/Container/hkContainerAllocators.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkBool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }

private:
    STORAGE m_storage;
};

class hkStringPtr
{
private:
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase
{
public:
    T& operator[](int i);
    int getSize() const;

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline T& hkArrayBase<T>::operator[](int i)
{
    return m_data[i];
}

template <typename T>
inline int hkArrayBase<T>::getSize() const
{
    return m_size;
}

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
};

class hkxVertexDescription
{
public:
    enum DataType
    {
    };

    enum DataUsage
    {
    };

    struct ElementDecl
    {
        hkUint32 m_byteOffset;
        hkEnum<DataType, hkUint16> m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        hkUint32 m_byteStride;
        hkUint8 m_numElements;
        hkStringPtr m_channelID;
    };

    // src: PC_PDB_2019 0x141a9b3a0
    const ElementDecl* getElementDecl(DataUsage usage, int index) const;
    ElementDecl* getElementDecl(DataUsage usage, int index);

    hkArray<struct ElementDecl> m_decls;
};

inline hkxVertexDescription::ElementDecl* hkxVertexDescription::getElementDecl(DataUsage usage, int index)
{
    int numDecl = 0;
    for (int di = 0; di < m_decls.getSize(); ++di)
    {
        if (m_decls[di].m_usage == usage)
        {
            if (numDecl == index)
            {
                return &m_decls[di];
            }
            else
            {
                ++numDecl;
            }
        }
    }
    return 0;
}

// src: PC_PDB_2019 0x141a9b3a0 (function name)
// src: PDB 1.10.155 (parameter names)
const hkxVertexDescription::ElementDecl* hkxVertexDescription::getElementDecl(DataUsage usage, int index) const
{
    return const_cast<hkxVertexDescription*>(this)->getElementDecl(usage, index);
}
}   // namespace f4m_141a9b3a0

// @f4 0x141a9b450
// hkArray<hkRefPtr<hkxIndexBuffer>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a9b460 {
// src: PC_PDB_2019 0x141a9b460
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkxIndexBuffer : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141a9b460
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>;
}   // namespace f4m_141a9b460

// @f4 0x141a9b4e0
// hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141a9b4f0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    // src: PC_PDB_2019 0x141a9b4f0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMeshBoneIndexMapping
{
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

template void hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_141a9b4f0
