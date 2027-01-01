#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkFourTransposedPointsfClass;
extern const hkTypeInfo hkFourTransposedPointsfTypeInfo;

static const hkInternalClassMember hkFourTransposedPointsfClass_Members[] = {
    {"vertices", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hkFourTransposedPointsf, m_vertices), 0},
};

const hkClass hkFourTransposedPointsfClass(
    "hkFourTransposedPointsf",
    0,
    sizeof(hkFourTransposedPointsf),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkFourTransposedPointsfClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkFourTransposedPointsf::staticClass() {
    return hkFourTransposedPointsfClass;
}

static void cleanupLoadedObjecthkFourTransposedPointsf(void *p) {
    static_cast<hkFourTransposedPointsf *>(p)->~hkFourTransposedPointsf();
}

const hkTypeInfo hkFourTransposedPointsfTypeInfo(
    "hkFourTransposedPointsf",
    "!hkFourTransposedPointsf",
    0,
    cleanupLoadedObjecthkFourTransposedPointsf,
    0,
    sizeof(hkFourTransposedPointsf));
