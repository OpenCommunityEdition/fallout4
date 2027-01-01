#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVertexSelectionInputClass;
extern const hkClassEnum *hclVertexSelectionInputVertexSelectionTypeEnum;
extern const hkTypeInfo hclVertexSelectionInputTypeInfo;

static const hkInternalClassEnumItem hclVertexSelectionInputVertexSelectionTypeEnumItems[] = {
    {0, "VERTEX_SELECTION_ALL"},
    {1, "VERTEX_SELECTION_NONE"},
    {2, "VERTEX_SELECTION_CHANNEL"},
    {3, "VERTEX_SELECTION_INVERSE_CHANNEL"},
};

static const hkInternalClassEnum hclVertexSelectionInputEnums[] = {
    {"VertexSelectionType", hclVertexSelectionInputVertexSelectionTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hclVertexSelectionInputVertexSelectionTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclVertexSelectionInputEnums[0]);

static const hkInternalClassMember hclVertexSelectionInputClass_Members[] = {
    {"type", 0, hclVertexSelectionInputVertexSelectionTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclVertexSelectionInput, m_type), 0},
    {"channelName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexSelectionInput, m_channelName), 0},
};

const hkClass hclVertexSelectionInputClass(
    "hclVertexSelectionInput",
    0,
    sizeof(hclVertexSelectionInput),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclVertexSelectionInputEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclVertexSelectionInputClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclVertexSelectionInput::staticClass() {
    return hclVertexSelectionInputClass;
}

static void finishLoadedObjecthclVertexSelectionInput(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclVertexSelectionInput(f);
}

static void cleanupLoadedObjecthclVertexSelectionInput(void *p) {
    static_cast<hclVertexSelectionInput *>(p)->~hclVertexSelectionInput();
}

const hkTypeInfo hclVertexSelectionInputTypeInfo(
    "hclVertexSelectionInput",
    "!hclVertexSelectionInput",
    finishLoadedObjecthclVertexSelectionInput,
    cleanupLoadedObjecthclVertexSelectionInput,
    0,
    sizeof(hclVertexSelectionInput));
