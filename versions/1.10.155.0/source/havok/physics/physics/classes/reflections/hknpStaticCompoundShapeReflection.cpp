#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

extern const hkClass hknpStaticCompoundShapeClass;
extern const hkTypeInfo hknpStaticCompoundShapeTypeInfo;

const hkClass &hknpStaticCompoundShape::staticClass() {
    return hknpStaticCompoundShapeClass;
}

static void finishLoadedObjecthknpStaticCompoundShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpStaticCompoundShape(f);
}

static void cleanupLoadedObjecthknpStaticCompoundShape(void *p) {
    static_cast<hknpStaticCompoundShape *>(p)->~hknpStaticCompoundShape();
}

static const void *getVtablehknpStaticCompoundShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpStaticCompoundShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpStaticCompoundShape(f);
    return u.pointer;
}

const hkTypeInfo hknpStaticCompoundShapeTypeInfo(
    "hknpStaticCompoundShape",
    "!hknpStaticCompoundShape",
    finishLoadedObjecthknpStaticCompoundShape,
    cleanupLoadedObjecthknpStaticCompoundShape,
    getVtablehknpStaticCompoundShape(),
    sizeof(hknpStaticCompoundShape));
