#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

const hkpShapeContainer *hkpShapeCollection::getContainer() const {
    if (this)
        return this;
    return 0;
}

void hkpShapeCollection::setWeldingInfo(unsigned int auiValue, short asValue) {}

void hkpShapeCollection::initWeldingInfo(hkpWeldingUtility::WeldingType aeWeldingType) {}
