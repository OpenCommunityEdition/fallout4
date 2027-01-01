#include "havok/behavior/utilities/generator/customtest/hkbcustomtestgenerator.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbCustomTestGeneratorHiddenTypesClass;
extern const hkClass hkbCustomTestGeneratorSimpleTypesClass;
extern const hkClass hkbCustomTestGeneratorComplexTypesClass;
extern const hkClass hkbCustomTestGeneratorNestedTypesBaseClass;
extern const hkClass hkbCustomTestGeneratorNestedTypesClass;
extern const hkClass hkbCustomTestGeneratorBoneTypesClass;
extern const hkClass hkbCustomTestGeneratorAnnotatedTypesClass;
extern const hkClass hkbCustomTestGeneratorClass;
extern hkUiAttribute hkbCustomTestGenerator_hkUi;
extern const hkClass hkUiAttributeClass;
extern const hkTypeInfo hkbCustomTestGeneratorTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkTypeInfo hkbCustomTestGeneratorAnnotatedTypesTypeInfo;
extern const hkClass hkbBoneWeightArrayClass;
extern const hkClass hkbBoneIndexArrayClass;
extern const hkTypeInfo hkbCustomTestGeneratorBoneTypesTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkClassEnum *hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
extern const hkClassEnum *hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
extern const hkTypeInfo hkbCustomTestGeneratorComplexTypesTypeInfo;
extern const hkClass hkbReferencePoseGeneratorClass;
extern const hkTypeInfo hkbCustomTestGeneratorHiddenTypesTypeInfo;
extern const hkTypeInfo hkbCustomTestGeneratorNestedTypesTypeInfo;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbModifierClass;
extern const hkClass hkbCustomIdSelectorClass;
extern const hkTypeInfo hkbCustomTestGeneratorNestedTypesBaseTypeInfo;
extern const hkClass hkRangeInt32AttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkTypeInfo hkbCustomTestGeneratorSimpleTypesTypeInfo;

const hkInternalCustomAttributes::Attribute hkbCustomTestGenerator_AttributesList[] = {
    { "hk.Ui", &hkbCustomTestGenerator_hkUi, &hkUiAttributeClass },
};

const hkInternalCustomAttributes hkbCustomTestGenerator_Attributes = { hkbCustomTestGenerator_AttributesList, 1 };

const hkClass hkbCustomTestGeneratorClass("hkbCustomTestGenerator", &hkbCustomTestGeneratorAnnotatedTypesClass,
    sizeof(hkbCustomTestGenerator), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkbCustomTestGenerator::Members), 2, 0,
    reinterpret_cast<const hkCustomAttributes *>(&hkbCustomTestGenerator_Attributes), 0, 4);

const hkClass &hkbCustomTestGenerator::staticClass() {
    return hkbCustomTestGeneratorClass;
}

static void finishLoadedObjecthkbCustomTestGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGenerator(f);
}

static void cleanupLoadedObjecthkbCustomTestGenerator(void *p) {
    static_cast<hkbCustomTestGenerator *>(p)->~hkbCustomTestGenerator();
}

static const void *getVtablehkbCustomTestGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorTypeInfo(
    "hkbCustomTestGenerator",
    "!hkbCustomTestGenerator",
    finishLoadedObjecthkbCustomTestGenerator,
    cleanupLoadedObjecthkbCustomTestGenerator,
    getVtablehkbCustomTestGenerator(),
    sizeof(hkbCustomTestGenerator));

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_hkbRoleAttribute = {hkbRoleAttribute::ROLE_FILE_NAME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_hkDescription = {"This should use an ellipses file name selection dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_hkbRoleAttribute = {hkbRoleAttribute::ROLE_FILE_NAME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_hkDescription = {"This should use an ellipses file name selection dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_hkDescription = {"This should use an ellipses script control (opens Scripts debugger)"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_hkDescription = {"This should use an ellipses script control (opens Scripts debugger)"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_ATTACHMENT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_hkDescription = {"This should use an ellipses bone attachment dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_ATTACHMENT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_hkDescription = {"This should use an ellipses bone attachment dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_hkbRoleAttribute = {hkbRoleAttribute::ROLE_LOCAL_FRAME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_hkDescription = {"This should use an ellipses local frame dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_hkbRoleAttribute = {hkbRoleAttribute::ROLE_LOCAL_FRAME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_hkDescription = {"This should use an ellipses local frame dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_hkDescription = {"This should use an ellipses local frame dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_VARIABLE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_hkDescription = {"This should use an ellipses local frame dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_ATTRIBUTE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_hkDescription = {"This should use an ellipses local frame dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_hkDescription = {"This should use an ellipses local frame dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_hkDescription = {"This should have an unchecked checkbox"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_hkDescription = {"This should have an unchecked checkbox"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -100/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -100/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -100/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/1.0"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_hkDescription = {"This should have \"<==OUTPUT==>\" listed in the property name and \"n/a\" for the control; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_FILE_NAME, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_ATTACHMENT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_LOCAL_FRAME, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_hkbRoleAttribute = {hkbRoleAttribute::ROLE_VARIABLE_INDEX, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_hkbRoleAttribute = {hkbRoleAttribute::ROLE_ATTRIBUTE_INDEX, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_Attributes = {hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_AttributesList, 2};

static const hkInternalClassMember hkbCustomTestGeneratorAnnotatedTypesClass_Members[] = {
    {"annotatedTypeCStringFilename", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeCStringFilename), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringFilename_Attributes},
    {"annotatedTypeHkStringPtrFilename", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkStringPtrFilename), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrFilename_Attributes},
    {"annotatedTypeCStringScript", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeCStringScript), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringScript_Attributes},
    {"annotatedTypeHkStringPtrScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkStringPtrScript), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrScript_Attributes},
    {"annotatedTypeCStringBoneAttachment", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeCStringBoneAttachment), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringBoneAttachment_Attributes},
    {"annotatedTypeHkStringPtrBoneAttachment", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkStringPtrBoneAttachment), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrBoneAttachment_Attributes},
    {"annotatedTypeCStringLocalFrame", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeCStringLocalFrame), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeCStringLocalFrame_Attributes},
    {"annotatedTypeHkStringPtrLocalFrame", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkStringPtrLocalFrame), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkStringPtrLocalFrame_Attributes},
    {"annotatedHiddenTypeCopyStart", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeCopyStart), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyStart_Attributes},
    {"annotatedTypeHkInt32EventID", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt32EventID), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32EventID_Attributes},
    {"annotatedTypeHkInt32VariableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt32VariableIndex), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32VariableIndex_Attributes},
    {"annotatedTypeHkInt32AttributeIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt32AttributeIndex), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32AttributeIndex_Attributes},
    {"annotatedTypeHkRealTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkRealTime), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealTime_Attributes},
    {"annotatedTypeBoolNoVar", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeBoolNoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolNoVar_Attributes},
    {"annotatedTypeHkBoolNoVar", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkBoolNoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolNoVar_Attributes},
    {"annotatedTypeHkInt8NoVar", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt8NoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8NoVar_Attributes},
    {"annotatedTypeHkInt16NoVar", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt16NoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16NoVar_Attributes},
    {"annotatedTypeHkInt32NoVar", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt32NoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32NoVar_Attributes},
    {"annotatedTypeHkUint8NoVar", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkUint8NoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8NoVar_Attributes},
    {"annotatedTypeHkUint16NoVar", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkUint16NoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16NoVar_Attributes},
    {"annotatedTypeHkUint32NoVar", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkUint32NoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32NoVar_Attributes},
    {"annotatedTypeHkRealNoVar", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkRealNoVar), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealNoVar_Attributes},
    {"annotatedTypeBoolOutput", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeBoolOutput), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeBoolOutput_Attributes},
    {"annotatedTypeHkBoolOutput", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkBoolOutput), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkBoolOutput_Attributes},
    {"annotatedTypeHkInt8Output", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt8Output), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt8Output_Attributes},
    {"annotatedTypeHkInt16Output", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt16Output), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt16Output_Attributes},
    {"annotatedTypeHkInt32Output", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkInt32Output), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkInt32Output_Attributes},
    {"annotatedTypeHkUint8Output", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkUint8Output), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint8Output_Attributes},
    {"annotatedTypeHkUint16Output", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkUint16Output), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint16Output_Attributes},
    {"annotatedTypeHkUint32Output", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkUint32Output), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkUint32Output_Attributes},
    {"annotatedTypeHkRealOutput", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedTypeHkRealOutput), &hkbCustomTestGeneratorAnnotatedTypes_annotatedTypeHkRealOutput_Attributes},
    {"annotatedHiddenTypeBool", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeBool), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeBool_Attributes},
    {"annotatedHiddenTypeHkBool", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkBool), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkBool_Attributes},
    {"annotatedHiddenTypeCString1", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeCString1), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString1_Attributes},
    {"annotatedHiddenTypeHkStringPtr1", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkStringPtr1), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr1_Attributes},
    {"annotatedHiddenTypeCString2", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeCString2), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCString2_Attributes},
    {"annotatedHiddenTypeHkStringPtr2", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkStringPtr2), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkStringPtr2_Attributes},
    {"annotatedHiddenTypeHkInt8", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkInt8), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt8_Attributes},
    {"annotatedHiddenTypeHkInt16", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkInt16), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt16_Attributes},
    {"annotatedHiddenTypeHkInt32", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkInt32), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkInt32_Attributes},
    {"annotatedHiddenTypeHkUint8", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkUint8), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint8_Attributes},
    {"annotatedHiddenTypeHkUint16", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkUint16), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint16_Attributes},
    {"annotatedHiddenTypeHkUint32", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeHkUint32), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeHkUint32_Attributes},
    {"annotatedHiddenTypeCopyEnd", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorAnnotatedTypes, m_annotatedHiddenTypeCopyEnd), &hkbCustomTestGeneratorAnnotatedTypes_annotatedHiddenTypeCopyEnd_Attributes},
};

