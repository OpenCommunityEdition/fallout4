#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/constraint/breakable/hkpbreakableconstraintdata.h"

extern const hkClass hkpBreakableConstraintDataClass;
extern const hkTypeInfo hkpBreakableConstraintDataTypeInfo;

const hkClass &hkpBreakableConstraintData::staticClass() {
    return hkpBreakableConstraintDataClass;
}

static void finishLoadedObjecthkpBreakableConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBreakableConstraintData(f);
}

static void cleanupLoadedObjecthkpBreakableConstraintData(void *p) {
    static_cast<hkpBreakableConstraintData *>(p)->~hkpBreakableConstraintData();
}

static const void *getVtablehkpBreakableConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpBreakableConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpBreakableConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpBreakableConstraintDataTypeInfo(
    "hkpBreakableConstraintData",
    "!hkpBreakableConstraintData",
    finishLoadedObjecthkpBreakableConstraintData,
    cleanupLoadedObjecthkpBreakableConstraintData,
    getVtablehkpBreakableConstraintData(),
    sizeof(hkpBreakableConstraintData));
