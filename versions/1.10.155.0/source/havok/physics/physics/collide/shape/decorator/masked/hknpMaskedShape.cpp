#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/source/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

hknpMaskedShape::hknpMaskedShape(hkFinishLoadedObjectFlag f) : hknpDecoratorShape(f), m_maskWrapper(f) {
    if (f.m_finishing)
        m_maskWrapper.m_maskedShape = this;
}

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

int hknpMaskedShape::getShapeKeys(unsigned int *shapeKeysOut, int capacity, unsigned int previousKey,
    const hknpShape::GetShapeKeysConfig &config) const {
    const hknpShape *child = m_coreShape;
    hknpShape::GetShapeKeysConfig childConfig = config;
    childConfig.m_mask = m_mask;
    return const_cast<hknpShape *>(child)->getShapeKeys(shapeKeysOut, capacity, previousKey, childConfig);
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
