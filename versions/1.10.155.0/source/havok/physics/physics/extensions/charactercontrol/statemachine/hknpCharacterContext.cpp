#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"

void hknpCharacterContext::setFilterEnable(hkBool aBool) {
    m_filterEnable = aBool;
}

void hknpCharacterContext::setFilterParameters(float afValue, float afValue2, float afValue3) {
    m_gain = afValue;
    m_maxLinearSpeed = afValue2;
    m_maxLinearAcceleration = afValue3;
}

void hknpCharacterContext::setCharacterType(hknpCharacterContext::CharacterType aeCharacterType) {
    m_characterType = aeCharacterType;
}

int hknpCharacterContext::getNumUpdatesInCurrentState() const {
    return m_numUpdatesInCurrentState;
}

const hkVector4f &hknpCharacterContext::getPreviousSurfaceVelocity() const {
    return m_previousSurfaceVelocity;
}
