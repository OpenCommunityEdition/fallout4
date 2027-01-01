#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"

bool hkbGenerator::canRecycleOutput() const {
    return false;
}

void hkbGenerator::setLocalTime(const hkbContext &arHkbContext, float afValue) {}

void hkbGenerator::discardSyncInfo() {
    delete m_syncInfo;
    m_syncInfo = 0;
}
