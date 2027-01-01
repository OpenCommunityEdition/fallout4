#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>

// @f4 0x141f5daa0
// hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer   hkmemorymeshvertexbuffer.cpp:24
namespace f4m_141f5dab0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    unsigned int m_memSizeAndRefCount;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
};

class hkVertexFormat
{
public:
    hkVertexFormat() throw();
    char data[0x104];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
    char m_bool;
};

template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer();

    hkVertexFormat m_format;                // 0x10
    int m_elementOffsets[32];               // 0x114
    hkArray<unsigned char> m_memory;        // 0x198
    int m_vertexStride;                     // 0x1a8
    hkBool m_locked;                          // 0x1ac
    int m_numVertices;                      // 0x1b0
    hkBool m_isBigEndian;                     // 0x1b4
    hkBool m_isSharable;                      // 0x1b5
};

// src: PC_PDB_2019 0x141f5dab0
hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer()
    : m_locked(false), m_numVertices(0), m_isBigEndian(false), m_isSharable(true)
{
    m_vertexStride = 0;
}
}   // namespace f4m_141f5dab0

// @f4 0x141f5dba0
// hkMemoryMeshVertexBuffer::~hkMemoryMeshVertexBuffer   hkmemorymeshvertexbuffer.cpp:232
namespace f4m_141f5dbb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    int m1a0; // +0x1a0
    int m1a4; // +0x1a4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea3da8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkMemoryMeshVertexBuffer_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea3da8;
    int value = (&apArg1->m1a4)[0];
    apArg1->m1a0 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m198, value & 0x3fffffff);
    }
    apArg1->m198 = 0;
    apArg1->m1a4 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f5dbb0

// @f4 0x141f5dc20
// hkMemoryMeshVertexBuffer::lock   hkmemorymeshvertexbuffer.cpp:261
namespace f4m_141f5dc30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac; // +0x1ac
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

void hkMemoryMeshVertexBuffer_getLockedVertices(Object*, int, int, void*);

int hkMemoryMeshVertexBuffer_lock(Object* apArg1, Object2* apArg2, void* apArg3)
{
    if (apArg1->m1ac != 0)
    {
        return 0;
    }
    hkMemoryMeshVertexBuffer_getLockedVertices(apArg1, apArg2->m0, apArg2->m4, apArg3);
    apArg1->m1ac = 1;
    return 1;
}
}   // namespace f4m_141f5dc30

// @f4 0x141f5dc60
// hkMemoryMeshVertexBuffer::partialLock   hkmemorymeshvertexbuffer.cpp:299
namespace f4m_141f5dc70 {
struct hkVertexFormat
{
	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint32 m_flags;
	};

	Element m_elements[32];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
	enum LockResult
	{
		RESULT_FAILURE = 0,
		RESULT_OK = 1
	};

	struct LockInput
	{
		int m_startVertex;
		int m_numVertices;
		hkBool m_noWait;
		hkBool m_contiguousAccess;
		int m_lockFlags;
	};

	struct PartialLockInput
	{
		int m_numLockFlags;
		int m_elementIndices[32];
		hkUint8 m_lockFlags[32];
	};

	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			hkVertexFormat::Element m_element;
		};

		Buffer m_buffers[32];
		int m_numBuffers;
		int m_numVertices;
		hkBool m_isInterleaved;
	};

	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput,
	                               LockedVertices& lockedOut) = 0;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput,
	                               LockedVertices& lockedOut);

private:
	hkVertexFormat m_format;
	int m_elementOffsets[32];
	hkArray<hkUint8, hkContainerHeapAllocator> m_memory;
	int m_vertexStride;
	hkBool m_locked;
	int m_numVertices;
	hkBool m_isBigEndian;
	hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5dc70
