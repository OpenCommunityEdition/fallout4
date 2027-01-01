#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bsistatemanager/bsistatemanagermodifier.h"

extern const hkClass BSIStateManagerModifierClass;
extern const hkClass BSIStateManagerModifierBSiStateDataClass;
extern const hkClass BSIStateManagerModifierBSIStateManagerStateListenerClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo BSIStateManagerModifierBSiStateDataTypeInfo;
extern const hkClass hkbStateListenerClass;
extern const hkTypeInfo BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSIStateManagerModifierTypeInfo;

static const hkDescriptionAttribute BSIStateManagerModifierBSiStateData_pStateMachine_hkDescription = {"The state machine whose state we want to watch for being entered."};
static const hkInternalCustomAttributes::Attribute BSIStateManagerModifierBSiStateData_pStateMachine_AttributesList[] = {
    {"hk.Description", &BSIStateManagerModifierBSiStateData_pStateMachine_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIStateManagerModifierBSiStateData_pStateMachine_Attributes = {BSIStateManagerModifierBSiStateData_pStateMachine_AttributesList, 1};

static const hkDescriptionAttribute BSIStateManagerModifierBSiStateData_StateID_hkDescription = {"The state ID of the state we want to watch for being entered."};
static const hkInternalCustomAttributes::Attribute BSIStateManagerModifierBSiStateData_StateID_AttributesList[] = {
    {"hk.Description", &BSIStateManagerModifierBSiStateData_StateID_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIStateManagerModifierBSiStateData_StateID_Attributes = {BSIStateManagerModifierBSiStateData_StateID_AttributesList, 1};

static const hkDescriptionAttribute BSIStateManagerModifierBSiStateData_iStateToSetAs_hkDescription = {"The iState_* variable to use for setting m_iStateVar with when this state is entered."};
static const hkInternalCustomAttributes::Attribute BSIStateManagerModifierBSiStateData_iStateToSetAs_AttributesList[] = {
    {"hk.Description", &BSIStateManagerModifierBSiStateData_iStateToSetAs_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIStateManagerModifierBSiStateData_iStateToSetAs_Attributes = {BSIStateManagerModifierBSiStateData_iStateToSetAs_AttributesList, 1};

static const hkInternalClassMember BSIStateManagerModifier_BSiStateDataClass_Members[] = {
    {"pStateMachine", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSIStateManagerModifier::BSiStateData, m_pStateMachine), &BSIStateManagerModifierBSiStateData_pStateMachine_Attributes},
    {"StateID", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIStateManagerModifier::BSiStateData, m_StateID), &BSIStateManagerModifierBSiStateData_StateID_Attributes},
    {"iStateToSetAs", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIStateManagerModifier::BSiStateData, m_iStateToSetAs), &BSIStateManagerModifierBSiStateData_iStateToSetAs_Attributes},
};

namespace {
struct BSIStateManagerModifierBSiStateData_DefaultStruct {
    int s_defaultOffsets[3];
};
const BSIStateManagerModifierBSiStateData_DefaultStruct BSIStateManagerModifierBSiStateData_Default = {
    {-2, -2, -2},
};
}  // namespace

const hkClass BSIStateManagerModifierBSiStateDataClass(
    "BSIStateManagerModifierBSiStateData",
    0,
    sizeof(BSIStateManagerModifier::BSiStateData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSIStateManagerModifier_BSiStateDataClass_Members),
    3,
    &BSIStateManagerModifierBSiStateData_Default,
    0,
    0,
    0);

const hkClass &BSIStateManagerModifier::BSiStateData::staticClass() {
    return BSIStateManagerModifierBSiStateDataClass;
}

static void cleanupLoadedObjectBSIStateManagerModifierBSiStateData(void *p) {
    static_cast<BSIStateManagerModifier::BSiStateData *>(p)->~BSiStateData();
}

const hkTypeInfo BSIStateManagerModifierBSiStateDataTypeInfo(
    "BSIStateManagerModifierBSiStateData",
    "!BSIStateManagerModifier::BSiStateData",
    0,
    cleanupLoadedObjectBSIStateManagerModifierBSiStateData,
    0,
    sizeof(BSIStateManagerModifier::BSiStateData));

const hkInternalClassMember BSIStateManagerModifier::BSIStateManagerStateListener::Members[] = {
    {"pStateManager", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSIStateManagerModifier::BSIStateManagerStateListener, m_pStateManager), 0},
};

const hkClass BSIStateManagerModifierBSIStateManagerStateListenerClass(
    "BSIStateManagerModifierBSIStateManagerStateListener",
    &hkbStateListenerClass,
    sizeof(BSIStateManagerModifier::BSIStateManagerStateListener),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSIStateManagerModifier::BSIStateManagerStateListener::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &BSIStateManagerModifier::BSIStateManagerStateListener::staticClass() {
    return BSIStateManagerModifierBSIStateManagerStateListenerClass;
}

static void cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener(void *p) {
    static_cast<BSIStateManagerModifier::BSIStateManagerStateListener *>(p)->~BSIStateManagerStateListener();
}

static const void *getVtableBSIStateManagerModifierBSIStateManagerStateListener() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSIStateManagerModifier::BSIStateManagerStateListener)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSIStateManagerModifier::BSIStateManagerStateListener(f);
    return u.pointer;
}

static void finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSIStateManagerModifier::BSIStateManagerStateListener(f);
}

