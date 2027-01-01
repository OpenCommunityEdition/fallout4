#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"

extern const hkClass hkxVertexDescriptionClass;
extern const hkClass hkxVertexDescriptionElementDeclClass;
extern const hkTypeInfo hkxVertexDescriptionElementDeclTypeInfo;
extern const hkTypeInfo hkxVertexDescriptionTypeInfo;

static const hkInternalClassMember hkxVertexDescription_ElementDeclClass_Members[] = {
    {"byteOffset", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexDescription::ElementDecl, m_byteOffset), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkxVertexDescription::ElementDecl, m_type), 0},
    {"usage", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkxVertexDescription::ElementDecl, m_usage), 0},
    {"byteStride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexDescription::ElementDecl, m_byteStride), 0},
    {"numElements", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexDescription::ElementDecl, m_numElements), 0},
    {"channelID", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexDescription::ElementDecl, m_channelID), 0},
};

const hkClass hkxVertexDescriptionElementDeclClass(
    "hkxVertexDescriptionElementDecl",
    0,
    sizeof(hkxVertexDescription::ElementDecl),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexDescription_ElementDeclClass_Members),
    6,
    0,
    0,
    0,
    4);

const hkClass &hkxVertexDescription::ElementDecl::staticClass() {
    return hkxVertexDescriptionElementDeclClass;
}

static void finishLoadedObjecthkxVertexDescriptionElementDecl(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexDescription::ElementDecl(f);
}

static void cleanupLoadedObjecthkxVertexDescriptionElementDecl(void *p) {
    static_cast<hkxVertexDescription::ElementDecl *>(p)->~ElementDecl();
}

const hkTypeInfo hkxVertexDescriptionElementDeclTypeInfo(
    "hkxVertexDescriptionElementDecl",
    "!hkxVertexDescription::ElementDecl",
    finishLoadedObjecthkxVertexDescriptionElementDecl,
    cleanupLoadedObjecthkxVertexDescriptionElementDecl,
    0,
    sizeof(hkxVertexDescription::ElementDecl));

static const hkInternalClassEnumItem hkxVertexDescriptionDataTypeEnumItems[] = {
    {0, "HKX_DT_NONE"},
    {1, "HKX_DT_UINT8"},
    {2, "HKX_DT_INT16"},
    {3, "HKX_DT_UINT32"},
    {4, "HKX_DT_FLOAT"},
};

static const hkInternalClassEnumItem hkxVertexDescriptionDataUsageEnumItems[] = {
    {0, "HKX_DU_NONE"},
    {1, "HKX_DU_POSITION"},
    {2, "HKX_DU_COLOR"},
    {4, "HKX_DU_NORMAL"},
    {8, "HKX_DU_TANGENT"},
    {16, "HKX_DU_BINORMAL"},
    {32, "HKX_DU_TEXCOORD"},
    {64, "HKX_DU_BLENDWEIGHTS"},
    {128, "HKX_DU_BLENDINDICES"},
    {256, "HKX_DU_USERDATA"},
};

static const hkInternalClassEnum hkxVertexDescriptionEnums[] = {
    {"DataType", hkxVertexDescriptionDataTypeEnumItems, 5, 0, 0},
    {"DataUsage", hkxVertexDescriptionDataUsageEnumItems, 10, 0, 0},
};

const hkClassEnum *hkxVertexDescriptionDataTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxVertexDescriptionEnums[0]);
const hkClassEnum *hkxVertexDescriptionDataUsageEnum = reinterpret_cast<const hkClassEnum *>(&hkxVertexDescriptionEnums[1]);

static const hkInternalClassMember hkxVertexDescriptionClass_Members[] = {
    {"decls", &hkxVertexDescriptionElementDeclClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxVertexDescription, m_decls), 0},
};

const hkClass hkxVertexDescriptionClass(
    "hkxVertexDescription",
    0,
    sizeof(hkxVertexDescription),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxVertexDescriptionEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkxVertexDescriptionClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxVertexDescription::staticClass() {
    return hkxVertexDescriptionClass;
}

static void finishLoadedObjecthkxVertexDescription(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexDescription(f);
}

static void cleanupLoadedObjecthkxVertexDescription(void *p) {
    static_cast<hkxVertexDescription *>(p)->~hkxVertexDescription();
}

const hkTypeInfo hkxVertexDescriptionTypeInfo(
    "hkxVertexDescription",
    "!hkxVertexDescription",
    finishLoadedObjecthkxVertexDescription,
    cleanupLoadedObjecthkxVertexDescription,
    0,
    sizeof(hkxVertexDescription));
