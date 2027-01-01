#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"

extern const hkClass hkpCdBodyClass;
extern const hkClass hkpShapeClass;
extern const hkTypeInfo hkpCdBodyTypeInfo;

const hkInternalClassMember hkpCdBody::Members[] = {
    {"shape", &hkpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpCdBody, m_shape), 0},
    {"shapeKey", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCdBody, m_shapeKey), 0},
    {"motion", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCdBody, m_motion), 0},
    {"parent", &hkpCdBodyClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCdBody, m_parent), 0},
};

const hkClass hkpCdBodyClass(
    "hkpCdBody",
    0,
    sizeof(hkpCdBody),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpCdBody::Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkpCdBody::staticClass() {
    return hkpCdBodyClass;
}

static void cleanupLoadedObjecthkpCdBody(void *p) {
    static_cast<hkpCdBody *>(p)->~hkpCdBody();
}

const hkTypeInfo hkpCdBodyTypeInfo(
    "hkpCdBody",
    "!hkpCdBody",
    0,
    cleanupLoadedObjecthkpCdBody,
    0,
    sizeof(hkpCdBody));
