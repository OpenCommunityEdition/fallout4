#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkRangeInt32AttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkGizmoAttributeClass;
extern const hkClass hkModelerNodeTypeAttributeClass;
extern const hkClass hkLinkAttributeClass;
extern const hkClass hkSemanticsAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkArrayTypeAttributeClass;
extern const hkClass hkDataObjectTypeAttributeClass;
extern const hkClass hkDocumentationAttributeClass;
extern const hkClass hkPostFinishAttributeClass;
extern const hkClass hkScriptableAttributeClass;
extern const hkClassEnum *hkArrayTypeAttributeArrayTypeEnum;
extern const hkTypeInfo hkArrayTypeAttributeTypeInfo;
extern const hkTypeInfo hkDataObjectTypeAttributeTypeInfo;
extern const hkTypeInfo hkDescriptionAttributeTypeInfo;
extern const hkTypeInfo hkDocumentationAttributeTypeInfo;
extern const hkClassEnum *hkGizmoAttributeGizmoTypeEnum;
extern const hkTypeInfo hkGizmoAttributeTypeInfo;
extern const hkClassEnum *hkLinkAttributeLinkEnum;
extern const hkTypeInfo hkLinkAttributeTypeInfo;
extern const hkClassEnum *hkModelerNodeTypeAttributeModelerTypeEnum;
extern const hkTypeInfo hkModelerNodeTypeAttributeTypeInfo;
extern const hkTypeInfo hkPostFinishAttributeTypeInfo;
extern const hkTypeInfo hkRangeInt32AttributeTypeInfo;
extern const hkTypeInfo hkRangeRealAttributeTypeInfo;
extern const hkTypeInfo hkScriptableAttributeTypeInfo;
extern const hkClassEnum *hkSemanticsAttributeSemanticsEnum;
extern const hkTypeInfo hkSemanticsAttributeTypeInfo;
extern const hkClassEnum *hkUiAttributeHideCriteriaEnum;
extern const hkTypeInfo hkUiAttributeTypeInfo;

static const hkInternalClassEnumItem hkArrayTypeAttributeArrayTypeEnumItems[] = {
    {0, "NONE"},
    {1, "POINTSOUP"},
    {2, "ENTITIES"},
};

static const hkInternalClassEnum hkArrayTypeAttributeEnums[] = {
    {"ArrayType", hkArrayTypeAttributeArrayTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkArrayTypeAttributeArrayTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkArrayTypeAttributeEnums[0]);

static const hkInternalClassMember hkArrayTypeAttributeClass_Members[] = {
    {"type", 0, hkArrayTypeAttributeArrayTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkArrayTypeAttribute, m_type), 0},
};

