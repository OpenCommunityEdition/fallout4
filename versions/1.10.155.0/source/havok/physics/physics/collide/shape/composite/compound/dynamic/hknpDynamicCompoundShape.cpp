#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"

extern const hkClass hknpDynamicCompoundShapeClass;

hknpDynamicCompoundShape::hknpDynamicCompoundShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                   hknpCompoundShape(aFinishLoadedObjectFlag) {}

hknpDynamicCompoundShape::~hknpDynamicCompoundShape() {
    if (m_boundingVolumeData) {
        m_boundingVolumeData->removeReference();
        m_boundingVolumeData = 0;
    }
}

const hkClass *hknpDynamicCompoundShape::getClassType() const {
    return &hknpDynamicCompoundShapeClass;
}

int hknpDynamicCompoundShape::calcSize() const {
    return 208;
}
