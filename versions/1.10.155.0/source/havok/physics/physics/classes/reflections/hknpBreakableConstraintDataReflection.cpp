#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/constraint/breakable/hknpbreakableconstraintdata.h"

extern const hkClass hknpBreakableConstraintDataClass;
extern const hkClass hkpWrappedConstraintDataClass;
extern const hkTypeInfo hknpBreakableConstraintDataTypeInfo;

const hkInternalClassMember hknpBreakableConstraintData::Members[] = {
    {"threshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBreakableConstraintData, m_threshold), 0},
};

const hkClass hknpBreakableConstraintDataClass(
    "hknpBreakableConstraintData",
    &hkpWrappedConstraintDataClass,
    sizeof(hknpBreakableConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBreakableConstraintData::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpBreakableConstraintData::staticClass() {
    return hknpBreakableConstraintDataClass;
}

static void finishLoadedObjecthknpBreakableConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBreakableConstraintData(f);
}

static void cleanupLoadedObjecthknpBreakableConstraintData(void *p) {
    static_cast<hknpBreakableConstraintData *>(p)->~hknpBreakableConstraintData();
}

static const void *getVtablehknpBreakableConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpBreakableConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpBreakableConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hknpBreakableConstraintDataTypeInfo(
    "hknpBreakableConstraintData",
    "!hknpBreakableConstraintData",
    finishLoadedObjecthknpBreakableConstraintData,
    cleanupLoadedObjecthknpBreakableConstraintData,
    getVtablehknpBreakableConstraintData(),
    sizeof(hknpBreakableConstraintData));
