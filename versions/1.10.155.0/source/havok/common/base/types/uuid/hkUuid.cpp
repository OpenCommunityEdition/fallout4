#include "havok/common/base/types/uuid/hkuuid.local.h"

unsigned int hkUuidPseudoRandomGenerator::getRand32() {
    return m_randomGenerator.getRand();
}
