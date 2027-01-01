#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"

extern const hkClass hknpDynamicCompoundShapeClass;
extern const hkTypeInfo hknpDynamicCompoundShapeTypeInfo;

const hkClass &hknpDynamicCompoundShape::staticClass() {
    return hknpDynamicCompoundShapeClass;
}

static void finishLoadedObjecthknpDynamicCompoundShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDynamicCompoundShape(f);
}

static void cleanupLoadedObjecthknpDynamicCompoundShape(void *p) {
    static_cast<hknpDynamicCompoundShape *>(p)->~hknpDynamicCompoundShape();
}

static const void *getVtablehknpDynamicCompoundShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDynamicCompoundShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDynamicCompoundShape(f);
    return u.pointer;
}

const hkTypeInfo hknpDynamicCompoundShapeTypeInfo(
    "hknpDynamicCompoundShape",
    "!hknpDynamicCompoundShape",
    finishLoadedObjecthknpDynamicCompoundShape,
    cleanupLoadedObjecthknpDynamicCompoundShape,
    getVtablehknpDynamicCompoundShape(),
    sizeof(hknpDynamicCompoundShape));
