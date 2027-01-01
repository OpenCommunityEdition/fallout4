#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"

extern const hkClass hkpPointToPathConstraintDataClass;
extern const hkClass hkpBridgeAtomsClass;
extern const hkClass hkpParametricCurveClass;
extern const hkClassEnum *hkpPointToPathConstraintDataOrientationConstraintTypeEnum;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpPointToPathConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpPointToPathConstraintDataOrientationConstraintTypeEnumItems[] = {
    {0, "CONSTRAIN_ORIENTATION_INVALID"},
    {1, "CONSTRAIN_ORIENTATION_NONE"},
    {2, "CONSTRAIN_ORIENTATION_ALLOW_SPIN"},
    {3, "CONSTRAIN_ORIENTATION_TO_PATH"},
    {4, "CONSTRAIN_ORIENTATION_MAX_ID"},
};

static const hkInternalClassEnum hkpPointToPathConstraintDataEnums[] = {
    {"OrientationConstraintType", hkpPointToPathConstraintDataOrientationConstraintTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkpPointToPathConstraintDataOrientationConstraintTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpPointToPathConstraintDataEnums[0]);

const hkInternalClassMember hkpPointToPathConstraintData::Members[] = {
    {"atoms", &hkpBridgeAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPointToPathConstraintData, m_atoms), 0},
    {"path", &hkpParametricCurveClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpPointToPathConstraintData, m_path), 0},
    {"maxFrictionForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPointToPathConstraintData, m_maxFrictionForce), 0},
    {"angularConstrainedDOF", 0, hkpPointToPathConstraintDataOrientationConstraintTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpPointToPathConstraintData, m_angularConstrainedDOF), 0},
    {"transform_OS_KS", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpPointToPathConstraintData, m_transform_OS_KS), 0},
};

const hkClass hkpPointToPathConstraintDataClass(
    "hkpPointToPathConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpPointToPathConstraintData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpPointToPathConstraintDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpPointToPathConstraintData::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkpPointToPathConstraintData::staticClass() {
    return hkpPointToPathConstraintDataClass;
}

static void cleanupLoadedObjecthkpPointToPathConstraintData(void *p) {
    static_cast<hkpPointToPathConstraintData *>(p)->~hkpPointToPathConstraintData();
}

static const void *getVtablehkpPointToPathConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPointToPathConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPointToPathConstraintData(f);
    return u.pointer;
}

static void finishLoadedObjecthkpPointToPathConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPointToPathConstraintData(f);
}

const hkTypeInfo hkpPointToPathConstraintDataTypeInfo(
    "hkpPointToPathConstraintData",
    "!hkpPointToPathConstraintData",
    finishLoadedObjecthkpPointToPathConstraintData,
    cleanupLoadedObjecthkpPointToPathConstraintData,
    getVtablehkpPointToPathConstraintData(),
    sizeof(hkpPointToPathConstraintData));
