#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

class hkTransformf;
class hknpWorld;
struct hknpBodyId;

class hknpSpringAction : public hknpBinaryAction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSpringAction(hknpBodyId, hknpBodyId);
    void setPositionsInWorldSpace(const hkTransformf &, const hkVector4f &, const hkTransformf &, const hkVector4f &);
    void setPositionsInBodySpace(const hkVector4f &, const hkVector4f &, float);
    const hkVector4f & getPositionAinA();
    const hkVector4f & getPositionBinB();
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
    const hkVector4f & getLastForce();
    virtual hknpAction::Result applyAction(hknpWorld *, float);
    virtual void onWorldShifted(const hkVector4f &);
    static float calcDampingfromDampingRatio(const float &, const float &, const float &);
    static float calcDampingRatiofromDamping(const float &, const float &, const float &);
    hkVector4f m_lastForce;  // 0x20
    hkVector4f m_positionAinA;  // 0x30
    hkVector4f m_positionBinB;  // 0x40
    float m_restLength;  // 0x50
    float m_strength;  // 0x54
    float m_damping;  // 0x58
    hkBool m_onCompression;  // 0x5c
    hkBool m_onExtension;  // 0x5d
};
