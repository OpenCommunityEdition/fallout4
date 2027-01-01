#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshvertexbuffer.h"

extern const hkClass hkMemoryMeshVertexBufferClass;
extern const hkClass hkVertexFormatClass;
extern const hkClass hkMeshVertexBufferClass;
extern const hkTypeInfo hkMemoryMeshVertexBufferTypeInfo;

const hkInternalClassMember hkMemoryMeshVertexBuffer::Members[] = {
    {"format", &hkVertexFormatClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_format), 0},
    {"elementOffsets", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 32, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_elementOffsets), 0},
    {"memory", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_memory), 0},
    {"vertexStride", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_vertexStride), 0},
    {"locked", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_locked), 0},
    {"numVertices", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_numVertices), 0},
    {"isBigEndian", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_isBigEndian), 0},
    {"isSharable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshVertexBuffer, m_isSharable), 0},
};

const hkClass hkMemoryMeshVertexBufferClass(
    "hkMemoryMeshVertexBuffer",
    &hkMeshVertexBufferClass,
    sizeof(hkMemoryMeshVertexBuffer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryMeshVertexBuffer::Members),
    8,
    0,
    0,
    0,
    1);

const hkClass &hkMemoryMeshVertexBuffer::staticClass() {
    return hkMemoryMeshVertexBufferClass;
}

static void finishLoadedObjecthkMemoryMeshVertexBuffer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryMeshVertexBuffer(f);
}

static void cleanupLoadedObjecthkMemoryMeshVertexBuffer(void *p) {
    static_cast<hkMemoryMeshVertexBuffer *>(p)->~hkMemoryMeshVertexBuffer();
}

static const void *getVtablehkMemoryMeshVertexBuffer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryMeshVertexBuffer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryMeshVertexBuffer(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryMeshVertexBufferTypeInfo(
    "hkMemoryMeshVertexBuffer",
    "!hkMemoryMeshVertexBuffer",
    finishLoadedObjecthkMemoryMeshVertexBuffer,
    cleanupLoadedObjecthkMemoryMeshVertexBuffer,
    getVtablehkMemoryMeshVertexBuffer(),
    sizeof(hkMemoryMeshVertexBuffer));
