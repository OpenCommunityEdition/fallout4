#include "havok/source/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/source/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

int hknpMaskedShape::calcSize() const {
    return 112;
}

void hknpMaskedShape::postFinish(void *apBuffer) {}

bool hknpMaskedShape::commitChanges() {
    bool bCommitChanges = m_mask->commitChanges();
    m_mutationSignals.m_shapeMutated.fire(2);
    return bCommitChanges;
}

int hknpMaskedShape::getLeafShapes(const unsigned int *apValue, int aiValue, hknpShapeCollector *apHknpShapeCollector) const {
    return m_coreShape->getLeafShapes(apValue, aiValue, apHknpShapeCollector);
}

hknpShapeSignals *hknpMaskedShape::getMutationSignals() {
    return &m_mutationSignals;
}

void hknpMaskedShape::MaskWrapper::setShapeKeyEnabled(unsigned int auiValue, bool abValue) {
    m_maskedShape->m_mask->setShapeKeyEnabled(auiValue, abValue);
}

bool hknpMaskedShape::MaskWrapper::commitChanges() {
    return m_maskedShape->commitChanges();
}

bool hknpMaskedShape::MaskWrapper::isShapeKeyEnabled(unsigned int auiValue) const {
    return m_maskedShape->m_mask->isShapeKeyEnabled(auiValue);
}

int hknpMaskedShape::MaskWrapper::calcSize() const {
    return 16;
}

hknpMaskedShape::MaskWrapper::MaskWrapper(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hknpShapeKeyMask(aFinishLoadedObjectFlag) {}
