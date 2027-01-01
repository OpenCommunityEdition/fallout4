#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraintsolver/jacobian/hkpstableschemas.h"

class hkVector4f;
class hkp1Lin2AngJacobian;
class hkpJacobianSchema;
class hkpVelocityAccumulatorOffset;

class hkpChainLinkData : public hkpStableBallSocketSchema {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpChainLinkData);
};

class __declspec(align(16)) hkpJacobianStabilizedBallSocketChainSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianStabilizedBallSocketChainSchema);
    void initStabilizedBallSocketChainSchema(int, hkpVelocityAccumulatorOffset *, float, float, float, float);
    hkpChainLinkData *getLinkDatas();
    static hkp1Lin2AngJacobian *getJacobians(hkpJacobianSchema *);
    hkVector4f *getTempBuffer();
    hkpVelocityAccumulatorOffset *getAccumulatorOffsetsBase();
    void *getEnd();
    float m_typeBuffer;
    unsigned short m_numConstraints;
    unsigned int m_size;
    float m_tau;
    float m_damping;
    float m_cfm;
    float m_virtualMassFactor;
};
