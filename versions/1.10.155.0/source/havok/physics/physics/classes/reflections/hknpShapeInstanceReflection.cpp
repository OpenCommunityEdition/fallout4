#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"

extern const hkClass hknpShapeInstanceClass;
extern const hkClass hknpShapeClass;
extern const hkTypeInfo hknpShapeInstanceTypeInfo;

static const hkInternalClassEnumItem hknpShapeInstanceFlagsEnumItems[] = {
    {2, "HAS_TRANSLATION"},
    {4, "HAS_ROTATION"},
    {8, "HAS_SCALE"},
    {16, "FLIP_ORIENTATION"},
    {32, "SCALE_SURFACE"},
    {64, "IS_ENABLED"},
    {64, "DEFAULT_FLAGS"},
};

static const hkInternalClassEnum hknpShapeInstanceEnums[] = {
    {"Flags", hknpShapeInstanceFlagsEnumItems, 7, 0, 0},
};

const hkClassEnum *hknpShapeInstanceFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hknpShapeInstanceEnums[0]);

const hkInternalClassMember hknpShapeInstance::Members[] = {
    {"transform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShapeInstance, m_transform), 0},
    {"scale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShapeInstance, m_scale), 0},
    {"shape", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpShapeInstance, m_shape), 0},
    {"shapeTag", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShapeInstance, m_shapeTag), 0},
    {"destructionTag", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpShapeInstance, m_destructionTag), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 30, 0, HK_OFFSET_OF(hknpShapeInstance, m_padding), 0},
};

const hkClass hknpShapeInstanceClass(
    "hknpShapeInstance",
    0,
    sizeof(hknpShapeInstance),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpShapeInstanceEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpShapeInstance::Members),
    6,
    0,
    0,
    0,
    1);

const hkClass &hknpShapeInstance::staticClass() {
    return hknpShapeInstanceClass;
}

static void finishLoadedObjecthknpShapeInstance(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpShapeInstance(f);
}

static void cleanupLoadedObjecthknpShapeInstance(void *p) {
    static_cast<hknpShapeInstance *>(p)->~hknpShapeInstance();
}

const hkTypeInfo hknpShapeInstanceTypeInfo(
    "hknpShapeInstance",
    "!hknpShapeInstance",
    finishLoadedObjecthknpShapeInstance,
    cleanupLoadedObjecthknpShapeInstance,
    0,
    sizeof(hknpShapeInstance));
