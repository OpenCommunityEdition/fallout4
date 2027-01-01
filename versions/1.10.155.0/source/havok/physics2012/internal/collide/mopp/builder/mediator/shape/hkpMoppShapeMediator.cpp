#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/internal/collide/mopp/builder/mediator/hkpmoppmediator.h"
#include "havok/physics2012/internal/collide/mopp/builder/mediator/shape/hkpmoppshapemediator.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

hkpMoppShapeMediator::hkpMoppShapeMediator(const hkpShapeContainer *apShapeContainer) : m_shape(apShapeContainer) {
    m_numChildShapes = apShapeContainer->getNumChildShapes();
}

hkpMoppShapeMediator::~hkpMoppShapeMediator() {
    m_shape = 0;
}

void hkpMoppShapeMediator::setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *apMoppSplittingPlaneDirection, int aiValue) {}

void hkpMoppShapeMediator::splitPrimitive(const hkpMoppCompilerPrimitive &arMoppCompilerPrimitive, const hkVector4f &arVector4f,
                                          float afValue, int aiValue, hkpMoppCompilerPrimitive *apMoppCompilerPrimitive) {
    *apMoppCompilerPrimitive = arMoppCompilerPrimitive;
}

int hkpMoppShapeMediator::getNumPrimitives() {
    return m_numChildShapes;
}