hkMeshVertexBuffer::LockResult hkMemoryMeshVertexBuffer::partialLock(const LockInput& input,
                                                                     const PartialLockInput& partialInput,
                                                                     LockedVertices& lockedOut)
{
	if (m_locked)
	{
		return RESULT_FAILURE;
	}

	int numVertices = input.m_numVertices;
	if (numVertices < 0)
	{
		numVertices = m_numVertices - input.m_startVertex;
	}

	hkUint8* base = m_memory.begin() + m_vertexStride * input.m_startVertex;
	lockedOut.m_isInterleaved = true;
	lockedOut.m_numVertices = numVertices;
	int numBuffers = partialInput.m_numLockFlags;
	lockedOut.m_numBuffers = numBuffers;

	for (int i = 0; i < numBuffers; ++i)
	{
		int idx = partialInput.m_elementIndices[i];
		LockedVertices::Buffer& buf = lockedOut.m_buffers[i];
		buf.m_start = base + m_elementOffsets[idx];
		buf.m_stride = m_vertexStride;
		buf.m_element = m_format.m_elements[idx];
	}

	m_locked = true;
	return RESULT_OK;
}
}   // namespace f4m_141f5dc70

// @f4 0x141f5dd20
// hkMemoryMeshVertexBuffer::getElementVectorArray   hkmemorymeshvertexbuffer.cpp:356
namespace f4m_141f5dd30 {
// Result of an operation that can fail.
struct hkResult
{
    hkResult() {}
    ~hkResult() {}

    unsigned char m_result;   // 0x00
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

// Helpers that read and write vertex arrays.
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, float* data);
};

// Vertex buffer held in main memory.
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                       int elementIndex, const float* data);
};

// src: PC_PDB_2019 0x141f5dd30
void hkMemoryMeshVertexBuffer::setElementVectorArray(
    const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const float* data)
{
    hkMeshVertexBufferUtil::getElementVectorArray(lockedVertices, elementIndex, const_cast<float*>(data));
}
}   // namespace f4m_141f5dd30

// @f4 0x141f5dd40
// hkMemoryMeshVertexBuffer::setElementVectorArray   hkmemorymeshvertexbuffer.cpp:361
namespace f4m_141f5dd50 {
// src: PC_PDB_2019 0x141f5dd50
// Forwards to the shared vertex-buffer utility; the returned hkResult is ignored.

namespace hkMeshVertexBuffer
{
    struct LockedVertices
    {
        int m_numBuffers;
        int m_numVertices;
    };
}

struct hkResult
{
    enum Result
    {
        HK_FAILURE = 0,
        HK_SUCCESS = 1
    };

    Result m_result;

    hkResult() : m_result(HK_SUCCESS) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
};

struct hkMeshVertexBufferUtil
{
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, const float* data);
};

class hkMemoryMeshVertexBuffer
{
public:
    void hkMemoryMeshVertexBuffer_setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                       int elementIndex, const float* data);
};

void hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer_setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                             int elementIndex, const float* data)
{
    hkMeshVertexBufferUtil::setElementVectorArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5dd50

// @f4 0x141f5dd60
// hkMemoryMeshVertexBuffer::getElementIntArray   hkmemorymeshvertexbuffer.cpp:366
namespace f4m_141f5dd70 {
// Result of an operation that can fail.
struct hkResult
{
    hkResult() {}
    ~hkResult() {}

    unsigned char m_result;   // 0x00
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

// Helpers that read and write vertex arrays.
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                       int elementIndex, int* data);
};

// Vertex buffer held in main memory.
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                    int elementIndex, const int* data);
};

// src: PC_PDB_2019 0x141f5dd70
void hkMemoryMeshVertexBuffer::setElementIntArray(
    const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::getElementIntArray(lockedVertices, elementIndex, const_cast<int*>(data));
}
}   // namespace f4m_141f5dd70

// @f4 0x141f5dd80
// hkMemoryMeshVertexBuffer::setElementIntArray   hkmemorymeshvertexbuffer.cpp:371
namespace f4m_141f5dd90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data);
};

class hkMemoryMeshVertexBuffer
{
public:
    void setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data);
};

// src: PC_PDB_2019 0x141f5dd90
void hkMemoryMeshVertexBuffer::setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::setElementIntArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5dd90

// @f4 0x141f5dda0
// hkMemoryMeshVertexBuffer::unlock   hkmemorymeshvertexbuffer.cpp:350
namespace f4m_141f5ddb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac; // +0x1ac
};


