#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/uuid/hkuuid.h"
#include "havok/common/base/types/uuid/hkuuid.local.h"

extern hkUuid s_nilUuid;

unsigned int hkUuidPseudoRandomGenerator::getRand32() {
    return m_randomGenerator.getRand();
}

const hkUuid &hkUuid::getNil() {
    return s_nilUuid;
}

hkUuid::hkUuid(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4) {
    m_data[0] = auiValue;
    m_data[1] = auiValue2;
    m_data[3] = auiValue4;
    m_data[2] = auiValue3;
}

hkUuid::hkUuid(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) {}
