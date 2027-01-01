#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/internal/collide/mopp/builder/mediator/cachedshape/hkpmoppcachedshapemediator.h"
#include "havok/physics2012/internal/collide/mopp/builder/mediator/hkpmoppmediator.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpMoppCachedShapeMediator::hkpMoppCachedShapeMediator(const hkpShapeContainer *apShapeContainer) : m_shapeCollection(apShapeContainer) {
    m_numChildShapes = apShapeContainer->getNumChildShapes();
}

void hkpMoppCachedShapeMediator::projectPrimitive(const hkpMoppCompilerPrimitive &arMoppCompilerPrimitive, int aiValue, float *apValue,
                                                  float *apValue2) {
    *apValue = m_arrayConvexShapeData[static_cast<int>(arMoppCompilerPrimitive.m_primitiveID2)].m_extents[aiValue].m_min;
    *apValue2 = m_arrayConvexShapeData[static_cast<int>(arMoppCompilerPrimitive.m_primitiveID2)].m_extents[aiValue].m_max;
}

void hkpMoppCachedShapeMediator::splitPrimitive(const hkpMoppCompilerPrimitive &arMoppCompilerPrimitive, const hkVector4f &arVector4f,
                                                float afValue, int aiValue, hkpMoppCompilerPrimitive *apMoppCompilerPrimitive) {
    *apMoppCompilerPrimitive = arMoppCompilerPrimitive;
}

int hkpMoppCachedShapeMediator::getNumPrimitives() {
    return m_numChildShapes;
}
