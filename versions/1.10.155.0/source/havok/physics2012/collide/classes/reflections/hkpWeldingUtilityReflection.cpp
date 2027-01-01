#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

extern const hkClass hkpWeldingUtilityClass;
extern const hkTypeInfo hkpWeldingUtilityTypeInfo;

static const hkInternalClassEnumItem hkpWeldingUtilityWeldingTypeEnumItems[] = {
    {0, "WELDING_TYPE_ANTICLOCKWISE"},
    {4, "WELDING_TYPE_CLOCKWISE"},
    {5, "WELDING_TYPE_TWO_SIDED"},
    {6, "WELDING_TYPE_NONE"},
};

static const hkInternalClassEnumItem hkpWeldingUtilitySectorTypeEnumItems[] = {
    {1, "ACCEPT_0"},
    {0, "SNAP_0"},
    {2, "REJECT"},
    {4, "SNAP_1"},
    {3, "ACCEPT_1"},
};

static const hkInternalClassEnumItem hkpWeldingUtilityNumAnglesEnumItems[] = {
    {31, "NUM_ANGLES"},
};

static const hkInternalClassEnum hkpWeldingUtilityEnums[] = {
    {"WeldingType", hkpWeldingUtilityWeldingTypeEnumItems, 4, 0, 0},
    {"SectorType", hkpWeldingUtilitySectorTypeEnumItems, 5, 0, 0},
    {"NumAngles", hkpWeldingUtilityNumAnglesEnumItems, 1, 0, 0},
};

const hkClassEnum *hkpWeldingUtilityWeldingTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpWeldingUtilityEnums[0]);
const hkClassEnum *hkpWeldingUtilitySectorTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpWeldingUtilityEnums[1]);
const hkClassEnum *hkpWeldingUtilityNumAnglesEnum = reinterpret_cast<const hkClassEnum *>(&hkpWeldingUtilityEnums[2]);

const hkClass hkpWeldingUtilityClass(
    "hkpWeldingUtility",
    0,
    sizeof(hkpWeldingUtility),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpWeldingUtilityEnums),
    3,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpWeldingUtility::staticClass() {
    return hkpWeldingUtilityClass;
}

static void cleanupLoadedObjecthkpWeldingUtility(void *p) {
    static_cast<hkpWeldingUtility *>(p)->~hkpWeldingUtility();
}

const hkTypeInfo hkpWeldingUtilityTypeInfo(
    "hkpWeldingUtility",
    "!hkpWeldingUtility",
    0,
    cleanupLoadedObjecthkpWeldingUtility,
    0,
    sizeof(hkpWeldingUtility));
