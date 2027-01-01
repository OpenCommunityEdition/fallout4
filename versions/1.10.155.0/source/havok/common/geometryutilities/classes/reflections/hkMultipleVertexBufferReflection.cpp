#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/multiplevertexbuffer/hkmultiplevertexbuffer.h"

extern const hkClass hkMultipleVertexBufferClass;
extern const hkClass hkMultipleVertexBufferVertexBufferInfoClass;
extern const hkClass hkMultipleVertexBufferElementInfoClass;
extern const hkClass hkMultipleVertexBufferLockedElementClass;
extern const hkClass hkMeshVertexBufferClass;
extern const hkTypeInfo hkMultipleVertexBufferVertexBufferInfoTypeInfo;
extern const hkTypeInfo hkMultipleVertexBufferElementInfoTypeInfo;
extern const hkTypeInfo hkMultipleVertexBufferLockedElementTypeInfo;
extern const hkClass hkVertexFormatClass;
extern const hkClass hkMemoryMeshVertexBufferClass;
extern const hkTypeInfo hkMultipleVertexBufferTypeInfo;

static const hkInternalClassMember hkMultipleVertexBuffer_VertexBufferInfoClass_Members[] = {
    {"vertexBuffer", &hkMeshVertexBufferClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::VertexBufferInfo, m_vertexBuffer), 0},
    {"lockedVertices", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMultipleVertexBuffer::VertexBufferInfo, m_lockedVertices), 0},
    {"isLocked", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::VertexBufferInfo, m_isLocked), 0},
};

const hkClass hkMultipleVertexBufferVertexBufferInfoClass(
    "hkMultipleVertexBufferVertexBufferInfo",
    0,
    sizeof(hkMultipleVertexBuffer::VertexBufferInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMultipleVertexBuffer_VertexBufferInfoClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkMultipleVertexBuffer::VertexBufferInfo::staticClass() {
    return hkMultipleVertexBufferVertexBufferInfoClass;
}

static void finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMultipleVertexBuffer::VertexBufferInfo(f);
}

static void cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo(void *p) {
    static_cast<hkMultipleVertexBuffer::VertexBufferInfo *>(p)->~VertexBufferInfo();
}

const hkTypeInfo hkMultipleVertexBufferVertexBufferInfoTypeInfo(
    "hkMultipleVertexBufferVertexBufferInfo",
    "!hkMultipleVertexBuffer::VertexBufferInfo",
    finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo,
    cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo,
    0,
    sizeof(hkMultipleVertexBuffer::VertexBufferInfo));

static const hkInternalClassMember hkMultipleVertexBuffer_ElementInfoClass_Members[] = {
    {"vertexBufferIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::ElementInfo, m_vertexBufferIndex), 0},
    {"elementIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::ElementInfo, m_elementIndex), 0},
};

const hkClass hkMultipleVertexBufferElementInfoClass(
    "hkMultipleVertexBufferElementInfo",
    0,
    sizeof(hkMultipleVertexBuffer::ElementInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMultipleVertexBuffer_ElementInfoClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkMultipleVertexBuffer::ElementInfo::staticClass() {
    return hkMultipleVertexBufferElementInfoClass;
}

static void cleanupLoadedObjecthkMultipleVertexBufferElementInfo(void *p) {
    static_cast<hkMultipleVertexBuffer::ElementInfo *>(p)->~ElementInfo();
}

const hkTypeInfo hkMultipleVertexBufferElementInfoTypeInfo(
    "hkMultipleVertexBufferElementInfo",
    "!hkMultipleVertexBuffer::ElementInfo",
    0,
    cleanupLoadedObjecthkMultipleVertexBufferElementInfo,
    0,
    sizeof(hkMultipleVertexBuffer::ElementInfo));

static const hkInternalClassMember hkMultipleVertexBuffer_LockedElementClass_Members[] = {
    {"vertexBufferIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_vertexBufferIndex), 0},
    {"elementIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_elementIndex), 0},
    {"lockedBufferIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_lockedBufferIndex), 0},
    {"vertexFormatIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_vertexFormatIndex), 0},
    {"lockFlags", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_lockFlags), 0},
    {"outputBufferIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_outputBufferIndex), 0},
    {"emulatedIndex", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer::LockedElement, m_emulatedIndex), 0},
};

const hkClass hkMultipleVertexBufferLockedElementClass(
    "hkMultipleVertexBufferLockedElement",
    0,
    sizeof(hkMultipleVertexBuffer::LockedElement),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMultipleVertexBuffer_LockedElementClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hkMultipleVertexBuffer::LockedElement::staticClass() {
    return hkMultipleVertexBufferLockedElementClass;
}

static void cleanupLoadedObjecthkMultipleVertexBufferLockedElement(void *p) {
    static_cast<hkMultipleVertexBuffer::LockedElement *>(p)->~LockedElement();
}

const hkTypeInfo hkMultipleVertexBufferLockedElementTypeInfo(
    "hkMultipleVertexBufferLockedElement",
    "!hkMultipleVertexBuffer::LockedElement",
    0,
    cleanupLoadedObjecthkMultipleVertexBufferLockedElement,
    0,
    sizeof(hkMultipleVertexBuffer::LockedElement));

const hkInternalClassMember hkMultipleVertexBuffer::Members[] = {
    {"vertexFormat", &hkVertexFormatClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_vertexFormat), 0},
    {"lockedElements", &hkMultipleVertexBufferLockedElementClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_lockedElements), 0},
    {"lockedBuffer", &hkMemoryMeshVertexBufferClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_lockedBuffer), 0},
    {"elementInfos", &hkMultipleVertexBufferElementInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_elementInfos), 0},
    {"vertexBufferInfos", &hkMultipleVertexBufferVertexBufferInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_vertexBufferInfos), 0},
    {"numVertices", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_numVertices), 0},
    {"isLocked", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_isLocked), 0},
    {"updateCount", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_updateCount), 0},
    {"writeLock", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_writeLock), 0},
    {"isSharable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_isSharable), 0},
    {"constructionComplete", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMultipleVertexBuffer, m_constructionComplete), 0},
};

const hkClass hkMultipleVertexBufferClass(
    "hkMultipleVertexBuffer",
    &hkMeshVertexBufferClass,
    sizeof(hkMultipleVertexBuffer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMultipleVertexBuffer::Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkMultipleVertexBuffer::staticClass() {
    return hkMultipleVertexBufferClass;
}

static void finishLoadedObjecthkMultipleVertexBuffer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMultipleVertexBuffer(f);
}

static void cleanupLoadedObjecthkMultipleVertexBuffer(void *p) {
    static_cast<hkMultipleVertexBuffer *>(p)->~hkMultipleVertexBuffer();
}

static const void *getVtablehkMultipleVertexBuffer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMultipleVertexBuffer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMultipleVertexBuffer(f);
    return u.pointer;
}

const hkTypeInfo hkMultipleVertexBufferTypeInfo(
    "hkMultipleVertexBuffer",
    "!hkMultipleVertexBuffer",
    finishLoadedObjecthkMultipleVertexBuffer,
    cleanupLoadedObjecthkMultipleVertexBuffer,
    getVtablehkMultipleVertexBuffer(),
    sizeof(hkMultipleVertexBuffer));
