#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"

void hkMemorySnapshot::setRouterWiring(int aiValue, int aiValue2, int aiValue3, int aiValue4, int aiValue5) {
    m_routerWiring[0] = aiValue;
    m_routerWiring[1] = aiValue2;
    m_routerWiring[3] = aiValue4;
    m_routerWiring[2] = aiValue3;
    m_routerWiring[4] = aiValue5;
}
