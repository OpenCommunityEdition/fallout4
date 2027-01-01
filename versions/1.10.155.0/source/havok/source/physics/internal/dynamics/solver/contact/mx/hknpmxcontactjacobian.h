#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

struct hknpManifoldCollisionCache;

struct hknpContactJacobianTypes {
    struct HeaderData {
        unsigned int m_solverVelIdA;  // 0x0
        unsigned int m_solverVelIdB;  // 0x4
        hknpBodyId m_bodyIdA;  // 0x8
        hknpBodyId m_bodyIdB;  // 0xc
        unsigned int m_shapeKeyA;  // 0x10
        unsigned int m_shapeKeyB;  // 0x14
        unsigned char m_cellIndexA;  // 0x18
        unsigned char m_cellIndexB;  // 0x19
        unsigned char m_manifoldType;  // 0x1a
        unsigned char m_isLinkFlipped;  // 0x1b
        unsigned char m_numContactPoints;  // 0x1c
        unsigned char m_frictionEnabled;  // 0x1d
        unsigned char m_fractionOfClippedImpulseToApply;  // 0x1e
        unsigned char m_padding[1];  // 0x1f
        hknpCollisionFlags m_enabledModifiers;  // 0x20
        float m_contactPointMinusComA_DotNormal;  // 0x24
        hknpManifoldCollisionCache * m_collisionCacheInMainMemory;  // 0x28
    };
    template <int T>
    struct ContactPointData {
        // TODO m_effectiveMass: its type differs between instantiations, such as ?
        // TODO m_rhs: its type differs between instantiations, such as ?
        hkHalf m_angular[1][8];
    };
    typedef hknpContactJacobianTypes::ContactPointData<1> ?$ContactPointData@$00;
};

struct hknpContactFrictionJacobian {
    float m_frictionEffMass[3];  // 0x0
    float m_frictionRadius[1];  // 0xc
    float m_frictionRhs[3];  // 0x10
    float m_maxFrictionImpulse[1];  // 0x1c
    hkHalf m_deltaFictionRhs[3];  // 0x20
    hkHalf m_padding;  // 0x26
    hkHalf m_friction01Lin0[8];  // 0x30
    hkHalf m_friction0Ang01[8];  // 0x40
    hkHalf m_friction1Ang01[8];  // 0x50
    hkHalf m_frictionAngularAng01[8];  // 0x60
};

template <int T>
struct hknpMxContactJacobianBase {
    typedef hknpContactJacobianTypes::HeaderData ManifoldData;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO zeroManifold: DEPENDENT zeroManifold(DEPENDENT)
    // TODO prefetch: DEPENDENT prefetch()
    // TODO getSizeInBytes: DEPENDENT getSizeInBytes()
    // TODO unpackManifoldAngular: DEPENDENT unpackManifoldAngular(DEPENDENT, hkMxVector<DEPENDENT> *, hkMxVector<DEPENDENT> *)
    // TODO unpackContactPointAngular: DEPENDENT unpackContactPointAngular(DEPENDENT, hkVector4f *, hkVector4f *)
    // TODO unpackContactPointAngular: DEPENDENT unpackContactPointAngular(DEPENDENT, hkMxVector<T> *, hkMxVector<T> *)
    // TODO m_disableNegImpulseClip: its type differs between instantiations, such as unsigned char
    // TODO m_useIncreasedIterations: its type differs between instantiations, such as unsigned char
    // TODO m_maxNumContactPoints: its type differs between instantiations, such as unsigned char
    // TODO m_executeLastIterationOnly: its type differs between instantiations, such as unsigned char
    // TODO m_maxImpulsePerStep: its type differs between instantiations, such as ?
    // TODO m_massChangerData: its type differs between instantiations, such as ?
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData<T> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};