void hkMemoryMeshVertexBuffer_unlock(Object* apArg1)
{
    apArg1->m1ac = 0;
}
}   // namespace f4m_141f5ddb0

// @f4 0x141f5de80
// hkMemoryMeshVertexBuffer::getLockedVerticesBuffer   hkmemorymeshvertexbuffer.cpp:341
namespace f4m_141f5de90 {
void hkMemoryMeshVertexBuffer_getLockedVerticesBuffer(int64_t argument1,int argument2,int64_t *argument3)
{
  *argument3 = (int64_t)*(int *)(argument1 + 0x114 + (int64_t)argument2 * 4) +
             *(int64_t *)(argument1 + 0x198);
  *(uint32_t *)(argument3 + 1) = *(uint32_t *)(argument1 + 0x1a8);
  *(uint64_t *)((int64_t)argument3 + 0xc) = *(uint64_t *)(argument1 + 0x10 + (int64_t)argument2 * 8)
  ;
  return;
}
}   // namespace f4m_141f5de90

// @f4 0x141f5deb0
// hkMemoryMeshVertexBuffer::getLockedVertices   hkmemorymeshvertexbuffer.cpp:274
namespace f4m_141f5dec0 {
struct Element { unsigned char unk00[8]; };
struct hkVertexFormat
{
    Element m_elements[32];
    int m_numElements;
};
struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        struct Buffer
        {
            const char* m_start;
            int m_strideInBytes;
            Element m_element;
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
    };
};
class hkMemoryMeshVertexBuffer
{
public:
    void* vtbl;
    char unk08[8];
    hkVertexFormat m_format;
    int m_elementOffsets[32];
    char unk194[4];
    char* m_memory;
    char unk1a0[8];
    int m_vertexStride;
    char unk1ac[4];
    int m_numVertices;
    void hkMemoryMeshVertexBuffer_getLockedVertices(int startVertex, int numVertices, hkMeshVertexBuffer::LockedVertices& lockedVerticesOut);
};
// src: PC_PDB_2019 0x141f5dec0
void hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer_getLockedVertices(int startVertex, int numVertices, hkMeshVertexBuffer::LockedVertices& lockedVerticesOut)
{
    if (numVertices < 0)
        numVertices = m_numVertices - startVertex;
    const char* base = m_memory + m_vertexStride * startVertex;
    lockedVerticesOut.m_isInterleaved = true;
    lockedVerticesOut.m_numVertices = numVertices;
    int n = m_format.m_numElements;
    lockedVerticesOut.m_numBuffers = n;
    for (int i = 0; i < n; i++)
    {
        hkMeshVertexBuffer::LockedVertices::Buffer& b = lockedVerticesOut.m_buffers[i];
        b.m_start = base + m_elementOffsets[i];
        b.m_strideInBytes = m_vertexStride;
        b.m_element = m_format.m_elements[i];
    }
}
}   // namespace f4m_141f5dec0

// @f4 0x141f5df50
// hkMemoryMeshVertexBuffer::setVertexFormat   hkmemorymeshvertexbuffer.cpp:126
namespace f4m_141f5df60 {
extern void hkVertexFormat_op_assign(uint64_t);
extern uint64_t hkVertexFormat_calculateSharingType(uint64_t);
extern uint64_t hkMemoryMeshVertexBuffer_calculateElementOffsets(uint64_t, uint64_t);

void hkMemoryMeshVertexBuffer_setVertexFormat(int64_t argument1,uint64_t argument2)
{
  uint32_t value1;
  int value2;

  hkVertexFormat_op_assign((uint64_t)(argument1 + 0x10));
  *(uint32_t *)(argument1 + 0x1b0) = 0;
  value1 = (uint32_t)hkMemoryMeshVertexBuffer_calculateElementOffsets((uint64_t)(argument2), (uint64_t)(argument1 + 0x114));
  *(uint32_t *)(argument1 + 0x1a8) = value1;
  value2 = (int)hkVertexFormat_calculateSharingType((uint64_t)(argument2));
  *(bool *)(argument1 + 0x1b5) = value2 == 0;
  return;
}
}   // namespace f4m_141f5df60