const hkClass hkbCustomTestGeneratorAnnotatedTypesClass(
    "hkbCustomTestGeneratorAnnotatedTypes",
    &hkbCustomTestGeneratorBoneTypesClass,
    sizeof(hkbCustomTestGeneratorAnnotatedTypes),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorAnnotatedTypesClass_Members),
    44,
    0,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorAnnotatedTypes::staticClass() {
    return hkbCustomTestGeneratorAnnotatedTypesClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorAnnotatedTypes(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes(void *p) {
    static_cast<hkbCustomTestGeneratorAnnotatedTypes *>(p)->~hkbCustomTestGeneratorAnnotatedTypes();
}

static const void *getVtablehkbCustomTestGeneratorAnnotatedTypes() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorAnnotatedTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorAnnotatedTypes(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorAnnotatedTypesTypeInfo(
    "hkbCustomTestGeneratorAnnotatedTypes",
    "!hkbCustomTestGeneratorAnnotatedTypes",
    finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes,
    cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes,
    getVtablehkbCustomTestGeneratorAnnotatedTypes(),
    sizeof(hkbCustomTestGeneratorAnnotatedTypes));

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_Attributes = {hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_oldBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_oldBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_oldBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_oldBoneIndex_Attributes = {hkbCustomTestGeneratorBoneTypes_oldBoneIndex_AttributesList, 1};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_oldBoneIndexNoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_oldBoneIndexNoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_oldBoneIndexNoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_oldBoneIndexNoVar_Attributes = {hkbCustomTestGeneratorBoneTypes_oldBoneIndexNoVar_AttributesList, 1};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Single Bone Index", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneIndex_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneIndex_Attributes = {hkbCustomTestGeneratorBoneTypes_boneIndex_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_hkUi = {true, true, hkUiAttribute::NONE, "", "Single Bone Index No Var", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_Attributes = {hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneChainIndex0_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneChainIndex0_hkUi = {true, true, hkUiAttribute::NONE, "", "Chain Indices", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneChainIndex0_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneChainIndex0_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneChainIndex0_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneChainIndex0_Attributes = {hkbCustomTestGeneratorBoneTypes_boneChainIndex0_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneChainIndex1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneChainIndex1_hkUi = {true, true, hkUiAttribute::NONE, "", "Chain Indices", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneChainIndex1_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneChainIndex1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneChainIndex1_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneChainIndex1_Attributes = {hkbCustomTestGeneratorBoneTypes_boneChainIndex1_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneChainIndex2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneChainIndex2_hkUi = {true, true, hkUiAttribute::NONE, "", "Chain Indices", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneChainIndex2_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneChainIndex2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneChainIndex2_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneChainIndex2_Attributes = {hkbCustomTestGeneratorBoneTypes_boneChainIndex2_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneContractIndex0_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneContractIndex0_hkUi = {true, true, hkUiAttribute::NONE, "", "Contract Indices", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneContractIndex0_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneContractIndex0_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneContractIndex0_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneContractIndex0_Attributes = {hkbCustomTestGeneratorBoneTypes_boneContractIndex0_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneContractIndex1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneContractIndex1_hkUi = {true, true, hkUiAttribute::NONE, "", "Contract Indices", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneContractIndex1_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneContractIndex1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneContractIndex1_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneContractIndex1_Attributes = {hkbCustomTestGeneratorBoneTypes_boneContractIndex1_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneContractIndex2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbCustomTestGeneratorBoneTypes_boneContractIndex2_hkUi = {true, true, hkUiAttribute::NONE, "", "Contract Indices", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneContractIndex2_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneContractIndex2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbCustomTestGeneratorBoneTypes_boneContractIndex2_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneContractIndex2_Attributes = {hkbCustomTestGeneratorBoneTypes_boneContractIndex2_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_Attributes = {hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_AttributesList, 2};

static const hkInternalClassMember hkbCustomTestGeneratorBoneTypesClass_Members[] = {
    {"boneHiddenTypeCopyStart", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneHiddenTypeCopyStart), &hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyStart_Attributes},
    {"oldBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_oldBoneIndex), &hkbCustomTestGeneratorBoneTypes_oldBoneIndex_Attributes},
    {"oldBoneIndexNoVar", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_oldBoneIndexNoVar), &hkbCustomTestGeneratorBoneTypes_oldBoneIndexNoVar_Attributes},
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneIndex), &hkbCustomTestGeneratorBoneTypes_boneIndex_Attributes},
    {"boneIndexNoVar", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneIndexNoVar), &hkbCustomTestGeneratorBoneTypes_boneIndexNoVar_Attributes},
    {"boneChainIndex0", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneChainIndex0), &hkbCustomTestGeneratorBoneTypes_boneChainIndex0_Attributes},
    {"boneChainIndex1", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneChainIndex1), &hkbCustomTestGeneratorBoneTypes_boneChainIndex1_Attributes},
    {"boneChainIndex2", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneChainIndex2), &hkbCustomTestGeneratorBoneTypes_boneChainIndex2_Attributes},
    {"boneContractIndex0", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneContractIndex0), &hkbCustomTestGeneratorBoneTypes_boneContractIndex0_Attributes},
    {"boneContractIndex1", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneContractIndex1), &hkbCustomTestGeneratorBoneTypes_boneContractIndex1_Attributes},
    {"boneContractIndex2", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneContractIndex2), &hkbCustomTestGeneratorBoneTypes_boneContractIndex2_Attributes},
    {"boneHiddenTypeCopyEnd", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneHiddenTypeCopyEnd), &hkbCustomTestGeneratorBoneTypes_boneHiddenTypeCopyEnd_Attributes},
    {"boneWeightArray", &hkbBoneWeightArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneWeightArray), 0},
    {"boneIndexArray", &hkbBoneIndexArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorBoneTypes, m_boneIndexArray), 0},
};

