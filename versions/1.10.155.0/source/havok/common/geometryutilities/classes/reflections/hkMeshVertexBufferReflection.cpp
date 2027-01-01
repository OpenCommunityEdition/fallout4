#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"

extern const hkClass hkVertexFormatClass;
extern const hkClass hkVertexFormatElementClass;
extern const hkClass hkMeshVertexBufferClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkVertexFormatElementTypeInfo;
extern const hkTypeInfo hkVertexFormatTypeInfo;

static const hkInternalClassEnumItem hkMeshVertexBufferFlagsEnumItems[] = {
    {1, "ACCESS_READ"},
    {2, "ACCESS_WRITE"},
    {3, "ACCESS_READ_WRITE"},
    {4, "ACCESS_WRITE_DISCARD"},
    {8, "ACCESS_ELEMENT_ARRAY"},
};

static const hkInternalClassEnumItem hkMeshVertexBufferLockResultEnumItems[] = {
    {0, "RESULT_FAILURE"},
    {1, "RESULT_SUCCESS"},
    {2, "RESULT_IN_USE"},
};

static const hkInternalClassEnum hkMeshVertexBufferEnums[] = {
    {"Flags", hkMeshVertexBufferFlagsEnumItems, 5, 0, 0},
    {"LockResult", hkMeshVertexBufferLockResultEnumItems, 3, 0, 0},
};

const hkClassEnum *hkMeshVertexBufferFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshVertexBufferEnums[0]);
const hkClassEnum *hkMeshVertexBufferLockResultEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshVertexBufferEnums[1]);

const hkClass hkMeshVertexBufferClass(
    "hkMeshVertexBuffer",
    &hkReferencedObjectClass,
    sizeof(hkMeshVertexBuffer),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMeshVertexBufferEnums),
    2,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkMeshVertexBuffer::staticClass() {
    return hkMeshVertexBufferClass;
}

static const hkInternalClassMember hkVertexFormat_ElementClass_Members[] = {
    {"dataType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkVertexFormat::Element, m_dataType), 0},
    {"numValues", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVertexFormat::Element, m_numValues), 0},
    {"usage", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkVertexFormat::Element, m_usage), 0},
    {"subUsage", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVertexFormat::Element, m_subUsage), 0},
    {"flags", 0, 0, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkVertexFormat::Element, m_flags), 0},
    {"pad", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkVertexFormat::Element, m_pad), 0},
};

const hkClass hkVertexFormatElementClass(
    "hkVertexFormatElement",
    0,
    sizeof(hkVertexFormat::Element),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkVertexFormat_ElementClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkVertexFormat::Element::staticClass() {
    return hkVertexFormatElementClass;
}

static void cleanupLoadedObjecthkVertexFormatElement(void *p) {
    static_cast<hkVertexFormat::Element *>(p)->~Element();
}

const hkTypeInfo hkVertexFormatElementTypeInfo(
    "hkVertexFormatElement",
    "!hkVertexFormat::Element",
    0,
    cleanupLoadedObjecthkVertexFormatElement,
    0,
    sizeof(hkVertexFormat::Element));

static const hkInternalClassEnumItem hkVertexFormatComponentTypeEnumItems[] = {
    {0, "TYPE_NONE"},
    {1, "TYPE_INT8"},
    {2, "TYPE_UINT8"},
    {3, "TYPE_INT16"},
    {4, "TYPE_UINT16"},
    {5, "TYPE_INT32"},
    {6, "TYPE_UINT32"},
    {7, "TYPE_UINT8_DWORD"},
    {8, "TYPE_ARGB32"},
    {9, "TYPE_FLOAT16"},
    {10, "TYPE_FLOAT32"},
    {11, "TYPE_VECTOR4"},
    {12, "TYPE_LAST"},
};

static const hkInternalClassEnumItem hkVertexFormatComponentUsageEnumItems[] = {
    {0, "USAGE_NONE"},
    {1, "USAGE_POSITION"},
    {2, "USAGE_NORMAL"},
    {3, "USAGE_COLOR"},
    {4, "USAGE_TANGENT"},
    {5, "USAGE_BINORMAL"},
    {6, "USAGE_BLEND_MATRIX_INDEX"},
    {7, "USAGE_BLEND_WEIGHTS"},
    {8, "USAGE_BLEND_WEIGHTS_LAST_IMPLIED"},
    {9, "USAGE_TEX_COORD"},
    {10, "USAGE_POINT_SIZE"},
    {11, "USAGE_USER"},
    {12, "USAGE_LAST"},
};

static const hkInternalClassEnumItem hkVertexFormatHintFlagsEnumItems[] = {
    {1, "FLAG_READ"},
    {2, "FLAG_WRITE"},
    {4, "FLAG_DYNAMIC"},
    {8, "FLAG_NOT_SHARED"},
};

static const hkInternalClassEnumItem hkVertexFormatSharingTypeEnumItems[] = {
    {0, "SHARING_ALL_SHARED"},
    {1, "SHARING_ALL_NOT_SHARED"},
    {2, "SHARING_MIXTURE"},
};

static const hkInternalClassEnum hkVertexFormatEnums[] = {
    {"ComponentType", hkVertexFormatComponentTypeEnumItems, 13, 0, 0},
    {"ComponentUsage", hkVertexFormatComponentUsageEnumItems, 13, 0, 0},
    {"HintFlags", hkVertexFormatHintFlagsEnumItems, 4, 0, 0},
    {"SharingType", hkVertexFormatSharingTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkVertexFormatComponentTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkVertexFormatEnums[0]);
const hkClassEnum *hkVertexFormatComponentUsageEnum = reinterpret_cast<const hkClassEnum *>(&hkVertexFormatEnums[1]);
const hkClassEnum *hkVertexFormatHintFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkVertexFormatEnums[2]);
const hkClassEnum *hkVertexFormatSharingTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkVertexFormatEnums[3]);

static const hkInternalClassMember hkVertexFormatClass_Members[] = {
    {"elements", &hkVertexFormatElementClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 32, 0, HK_OFFSET_OF(hkVertexFormat, m_elements), 0},
    {"numElements", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVertexFormat, m_numElements), 0},
};

const hkClass hkVertexFormatClass(
    "hkVertexFormat",
    0,
    sizeof(hkVertexFormat),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkVertexFormatEnums),
    4,
    reinterpret_cast<const hkClassMember *>(hkVertexFormatClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkVertexFormat::staticClass() {
    return hkVertexFormatClass;
}

static void finishLoadedObjecthkVertexFormat(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkVertexFormat(f);
}

static void cleanupLoadedObjecthkVertexFormat(void *p) {
    static_cast<hkVertexFormat *>(p)->~hkVertexFormat();
}

const hkTypeInfo hkVertexFormatTypeInfo(
    "hkVertexFormat",
    "!hkVertexFormat",
    finishLoadedObjecthkVertexFormat,
    cleanupLoadedObjecthkVertexFormat,
    0,
    sizeof(hkVertexFormat));
