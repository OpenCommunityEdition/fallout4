#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"

extern const hkClass hkpEntitySmallArraySerializeOverrideTypeClass;
extern const hkClass hkpEntitySpuCollisionCallbackClass;
extern const hkClass hkpEntityExtendedListenersClass;
extern const hkClass hkpEntityClass;
extern const hkTypeInfo hkpEntitySmallArraySerializeOverrideTypeTypeInfo;
extern const hkTypeInfo hkpEntitySpuCollisionCallbackTypeInfo;
extern const hkClass hkpMaterialClass;
extern const hkClass hkpConstraintInstanceClass;
extern const hkClass hkDataObjectTypeAttributeClass;
extern const hkClass hkpMaxSizeMotionClass;
extern const hkClass hkLocalFrameClass;
extern const hkClass hkpWorldObjectClass;
extern const hkTypeInfo hkpEntityTypeInfo;

static const hkInternalClassMember hkpEntity_SmallArraySerializeOverrideTypeClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity::SmallArraySerializeOverrideType, m_data), 0},
    {"size", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity::SmallArraySerializeOverrideType, m_size), 0},
    {"capacityAndFlags", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity::SmallArraySerializeOverrideType, m_capacityAndFlags), 0},
};

const hkClass hkpEntitySmallArraySerializeOverrideTypeClass(
    "hkpEntitySmallArraySerializeOverrideType",
    0,
    sizeof(hkpEntity::SmallArraySerializeOverrideType),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpEntity_SmallArraySerializeOverrideTypeClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpEntity::SmallArraySerializeOverrideType::staticClass() {
    return hkpEntitySmallArraySerializeOverrideTypeClass;
}

static void cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType(void *p) {
    static_cast<hkpEntity::SmallArraySerializeOverrideType *>(p)->~SmallArraySerializeOverrideType();
}

const hkTypeInfo hkpEntitySmallArraySerializeOverrideTypeTypeInfo(
    "hkpEntitySmallArraySerializeOverrideType",
    "!hkpEntity::SmallArraySerializeOverrideType",
    0,
    cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType,
    0,
    sizeof(hkpEntity::SmallArraySerializeOverrideType));

static const hkInternalClassMember hkpEntity_SpuCollisionCallbackClass_Members[] = {
    {"util", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity::SpuCollisionCallback, m_util), 0},
    {"capacity", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity::SpuCollisionCallback, m_capacity), 0},
    {"eventFilter", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity::SpuCollisionCallback, m_eventFilter), 0},
    {"userFilter", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity::SpuCollisionCallback, m_userFilter), 0},
};

const hkClass hkpEntitySpuCollisionCallbackClass(
    "hkpEntitySpuCollisionCallback",
    0,
    sizeof(hkpEntity::SpuCollisionCallback),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpEntity_SpuCollisionCallbackClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpEntity::SpuCollisionCallback::staticClass() {
    return hkpEntitySpuCollisionCallbackClass;
}

static void finishLoadedObjecthkpEntitySpuCollisionCallback(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpEntity::SpuCollisionCallback(f);
}

static void cleanupLoadedObjecthkpEntitySpuCollisionCallback(void *p) {
    static_cast<hkpEntity::SpuCollisionCallback *>(p)->~SpuCollisionCallback();
}

const hkTypeInfo hkpEntitySpuCollisionCallbackTypeInfo(
    "hkpEntitySpuCollisionCallback",
    "!hkpEntity::SpuCollisionCallback",
    finishLoadedObjecthkpEntitySpuCollisionCallback,
    cleanupLoadedObjecthkpEntitySpuCollisionCallback,
    0,
    sizeof(hkpEntity::SpuCollisionCallback));

static const hkInternalClassMember hkpEntity_ExtendedListenersClass_Members[] = {
    {"activationListeners", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity::ExtendedListeners, m_activationListeners), 0},
    {"entityListeners", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity::ExtendedListeners, m_entityListeners), 0},
};