const hkClass hkbCustomTestGeneratorBoneTypesClass(
    "hkbCustomTestGeneratorBoneTypes",
    &hkbCustomTestGeneratorNestedTypesClass,
    sizeof(hkbCustomTestGeneratorBoneTypes),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorBoneTypesClass_Members),
    14,
    0,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorBoneTypes::staticClass() {
    return hkbCustomTestGeneratorBoneTypesClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorBoneTypes(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorBoneTypes(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes(void *p) {
    static_cast<hkbCustomTestGeneratorBoneTypes *>(p)->~hkbCustomTestGeneratorBoneTypes();
}

static const void *getVtablehkbCustomTestGeneratorBoneTypes() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorBoneTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorBoneTypes(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorBoneTypesTypeInfo(
    "hkbCustomTestGeneratorBoneTypes",
    "!hkbCustomTestGeneratorBoneTypes",
    finishLoadedObjecthkbCustomTestGeneratorBoneTypes,
    cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes,
    getVtablehkbCustomTestGeneratorBoneTypes(),
    sizeof(hkbCustomTestGeneratorBoneTypes));

static const hkInternalClassEnumItem hkbCustomTestGeneratorComplexTypesCustomEnumEnumItems[] = {
    {0, "CUSTOM_ENUM_ALA"},
    {1, "CUSTOM_ENUM_DEPECHE"},
    {5, "CUSTOM_ENUM_FURIOUS"},
};

static const hkInternalClassEnumItem hkbCustomTestGeneratorComplexTypesCustomFlagEnumItems[] = {
    {0, "CUSTOM_FLAG_NONE"},
    {1, "CUSTOM_FLAG_UNO"},
    {2, "CUSTOM_FLAG_ZWEI"},
    {4, "CUSTOM_FLAG_SHI_OR_YON"},
    {240, "CUSTOM_FLAG_LOTS_O_BITS"},
};

static const hkInternalClassEnum hkbCustomTestGeneratorComplexTypesEnums[] = {
    {"CustomEnum", hkbCustomTestGeneratorComplexTypesCustomEnumEnumItems, 3, 0, 0},
    {"CustomFlag", hkbCustomTestGeneratorComplexTypesCustomFlagEnumItems, 5, 0, 0},
};

const hkClassEnum *hkbCustomTestGeneratorComplexTypesCustomEnumEnum = reinterpret_cast<const hkClassEnum *>(&hkbCustomTestGeneratorComplexTypesEnums[0]);
const hkClassEnum *hkbCustomTestGeneratorComplexTypesCustomFlagEnum = reinterpret_cast<const hkClassEnum *>(&hkbCustomTestGeneratorComplexTypesEnums[1]);

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeHkObjectPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeHkObjectPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeHkObjectPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeHkObjectPtr_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeHkObjectPtr_AttributesList, 1};

static const hkbRoleAttribute hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_Attributes = {hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeHkQuaternion_hkDescription = {"This should use a rotation editor with an initial identity value; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeHkQuaternion_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeHkQuaternion_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeHkQuaternion_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeHkQuaternion_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeHkVector4_hkDescription = {"This should use a vector editor with an initial zero vector value; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeHkVector4_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeHkVector4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeHkVector4_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeHkVector4_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8_hkDescription = {"This should use have a combo box with an initial value of \"Ala\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16_hkDescription = {"This should use have a combo box with an initial value of \"Ala\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32_hkDescription = {"This should use have a combo box with an initial value of \"Ala\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8_hkDescription = {"This should use have a combo box with an initial value of \"Ala\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16_hkDescription = {"This should use have a combo box with an initial value of \"Ala\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32_hkDescription = {"This should use have a combo box with an initial value of \"Ala\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8InvalidCheck_hkDescription = {"This should use have a combo box with no initial value"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16InvalidCheck_hkDescription = {"This should use have a combo box with no initial value"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32InvalidCheck_hkDescription = {"This should use have a combo box with no initial value"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8InvalidCheck_hkDescription = {"This should use have a combo box with no initial value"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16InvalidCheck_hkDescription = {"This should use have a combo box with no initial value"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32InvalidCheck_hkDescription = {"This should use have a combo box with no initial value"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8_hkDescription = {"This should use have a custom flag selection box with an initial value of \"None\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16_hkDescription = {"This should use have a custom flag selection box with an initial value of \"None\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32_hkDescription = {"This should use have a custom flag selection box with an initial value of \"None\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8_hkDescription = {"This should use have a custom flag selection box with an initial value of \"None\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16_hkDescription = {"This should use have a custom flag selection box with an initial value of \"None\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32_hkDescription = {"This should use have a custom flag selection box with an initial value of \"None\""};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8InvalidCheck_hkDescription = {"This should use have a custom flag selection box with an initial value of -1"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16InvalidCheck_hkDescription = {"This should use have a custom flag selection box with an initial value of -1"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32InvalidCheck_hkDescription = {"This should use have a custom flag selection box with an initial value of -1"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8InvalidCheck_hkDescription = {"This should use have a custom flag selection box with an initial value of -1"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16InvalidCheck_hkDescription = {"This should use have a custom flag selection box with an initial value of -1"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16InvalidCheck_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32InvalidCheck_hkDescription = {"This should use have a custom flag selection box with an initial value of -1"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32InvalidCheck_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32InvalidCheck_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32InvalidCheck_Attributes = {hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32InvalidCheck_AttributesList, 1};

static const hkbRoleAttribute hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_Attributes = {hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_AttributesList, 2};

static const hkInternalClassMember hkbCustomTestGeneratorComplexTypesClass_Members[] = {
    {"complexTypeHkObjectPtr", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeHkObjectPtr), &hkbCustomTestGeneratorComplexTypes_complexTypeHkObjectPtr_Attributes},
    {"complexHiddenTypeCopyStart", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexHiddenTypeCopyStart), &hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyStart_Attributes},
    {"complexTypeHkQuaternion", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeHkQuaternion), &hkbCustomTestGeneratorComplexTypes_complexTypeHkQuaternion_Attributes},
    {"complexTypeHkVector4", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeHkVector4), &hkbCustomTestGeneratorComplexTypes_complexTypeHkVector4_Attributes},
    {"complexTypeEnumHkInt8", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkInt8), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8_Attributes},
    {"complexTypeEnumHkInt16", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkInt16), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16_Attributes},
    {"complexTypeEnumHkInt32", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkInt32), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32_Attributes},
    {"complexTypeEnumHkUint8", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkUint8), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8_Attributes},
    {"complexTypeEnumHkUint16", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkUint16), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16_Attributes},
    {"complexTypeEnumHkUint32", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkUint32), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32_Attributes},
    {"complexTypeEnumHkInt8InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkInt8InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt8InvalidCheck_Attributes},
    {"complexTypeEnumHkInt16InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkInt16InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt16InvalidCheck_Attributes},
    {"complexTypeEnumHkInt32InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkInt32InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkInt32InvalidCheck_Attributes},
    {"complexTypeEnumHkUint8InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkUint8InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint8InvalidCheck_Attributes},
    {"complexTypeEnumHkUint16InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkUint16InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint16InvalidCheck_Attributes},
    {"complexTypeEnumHkUint32InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomEnumEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeEnumHkUint32InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeEnumHkUint32InvalidCheck_Attributes},
    {"complexTypeFlagsHkInt8", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkInt8), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8_Attributes},
    {"complexTypeFlagsHkInt16", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkInt16), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16_Attributes},
    {"complexTypeFlagsHkInt32", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkInt32), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32_Attributes},
    {"complexTypeFlagsHkUint8", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkUint8), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8_Attributes},
    {"complexTypeFlagsHkUint16", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkUint16), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16_Attributes},
    {"complexTypeFlagsHkUint32", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkUint32), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32_Attributes},
    {"complexTypeFlagsHkInt8InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkInt8InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt8InvalidCheck_Attributes},
    {"complexTypeFlagsHkInt16InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkInt16InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt16InvalidCheck_Attributes},
    {"complexTypeFlagsHkInt32InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkInt32InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkInt32InvalidCheck_Attributes},
    {"complexTypeFlagsHkUint8InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkUint8InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint8InvalidCheck_Attributes},
    {"complexTypeFlagsHkUint16InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkUint16InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint16InvalidCheck_Attributes},
    {"complexTypeFlagsHkUint32InvalidCheck", 0, hkbCustomTestGeneratorComplexTypesCustomFlagEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexTypeFlagsHkUint32InvalidCheck), &hkbCustomTestGeneratorComplexTypes_complexTypeFlagsHkUint32InvalidCheck_Attributes},
    {"complexHiddenTypeCopyEnd", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorComplexTypes, m_complexHiddenTypeCopyEnd), &hkbCustomTestGeneratorComplexTypes_complexHiddenTypeCopyEnd_Attributes},
};

const hkClass hkbCustomTestGeneratorComplexTypesClass(
    "hkbCustomTestGeneratorComplexTypes",
    &hkbCustomTestGeneratorSimpleTypesClass,
    sizeof(hkbCustomTestGeneratorComplexTypes),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbCustomTestGeneratorComplexTypesEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorComplexTypesClass_Members),
    29,
    0,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorComplexTypes::staticClass() {
    return hkbCustomTestGeneratorComplexTypesClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorComplexTypes(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorComplexTypes(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes(void *p) {
    static_cast<hkbCustomTestGeneratorComplexTypes *>(p)->~hkbCustomTestGeneratorComplexTypes();
}

static const void *getVtablehkbCustomTestGeneratorComplexTypes() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorComplexTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorComplexTypes(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorComplexTypesTypeInfo(
    "hkbCustomTestGeneratorComplexTypes",
    "!hkbCustomTestGeneratorComplexTypes",
    finishLoadedObjecthkbCustomTestGeneratorComplexTypes,
    cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes,
    getVtablehkbCustomTestGeneratorComplexTypes(),
    sizeof(hkbCustomTestGeneratorComplexTypes));

static const hkDescriptionAttribute hkbCustomTestGeneratorHiddenTypes_inheritedHiddenMember_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorHiddenTypes_inheritedHiddenMember_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorHiddenTypes_inheritedHiddenMember_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorHiddenTypes_inheritedHiddenMember_Attributes = {hkbCustomTestGeneratorHiddenTypes_inheritedHiddenMember_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorHiddenTypes_protectedInheritedHiddenMember_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorHiddenTypes_protectedInheritedHiddenMember_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorHiddenTypes_protectedInheritedHiddenMember_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorHiddenTypes_protectedInheritedHiddenMember_Attributes = {hkbCustomTestGeneratorHiddenTypes_protectedInheritedHiddenMember_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorHiddenTypes_privateInheritedHiddenMember_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorHiddenTypes_privateInheritedHiddenMember_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorHiddenTypes_privateInheritedHiddenMember_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorHiddenTypes_privateInheritedHiddenMember_Attributes = {hkbCustomTestGeneratorHiddenTypes_privateInheritedHiddenMember_AttributesList, 1};

const hkInternalClassMember hkbCustomTestGeneratorHiddenTypes::Members[] = {
    {"inheritedHiddenMember", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorHiddenTypes, m_inheritedHiddenMember), &hkbCustomTestGeneratorHiddenTypes_inheritedHiddenMember_Attributes},
    {"protectedInheritedHiddenMember", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorHiddenTypes, m_protectedInheritedHiddenMember), &hkbCustomTestGeneratorHiddenTypes_protectedInheritedHiddenMember_Attributes},
    {"privateInheritedHiddenMember", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorHiddenTypes, m_privateInheritedHiddenMember), &hkbCustomTestGeneratorHiddenTypes_privateInheritedHiddenMember_Attributes},
};

const hkClass hkbCustomTestGeneratorHiddenTypesClass(
    "hkbCustomTestGeneratorHiddenTypes",
    &hkbReferencePoseGeneratorClass,
    sizeof(hkbCustomTestGeneratorHiddenTypes),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorHiddenTypes::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorHiddenTypes::staticClass() {
    return hkbCustomTestGeneratorHiddenTypesClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorHiddenTypes(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorHiddenTypes(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes(void *p) {
    static_cast<hkbCustomTestGeneratorHiddenTypes *>(p)->~hkbCustomTestGeneratorHiddenTypes();
}

static const void *getVtablehkbCustomTestGeneratorHiddenTypes() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorHiddenTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorHiddenTypes(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorHiddenTypesTypeInfo(
    "hkbCustomTestGeneratorHiddenTypes",
    "!hkbCustomTestGeneratorHiddenTypes",
    finishLoadedObjecthkbCustomTestGeneratorHiddenTypes,
    cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes,
    getVtablehkbCustomTestGeneratorHiddenTypes(),
    sizeof(hkbCustomTestGeneratorHiddenTypes));

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypes_nestedTypeStruct_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the struct; populating with the correct controls for its contents"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypes_nestedTypeStruct_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypes_nestedTypeStruct_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypes_nestedTypeStruct_Attributes = {hkbCustomTestGeneratorNestedTypes_nestedTypeStruct_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypes_nestedTypeArrayStruct_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with nested structs"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypes_nestedTypeArrayStruct_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypes_nestedTypeArrayStruct_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypes_nestedTypeArrayStruct_Attributes = {hkbCustomTestGeneratorNestedTypes_nestedTypeArrayStruct_AttributesList, 1};

static const hkInternalClassMember hkbCustomTestGeneratorNestedTypesClass_Members[] = {
    {"nestedTypeStruct", &hkbCustomTestGeneratorNestedTypesBaseClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypes, m_nestedTypeStruct), &hkbCustomTestGeneratorNestedTypes_nestedTypeStruct_Attributes},
    {"nestedTypeArrayStruct", &hkbCustomTestGeneratorNestedTypesBaseClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypes, m_nestedTypeArrayStruct), &hkbCustomTestGeneratorNestedTypes_nestedTypeArrayStruct_Attributes},
};

const hkClass hkbCustomTestGeneratorNestedTypesClass(
    "hkbCustomTestGeneratorNestedTypes",
    &hkbCustomTestGeneratorNestedTypesBaseClass,
    sizeof(hkbCustomTestGeneratorNestedTypes),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorNestedTypesClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorNestedTypes::staticClass() {
    return hkbCustomTestGeneratorNestedTypesClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorNestedTypes(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorNestedTypes(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes(void *p) {
    static_cast<hkbCustomTestGeneratorNestedTypes *>(p)->~hkbCustomTestGeneratorNestedTypes();
}

static const void *getVtablehkbCustomTestGeneratorNestedTypes() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorNestedTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorNestedTypes(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorNestedTypesTypeInfo(
    "hkbCustomTestGeneratorNestedTypes",
    "!hkbCustomTestGeneratorNestedTypes",
    finishLoadedObjecthkbCustomTestGeneratorNestedTypes,
    cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes,
    getVtablehkbCustomTestGeneratorNestedTypes(),
    sizeof(hkbCustomTestGeneratorNestedTypes));

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorRefPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorRefPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorRefPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorRefPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorRefPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierRefPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierRefPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierRefPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierRefPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierRefPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorRefPtr_hkDescription = {"This should use an ellipses select objects form dialog"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorRefPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorRefPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorRefPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorRefPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayBool_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayBool_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayBool_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayBool_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayBool_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkBool_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkBool_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkBool_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkBool_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkBool_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayCString_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayCString_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayCString_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayCString_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayCString_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkStringPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkStringPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkStringPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkStringPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkStringPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt8_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt8_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt16_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt16_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt32_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt32_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint8_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint8_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint16_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint16_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint32_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint32_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkReal_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkReal_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkReal_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkReal_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkReal_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorRefPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorRefPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorRefPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorRefPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorRefPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierRefPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierRefPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierRefPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierRefPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierRefPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorRefPtr_hkDescription = {"This should have \"Double-Click to Edit\" which drills down into the array; then you can add rows with the proper control for the type"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorRefPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorRefPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorRefPtr_Attributes = {hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorRefPtr_AttributesList, 1};

static const hkInternalClassMember hkbCustomTestGeneratorNestedTypesBaseClass_Members[] = {
    {"nestedTypeHkbGeneratorPtr", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeHkbGeneratorPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorPtr_Attributes},
    {"nestedTypeHkbGeneratorRefPtr", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeHkbGeneratorRefPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbGeneratorRefPtr_Attributes},
    {"nestedTypeHkbModifierPtr", &hkbModifierClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeHkbModifierPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierPtr_Attributes},
    {"nestedTypeHkbModifierRefPtr", &hkbModifierClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeHkbModifierRefPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbModifierRefPtr_Attributes},
    {"nestedTypeHkbCustomIdSelectorPtr", &hkbCustomIdSelectorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeHkbCustomIdSelectorPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorPtr_Attributes},
    {"nestedTypeHkbCustomIdSelectorRefPtr", &hkbCustomIdSelectorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeHkbCustomIdSelectorRefPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeHkbCustomIdSelectorRefPtr_Attributes},
    {"nestedTypeArrayBool", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayBool), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayBool_Attributes},
    {"nestedTypeArrayHkBool", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkBool), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkBool_Attributes},
    {"nestedTypeArrayCString", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_CSTRING, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayCString), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayCString_Attributes},
    {"nestedTypeArrayHkStringPtr", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkStringPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkStringPtr_Attributes},
    {"nestedTypeArrayHkInt8", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkInt8), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt8_Attributes},
    {"nestedTypeArrayHkInt16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkInt16), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt16_Attributes},
    {"nestedTypeArrayHkInt32", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkInt32), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkInt32_Attributes},
    {"nestedTypeArrayHkUint8", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkUint8), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint8_Attributes},
    {"nestedTypeArrayHkUint16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkUint16), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint16_Attributes},
    {"nestedTypeArrayHkUint32", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkUint32), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkUint32_Attributes},
    {"nestedTypeArrayHkReal", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkReal), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkReal_Attributes},
    {"nestedTypeArrayHkbGeneratorPtr", &hkbGeneratorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkbGeneratorPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorPtr_Attributes},
    {"nestedTypeArrayHkbGeneratorRefPtr", &hkbGeneratorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkbGeneratorRefPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbGeneratorRefPtr_Attributes},
    {"nestedTypeArrayHkbModifierPtr", &hkbModifierClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkbModifierPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierPtr_Attributes},
    {"nestedTypeArrayHkbModifierRefPtr", &hkbModifierClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkbModifierRefPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbModifierRefPtr_Attributes},
    {"nestedTypeArrayHkbCustomIdSelectorPtr", &hkbCustomIdSelectorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkbCustomIdSelectorPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorPtr_Attributes},
    {"nestedTypeArrayHkbCustomIdSelectorRefPtr", &hkbCustomIdSelectorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorNestedTypesBase, m_nestedTypeArrayHkbCustomIdSelectorRefPtr), &hkbCustomTestGeneratorNestedTypesBase_nestedTypeArrayHkbCustomIdSelectorRefPtr_Attributes},
};

const hkClass hkbCustomTestGeneratorNestedTypesBaseClass(
    "hkbCustomTestGeneratorNestedTypesBase",
    &hkbCustomTestGeneratorComplexTypesClass,
    sizeof(hkbCustomTestGeneratorNestedTypesBase),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorNestedTypesBaseClass_Members),
    23,
    0,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorNestedTypesBase::staticClass() {
    return hkbCustomTestGeneratorNestedTypesBaseClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorNestedTypesBase(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase(void *p) {
    static_cast<hkbCustomTestGeneratorNestedTypesBase *>(p)->~hkbCustomTestGeneratorNestedTypesBase();
}

static const void *getVtablehkbCustomTestGeneratorNestedTypesBase() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorNestedTypesBase)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorNestedTypesBase(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorNestedTypesBaseTypeInfo(
    "hkbCustomTestGeneratorNestedTypesBase",
    "!hkbCustomTestGeneratorNestedTypesBase",
    finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase,
    cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase,
    getVtablehkbCustomTestGeneratorNestedTypesBase(),
    sizeof(hkbCustomTestGeneratorNestedTypesBase));

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt64_hkDescription = {"This should use a spinner with an initial value of 1 and min/max of -100/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt64_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt64_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt64_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt64_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint64_hkDescription = {"This should use a spinner with an initial value of 1 and min/max of 0/100"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint64_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint64_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint64_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint64_AttributesList, 1};

static const hkbRoleAttribute hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeBool_hkDescription = {"This should have an unchecked checkbox; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeBool_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeBool_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeBool_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeBool_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkBool_hkDescription = {"This should have an unchecked checkbox; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkBool_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkBool_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkBool_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkBool_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeCString_hkDescription = {"This should use an ellipses string editor"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeCString_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeCString_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeCString_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeCString_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkStringPtr_hkDescription = {"This should use an ellipses string editor"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkStringPtr_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkStringPtr_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkStringPtr_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkStringPtr_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -100/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -100/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -100/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkReal_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/1.0; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkReal_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkReal_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkReal_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkReal_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Default_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max of -100/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Default_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Default_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Default_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Default_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Default_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max of -100/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Default_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Default_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Default_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Default_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Default_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max of -100/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Default_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Default_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Default_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Default_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Default_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Default_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Default_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Default_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Default_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Default_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Default_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Default_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Default_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Default_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Default_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max/100; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Default_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Default_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Default_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Default_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealDefault_hkDescription = {"This should use a spinner with any initial value which can be reset to 1 with a right click on up/down arrows and min/max of 0/1.0; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealDefault_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealDefault_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealDefault_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealDefault_AttributesList, 1};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -1/1; it can be assigned to a variable or character property"};
static const hkRangeInt32Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_hkRangeInt32(-2, 2, -1, 1);
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -1/1; it can be assigned to a variable or character property"};
static const hkRangeInt32Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_hkRangeInt32(-2, 2, -1, 1);
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -1/1; it can be assigned to a variable or character property"};
static const hkRangeInt32Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_hkRangeInt32(-2, 2, -1, 1);
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/1; it can be assigned to a variable or character property"};
static const hkRangeInt32Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_hkRangeInt32(-2147483648, 2, -2147483648, 1);
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/1; it can be assigned to a variable or character property"};
static const hkRangeInt32Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_hkRangeInt32(-2147483648, 2, -2147483648, 1);
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_AttributesList, 2};

static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of 0/1; it can be assigned to a variable or character property"};
static const hkRangeInt32Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_hkRangeInt32(-2147483648, 2, -2147483648, 1);
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_AttributesList[] = {
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_AttributesList, 2};

static const hkRangeRealAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_hkRangeReal(-2.0f, 2.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_hkDescription = {"This should use a spinner with an initial value of 0 and min/max of -1.0/1.0; it can be assigned to a variable or character property"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_AttributesList[] = {
    {"hk.RangeReal", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_AttributesList, 2};

static const hkbRoleAttribute hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_hkDescription = {"This should not be visible"};
static const hkInternalCustomAttributes::Attribute hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_Attributes = {hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_AttributesList, 2};

static const hkInternalClassMember hkbCustomTestGeneratorSimpleTypesClass_Members[] = {
    {"simpleTypeHkInt64", 0, 0, hkClassMember::TYPE_INT64, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_8, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt64), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt64_Attributes},
    {"simpleTypeHkUint64", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint64), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint64_Attributes},
    {"simpleHiddenTypeCopyStart", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleHiddenTypeCopyStart), &hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyStart_Attributes},
    {"simpleTypeBool", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeBool), &hkbCustomTestGeneratorSimpleTypes_simpleTypeBool_Attributes},
    {"simpleTypeHkBool", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkBool), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkBool_Attributes},
    {"simpleTypeCString", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeCString), &hkbCustomTestGeneratorSimpleTypes_simpleTypeCString_Attributes},
    {"simpleTypeHkStringPtr", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkStringPtr), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkStringPtr_Attributes},
    {"simpleTypeHkInt8", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt8), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8_Attributes},
    {"simpleTypeHkInt16", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt16), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16_Attributes},
    {"simpleTypeHkInt32", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt32), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32_Attributes},
    {"simpleTypeHkUint8", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint8), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8_Attributes},
    {"simpleTypeHkUint16", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint16), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16_Attributes},
    {"simpleTypeHkUint32", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint32), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32_Attributes},
    {"simpleTypeHkReal", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkReal), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkReal_Attributes},
    {"simpleTypeHkInt8Default", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt8Default), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Default_Attributes},
    {"simpleTypeHkInt16Default", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt16Default), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Default_Attributes},
    {"simpleTypeHkInt32Default", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt32Default), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Default_Attributes},
    {"simpleTypeHkUint8Default", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint8Default), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Default_Attributes},
    {"simpleTypeHkUint16Default", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint16Default), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Default_Attributes},
    {"simpleTypeHkUint32Default", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint32Default), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Default_Attributes},
    {"simpleTypeHkRealDefault", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkRealDefault), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealDefault_Attributes},
    {"simpleTypeHkInt8Clamp", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt8Clamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt8Clamp_Attributes},
    {"simpleTypeHkInt16Clamp", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt16Clamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt16Clamp_Attributes},
    {"simpleTypeHkInt32Clamp", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkInt32Clamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkInt32Clamp_Attributes},
    {"simpleTypeHkUint8Clamp", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint8Clamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint8Clamp_Attributes},
    {"simpleTypeHkUint16Clamp", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint16Clamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint16Clamp_Attributes},
    {"simpleTypeHkUint32Clamp", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkUint32Clamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkUint32Clamp_Attributes},
    {"simpleTypeHkRealClamp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleTypeHkRealClamp), &hkbCustomTestGeneratorSimpleTypes_simpleTypeHkRealClamp_Attributes},
    {"simpleHiddenTypeCopyEnd", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes, m_simpleHiddenTypeCopyEnd), &hkbCustomTestGeneratorSimpleTypes_simpleHiddenTypeCopyEnd_Attributes},
};

