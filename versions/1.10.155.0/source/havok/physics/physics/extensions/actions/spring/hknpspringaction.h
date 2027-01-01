#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"

class hkTransformf;
class hknpWorld;
struct hknpBodyId;

class hknpSpringAction : public hknpBinaryAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpSpringAction);
    hknpSpringAction(hknpBodyId, hknpBodyId);
    void setPositionsInWorldSpace(const hkTransformf &, const hkVector4f &, const hkTransformf &, const hkVector4f &);
    void setPositionsInBodySpace(const hkVector4f &, const hkVector4f &, float);
    const hkVector4f &getPositionAinA();
    const hkVector4f &getPositionBinB();
    void setStrength(float);
    float getStrength();
    void setDamping(float);
    float getDamping();
    void setRestLength(float);
    float getRestLength();
    void setOnCompression(hkBool);
    hkBool getOnCompression();
    void setOnExtension(hkBool);
    hkBool getOnExtension();
    const hkVector4f &getLastForce();
    virtual hknpAction::Result applyAction(hknpWorld *, float);
    virtual void onWorldShifted(const hkVector4f &);
    static float calcDampingfromDampingRatio(const float &, const float &, const float &);
    static float calcDampingRatiofromDamping(const float &, const float &, const float &);
    hkVector4f m_lastForce;
    hkVector4f m_positionAinA;
    hkVector4f m_positionBinB;
    float m_restLength;
    float m_strength;
    float m_damping;
    hkBool m_onCompression;
    hkBool m_onExtension;
};