const hkClass hkArrayTypeAttributeClass(
    "hkArrayTypeAttribute",
    0,
    sizeof(hkArrayTypeAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkArrayTypeAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkArrayTypeAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkArrayTypeAttribute::staticClass() {
    return hkArrayTypeAttributeClass;
}

static void cleanupLoadedObjecthkArrayTypeAttribute(void *p) {
    static_cast<hkArrayTypeAttribute *>(p)->~hkArrayTypeAttribute();
}

const hkTypeInfo hkArrayTypeAttributeTypeInfo(
    "hkArrayTypeAttribute",
    "!hkArrayTypeAttribute",
    0,
    cleanupLoadedObjecthkArrayTypeAttribute,
    0,
    sizeof(hkArrayTypeAttribute));

static const hkInternalClassMember hkDataObjectTypeAttributeClass_Members[] = {
    {"typeName", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkDataObjectTypeAttribute, m_typeName), 0},
};

const hkClass hkDataObjectTypeAttributeClass(
    "hkDataObjectTypeAttribute",
    0,
    sizeof(hkDataObjectTypeAttribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkDataObjectTypeAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkDataObjectTypeAttribute::staticClass() {
    return hkDataObjectTypeAttributeClass;
}

static void cleanupLoadedObjecthkDataObjectTypeAttribute(void *p) {
    static_cast<hkDataObjectTypeAttribute *>(p)->~hkDataObjectTypeAttribute();
}

const hkTypeInfo hkDataObjectTypeAttributeTypeInfo(
    "hkDataObjectTypeAttribute",
    "!hkDataObjectTypeAttribute",
    0,
    cleanupLoadedObjecthkDataObjectTypeAttribute,
    0,
    sizeof(hkDataObjectTypeAttribute));

static const hkInternalClassMember hkDescriptionAttributeClass_Members[] = {
    {"string", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkDescriptionAttribute, m_string), 0},
};

const hkClass hkDescriptionAttributeClass(
    "hkDescriptionAttribute",
    0,
    sizeof(hkDescriptionAttribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkDescriptionAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkDescriptionAttribute::staticClass() {
    return hkDescriptionAttributeClass;
}

static void cleanupLoadedObjecthkDescriptionAttribute(void *p) {
    static_cast<hkDescriptionAttribute *>(p)->~hkDescriptionAttribute();
}

const hkTypeInfo hkDescriptionAttributeTypeInfo(
    "hkDescriptionAttribute",
    "!hkDescriptionAttribute",
    0,
    cleanupLoadedObjecthkDescriptionAttribute,
    0,
    sizeof(hkDescriptionAttribute));

static const hkInternalClassMember hkDocumentationAttributeClass_Members[] = {
    {"docsSectionTag", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkDocumentationAttribute, m_docsSectionTag), 0},
};

const hkClass hkDocumentationAttributeClass(
    "hkDocumentationAttribute",
    0,
    sizeof(hkDocumentationAttribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkDocumentationAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkDocumentationAttribute::staticClass() {
    return hkDocumentationAttributeClass;
}

static void cleanupLoadedObjecthkDocumentationAttribute(void *p) {
    static_cast<hkDocumentationAttribute *>(p)->~hkDocumentationAttribute();
}

const hkTypeInfo hkDocumentationAttributeTypeInfo(
    "hkDocumentationAttribute",
    "!hkDocumentationAttribute",
    0,
    cleanupLoadedObjecthkDocumentationAttribute,
    0,
    sizeof(hkDocumentationAttribute));

static const hkInternalClassEnumItem hkGizmoAttributeGizmoTypeEnumItems[] = {
    {0, "POINT"},
    {1, "SPHERE"},
    {2, "PLANE"},
    {3, "ARROW"},
};

static const hkInternalClassEnum hkGizmoAttributeEnums[] = {
    {"GizmoType", hkGizmoAttributeGizmoTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkGizmoAttributeGizmoTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkGizmoAttributeEnums[0]);

static const hkInternalClassMember hkGizmoAttributeClass_Members[] = {
    {"visible", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkGizmoAttribute, m_visible), 0},
    {"label", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkGizmoAttribute, m_label), 0},
    {"type", 0, hkGizmoAttributeGizmoTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkGizmoAttribute, m_type), 0},
};

const hkClass hkGizmoAttributeClass(
    "hkGizmoAttribute",
    0,
    sizeof(hkGizmoAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkGizmoAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkGizmoAttributeClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkGizmoAttribute::staticClass() {
    return hkGizmoAttributeClass;
}

static void cleanupLoadedObjecthkGizmoAttribute(void *p) {
    static_cast<hkGizmoAttribute *>(p)->~hkGizmoAttribute();
}

const hkTypeInfo hkGizmoAttributeTypeInfo(
    "hkGizmoAttribute",
    "!hkGizmoAttribute",
    0,
    cleanupLoadedObjecthkGizmoAttribute,
    0,
    sizeof(hkGizmoAttribute));

static const hkInternalClassEnumItem hkLinkAttributeLinkEnumItems[] = {
    {0, "NONE"},
    {1, "DIRECT_LINK"},
    {2, "CHILD"},
    {3, "MESH"},
    {4, "PARENT_NAME"},
    {5, "IMGSELECT"},
};

static const hkInternalClassEnum hkLinkAttributeEnums[] = {
    {"Link", hkLinkAttributeLinkEnumItems, 6, 0, 0},
};

const hkClassEnum *hkLinkAttributeLinkEnum = reinterpret_cast<const hkClassEnum *>(&hkLinkAttributeEnums[0]);

static const hkInternalClassMember hkLinkAttributeClass_Members[] = {
    {"type", 0, hkLinkAttributeLinkEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkLinkAttribute, m_type), 0},
};

const hkClass hkLinkAttributeClass(
    "hkLinkAttribute",
    0,
    sizeof(hkLinkAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkLinkAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkLinkAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkLinkAttribute::staticClass() {
    return hkLinkAttributeClass;
}

static void cleanupLoadedObjecthkLinkAttribute(void *p) {
    static_cast<hkLinkAttribute *>(p)->~hkLinkAttribute();
}

const hkTypeInfo hkLinkAttributeTypeInfo(
    "hkLinkAttribute",
    "!hkLinkAttribute",
    0,
    cleanupLoadedObjecthkLinkAttribute,
    0,
    sizeof(hkLinkAttribute));

static const hkInternalClassEnumItem hkModelerNodeTypeAttributeModelerTypeEnumItems[] = {
    {0, "DEFAULT"},
    {1, "LOCATOR"},
};

static const hkInternalClassEnum hkModelerNodeTypeAttributeEnums[] = {
    {"ModelerType", hkModelerNodeTypeAttributeModelerTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkModelerNodeTypeAttributeModelerTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkModelerNodeTypeAttributeEnums[0]);

static const hkInternalClassMember hkModelerNodeTypeAttributeClass_Members[] = {
    {"type", 0, hkModelerNodeTypeAttributeModelerTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkModelerNodeTypeAttribute, m_type), 0},
};

const hkClass hkModelerNodeTypeAttributeClass(
    "hkModelerNodeTypeAttribute",
    0,
    sizeof(hkModelerNodeTypeAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkModelerNodeTypeAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkModelerNodeTypeAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkModelerNodeTypeAttribute::staticClass() {
    return hkModelerNodeTypeAttributeClass;
}

static void cleanupLoadedObjecthkModelerNodeTypeAttribute(void *p) {
    static_cast<hkModelerNodeTypeAttribute *>(p)->~hkModelerNodeTypeAttribute();
}

const hkTypeInfo hkModelerNodeTypeAttributeTypeInfo(
    "hkModelerNodeTypeAttribute",
    "!hkModelerNodeTypeAttribute",
    0,
    cleanupLoadedObjecthkModelerNodeTypeAttribute,
    0,
    sizeof(hkModelerNodeTypeAttribute));

static const hkInternalClassMember hkPostFinishAttributeClass_Members[] = {
    {"postFinishFunction", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkPostFinishAttribute, m_postFinishFunction), 0},
};

const hkClass hkPostFinishAttributeClass(
    "hkPostFinishAttribute",
    0,
    sizeof(hkPostFinishAttribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkPostFinishAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkPostFinishAttribute::staticClass() {
    return hkPostFinishAttributeClass;
}

static void cleanupLoadedObjecthkPostFinishAttribute(void *p) {
    static_cast<hkPostFinishAttribute *>(p)->~hkPostFinishAttribute();
}

const hkTypeInfo hkPostFinishAttributeTypeInfo(
    "hkPostFinishAttribute",
    "!hkPostFinishAttribute",
    0,
    cleanupLoadedObjecthkPostFinishAttribute,
    0,
    sizeof(hkPostFinishAttribute));

static const hkInternalClassMember hkRangeInt32AttributeClass_Members[] = {
    {"absmin", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeInt32Attribute, m_absmin), 0},
    {"absmax", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeInt32Attribute, m_absmax), 0},
    {"softmin", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeInt32Attribute, m_softmin), 0},
    {"softmax", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeInt32Attribute, m_softmax), 0},
};

const hkClass hkRangeInt32AttributeClass(
    "hkRangeInt32Attribute",
    0,
    sizeof(hkRangeInt32Attribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkRangeInt32AttributeClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkRangeInt32Attribute::staticClass() {
    return hkRangeInt32AttributeClass;
}

static void cleanupLoadedObjecthkRangeInt32Attribute(void *p) {
    static_cast<hkRangeInt32Attribute *>(p)->~hkRangeInt32Attribute();
}

const hkTypeInfo hkRangeInt32AttributeTypeInfo(
    "hkRangeInt32Attribute",
    "!hkRangeInt32Attribute",
    0,
    cleanupLoadedObjecthkRangeInt32Attribute,
    0,
    sizeof(hkRangeInt32Attribute));

static const hkInternalClassMember hkRangeRealAttributeClass_Members[] = {
    {"absmin", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeRealAttribute, m_absmin), 0},
    {"absmax", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeRealAttribute, m_absmax), 0},
    {"softmin", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeRealAttribute, m_softmin), 0},
    {"softmax", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRangeRealAttribute, m_softmax), 0},
};

const hkClass hkRangeRealAttributeClass(
    "hkRangeRealAttribute",
    0,
    sizeof(hkRangeRealAttribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkRangeRealAttributeClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkRangeRealAttribute::staticClass() {
    return hkRangeRealAttributeClass;
}

static void cleanupLoadedObjecthkRangeRealAttribute(void *p) {
    static_cast<hkRangeRealAttribute *>(p)->~hkRangeRealAttribute();
}

const hkTypeInfo hkRangeRealAttributeTypeInfo(
    "hkRangeRealAttribute",
    "!hkRangeRealAttribute",
    0,
    cleanupLoadedObjecthkRangeRealAttribute,
    0,
    sizeof(hkRangeRealAttribute));

const hkClass hkScriptableAttributeClass(
    "hkScriptableAttribute",
    0,
    sizeof(hkScriptableAttribute),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkScriptableAttribute::staticClass() {
    return hkScriptableAttributeClass;
}

static void cleanupLoadedObjecthkScriptableAttribute(void *p) {
    static_cast<hkScriptableAttribute *>(p)->~hkScriptableAttribute();
}

const hkTypeInfo hkScriptableAttributeTypeInfo(
    "hkScriptableAttribute",
    "!hkScriptableAttribute",
    0,
    cleanupLoadedObjecthkScriptableAttribute,
    0,
    sizeof(hkScriptableAttribute));

static const hkInternalClassEnumItem hkSemanticsAttributeSemanticsEnumItems[] = {
    {0, "UNKNOWN"},
    {1, "DISTANCE"},
    {2, "ANGLE"},
    {3, "NORMAL"},
    {4, "POSITION"},
    {5, "COSINE_ANGLE"},
};

static const hkInternalClassEnum hkSemanticsAttributeEnums[] = {
    {"Semantics", hkSemanticsAttributeSemanticsEnumItems, 6, 0, 0},
};

const hkClassEnum *hkSemanticsAttributeSemanticsEnum = reinterpret_cast<const hkClassEnum *>(&hkSemanticsAttributeEnums[0]);

static const hkInternalClassMember hkSemanticsAttributeClass_Members[] = {
    {"type", 0, hkSemanticsAttributeSemanticsEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkSemanticsAttribute, m_type), 0},
};

const hkClass hkSemanticsAttributeClass(
    "hkSemanticsAttribute",
    0,
    sizeof(hkSemanticsAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkSemanticsAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkSemanticsAttributeClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkSemanticsAttribute::staticClass() {
    return hkSemanticsAttributeClass;
}

static void cleanupLoadedObjecthkSemanticsAttribute(void *p) {
    static_cast<hkSemanticsAttribute *>(p)->~hkSemanticsAttribute();
}

const hkTypeInfo hkSemanticsAttributeTypeInfo(
    "hkSemanticsAttribute",
    "!hkSemanticsAttribute",
    0,
    cleanupLoadedObjecthkSemanticsAttribute,
    0,
    sizeof(hkSemanticsAttribute));

static const hkInternalClassEnumItem hkUiAttributeHideCriteriaEnumItems[] = {
    {0, "NONE"},
    {1, "MODELER_IS_MAX"},
    {2, "MODELER_IS_MAYA"},
    {4, "UI_SCHEME_IS_DESTRUCTION"},
    {8, "UI_SCHEME_IS_DESTRUCTION_2012"},
};

static const hkInternalClassEnum hkUiAttributeEnums[] = {
    {"HideCriteria", hkUiAttributeHideCriteriaEnumItems, 5, 0, 0},
};

const hkClassEnum *hkUiAttributeHideCriteriaEnum = reinterpret_cast<const hkClassEnum *>(&hkUiAttributeEnums[0]);

static const hkInternalClassMember hkUiAttributeClass_Members[] = {
    {"visible", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_visible), 0},
    {"editable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_editable), 0},
    {"hideCriteria", 0, hkUiAttributeHideCriteriaEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_hideCriteria), 0},
    {"label", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_label), 0},
    {"group", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_group), 0},
    {"hideBaseClassMembers", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_hideBaseClassMembers), 0},
    {"endGroup", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_endGroup), 0},
    {"endGroup2", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_endGroup2), 0},
    {"advanced", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkUiAttribute, m_advanced), 0},
};

const hkClass hkUiAttributeClass(
    "hkUiAttribute",
    0,
    sizeof(hkUiAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkUiAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkUiAttributeClass_Members),
    9,
    0,
    0,
    0,
    4);

const hkClass &hkUiAttribute::staticClass() {
    return hkUiAttributeClass;
}

static void cleanupLoadedObjecthkUiAttribute(void *p) {
    static_cast<hkUiAttribute *>(p)->~hkUiAttribute();
}

const hkTypeInfo hkUiAttributeTypeInfo(
    "hkUiAttribute",
    "!hkUiAttribute",
    0,
    cleanupLoadedObjecthkUiAttribute,
    0,
    sizeof(hkUiAttribute));
