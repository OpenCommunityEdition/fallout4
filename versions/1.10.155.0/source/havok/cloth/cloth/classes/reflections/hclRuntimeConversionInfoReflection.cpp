#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"

extern const hkClass hclRuntimeConversionInfoClass;
extern const hkClass hclRuntimeConversionInfoSlotConversionClass;
extern const hkClass hclRuntimeConversionInfoElementConversionClass;
extern const hkTypeInfo hclRuntimeConversionInfoSlotConversionTypeInfo;
extern const hkTypeInfo hclRuntimeConversionInfoElementConversionTypeInfo;
extern const hkTypeInfo hclRuntimeConversionInfoTypeInfo;

static const hkInternalClassMember hclRuntimeConversionInfo_SlotConversionClass_Members[] = {
    {"elements", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::SlotConversion, m_elements), 0},
    {"numElements", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::SlotConversion, m_numElements), 0},
    {"index", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::SlotConversion, m_index), 0},
    {"partialWrite", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::SlotConversion, m_partialWrite), 0},
};

const hkClass hclRuntimeConversionInfoSlotConversionClass(
    "hclRuntimeConversionInfoSlotConversion",
    0,
    sizeof(hclRuntimeConversionInfo::SlotConversion),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclRuntimeConversionInfo_SlotConversionClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclRuntimeConversionInfo::SlotConversion::staticClass() {
    return hclRuntimeConversionInfoSlotConversionClass;
}

static void cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion(void *p) {
    static_cast<hclRuntimeConversionInfo::SlotConversion *>(p)->~SlotConversion();
}

const hkTypeInfo hclRuntimeConversionInfoSlotConversionTypeInfo(
    "hclRuntimeConversionInfoSlotConversion",
    "!hclRuntimeConversionInfo::SlotConversion",
    0,
    cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion,
    0,
    sizeof(hclRuntimeConversionInfo::SlotConversion));

static const hkInternalClassMember hclRuntimeConversionInfo_ElementConversionClass_Members[] = {
    {"index", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::ElementConversion, m_index), 0},
    {"offset", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::ElementConversion, m_offset), 0},
    {"conversion", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo::ElementConversion, m_conversion), 0},
};

const hkClass hclRuntimeConversionInfoElementConversionClass(
    "hclRuntimeConversionInfoElementConversion",
    0,
    sizeof(hclRuntimeConversionInfo::ElementConversion),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclRuntimeConversionInfo_ElementConversionClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclRuntimeConversionInfo::ElementConversion::staticClass() {
    return hclRuntimeConversionInfoElementConversionClass;
}

static void cleanupLoadedObjecthclRuntimeConversionInfoElementConversion(void *p) {
    static_cast<hclRuntimeConversionInfo::ElementConversion *>(p)->~ElementConversion();
}

const hkTypeInfo hclRuntimeConversionInfoElementConversionTypeInfo(
    "hclRuntimeConversionInfoElementConversion",
    "!hclRuntimeConversionInfo::ElementConversion",
    0,
    cleanupLoadedObjecthclRuntimeConversionInfoElementConversion,
    0,
    sizeof(hclRuntimeConversionInfo::ElementConversion));

static const hkInternalClassEnumItem hclRuntimeConversionInfoVectorConversionEnumItems[] = {
    {0, "VC_FLOAT4"},
    {1, "VC_FLOAT3"},
    {2, "VC_BYTE4"},
    {3, "VC_SHORT3"},
    {4, "VC_HFLOAT3"},
    {20, "VC_CUSTOM_A"},
    {21, "VC_CUSTOM_B"},
    {22, "VC_CUSTOM_C"},
    {23, "VC_CUSTOM_D"},
    {24, "VC_CUSTOM_E"},
    {250, "VC_NONE"},
};

static const hkInternalClassEnum hclRuntimeConversionInfoEnums[] = {
    {"VectorConversion", hclRuntimeConversionInfoVectorConversionEnumItems, 11, 0, 0},
};

const hkClassEnum *hclRuntimeConversionInfoVectorConversionEnum = reinterpret_cast<const hkClassEnum *>(&hclRuntimeConversionInfoEnums[0]);

static const hkInternalClassMember hclRuntimeConversionInfoClass_Members[] = {
    {"slotConversions", &hclRuntimeConversionInfoSlotConversionClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclRuntimeConversionInfo, m_slotConversions), 0},
    {"elementConversions", &hclRuntimeConversionInfoElementConversionClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclRuntimeConversionInfo, m_elementConversions), 0},
    {"numSlotsConverted", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo, m_numSlotsConverted), 0},
    {"numElementsConverted", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclRuntimeConversionInfo, m_numElementsConverted), 0},
};

const hkClass hclRuntimeConversionInfoClass(
    "hclRuntimeConversionInfo",
    0,
    sizeof(hclRuntimeConversionInfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclRuntimeConversionInfoEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclRuntimeConversionInfoClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclRuntimeConversionInfo::staticClass() {
    return hclRuntimeConversionInfoClass;
}

static void cleanupLoadedObjecthclRuntimeConversionInfo(void *p) {
    static_cast<hclRuntimeConversionInfo *>(p)->~hclRuntimeConversionInfo();
}

const hkTypeInfo hclRuntimeConversionInfoTypeInfo(
    "hclRuntimeConversionInfo",
    "!hclRuntimeConversionInfo",
    0,
    cleanupLoadedObjecthclRuntimeConversionInfo,
    0,
    sizeof(hclRuntimeConversionInfo));
