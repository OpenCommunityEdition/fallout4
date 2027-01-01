#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h"

void hknpThreadSafetyCheck::setEnabled(bool abValue) {
    m_enabled = abValue;
}
