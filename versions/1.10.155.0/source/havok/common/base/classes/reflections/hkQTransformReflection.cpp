#include "havok/common/base/math/qtransform/hkqtransform.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkQTransformClass;
extern const hkClass hkQTransformfClass;
extern const hkTypeInfo hkQTransformTypeInfo;

const hkClass hkQTransformClass(
    "hkQTransform",
    &hkQTransformfClass,
    sizeof(hkQTransform),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    2);

const hkClass &hkQTransform::staticClass() {
    return hkQTransformClass;
}

static void finishLoadedObjecthkQTransform(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkQTransform(f);
}

static void cleanupLoadedObjecthkQTransform(void *p) {
    static_cast<hkQTransform *>(p)->~hkQTransform();
}

const hkTypeInfo hkQTransformTypeInfo(
    "hkQTransform",
    "!hkQTransform",
    finishLoadedObjecthkQTransform,
    cleanupLoadedObjecthkQTransform,
    0,
    sizeof(hkQTransform));