const hkClass hkpEntityExtendedListenersClass(
    "hkpEntityExtendedListeners",
    0,
    sizeof(hkpEntity::ExtendedListeners),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpEntity_ExtendedListenersClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpEntity::ExtendedListeners::staticClass() {
    return hkpEntityExtendedListenersClass;
}

static const hkInternalClassEnumItem hkpEntitySpuCollisionCallbackEventFilterEnumItems[] = {
    {0, "SPU_SEND_NONE"},
    {1, "SPU_SEND_CONTACT_POINT_ADDED"},
    {2, "SPU_SEND_CONTACT_POINT_PROCESS"},
    {4, "SPU_SEND_CONTACT_POINT_REMOVED"},
    {3, "SPU_SEND_CONTACT_POINT_ADDED_OR_PROCESS"},
};

static const hkInternalClassEnum hkpEntityEnums[] = {
    {"SpuCollisionCallbackEventFilter", hkpEntitySpuCollisionCallbackEventFilterEnumItems, 5, 0, 0},
};

const hkClassEnum *hkpEntitySpuCollisionCallbackEventFilterEnum = reinterpret_cast<const hkClassEnum *>(&hkpEntityEnums[0]);

static const hkDataObjectTypeAttribute hkpEntity_motion_hkDataObjectType = {"hkpMotion"};
static const hkInternalCustomAttributes::Attribute hkpEntity_motion_AttributesList[] = {
    {"hk.DataObjectType", &hkpEntity_motion_hkDataObjectType, &hkDataObjectTypeAttributeClass},
};
static const hkInternalCustomAttributes hkpEntity_motion_Attributes = {hkpEntity_motion_AttributesList, 1};

const hkInternalClassMember hkpEntity::Members[] = {
    {"material", &hkpMaterialClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_material), 0},
    {"limitContactImpulseUtilAndFlag", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_limitContactImpulseUtilAndFlag), 0},
    {"damageMultiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_damageMultiplier), 0},
    {"breakableBody", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_breakableBody), 0},
    {"solverData", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_solverData), 0},
    {"storageIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_storageIndex), 0},
    {"contactPointCallbackDelay", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_contactPointCallbackDelay), 0},
    {"constraintsMaster", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_constraintsMaster), 0},
    {"constraintsSlave", &hkpConstraintInstanceClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED | hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkpEntity, m_constraintsSlave), 0},
    {"constraintRuntime", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_constraintRuntime), 0},
    {"simulationIsland", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_simulationIsland), 0},
    {"autoRemoveLevel", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_autoRemoveLevel), 0},
    {"numShapeKeysInContactPointProperties", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_numShapeKeysInContactPointProperties), 0},
    {"responseModifierFlags", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_responseModifierFlags), 0},
    {"uid", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_uid), 0},
    {"spuCollisionCallback", &hkpEntitySpuCollisionCallbackClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_spuCollisionCallback), 0},
    {"motion", &hkpMaxSizeMotionClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_motion), &hkpEntity_motion_Attributes},
    {"contactListeners", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_contactListeners), 0},
    {"actions", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_actions), 0},
    {"localFrame", &hkLocalFrameClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpEntity, m_localFrame), 0},
    {"extendedListeners", &hkpEntityExtendedListenersClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpEntity, m_extendedListeners), 0},
    {"npData", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpEntity, m_npData), 0},
};

namespace {
struct hkpEntity_DefaultStruct {
    int s_defaultOffsets[22];
    float m_damageMultiplier;
    unsigned int m_uid;
};
const hkpEntity_DefaultStruct hkpEntity_Default = {
    {
        -1, -1, HK_OFFSET_OF(hkpEntity_DefaultStruct, m_damageMultiplier), -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        HK_OFFSET_OF(hkpEntity_DefaultStruct, m_uid), -1, -1, -1, -1, -1, -1, -1
    },
    1.0f,
    4294967295,
};
}  // namespace

const hkClass hkpEntityClass(
    "hkpEntity",
    &hkpWorldObjectClass,
    sizeof(hkpEntity),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpEntityEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpEntity::Members),
    22,
    &hkpEntity_Default,
    0,
    0,
    3);

const hkClass &hkpEntity::staticClass() {
    return hkpEntityClass;
}

static void finishLoadedObjecthkpEntity(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpEntity(f);
}

static void cleanupLoadedObjecthkpEntity(void *p) {
    static_cast<hkpEntity *>(p)->~hkpEntity();
}

static const void *getVtablehkpEntity() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpEntity)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpEntity(f);
    return u.pointer;
}

const hkTypeInfo hkpEntityTypeInfo(
    "hkpEntity",
    "!hkpEntity",
    finishLoadedObjecthkpEntity,
    cleanupLoadedObjecthkpEntity,
    getVtablehkpEntity(),
    sizeof(hkpEntity));
