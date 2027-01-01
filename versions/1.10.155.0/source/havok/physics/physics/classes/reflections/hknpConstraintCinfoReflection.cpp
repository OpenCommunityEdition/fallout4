#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"

extern const hkClass hknpConstraintCinfoClass;
extern const hkClass hkpConstraintDataClass;
extern const hkClassEnum *hknpConstraintFlagsEnumEnum;
extern const hkTypeInfo hknpConstraintCinfoTypeInfo;

static const hkInternalClassMember hknpConstraintCinfoClass_Members[] = {
    {"constraintData", &hkpConstraintDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpConstraintCinfo, m_constraintData), 0},
    {"bodyA", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraintCinfo, m_bodyA), 0},
    {"bodyB", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpConstraintCinfo, m_bodyB), 0},
    {"flags", 0, hknpConstraintFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpConstraintCinfo, m_flags), 0},
};

const hkClass hknpConstraintCinfoClass(
    "hknpConstraintCinfo",
    0,
    sizeof(hknpConstraintCinfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpConstraintCinfoClass_Members),
    4,
    0,
    0,
    0,
    2);

const hkClass &hknpConstraintCinfo::staticClass() {
    return hknpConstraintCinfoClass;
}

static void finishLoadedObjecthknpConstraintCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpConstraintCinfo(f);
}

static void cleanupLoadedObjecthknpConstraintCinfo(void *p) {
    static_cast<hknpConstraintCinfo *>(p)->~hknpConstraintCinfo();
}

const hkTypeInfo hknpConstraintCinfoTypeInfo(
    "hknpConstraintCinfo",
    "!hknpConstraintCinfo",
    finishLoadedObjecthknpConstraintCinfo,
    cleanupLoadedObjecthknpConstraintCinfo,
    0,
    sizeof(hknpConstraintCinfo));