// @f4 0x141f5dfb0
// hkMemoryMeshVertexBuffer::setNumVerticesAndZero   hkmemorymeshvertexbuffer.cpp:139
namespace f4m_141f5dfc0 {
// Havok 2014.1: hkMeshVertexBuffer.h

struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices;
		struct LockInput;
		struct PartialLockInput;
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		hkMeshVertexBuffer() {}

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

// Havok 2014.1: hkMemoryMeshVertexBuffer.h
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
	public:
		hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
		virtual ~hkMemoryMeshVertexBuffer();

		void setNumVerticesAndZero(int numVertices);


		virtual void getVertexFormat( hkVertexFormat& formatOut );
		virtual int getNumVertices() { return m_numVertices; }
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut );
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
		virtual void unlock( const LockedVertices& lockedVertices );
		virtual hkMeshVertexBuffer* clone();
		virtual bool isSharable() { return m_isSharable; }

	protected:
		struct hkVertexFormat m_format;
		int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
		hkArray<hkUint8> m_memory;
		int m_vertexStride;
		hkBool m_locked;
		int m_numVertices;
		hkBool m_isBigEndian;
		hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5dfc0
void hkMemoryMeshVertexBuffer::setNumVerticesAndZero(int numVertices)
{
	const int size = m_vertexStride * numVertices;
	const int alignedSize = (size + 15) & ~15;
	m_memory.setSize(alignedSize);
	hkString::memClear16(m_memory.begin(), alignedSize >> 4);
	m_numVertices = numVertices;
	m_memory.setSizeUnchecked(size);
}
}   // namespace f4m_141f5dfc0

// @f4 0x141f5e0a0
// hkMemoryMeshVertexBuffer::calculateElementOffsets   hkmemorymeshvertexbuffer.cpp:157
namespace f4m_141f5e0b0 {
typedef unsigned char hkUint8;

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE = 0,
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
        TYPE_VECTOR4,
        TYPE_LAST
    };

    struct Element
    {
        hkUint8 m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    enum { MAX_ELEMENTS = 32 };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

// Size in bytes of one value of each component type.
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[];

class hkMemoryMeshVertexBuffer
{
public:
    static int calculateElementOffsets(const hkVertexFormat& format, int offsets[]);
};

// src: PC_PDB_2019 0x141f5e0b0
int hkMemoryMeshVertexBuffer::calculateElementOffsets(const hkVertexFormat& format, int offsets[])
{
    const int numElements = format.m_numElements;
    int offset = 0;
    int maxAlign = 4;

    // Vector4 elements go first so they stay 16-byte aligned
    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType == hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            maxAlign = 16;
            offset += 16 * ele.m_numValues;
        }
    }

    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType != hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            int size;
            if (ele.m_dataType == hkVertexFormat::TYPE_ARGB32)
            {
                size = 4;
            }
            else
            {
                size = hkVertexFormat_s_dataTypeToSize[ele.m_dataType] * ele.m_numValues;
            }
            offset = (offset + size + 3) & ~3;
        }
    }

    return (offset + maxAlign - 1) & ~(maxAlign - 1);
}
}   // namespace f4m_141f5e0b0

// @f4 0x141f5e160
// hkMemoryMeshVertexBuffer::calculateElementOffset   hkmemorymeshvertexbuffer.cpp:194
namespace f4m_141f5e170 {
extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char unk04[4];
    };
    Element m_elements[32];
    int m_numElements;
};
class hkMemoryMeshVertexBuffer
{
public:
    static int hkMemoryMeshVertexBuffer_calculateElementOffset(const hkVertexFormat& format, unsigned char usage, int subUsage);
};
// src: PC_PDB_2019 0x141f5e170
int hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer_calculateElementOffset(const hkVertexFormat& format, unsigned char usage, int subUsage)
{
    int offset = 0;
    int n = format.m_numElements;
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        if (e.m_dataType == 0xb)
            offset += e.m_numValues << 4;
    }
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        int size;
        if (e.m_dataType == 0xb)
            continue;
        if (e.m_dataType == 8)
            size = 4;
        else
            size = hkVertexFormat_s_dataTypeToSize[e.m_dataType] * e.m_numValues;
        offset = (offset + size + 3) & ~3;
    }
    return -1;
}
}   // namespace f4m_141f5e170

