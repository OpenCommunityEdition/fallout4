#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"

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
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
    hkSimdFloat32 getRhs() const { return m_angular[1].getComponent<3>(); }
    void setEffMass(const hkSimdFloat32 &val) { m_angular[0].setComponent<3>(val); }
    void setRhs(const hkSimdFloat32 &val) { m_angular[1].setComponent<3>(val); }
    float *getEffMassPtr() { return &m_angular[0](3); }
    float *getRhsPtr() { return &m_angular[1](3); }
    float getRhsReal() const { return m_angular[1](3); }
    hkVector4f m_angular[2];
};

struct Jac3dFriction {
    hkp1Lin2AngJacobian m_jacDir0;
    hkp1Lin2AngJacobian m_jacDir1;
    hkp2AngJacobian m_jacAng;
    float m_invJac01;
    float m_maxImpulse;
    float m_contactRadius;
    float m_iterativeFriction;
};

struct PairVelocities {
    hkVector4f m_angVelA;
    hkVector4f m_angVelB;
    hkVector4f m_linVelA;
    hkVector4f m_linVelB;
};

struct VelocityAccumulator : public StreamContactSolver::PairVelocities {
    template <int N>
    void write();
    template <int N>
    void read(const hknpStreamContactJacobian *, hknpSolverVelocity *__restrict *const);
    hkVector4f m_invMassA;
    hkVector4f m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};

struct SolveStateHdr {
    template <int N>
    void write(hknpManifoldCollisionCache *, int);
    float *getNormalImpulsesAddress();
    const float *getNormalImpulsesAddress() const;
    float *normalImpulse(int pi);
    void init(int numPoints);
    void read(const hknpManifoldCollisionCache *, int);
    float frictionFraction;
    float firstNormalImpulse;
};

struct ImpulseClipper {
    template <int N>
    void clip(const hkSimdFloat32 &, hkSimdFloat32 &);
    template <int N>
    void init(const hknpStreamContactJacobian *);
    void clipBelow(const hkSimdFloat32 &prevImpulse, hkSimdFloat32 &impulse) const;
    void clipAbove(hkSimdFloat32 &impulse);
    hkSimdFloat32 maxImpulseThreshold;
    hkSimdFloat32 maxImpulseToAppply;
    float sumUnclipped;
    float sumClipped;
    unsigned int wasClipped;
    bool hasModifier;
    bool enableSticky;
};

}  // namespace StreamContactSolver

namespace hknpStreamContactSolverInternal {

class BuildContext {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BuildContext);
    hknpCsContactJacWriter *m_writer;
    hknpStreamContactSolverTypes::BuildConfig m_buildConfig;
    hknpStreamContactSolverTypes::BuildState m_buildState;
};

}  // namespace hknpStreamContactSolverInternal
