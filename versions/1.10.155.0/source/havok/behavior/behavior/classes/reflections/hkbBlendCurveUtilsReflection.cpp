#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"

extern const hkClass hkbBlendCurveUtilsClass;
extern const hkTypeInfo hkbBlendCurveUtilsTypeInfo;

static const hkInternalClassEnumItem hkbBlendCurveUtilsBlendCurveEnumItems[] = {
    {0, "BLEND_CURVE_SMOOTH"},
    {1, "BLEND_CURVE_LINEAR"},
    {2, "BLEND_CURVE_LINEAR_TO_SMOOTH"},
    {3, "BLEND_CURVE_SMOOTH_TO_LINEAR"},
};

static const hkInternalClassEnum hkbBlendCurveUtilsEnums[] = {
    {"BlendCurve", hkbBlendCurveUtilsBlendCurveEnumItems, 4, 0, 0},
};

const hkClassEnum *hkbBlendCurveUtilsBlendCurveEnum = reinterpret_cast<const hkClassEnum *>(&hkbBlendCurveUtilsEnums[0]);

const hkClass hkbBlendCurveUtilsClass(
    "hkbBlendCurveUtils",
    0,
    sizeof(hkbBlendCurveUtils),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbBlendCurveUtilsEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbBlendCurveUtils::staticClass() {
    return hkbBlendCurveUtilsClass;
}

static void cleanupLoadedObjecthkbBlendCurveUtils(void *p) {
    static_cast<hkbBlendCurveUtils *>(p)->~hkbBlendCurveUtils();
}

const hkTypeInfo hkbBlendCurveUtilsTypeInfo(
    "hkbBlendCurveUtils",
    "!hkbBlendCurveUtils",
    0,
    cleanupLoadedObjecthkbBlendCurveUtils,
    0,
    sizeof(hkbBlendCurveUtils));
