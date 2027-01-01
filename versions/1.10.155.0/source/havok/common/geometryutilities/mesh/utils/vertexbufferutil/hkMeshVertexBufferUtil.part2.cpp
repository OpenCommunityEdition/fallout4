#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x142001d00
// hkMeshVertexBufferUtil::convert   hkmeshvertexbufferutil.cpp:1597
namespace f4m_142001d10 {
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[12];

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4
    };

    enum ComponentUsage
    {
        USAGE_COLOR = 3
    };

    enum HintFlags
    {
        HINT_NONE = 0
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_hintFlags;

        int getSize() const
        {
            return m_dataType == TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[m_dataType] * m_numValues;
        }
    };
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil
{
public:
    typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int size, int numVertices);
    static void convert(const Buffer& src, const Buffer& dst, int numVertices);

private:
    static void copy(const Buffer& src, const Buffer& dst, int numVertices)
    {
        stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (src.m_element.getSize() + 3) & ~3,
                    numVertices);
    }
};

namespace
{
    typedef hkMeshVertexBuffer::LockedVertices::Buffer VertexBuffer;
}

void hkMeshVertexBufferUtil_convertUint8DwordToUint8(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to unsigned bytes.
void hkMeshVertexBufferUtil_convertUint8DwordToInt16(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to signed shorts.
void hkMeshVertexBufferUtil_convertInt16ToUint8Dword(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to packed bytes.
void hkMeshVertexBufferUtil_convertUint8DwordToArgb32(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to ARGB.
void hkMeshVertexBufferUtil_convertArgb32ToToFloat32(const VertexBuffer&, const VertexBuffer&, int); // ARGB to floats.
void hkMeshVertexBufferUtil_convertUint8DwordToFloat32(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to floats.
void hkMeshVertexBufferUtil_convertUint8ToUint8Dword(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to packed bytes.
void hkMeshVertexBufferUtil_convertUint8ToFloat32(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to floats.
void hkMeshVertexBufferUtil_convertUint8ToInt16(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to signed shorts.
void hkMeshVertexBufferUtil_convertUint8ToUint16(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to unsigned shorts.
void hkMeshVertexBufferUtil_convertFloat32ToUint8(const VertexBuffer&, const VertexBuffer&, int); // Floats to unsigned bytes.
void hkMeshVertexBufferUtil_convertInt16ToUint8(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to unsigned bytes.
void hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(const VertexBuffer&, const VertexBuffer&, int); // Floats to a larger float element.
void hkMeshVertexBufferUtil_convertFloat32ToVector4(const VertexBuffer&, const VertexBuffer&, int); // Floats to a vector.
void hkMeshVertexBufferUtil_convertVector4ToFloat32Floats(const VertexBuffer&, const VertexBuffer&, int, int); // Vector to floats.
void hkMeshVertexBufferUtil_convertFloat32ToArgb32(const VertexBuffer&, const VertexBuffer&, int);
int hkError_messageWarning(int id, const char* description, const char* file, int line); // hkError warning.

// src: registered symbol
void hkMeshVertexBufferUtil::convert(const Buffer& src, const Buffer& dst, int numVertices)
{
    const hkUint8 srcType = src.m_element.m_dataType.val();
    const hkUint8 dstType = dst.m_element.m_dataType.val();

    if (srcType == dstType)
    {
        const hkUint8 numValues = src.m_element.m_numValues;
        if (numValues == dst.m_element.m_numValues)
        {
            const int size = srcType == hkVertexFormat::TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[srcType] * numValues;
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if ((srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16) &&
        (dstType == hkVertexFormat::TYPE_INT16 || dstType == hkVertexFormat::TYPE_UINT16))
    {
        copy(src, dst, numVertices);
        return;
    }

    if (srcType == dstType)
    {
        const hkUint8 numValues = dst.m_element.m_numValues;
        if (src.m_element.m_numValues >= numValues)
        {
            const int size = dstType == hkVertexFormat::TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[dstType] * numValues;
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if (srcType == hkVertexFormat::TYPE_UINT8_DWORD)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return hkMeshVertexBufferUtil_convertUint8DwordToUint8(src, dst, numVertices);
        case hkVertexFormat::TYPE_INT16:
            return hkMeshVertexBufferUtil_convertUint8DwordToInt16(src, dst, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertUint8DwordToArgb32(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertUint8DwordToFloat32(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_UINT8)
    {
        switch (dst.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_INT16:
            return hkMeshVertexBufferUtil_convertUint8ToInt16(src, dst, numVertices);
        case hkVertexFormat::TYPE_UINT16:
            return hkMeshVertexBufferUtil_convertUint8ToUint16(src, dst, numVertices);
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertUint8ToUint8Dword(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertUint8ToFloat32(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16)
    {
        switch (dst.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_UINT8:
            hkMeshVertexBufferUtil_convertInt16ToUint8(src, dst, numVertices);
            break;
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertInt16ToUint8Dword(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_FLOAT32)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return hkMeshVertexBufferUtil_convertFloat32ToUint8(src, dst, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertFloat32ToArgb32(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(src, dst, numVertices);
        case hkVertexFormat::TYPE_VECTOR4:
            return hkMeshVertexBufferUtil_convertFloat32ToVector4(src, dst, numVertices);
        }
    }
    else if (src.m_element.m_dataType == hkVertexFormat::TYPE_VECTOR4 &&
             dst.m_element.m_dataType == hkVertexFormat::TYPE_FLOAT32 && src.m_element.m_numValues == 1)
    {
        return hkMeshVertexBufferUtil_convertVector4ToFloat32Floats(src, dst, dst.m_element.m_numValues, numVertices);
    }
    else
    {
        if (src.m_element.m_dataType == hkVertexFormat::TYPE_UINT32)
        {
            if (src.m_element.m_numValues == 1 && dstType == hkVertexFormat::TYPE_ARGB32)
            {
                return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, 4, numVertices);
            }
            if (src.m_element.m_numValues == 1 && src.m_element.m_usage == hkVertexFormat::USAGE_COLOR &&
                dstType == hkVertexFormat::TYPE_FLOAT32)
            {
                Buffer color = src;
                color.m_element.m_dataType = hkVertexFormat::TYPE_ARGB32;
                return hkMeshVertexBufferUtil_convertArgb32ToToFloat32(color, dst, numVertices);
            }
        }

        if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 1 &&
            dstType == hkVertexFormat::TYPE_UINT32)
        {
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, 4, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 1 &&
                 dstType == hkVertexFormat::TYPE_FLOAT32)
        {
            return hkMeshVertexBufferUtil_convertArgb32ToToFloat32(src, dst, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 4 &&
                 dstType == hkVertexFormat::TYPE_UINT8)
        {
            return hkMeshVertexBufferUtil_convertUint8DwordToUint8(src, dst, numVertices);
        }
        else
        {
            char message[512];
            hkErrStream stream(message, sizeof(message));
            stream << "Cannot convert vertex format from " << int(src.m_element.m_dataType) << " to "
                   << int(dst.m_element.m_dataType);
            hkError_messageWarning(0xabba4523, message, "Mesh\\Utils\\VertexBufferUtil\\hkMeshVertexBufferUtil.cpp", 1794);
        }
    }
}
}   // namespace f4m_142001d10

// @f4 0x142002180
// hkMeshVertexBufferUtil::isContiguous   hkmeshvertexbufferutil.cpp:1804
namespace f4m_142002190 {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
class hkVertexFormat {
public:
    struct Element {
        unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags, m_pad[3];
        int alignedSize() const {
            int size = m_dataType == 8 ? 4 : hkVertexFormat_s_dataTypeToSize[m_dataType]*m_numValues;
            return (size+3)&~3;
        }
    };
};
class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void *m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        } m_buffers[32];
        int m_numBuffers, m_numVertices;
        hkBool m_isInterleaved;
    };
};
typedef hkMeshVertexBuffer::LockedVertices LockedVertices;
typedef LockedVertices::Buffer Buffer;
extern bool hkMeshVertexBufferUtil_orderBuffers(const Buffer &,const Buffer &);
extern void hkAlgorithm_quickSortRecursive(Buffer *,int,int,bool (*)(const Buffer &,const Buffer &));
extern void hkString_memCpy(void *,const void *,int);
class hkMeshVertexBufferUtil {
public:
    static hkBool isContiguous(const LockedVertices &,void **,int &);
};
// src: PC_PDB_2019 0x142002190
hkBool hkMeshVertexBufferUtil::isContiguous(const LockedVertices &lockedVertices,void **startOut,int &dataSize) {
    const int count=lockedVertices.m_numBuffers;
    if (count<=0) return false;
    if (count==1) {
        *startOut=lockedVertices.m_buffers[0].m_start;
        dataSize=lockedVertices.m_buffers[0].m_element.alignedSize();
        return true;
    }
    hkLocalArray<Buffer> sorted(count);
    hkString_memCpy(sorted.begin(),lockedVertices.m_buffers,count*sizeof(Buffer));
    if (count>1) hkAlgorithm_quickSortRecursive(sorted.begin(),0,count-1,hkMeshVertexBufferUtil_orderBuffers);
    char *start=static_cast<char *>(sorted[0].m_start);
    char *cursor=start;
    for (int i=0; i<count; ++i) {
        const Buffer &b=lockedVertices.m_buffers[i];
        if (b.m_start!=cursor) return false;
        cursor+=b.m_element.alignedSize();
    }
    dataSize=static_cast<int>(cursor-start);
    *startOut=start;
    return true;
}
}   // namespace f4m_142002190

// @f4 0x142005070
// hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::~hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>   hklocalarray.h:54
namespace f4m_142005080 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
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

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    struct Implementation;

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
        {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytes)
    {
        const int numBytesAligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(p) + numBytesAligned == m_cur && m_firstNonLifoEnd != p)
        {
            m_cur = p;
        }
        else
        {
            slowBlockFree(p, numBytesAligned);
        }
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytes);

public:
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static __forceinline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * int(sizeof(T)) + 127) & ~127);
}

struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
    };
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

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

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void clear()
    {
        this->m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Gives the lifo stack memory back (the elements too if they are still in it), then the heap buffer if it grew.
    // src: PC_PDB_2019 0x142005080
    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::~hkLocalArray();
}   // namespace f4m_142005080
