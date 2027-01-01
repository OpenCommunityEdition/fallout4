#include "havok/common/base/math/vector/hkvectornf.h"

void hkVectorNf::set(const float *apValue, int aiValue) {
    _setSize(aiValue);
    if (aiValue > 0)
        _setValues(m_elements, apValue, aiValue);
}

void hkVectorNf::setSizeAndZero(int aiValue) {
    _setSize(aiValue);
    setZero();
}
