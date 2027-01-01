#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/hkxindexbuffer.h"

extern const hkClass hkxIndexBufferClass;
extern const hkClassEnum *hkxIndexBufferIndexTypeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxIndexBufferTypeInfo;

static const hkInternalClassEnumItem hkxIndexBufferIndexTypeEnumItems[] = {
    {0, "INDEX_TYPE_INVALID"},
    {1, "INDEX_TYPE_TRI_LIST"},
    {2, "INDEX_TYPE_TRI_STRIP"},
    {3, "INDEX_TYPE_TRI_FAN"},
    {4, "INDEX_TYPE_MAX_ID"},
};

static const hkInternalClassEnum hkxIndexBufferEnums[] = {
    {"IndexType", hkxIndexBufferIndexTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkxIndexBufferIndexTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxIndexBufferEnums[0]);

static const hkInternalClassMember hkxIndexBufferClass_Members[] = {
    {"indexType", 0, hkxIndexBufferIndexTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkxIndexBuffer, m_indexType), 0},
    {"indices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkxIndexBuffer, m_indices16), 0},
    {"indices32", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkxIndexBuffer, m_indices32), 0},
    {"vertexBaseOffset", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxIndexBuffer, m_vertexBaseOffset), 0},
    {"length", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxIndexBuffer, m_length), 0},
};

const hkClass hkxIndexBufferClass(
    "hkxIndexBuffer",
    &hkReferencedObjectClass,
    sizeof(hkxIndexBuffer),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxIndexBufferEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxIndexBufferClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hkxIndexBuffer::staticClass() {
    return hkxIndexBufferClass;
}

static void finishLoadedObjecthkxIndexBuffer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxIndexBuffer(f);
}

static void cleanupLoadedObjecthkxIndexBuffer(void *p) {
    static_cast<hkxIndexBuffer *>(p)->~hkxIndexBuffer();
}

static const void *getVtablehkxIndexBuffer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxIndexBuffer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxIndexBuffer(f);
    return u.pointer;
}

const hkTypeInfo hkxIndexBufferTypeInfo(
    "hkxIndexBuffer",
    "!hkxIndexBuffer",
    finishLoadedObjecthkxIndexBuffer,
    cleanupLoadedObjecthkxIndexBuffer,
    getVtablehkxIndexBuffer(),
    sizeof(hkxIndexBuffer));