namespace {
struct hkbCustomTestGeneratorSimpleTypes_DefaultStruct {
    int s_defaultOffsets[29];
    signed char m_simpleTypeHkInt8Default;
    short m_simpleTypeHkInt16Default;
    int m_simpleTypeHkInt32Default;
    unsigned char m_simpleTypeHkUint8Default;
    unsigned short m_simpleTypeHkUint16Default;
    unsigned int m_simpleTypeHkUint32Default;
    float m_simpleTypeHkRealDefault;
};
const hkbCustomTestGeneratorSimpleTypes_DefaultStruct hkbCustomTestGeneratorSimpleTypes_Default = {
    {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct,
        m_simpleTypeHkInt8Default), HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct, m_simpleTypeHkInt16Default),
        HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct, m_simpleTypeHkInt32Default),
        HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct, m_simpleTypeHkUint8Default),
        HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct, m_simpleTypeHkUint16Default),
        HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct, m_simpleTypeHkUint32Default),
        HK_OFFSET_OF(hkbCustomTestGeneratorSimpleTypes_DefaultStruct, m_simpleTypeHkRealDefault), -1, -1, -1, -1, -1, -1, -1, -1
    },
    1,
    1,
    1,
    1,
    1,
    1,
    1.0f,
};
}  // namespace

