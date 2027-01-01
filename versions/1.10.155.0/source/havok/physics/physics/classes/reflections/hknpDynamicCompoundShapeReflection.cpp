#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"

extern const hkClass hknpDynamicCompoundShapeClass;
extern const hkClass hknpCompoundShapeClass;
extern hkPostFinishAttribute hknpDynamicCompoundShape_hkPostFinish;
extern const hkClass hkPostFinishAttributeClass;
extern const hkTypeInfo hknpDynamicCompoundShapeTypeInfo;

const hkInternalCustomAttributes::Attribute hknpDynamicCompoundShape_AttributesList[] = {
    { "hk.PostFinish", &hknpDynamicCompoundShape_hkPostFinish, &hkPostFinishAttributeClass },
};

const hkInternalCustomAttributes hknpDynamicCompoundShape_Attributes = { hknpDynamicCompoundShape_AttributesList, 1 };

const hkClass hknpDynamicCompoundShapeClass("hknpDynamicCompoundShape", &hknpCompoundShapeClass, sizeof(hknpDynamicCompoundShape), 0, 0, 0,
    0, reinterpret_cast<const hkClassMember *>(hknpDynamicCompoundShape::Members), 1, 0,
    reinterpret_cast<const hkCustomAttributes *>(&hknpDynamicCompoundShape_Attributes), 0, 1);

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
