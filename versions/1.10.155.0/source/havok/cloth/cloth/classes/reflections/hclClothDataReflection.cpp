#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"

extern const hkClass hclClothDataClass;
extern const hkClass hclSimClothDataClass;
extern const hkClass hclBufferDefinitionClass;
extern const hkClass hclTransformSetDefinitionClass;
extern const hkClass hclOperatorClass;
extern const hkClass hclClothStateClass;
extern const hkClass hclActionClass;
extern const hkClassEnum *hclClothDataPlatformEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclClothDataTypeInfo;

static const hkInternalClassEnumItem hclClothDataPlatformEnumItems[] = {
    {0, "HCL_PLATFORM_INVALID"},
    {1, "HCL_PLATFORM_WIN32"},
    {2, "HCL_PLATFORM_X64"},
    {4, "HCL_PLATFORM_MACPPC"},
    {8, "HCL_PLATFORM_IOS"},
    {16, "HCL_PLATFORM_MAC386"},
    {32, "HCL_PLATFORM_PS3"},
    {64, "HCL_PLATFORM_XBOX360"},
    {128, "HCL_PLATFORM_WII"},
    {256, "HCL_PLATFORM_LRB"},
    {512, "HCL_PLATFORM_LINUX"},
    {1024, "HCL_PLATFORM_PSVITA"},
    {2048, "HCL_PLATFORM_ANDROID"},
    {4096, "HCL_PLATFORM_CTR"},
    {8192, "HCL_PLATFORM_WIIU"},
    {16384, "HCL_PLATFORM_PS4"},
    {32768, "HCL_PLATFORM_XBOXONE"},
};

static const hkInternalClassEnum hclClothDataEnums[] = {
    {"Platform", hclClothDataPlatformEnumItems, 17, 0, 0},
};

const hkClassEnum *hclClothDataPlatformEnum = reinterpret_cast<const hkClassEnum *>(&hclClothDataEnums[0]);

static const hkInternalClassMember hclClothDataClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothData, m_name), 0},
    {"simClothDatas", &hclSimClothDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothData, m_simClothDatas), 0},
    {"bufferDefinitions", &hclBufferDefinitionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothData, m_bufferDefinitions), 0},
    {"transformSetDefinitions", &hclTransformSetDefinitionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothData, m_transformSetDefinitions), 0},
    {"operators", &hclOperatorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothData, m_operators), 0},
    {"clothStateDatas", &hclClothStateClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothData, m_clothStateDatas), 0},
    {"actions", &hclActionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothData, m_actions), 0},
    {"targetPlatform", 0, hclClothDataPlatformEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclClothData, m_targetPlatform), 0},
};

const hkClass hclClothDataClass(
    "hclClothData",
    &hkReferencedObjectClass,
    sizeof(hclClothData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclClothDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclClothDataClass_Members),
    8,
    0,
    0,
    0,
    1);

const hkClass &hclClothData::staticClass() {
    return hclClothDataClass;
}

static void finishLoadedObjecthclClothData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothData(f);
}

static void cleanupLoadedObjecthclClothData(void *p) {
    static_cast<hclClothData *>(p)->~hclClothData();
}

static const void *getVtablehclClothData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclClothData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclClothData(f);
    return u.pointer;
}

const hkTypeInfo hclClothDataTypeInfo(
    "hclClothData",
    "!hclClothData",
    finishLoadedObjecthclClothData,
    cleanupLoadedObjecthclClothData,
    getVtablehclClothData(),
    sizeof(hclClothData));
