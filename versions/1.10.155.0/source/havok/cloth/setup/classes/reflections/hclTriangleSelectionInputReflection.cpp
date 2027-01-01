#include "havok/cloth/setup/types/hcltriangleselectioninput.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclTriangleSelectionInputClass;
extern const hkClassEnum *hclTriangleSelectionInputTriangleSelectionTypeEnum;
extern const hkTypeInfo hclTriangleSelectionInputTypeInfo;

static const hkInternalClassEnumItem hclTriangleSelectionInputTriangleSelectionTypeEnumItems[] = {
    {0, "TRIANGLE_SELECTION_ALL"},
    {1, "TRIANGLE_SELECTION_NONE"},
    {2, "TRIANGLE_SELECTION_CHANNEL"},
    {3, "TRIANGLE_SELECTION_INVERSE_CHANNEL"},
};

static const hkInternalClassEnum hclTriangleSelectionInputEnums[] = {
    {"TriangleSelectionType", hclTriangleSelectionInputTriangleSelectionTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hclTriangleSelectionInputTriangleSelectionTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclTriangleSelectionInputEnums[0]);

static const hkInternalClassMember hclTriangleSelectionInputClass_Members[] = {
    {"type", 0, hclTriangleSelectionInputTriangleSelectionTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclTriangleSelectionInput, m_type), 0},
    {"channelName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTriangleSelectionInput, m_channelName), 0},
};

const hkClass hclTriangleSelectionInputClass(
    "hclTriangleSelectionInput",
    0,
    sizeof(hclTriangleSelectionInput),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclTriangleSelectionInputEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclTriangleSelectionInputClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclTriangleSelectionInput::staticClass() {
    return hclTriangleSelectionInputClass;
}

static void finishLoadedObjecthclTriangleSelectionInput(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTriangleSelectionInput(f);
}

static void cleanupLoadedObjecthclTriangleSelectionInput(void *p) {
    static_cast<hclTriangleSelectionInput *>(p)->~hclTriangleSelectionInput();
}

const hkTypeInfo hclTriangleSelectionInputTypeInfo(
    "hclTriangleSelectionInput",
    "!hclTriangleSelectionInput",
    finishLoadedObjecthclTriangleSelectionInput,
    cleanupLoadedObjecthclTriangleSelectionInput,
    0,
    sizeof(hclTriangleSelectionInput));
