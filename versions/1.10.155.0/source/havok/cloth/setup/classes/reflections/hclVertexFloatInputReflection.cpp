#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVertexFloatInputClass;
extern const hkClassEnum *hclVertexFloatInputVertexFloatTypeEnum;
extern const hkTypeInfo hclVertexFloatInputTypeInfo;

static const hkInternalClassEnumItem hclVertexFloatInputVertexFloatTypeEnumItems[] = {
    {0, "VERTEX_FLOAT_CONSTANT"},
    {1, "VERTEX_FLOAT_CHANNEL"},
};

static const hkInternalClassEnum hclVertexFloatInputEnums[] = {
    {"VertexFloatType", hclVertexFloatInputVertexFloatTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hclVertexFloatInputVertexFloatTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclVertexFloatInputEnums[0]);

static const hkInternalClassMember hclVertexFloatInputClass_Members[] = {
    {"type", 0, hclVertexFloatInputVertexFloatTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclVertexFloatInput, m_type), 0},
    {"constantValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexFloatInput, m_constantValue), 0},
    {"channelName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexFloatInput, m_channelName), 0},
};

const hkClass hclVertexFloatInputClass(
    "hclVertexFloatInput",
    0,
    sizeof(hclVertexFloatInput),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclVertexFloatInputEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclVertexFloatInputClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVertexFloatInput::staticClass() {
    return hclVertexFloatInputClass;
}

static void finishLoadedObjecthclVertexFloatInput(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclVertexFloatInput(f);
}

static void cleanupLoadedObjecthclVertexFloatInput(void *p) {
    static_cast<hclVertexFloatInput *>(p)->~hclVertexFloatInput();
}

const hkTypeInfo hclVertexFloatInputTypeInfo(
    "hclVertexFloatInput",
    "!hclVertexFloatInput",
    finishLoadedObjecthclVertexFloatInput,
    cleanupLoadedObjecthclVertexFloatInput,
    0,
    sizeof(hclVertexFloatInput));