const hkTypeInfo BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo(
    "BSIStateManagerModifierBSIStateManagerStateListener",
    "!BSIStateManagerModifier::BSIStateManagerStateListener",
    finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener,
    cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener,
    getVtableBSIStateManagerModifierBSIStateManagerStateListener(),
    sizeof(BSIStateManagerModifier::BSIStateManagerStateListener));

static const hkbRoleAttribute BSIStateManagerModifier_iStateVar_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSIStateManagerModifier_iStateVar_hkDescription = {"Variable to set when a state in the array is activated."};
static const hkInternalCustomAttributes::Attribute BSIStateManagerModifier_iStateVar_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIStateManagerModifier_iStateVar_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIStateManagerModifier_iStateVar_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIStateManagerModifier_iStateVar_Attributes = {BSIStateManagerModifier_iStateVar_AttributesList, 2};

static const hkDescriptionAttribute BSIStateManagerModifier_stateData_hkDescription = {"The list of state data listen for."};
static const hkInternalCustomAttributes::Attribute BSIStateManagerModifier_stateData_AttributesList[] = {
    {"hk.Description", &BSIStateManagerModifier_stateData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIStateManagerModifier_stateData_Attributes = {BSIStateManagerModifier_stateData_AttributesList, 1};

const hkInternalClassMember BSIStateManagerModifier::Members[] = {
    {"iStateVar", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIStateManagerModifier, m_iStateVar), &BSIStateManagerModifier_iStateVar_Attributes},
    {"stateData", &BSIStateManagerModifierBSiStateDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSIStateManagerModifier, m_stateData), &BSIStateManagerModifier_stateData_Attributes},
    {"myStateListener", &BSIStateManagerModifierBSIStateManagerStateListenerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSIStateManagerModifier, m_myStateListener), 0},
};

namespace {
struct BSIStateManagerModifier_DefaultStruct {
    int s_defaultOffsets[3];
};
const BSIStateManagerModifier_DefaultStruct BSIStateManagerModifier_Default = {
    {-2, -1, -1},
};
}  // namespace

const hkClass BSIStateManagerModifierClass(
    "BSIStateManagerModifier",
    &hkbModifierClass,
    sizeof(BSIStateManagerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSIStateManagerModifier::Members),
    3,
    &BSIStateManagerModifier_Default,
    0,
    0,
    1);

const hkClass &BSIStateManagerModifier::staticClass() {
    return BSIStateManagerModifierClass;
}

static void finishLoadedObjectBSIStateManagerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSIStateManagerModifier(f);
}

static void cleanupLoadedObjectBSIStateManagerModifier(void *p) {
    static_cast<BSIStateManagerModifier *>(p)->~BSIStateManagerModifier();
}

static const void *getVtableBSIStateManagerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSIStateManagerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSIStateManagerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSIStateManagerModifierTypeInfo(
    "BSIStateManagerModifier",
    "!BSIStateManagerModifier",
    finishLoadedObjectBSIStateManagerModifier,
    cleanupLoadedObjectBSIStateManagerModifier,
    getVtableBSIStateManagerModifier(),
    sizeof(BSIStateManagerModifier));
