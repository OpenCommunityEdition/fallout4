#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"

void BSLookAtModifier::ResetGains() {
    for (int i = 0; i < m_bones.getSize(); ++i)
        m_bones[i].m_currentGain = 0.0f;
    for (int j = 0; j < m_eyeBones.getSize(); ++j)
        m_eyeBones[j].m_currentGain = 0.0f;
}
