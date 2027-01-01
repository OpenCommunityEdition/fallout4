#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"

extern const hkClass hknpShapeSignalsClass;
extern const hkTypeInfo hknpShapeSignalsTypeInfo;

static const hkInternalClassEnumItem hknpShapeSignalsMutationFlagsEnumEnumItems[] = {
    {1, "MUTATION_AABB_CHANGED"},
    {2, "MUTATION_UPDATE_COLLISION_CACHES"},
    {4, "MUTATION_REBUILD_COLLISION_CACHES"},
};

static const hkInternalClassEnum hknpShapeSignalsEnums[] = {
    {"MutationFlagsEnum", hknpShapeSignalsMutationFlagsEnumEnumItems, 3, 0, 0},
};

const hkClassEnum *hknpShapeSignalsMutationFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeSignalsEnums[0]);

static const hkInternalClassMember hknpShapeSignalsClass_Members[] = {
    {"shapeMutated", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpShapeSignals, m_shapeMutated), 0},
    {"shapeDestroyed", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpShapeSignals, m_shapeDestroyed), 0},
};

const hkClass hknpShapeSignalsClass(
    "hknpShapeSignals",
    0,
    sizeof(hknpShapeSignals),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpShapeSignalsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpShapeSignalsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpShapeSignals::staticClass() {
    return hknpShapeSignalsClass;
}

static void cleanupLoadedObjecthknpShapeSignals(void *p) {
    static_cast<hknpShapeSignals *>(p)->~hknpShapeSignals();
}

const hkTypeInfo hknpShapeSignalsTypeInfo(
    "hknpShapeSignals",
    "!hknpShapeSignals",
    0,
    cleanupLoadedObjecthknpShapeSignals,
    0,
    sizeof(hknpShapeSignals));
