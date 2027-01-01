#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h"

extern const hkClass hkpLinearParametricCurveClass;
extern const hkClass hkpParametricCurveClass;
extern const hkTypeInfo hkpLinearParametricCurveTypeInfo;

static const hkInternalClassMember hkpLinearParametricCurveClass_Members[] = {
    {"smoothingFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearParametricCurve, m_smoothingFactor), 0},
    {"closedLoop", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearParametricCurve, m_closedLoop), 0},
    {"dirNotParallelToTangentAlongWholePath", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearParametricCurve, m_dirNotParallelToTangentAlongWholePath), 0},
    {"points", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkpLinearParametricCurve, m_points), 0},
    {"distance", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkpLinearParametricCurve, m_distance), 0},
};

const hkClass hkpLinearParametricCurveClass(
    "hkpLinearParametricCurve",
    &hkpParametricCurveClass,
    sizeof(hkpLinearParametricCurve),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinearParametricCurveClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkpLinearParametricCurve::staticClass() {
    return hkpLinearParametricCurveClass;
}

static void finishLoadedObjecthkpLinearParametricCurve(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinearParametricCurve(f);
}

static void cleanupLoadedObjecthkpLinearParametricCurve(void *p) {
    static_cast<hkpLinearParametricCurve *>(p)->~hkpLinearParametricCurve();
}

static const void *getVtablehkpLinearParametricCurve() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpLinearParametricCurve)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpLinearParametricCurve(f);
    return u.pointer;
}

const hkTypeInfo hkpLinearParametricCurveTypeInfo(
    "hkpLinearParametricCurve",
    "!hkpLinearParametricCurve",
    finishLoadedObjecthkpLinearParametricCurve,
    cleanupLoadedObjecthkpLinearParametricCurve,
    getVtablehkpLinearParametricCurve(),
    sizeof(hkpLinearParametricCurve));
