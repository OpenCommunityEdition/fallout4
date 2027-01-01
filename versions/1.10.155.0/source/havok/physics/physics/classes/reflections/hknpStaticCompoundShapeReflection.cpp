#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

extern const hkClass hknpStaticCompoundShapeClass;
extern const hkClass hknpCompoundShapeClass;
extern hkPostFinishAttribute hknpStaticCompoundShape_hkPostFinish;
extern const hkClass hkPostFinishAttributeClass;
extern const hkTypeInfo hknpStaticCompoundShapeTypeInfo;

const hkInternalCustomAttributes::Attribute hknpStaticCompoundShape_AttributesList[] = {
    { "hk.PostFinish", &hknpStaticCompoundShape_hkPostFinish, &hkPostFinishAttributeClass },
};

const hkInternalCustomAttributes hknpStaticCompoundShape_Attributes = { hknpStaticCompoundShape_AttributesList, 1 };

const hkClass hknpStaticCompoundShapeClass("hknpStaticCompoundShape", &hknpCompoundShapeClass, sizeof(hknpStaticCompoundShape), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hknpStaticCompoundShape::Members), 1, 0,
    reinterpret_cast<const hkCustomAttributes *>(&hknpStaticCompoundShape_Attributes), 0, 1);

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
