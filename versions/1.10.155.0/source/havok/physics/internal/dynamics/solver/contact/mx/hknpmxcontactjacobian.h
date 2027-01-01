#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

struct hknpManifoldCollisionCache;

struct hknpContactJacobianTypes {
    struct HeaderData {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    };
    template <int T>
    struct ContactPointData {
        __declspec(align(16)) hkHalf m_angular[1][8];
        float m_effectiveMass[1];
        float m_rhs[1];
    };
};

struct hknpContactFrictionJacobian {
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    __declspec(align(16)) hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

template <int SIZE>
struct hknpMxContactJacobianBase {
    typedef hknpContactJacobianTypes::HeaderData ManifoldData;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMxContactJacobianBase);
    template <int N>
    void copyFrom(const hknpMxContactJacobianBase<1> &, int, int);
    template <int N, int M>
    void packManifoldAngular(int manifoldIndex, int pointIndex, const hkMxVector<1> &angular0, const hkMxVector<1> &angular1);
    void zeroManifold(int);
    void prefetch();
    int getSizeInBytes() const { return sizeof(*this); }
    void unpackManifoldAngular(int manifoldIndex, hkMxVector<4> *__restrict angular0, hkMxVector<4> *__restrict angular1) const;
    void unpackContactPointAngular(int pointIndex, hkVector4f *angular0, hkVector4f *angular1) const;
    void unpackContactPointAngular(int pointIndex, hkMxVector<SIZE> *__restrict angular0, hkMxVector<SIZE> *__restrict angular1) const;
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[1];
    __declspec(align(16)) float m_massChangerData[1];
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData<SIZE> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};

#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.inl"
