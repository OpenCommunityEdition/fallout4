#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

inline hknpConstraint::hknpConstraint() : m_userData(0) {}

inline hknpConstraint::~hknpConstraint() {
    // 1 stands for a runtime that is not allocated yet.
    if (reinterpret_cast<unsigned __int64>(m_runtime) > 1) {
        hkMemoryRouter::getInstance().heap().blockFree(m_runtime, m_runtimeSize);
    }
}

inline bool hknpConstraint::isValid() const {
    return m_bodyIdA.isValid();
}
