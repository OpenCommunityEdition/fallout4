#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141e18a70
// hclBuffer::hclBuffer   hclbuffer.cpp:13
namespace f4m_141e18a80 {
// hclBuffer::hclBuffer (src: RTTI vtable name stored). Clears the element descriptors and
// resets both transforms to identity.

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() { memSizeAndRefCount = 0xffff0001; }
    virtual ~hkReferencedObject();
    uint32_t memSizeAndRefCount;  // +0x08
};

struct Matrix4 {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

class hclBuffer : public hkReferencedObject {
public:
    hclBuffer();
    virtual ~hclBuffer();

    void* positions;        // +0x10
    int32_t positionStride; // +0x18
    uint8_t positionType;   // +0x1c
    int32_t positionFlag;   // +0x20
    void* triangles;        // +0x28
    int32_t triangleCount;  // +0x30
    uint8_t triangleType;   // +0x34
    uint8_t triangleFlags;  // +0x35
    void* normals;          // +0x38
    int32_t normalStride;   // +0x40
    uint8_t normalType;     // +0x44
    int32_t normalFlag;     // +0x48
    void* tangents;         // +0x50
    int32_t tangentStride;  // +0x58
    uint8_t tangentType;    // +0x5c
    int32_t tangentFlag;    // +0x60
    void* bitangents;       // +0x68
    int32_t bitangentStride;// +0x70
    uint8_t bitangentType;  // +0x74
    int32_t bitangentFlag;  // +0x78
    Matrix4 transform0;     // +0x80
    Matrix4 transform1;     // +0xc0
};

hclBuffer::hclBuffer()
{
    positions = 0;
    positionStride = 0;
    positionType = 0;
    positionFlag = 0;
    triangles = 0;
    triangleCount = 0;
    triangleType = 0;
    triangleFlags = 0;
    normals = 0;
    normalStride = 0;
    normalType = 0;
    normalFlag = 0;
    tangents = 0;
    tangentStride = 0;
    tangentType = 0;
    tangentFlag = 0;
    bitangents = 0;
    bitangentStride = 0;
    bitangentType = 0;
    bitangentFlag = 0;
    transform0.col0 = DAT_143828620;
    transform0.col1 = DAT_143828630;
    transform0.col2 = DAT_143828640;
    transform0.col3 = DAT_143828650;
    transform1.col0 = DAT_143828620;
    transform1.col1 = DAT_143828630;
    transform1.col2 = DAT_143828640;
    transform1.col3 = DAT_143828650;
}
}   // namespace f4m_141e18a80

// @f4 0x141e18b40
// hclBuffer::~hclBuffer   hclbuffer.cpp:19
namespace f4m_141e18b50 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void hclBuffer_dtor(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141e18b50
