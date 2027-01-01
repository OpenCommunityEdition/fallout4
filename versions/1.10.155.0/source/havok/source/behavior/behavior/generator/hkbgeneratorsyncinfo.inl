#pragma once
#include "havok/common/base/container/string/hkstring.h"

inline void hkbGeneratorSyncInfo::operator=(const hkbGeneratorSyncInfo & other) {
    hkString::memCpy(this, &other, sizeof(hkbGeneratorSyncInfo));
    m_isMirrored = false;
}