const hkClass hkbCustomTestGeneratorSimpleTypesClass(
    "hkbCustomTestGeneratorSimpleTypes",
    &hkbCustomTestGeneratorHiddenTypesClass,
    sizeof(hkbCustomTestGeneratorSimpleTypes),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCustomTestGeneratorSimpleTypesClass_Members),
    29,
    &hkbCustomTestGeneratorSimpleTypes_Default,
    0,
    0,
    0);

const hkClass &hkbCustomTestGeneratorSimpleTypes::staticClass() {
    return hkbCustomTestGeneratorSimpleTypesClass;
}

static void finishLoadedObjecthkbCustomTestGeneratorSimpleTypes(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCustomTestGeneratorSimpleTypes(f);
}

static void cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes(void *p) {
    static_cast<hkbCustomTestGeneratorSimpleTypes *>(p)->~hkbCustomTestGeneratorSimpleTypes();
}

static const void *getVtablehkbCustomTestGeneratorSimpleTypes() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCustomTestGeneratorSimpleTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCustomTestGeneratorSimpleTypes(f);
    return u.pointer;
}

const hkTypeInfo hkbCustomTestGeneratorSimpleTypesTypeInfo(
    "hkbCustomTestGeneratorSimpleTypes",
    "!hkbCustomTestGeneratorSimpleTypes",
    finishLoadedObjecthkbCustomTestGeneratorSimpleTypes,
    cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes,
    getVtablehkbCustomTestGeneratorSimpleTypes(),
    sizeof(hkbCustomTestGeneratorSimpleTypes));
