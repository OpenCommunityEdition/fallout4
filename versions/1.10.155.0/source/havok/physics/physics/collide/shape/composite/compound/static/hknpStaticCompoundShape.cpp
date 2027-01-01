#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

extern hkClass hknpStaticCompoundShapeClass;

hknpStaticCompoundShape::hknpStaticCompoundShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hknpCompoundShape(aFinishLoadedObjectFlag) {}

hknpStaticCompoundShape::~hknpStaticCompoundShape() {
    if (m_boundingVolumeData) {
        m_boundingVolumeData->removeReference();
        m_boundingVolumeData = 0;
    }
}

const hkClass *hknpStaticCompoundShape::getClassType() const {
    return &hknpStaticCompoundShapeClass;
}

int hknpStaticCompoundShape::calcSize() const {
    return 208;
}