// @f4 0x141f5e240
// hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer   hkmemorymeshvertexbuffer.cpp:36
namespace f4m_141f5e250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1ac];
    unsigned char m1b4; // +0x1b4
};

extern unsigned char DAT_142ea3da8[];
void hkMemoryMeshVertexBuffer_handleEndian(Object*, int);

void* hkMemoryMeshVertexBuffer_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea3da8;
    if (apArg2 != 0)
    {
        if (apArg1->m1b4 != 0)
        {
            hkMemoryMeshVertexBuffer_handleEndian(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace f4m_141f5e250

// @f4 0x141f5e280
// hkMemoryMeshVertexBuffer::handleEndian   hkmemorymeshvertexbuffer.cpp:50
namespace f4m_141f5e290 {
// src: PC_PDB_2019 0x141f5e290
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshVertexBuffer.cpp

class hkVertexFormat
{
public:
    enum ComponentType
    {
        TYPE_NONE = 0,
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
        TYPE_VECTOR4,
        TYPE_LAST
    };

    enum { MAX_ELEMENTS = 32 };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    void handleEndian();

    hkVertexFormat m_format;
    int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
    hkArray<hkUint8> m_memory;
    int m_vertexStride;
    hkBool m_locked;
    int m_numVertices;
    hkBool m_isBigEndian;
    hkBool m_isSharable;
};

void hkMemoryMeshVertexBuffer::handleEndian()
{
    hkUint8* vertex = m_memory.begin();
    for (int i = 0; i < m_numVertices; i++)
    {
        for (int j = 0; j < m_format.m_numElements; j++)
        {
            hkUint8* data = vertex + m_elementOffsets[j];

            for (int k = 0; k < m_format.m_elements[j].m_numValues; k++)
            {
                switch (m_format.m_elements[j].m_dataType)
                {
                    case hkVertexFormat::TYPE_INT16:
                    case hkVertexFormat::TYPE_UINT16:
                    case hkVertexFormat::TYPE_FLOAT16:
                        {
                            hkMath::swap(data[0], data[1]);
                            data += 2;
                            break;
                        }
                    case hkVertexFormat::TYPE_INT32:
                    case hkVertexFormat::TYPE_UINT32:
                    case hkVertexFormat::TYPE_UINT8_DWORD:
                    case hkVertexFormat::TYPE_ARGB32:
                    case hkVertexFormat::TYPE_FLOAT32:
                        {
                            hkMath::swap(data[0], data[3]);
                            hkMath::swap(data[1], data[2]);
                            data += 4;
                            break;
                        }
                    case hkVertexFormat::TYPE_VECTOR4:
                        {
                            hk_size_t n = 4;
                            do
                            {
                                hkMath::swap(data[0], data[3]);
                                hkMath::swap(data[1], data[2]);
                                data += 4;
                            } while (--n);
                            break;
                        }
                    default:
                        break;
                }
            }
        }
        vertex += m_vertexStride;
    }
}
}   // namespace f4m_141f5e290

// @f4 0x141f5e510
// hkMemoryMeshVertexBuffer::`scalar deleting destructor'
namespace f4m_141f5e520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshVertexBuffer_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f5e520(hkObj* self, uint32_t flags) {
    hkMemoryMeshVertexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5e520

// @f4 0x141f5e610
// hkMemoryMeshVertexBuffer::getVertexFormat   hkmemorymeshvertexbuffer.h:33
namespace f4m_141f5e620 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkVertexFormat_op_assign(void*, void*);

void hkMemoryMeshVertexBuffer_getVertexFormat(Object* apArg1, void* apArg2)
{
    hkVertexFormat_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_141f5e620

// @f4 0x141f5e620
// hkMemoryMeshVertexBuffer::isSharable   hkmemorymeshvertexbuffer.h:63
namespace f4m_141f5e630 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b5];
    unsigned char m1b5; // +0x1b5
};


bool hkMemoryMeshVertexBuffer_isSharable(Object* apArg1)
{
    return (apArg1->m1b5 != 0);
}
}   // namespace f4m_141f5e630
