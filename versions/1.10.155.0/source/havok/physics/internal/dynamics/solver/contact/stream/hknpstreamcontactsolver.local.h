#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"

class hkSimdFloat32;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpManifoldCollisionCache;

namespace StreamContactSolver {

enum JacHeaderType {
    JH_SHIFT_DYNAMIC_STATIC,
    JH_SHIFT_NOT_CONTIG,
    JH_SHIFT_PAIR,
    JH_SHIFT_PURE,
    JH_SHIFT_NOT_BRANCHING,
    JH_DYNAMIC_STATIC = 1,
    JH_NOT_CONTIG,
    JH_PAIR = 4,
    JH_PURE = 8,
    JH_NOT_BRANCHING = 16,
};

enum JacHeaderFlags {
    JH_NO_FLAGS,
    JH_IS_LINK_FLIPPED,
    JH_CONVERGE,
    JH_ENABLE_STICKY = 4,
    JH_SURFACE_VELOCITY_DIRTY = 8,
};

enum FrictionType {
    JH_NO_FRICTION,
    JH_FRICTION_3D = 3,
    JH_FRICTION_3D_ITER,
    JH_NUM_FRICTION_TYPES,
};

enum ModifierType {
    MODIFIER_NONE,
    MODIFIER_MASSCHANGER,
    MODIFIER_SURFACEVEL,
    MODIFIER_FUNC_BEGIN = 4,
    MODIFIER_FUNC_POSTSOLVE = 4,
    MODIFIER_FUNC_CLIPPED = 8,
    MODIFIER_FUNC_TOI = 16,
    MODIFIER_MFOLD_DATA = 28,
};

struct JacAngular {
    hkSimdFloat32 getEffMass() const;
    hkSimdFloat32 getRhs() const;
    void setEffMass(const hkSimdFloat32 & val);
    void setRhs(const hkSimdFloat32 & val);
    float * getEffMassPtr();
    float * getRhsPtr();
    float getRhsReal() const;
    hkVector4f m_angular[2];  // 0x0
};

struct Jac3dFriction {
    hkp1Lin2AngJacobian m_jacDir0;  // 0x0
    hkp1Lin2AngJacobian m_jacDir1;  // 0x30
    hkp2AngJacobian m_jacAng;  // 0x60
    float m_invJac01;  // 0x80
    float m_maxImpulse;  // 0x84
    float m_contactRadius;  // 0x88
    float m_iterativeFriction;  // 0x8c
};

struct PairVelocities {
    hkVector4f m_angVelA;  // 0x0
    hkVector4f m_angVelB;  // 0x10
    hkVector4f m_linVelA;  // 0x20
    hkVector4f m_linVelB;  // 0x30
};

struct VelocityAccumulator : public StreamContactSolver::PairVelocities {
    hkVector4f m_invMassA;  // 0x40
    hkVector4f m_invMassB;  // 0x50
    hknpSolverVelocity * m_velA;  // 0x60
    hknpSolverVelocity * m_velB;  // 0x68
    hkSimdFloat32 m_iterSumImpulses;  // 0x70
};

struct SolveStateHdr {
    float * getNormalImpulsesAddress();
    const float * getNormalImpulsesAddress() const;
    float * normalImpulse(int pi);
    void init(int numPoints);
    void read(const hknpManifoldCollisionCache *, int);
    float frictionFraction;  // 0x0
    float firstNormalImpulse;  // 0x4
};

struct ImpulseClipper {
    void clipBelow(const hkSimdFloat32 & prevImpulse, hkSimdFloat32 & impulse) const;
    void clipAbove(hkSimdFloat32 & impulse);
    hkSimdFloat32 maxImpulseThreshold;  // 0x0
    hkSimdFloat32 maxImpulseToAppply;  // 0x10
    float sumUnclipped;  // 0x20
    float sumClipped;  // 0x24
    unsigned int wasClipped;  // 0x28
    bool hasModifier;  // 0x2c
    bool enableSticky;  // 0x2d
};

}  // namespace StreamContactSolver

namespace hknpStreamContactSolverInternal {

class BuildContext {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCsContactJacWriter * m_writer;  // 0x0
    hknpStreamContactSolverTypes::BuildConfig m_buildConfig;  // 0x10
    hknpStreamContactSolverTypes::BuildState m_buildState;  // 0xe0
};

}  // namespace hknpStreamContactSolverInternal
