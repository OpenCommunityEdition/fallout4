#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/hkxvertexbuffer.h"

extern const hkClass hkxVertexBufferClass;
extern const hkClass hkxVertexBufferVertexDataClass;
extern const hkTypeInfo hkxVertexBufferVertexDataTypeInfo;
extern const hkClass hkxVertexDescriptionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxVertexBufferTypeInfo;

static const hkInternalClassMember hkxVertexBuffer_VertexDataClass_Members[] = {
    {"vectorData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_vectorData), 0},
    {"floatData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_floatData), 0},
    {"uint32Data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_uint32Data), 0},
    {"uint16Data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_uint16Data), 0},
    {"uint8Data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_uint8Data), 0},
    {"numVerts", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_numVerts), 0},
    {"vectorStride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_vectorStride), 0},
    {"floatStride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_floatStride), 0},
    {"uint32Stride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_uint32Stride), 0},
    {"uint16Stride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_uint16Stride), 0},
    {"uint8Stride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer::VertexData, m_uint8Stride), 0},
};

const hkClass hkxVertexBufferVertexDataClass(
    "hkxVertexBufferVertexData",
    0,
    sizeof(hkxVertexBuffer::VertexData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexBuffer_VertexDataClass_Members),
    11,
    0,
    0,
    0,
    2);

const hkClass &hkxVertexBuffer::VertexData::staticClass() {
    return hkxVertexBufferVertexDataClass;
}

static void finishLoadedObjecthkxVertexBufferVertexData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexBuffer::VertexData(f);
}

static void cleanupLoadedObjecthkxVertexBufferVertexData(void *p) {
    static_cast<hkxVertexBuffer::VertexData *>(p)->~VertexData();
}

const hkTypeInfo hkxVertexBufferVertexDataTypeInfo(
    "hkxVertexBufferVertexData",
    "!hkxVertexBuffer::VertexData",
    finishLoadedObjecthkxVertexBufferVertexData,
    cleanupLoadedObjecthkxVertexBufferVertexData,
    0,
    sizeof(hkxVertexBuffer::VertexData));

const hkInternalClassMember hkxVertexBuffer::Members[] = {
    {"data", &hkxVertexBufferVertexDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer, m_data), 0},
    {"desc", &hkxVertexDescriptionClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexBuffer, m_desc), 0},
};

const hkClass hkxVertexBufferClass(
    "hkxVertexBuffer",
    &hkReferencedObjectClass,
    sizeof(hkxVertexBuffer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexBuffer::Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxVertexBuffer::staticClass() {
    return hkxVertexBufferClass;
}

static void finishLoadedObjecthkxVertexBuffer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexBuffer(f);
}

static void cleanupLoadedObjecthkxVertexBuffer(void *p) {
    static_cast<hkxVertexBuffer *>(p)->~hkxVertexBuffer();
}

static const void *getVtablehkxVertexBuffer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxVertexBuffer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxVertexBuffer(f);
    return u.pointer;
}

const hkTypeInfo hkxVertexBufferTypeInfo(
    "hkxVertexBuffer",
    "!hkxVertexBuffer",
    finishLoadedObjecthkxVertexBuffer,
    cleanupLoadedObjecthkxVertexBuffer,
    getVtablehkxVertexBuffer(),
    sizeof(hkxVertexBuffer));
