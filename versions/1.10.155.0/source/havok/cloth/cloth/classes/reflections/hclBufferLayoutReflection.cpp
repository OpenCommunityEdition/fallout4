#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"

extern const hkClass hclBufferLayoutClass;
extern const hkClass hclBufferLayoutBufferElementClass;
extern const hkClass hclBufferLayoutSlotClass;
extern const hkTypeInfo hclBufferLayoutBufferElementTypeInfo;
extern const hkTypeInfo hclBufferLayoutSlotTypeInfo;
extern const hkClassEnum *hclBufferLayoutTriangleFormatEnum;
extern const hkTypeInfo hclBufferLayoutTypeInfo;

static const hkInternalClassMember hclBufferLayout_BufferElementClass_Members[] = {
    {"vectorConversion", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclBufferLayout::BufferElement, m_vectorConversion), 0},
    {"vectorSize", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferLayout::BufferElement, m_vectorSize), 0},
    {"slotId", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferLayout::BufferElement, m_slotId), 0},
    {"slotStart", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferLayout::BufferElement, m_slotStart), 0},
};

const hkClass hclBufferLayoutBufferElementClass(
    "hclBufferLayoutBufferElement",
    0,
    sizeof(hclBufferLayout::BufferElement),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBufferLayout_BufferElementClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclBufferLayout::BufferElement::staticClass() {
    return hclBufferLayoutBufferElementClass;
}

static void finishLoadedObjecthclBufferLayoutBufferElement(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBufferLayout::BufferElement(f);
}

static void cleanupLoadedObjecthclBufferLayoutBufferElement(void *p) {
    static_cast<hclBufferLayout::BufferElement *>(p)->~BufferElement();
}

const hkTypeInfo hclBufferLayoutBufferElementTypeInfo(
    "hclBufferLayoutBufferElement",
    "!hclBufferLayout::BufferElement",
    finishLoadedObjecthclBufferLayoutBufferElement,
    cleanupLoadedObjecthclBufferLayoutBufferElement,
    0,
    sizeof(hclBufferLayout::BufferElement));

static const hkInternalClassMember hclBufferLayout_SlotClass_Members[] = {
    {"flags", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclBufferLayout::Slot, m_flags), 0},
    {"stride", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferLayout::Slot, m_stride), 0},
};

const hkClass hclBufferLayoutSlotClass(
    "hclBufferLayoutSlot",
    0,
    sizeof(hclBufferLayout::Slot),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBufferLayout_SlotClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBufferLayout::Slot::staticClass() {
    return hclBufferLayoutSlotClass;
}

static void finishLoadedObjecthclBufferLayoutSlot(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBufferLayout::Slot(f);
}

static void cleanupLoadedObjecthclBufferLayoutSlot(void *p) {
    static_cast<hclBufferLayout::Slot *>(p)->~Slot();
}

const hkTypeInfo hclBufferLayoutSlotTypeInfo(
    "hclBufferLayoutSlot",
    "!hclBufferLayout::Slot",
    finishLoadedObjecthclBufferLayoutSlot,
    cleanupLoadedObjecthclBufferLayoutSlot,
    0,
    sizeof(hclBufferLayout::Slot));

static const hkInternalClassEnumItem hclBufferLayoutSlotFlagsEnumItems[] = {
    {0, "SF_NO_ALIGNED_START"},
    {1, "SF_16BYTE_ALIGNED_START"},
    {3, "SF_64BYTE_ALIGNED_START"},
};

static const hkInternalClassEnumItem hclBufferLayoutTriangleFormatEnumItems[] = {
    {0, "TF_THREE_INT32S"},
    {1, "TF_THREE_INT16S"},
    {2, "TF_OTHER"},
};

static const hkInternalClassEnum hclBufferLayoutEnums[] = {
    {"SlotFlags", hclBufferLayoutSlotFlagsEnumItems, 3, 0, 0},
    {"TriangleFormat", hclBufferLayoutTriangleFormatEnumItems, 3, 0, 0},
};

const hkClassEnum *hclBufferLayoutSlotFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hclBufferLayoutEnums[0]);
const hkClassEnum *hclBufferLayoutTriangleFormatEnum = reinterpret_cast<const hkClassEnum *>(&hclBufferLayoutEnums[1]);

static const hkInternalClassMember hclBufferLayoutClass_Members[] = {
    {"elementsLayout", &hclBufferLayoutBufferElementClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclBufferLayout, m_elementsLayout), 0},
    {"slots", &hclBufferLayoutSlotClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclBufferLayout, m_slots), 0},
    {"numSlots", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferLayout, m_numSlots), 0},
    {"triangleFormat", 0, hclBufferLayoutTriangleFormatEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclBufferLayout, m_triangleFormat), 0},
};

const hkClass hclBufferLayoutClass(
    "hclBufferLayout",
    0,
    sizeof(hclBufferLayout),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclBufferLayoutEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hclBufferLayoutClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclBufferLayout::staticClass() {
    return hclBufferLayoutClass;
}

static void finishLoadedObjecthclBufferLayout(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBufferLayout(f);
}

static void cleanupLoadedObjecthclBufferLayout(void *p) {
    static_cast<hclBufferLayout *>(p)->~hclBufferLayout();
}

const hkTypeInfo hclBufferLayoutTypeInfo(
    "hclBufferLayout",
    "!hclBufferLayout",
    finishLoadedObjecthclBufferLayout,
    cleanupLoadedObjecthclBufferLayout,
    0,
    sizeof(hclBufferLayout));
