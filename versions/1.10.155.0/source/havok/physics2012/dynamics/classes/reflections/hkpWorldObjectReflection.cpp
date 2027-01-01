#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

extern const hkClass hkpWorldObjectClass;
extern const hkClass hkpLinkedCollidableClass;
extern const hkClass hkMultiThreadCheckClass;
extern const hkClass hkSimplePropertyClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkpWorldObjectMtChecksEnumItems[] = {
    {0, "MULTI_THREADING_CHECKS_ENABLE"},
    {1, "MULTI_THREADING_CHECKS_IGNORE"},
};

static const hkInternalClassEnumItem hkpWorldObjectBroadPhaseTypeEnumItems[] = {
    {0, "BROAD_PHASE_INVALID"},
    {1, "BROAD_PHASE_ENTITY"},
    {2, "BROAD_PHASE_PHANTOM"},
    {3, "BROAD_PHASE_BORDER"},
    {4, "BROAD_PHASE_MAX_ID"},
};

static const hkInternalClassEnum hkpWorldObjectEnums[] = {
    {"MtChecks", hkpWorldObjectMtChecksEnumItems, 2, 0, 0},
    {"BroadPhaseType", hkpWorldObjectBroadPhaseTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkpWorldObjectMtChecksEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldObjectEnums[0]);
const hkClassEnum *hkpWorldObjectBroadPhaseTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldObjectEnums[1]);

const hkInternalClassMember hkpWorldObject::Members[] = {
    {"world", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpWorldObject, m_world), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldObject, m_userData), 0},
    {"collidable", &hkpLinkedCollidableClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldObject, m_collidable), 0},
    {"multiThreadCheck", &hkMultiThreadCheckClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldObject, m_multiThreadCheck), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldObject, m_name), 0},
    {"properties", &hkSimplePropertyClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpWorldObject, m_properties), 0},
};

namespace {
struct hkpWorldObject_DefaultStruct {
    int s_defaultOffsets[6];
};
const hkpWorldObject_DefaultStruct hkpWorldObject_Default = {
    {-1, -2, -1, -1, -1, -1},
};
}  // namespace

const hkClass hkpWorldObjectClass(
    "hkpWorldObject",
    &hkReferencedObjectClass,
    sizeof(hkpWorldObject),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpWorldObjectEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkpWorldObject::Members),
    6,
    &hkpWorldObject_Default,
    0,
    0,
    0);

const hkClass &hkpWorldObject::staticClass() {
    return hkpWorldObjectClass;
}
