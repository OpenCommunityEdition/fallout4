#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

extern const hkClass hknpPhysicsSystemDataClass;
extern const hkClass hknpMaterialClass;
extern const hkClass hknpMotionPropertiesClass;
extern const hkClass hknpMotionCinfoClass;
extern const hkClass hknpBodyCinfoClass;
extern const hkClass hknpConstraintCinfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpPhysicsSystemDataTypeInfo;

static const hkInternalClassMember hknpPhysicsSystemDataClass_Members[] = {
    {"materials", &hknpMaterialClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_materials), 0},
    {"motionProperties", &hknpMotionPropertiesClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_motionProperties), 0},
    {"motionCinfos", &hknpMotionCinfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_motionCinfos), 0},
    {"bodyCinfos", &hknpBodyCinfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_bodyCinfos), 0},
    {"constraintCinfos", &hknpConstraintCinfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_constraintCinfos), 0},
    {"referencedObjects", &hkReferencedObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_referencedObjects), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpPhysicsSystemData, m_name), 0},
};

const hkClass hknpPhysicsSystemDataClass(
    "hknpPhysicsSystemData",
    &hkReferencedObjectClass,
    sizeof(hknpPhysicsSystemData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpPhysicsSystemDataClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hknpPhysicsSystemData::staticClass() {
    return hknpPhysicsSystemDataClass;
}

static void finishLoadedObjecthknpPhysicsSystemData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpPhysicsSystemData(f);
}

static void cleanupLoadedObjecthknpPhysicsSystemData(void *p) {
    static_cast<hknpPhysicsSystemData *>(p)->~hknpPhysicsSystemData();
}

static const void *getVtablehknpPhysicsSystemData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpPhysicsSystemData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpPhysicsSystemData(f);
    return u.pointer;
}

const hkTypeInfo hknpPhysicsSystemDataTypeInfo(
    "hknpPhysicsSystemData",
    "!hknpPhysicsSystemData",
    finishLoadedObjecthknpPhysicsSystemData,
    cleanupLoadedObjecthknpPhysicsSystemData,
    getVtablehknpPhysicsSystemData(),
    sizeof(hknpPhysicsSystemData));
