#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/collide/filter/hkpconvexlistfilter.h"

extern const hkClass hkpConvexListFilterClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkpConvexListFilterConvexListCollisionTypeEnumItems[] = {
    {0, "TREAT_CONVEX_LIST_AS_NORMAL"},
    {1, "TREAT_CONVEX_LIST_AS_LIST"},
    {2, "TREAT_CONVEX_LIST_AS_CONVEX"},
};

static const hkInternalClassEnum hkpConvexListFilterEnums[] = {
    {"ConvexListCollisionType", hkpConvexListFilterConvexListCollisionTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpConvexListFilterConvexListCollisionTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConvexListFilterEnums[0]);

const hkClass hkpConvexListFilterClass(
    "hkpConvexListFilter",
    &hkReferencedObjectClass,
    sizeof(hkpConvexListFilter),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConvexListFilterEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpConvexListFilter::staticClass() {
    return hkpConvexListFilterClass;
}
