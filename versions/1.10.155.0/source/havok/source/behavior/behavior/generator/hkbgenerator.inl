#pragma once
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"

inline hkbGeneratorSyncInfo & hkbGenerator::accessSyncInfo() {
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
}
