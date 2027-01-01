#include "havok/cloth/setup/types/hcledgeselectioninput.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclEdgeSelectionInputClass;
extern const hkClassEnum *hclEdgeSelectionInputEdgeSelectionTypeEnum;
extern const hkTypeInfo hclEdgeSelectionInputTypeInfo;

static const hkInternalClassEnumItem hclEdgeSelectionInputEdgeSelectionTypeEnumItems[] = {
    {0, "EDGE_SELECTION_ALL"},
    {1, "EDGE_SELECTION_NONE"},
    {2, "EDGE_SELECTION_CHANNEL"},
    {3, "EDGE_SELECTION_INVERSE_CHANNEL"},
};

static const hkInternalClassEnum hclEdgeSelectionInputEnums[] = {
    {"EdgeSelectionType", hclEdgeSelectionInputEdgeSelectionTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hclEdgeSelectionInputEdgeSelectionTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclEdgeSelectionInputEnums[0]);

static const hkInternalClassMember hclEdgeSelectionInputClass_Members[] = {
    {"type", 0, hclEdgeSelectionInputEdgeSelectionTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclEdgeSelectionInput, m_type), 0},
    {"channelName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclEdgeSelectionInput, m_channelName), 0},
};

const hkClass hclEdgeSelectionInputClass(
    "hclEdgeSelectionInput",
    0,
    sizeof(hclEdgeSelectionInput),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclEdgeSelectionInputEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclEdgeSelectionInputClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclEdgeSelectionInput::staticClass() {
    return hclEdgeSelectionInputClass;
}

static void finishLoadedObjecthclEdgeSelectionInput(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclEdgeSelectionInput(f);
}

static void cleanupLoadedObjecthclEdgeSelectionInput(void *p) {
    static_cast<hclEdgeSelectionInput *>(p)->~hclEdgeSelectionInput();
}

const hkTypeInfo hclEdgeSelectionInputTypeInfo(
    "hclEdgeSelectionInput",
    "!hclEdgeSelectionInput",
    finishLoadedObjecthclEdgeSelectionInput,
    cleanupLoadedObjecthclEdgeSelectionInput,
    0,
    sizeof(hclEdgeSelectionInput));
