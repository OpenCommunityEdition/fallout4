#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"

extern const hkClass hknpDynamicCompoundShapeClass;

hknpDynamicCompoundShape::hknpDynamicCompoundShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                   hknpCompoundShape(aFinishLoadedObjectFlag) {}

const hkClass *hknpDynamicCompoundShape::getClassType() const {
    return &hknpDynamicCompoundShapeClass;
}

int hknpDynamicCompoundShape::calcSize() const {
    return 208;
}
