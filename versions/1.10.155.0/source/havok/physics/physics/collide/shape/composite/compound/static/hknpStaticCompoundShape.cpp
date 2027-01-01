#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

extern hkClass hknpStaticCompoundShapeClass;

hknpStaticCompoundShape::hknpStaticCompoundShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hknpCompoundShape(aFinishLoadedObjectFlag) {}

const hkClass *hknpStaticCompoundShape::getClassType() const {
    return &hknpStaticCompoundShapeClass;
}

int hknpStaticCompoundShape::calcSize() const {
    return 208;
}
