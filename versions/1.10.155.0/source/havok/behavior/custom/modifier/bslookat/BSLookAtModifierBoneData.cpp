#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"

void BSLookAtModifierBoneData::Reset() {
    m_currentGain = 0.0f;
    m_currentFwdAxisLS = m_axisFwdLS;
    m_currentRotMS.setIdentity();
}
