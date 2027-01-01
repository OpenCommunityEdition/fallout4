#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x1419da4a0
// NpJacobianBuilder::buildJacobianFromRackAndPinionAtom   hkpbuildjacobianfromatoms.hxx:1401
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419da4b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpConstraintAtom {
  hkUint16 m_type;
};
struct hkpRackAndPinionConstraintAtom : hkpConstraintAtom {
  float m_pinionRadiusOrScrewPitch;
  hkBool m_isScrew;
  char m_memOffsetToInitialAngleOffset, m_memOffsetToPrevAngle, m_memOffsetToRevolutionCounter;
};

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  __forceinline const hkRotationf& getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf*>(&m_scratch0);
  }
};

struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator*> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf*> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
};
class hkpJacobianSchema;
class hkpConstraintRuntime;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
  hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};
struct hkp1Lin2AngJacobian {
  hkVector4f m_linear0, m_angular[2];
};
struct hkpJacobian1dBilateralUserTauSchema {
  hkp1Lin2AngJacobian m_jac;
  float m_tau, m_damping, m_padding[2];

  __forceinline void init1dBilateralUserTau(float tau, float damping) {
    m_tau = tau;
    m_damping = damping;
  }

  __forceinline void setType() {
    // The schema tag occupies the low byte of the biased first component.
    float* header = &m_jac.m_linear0(0);
    *header += FLT_EPSILON;
    *reinterpret_cast<hkUint8*>(this) = 7;
  }
};

namespace hkJacobianBuilder {
static __forceinline hkSimdFloat32 diagonal(const hkVector4f& angularA, const hkVector4f& angularB,
                                            const hkVector4f& invMassA, const hkVector4f& invMassB) {
  hkVector4f inertiaA, inertiaB, linear;
  inertiaA.setMul(angularA, angularA);
  inertiaB.setMul(angularB, angularB);
  inertiaA.mul(invMassA);
  inertiaB.mul(invMassB);
  inertiaA.add(inertiaB);
  linear.setAdd(invMassA, invMassB);
  linear.setMax(linear, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
  inertiaA.setW(linear);
  return inertiaA.horizontalAdd<4>();
}

static __forceinline void buildLinearAndRhs(const hkpVelocityAccumulator* a,
    const hkpVelocityAccumulator* b, const hkVector4f& positionA, const hkVector4f& positionB,
    const hkVector4f& axis, float virtualMass, const float& rhsFactor, hkp1Lin2AngJacobian& jac) {
  hkVector4f armA, armB, crossA, crossB;
  armA.setSub(positionA, a->m_scratch3);
  armB.setSub(positionB, b->m_scratch3);
  crossA.setCross(armA, axis);
  crossB.setCross(axis, armB);
  hkVector4f angularA, angularB;
  angularA._setRotatedDir(a->getCoreFromWorldMatrix(), crossA);
  angularB._setRotatedDir(b->getCoreFromWorldMatrix(), crossB);
  hkSimdFloat32 diag = diagonal(angularA, angularB, a->m_invMasses, b->m_invMasses);
  jac.m_angular[1].setXYZ_W(angularB, diag);
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(virtualMass);
  mass.div(diag);
  jac.m_angular[0].setXYZ_W(angularA, mass);
  hkVector4f diff;
  diff.setSub(positionB, positionA);
  jac.m_linear0.setW(diff.dot<3>(axis) * hkSimdFloat32::fromFloat(rhsFactor));
}

static __forceinline void buildLinearAndRhsForScrew(const hkpVelocityAccumulator* a,
    const hkpVelocityAccumulator* b, const hkVector4f& positionA, const hkVector4f& positionB,
    const hkVector4f& axis, float rhsFactor, float virtualMass, float pitch, hkp1Lin2AngJacobian& jac) {
  hkVector4f armA, armB, crossA, crossB;
  armA.setSub(positionA, a->m_scratch3);
  armB.setSub(positionB, b->m_scratch3);
  crossA.setCross(armA, axis);
  crossB.setCross(axis, armB);
  hkSimdFloat32 screwPitch = hkSimdFloat32::fromFloat(pitch);
  crossA.addMul(screwPitch, axis);
  crossB.subMul(screwPitch, axis);
  hkVector4f& angularA = jac.m_angular[0];
  angularA._setRotatedDir(a->getCoreFromWorldMatrix(), crossA);
  hkVector4f& angularB = jac.m_angular[1];
  angularB._setRotatedDir(b->getCoreFromWorldMatrix(), crossB);
  hkVector4f rotatedB = angularB;
  hkSimdFloat32 diag = diagonal(jac.m_angular[0], rotatedB, a->m_invMasses, b->m_invMasses);
  jac.m_angular[1].setXYZ_W(rotatedB, diag);
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(virtualMass) / diag;
  jac.m_angular[0].setW(mass);
  hkVector4f diff;
  diff.setSub(positionB, positionA);
  jac.m_linear0.setW(diff.dot<3>(axis) * hkSimdFloat32::fromFloat(rhsFactor));
}
}

extern const float DAT_142c5442c;
extern const float DAT_142deffd4;
namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419da4b0
void buildJacobianFromRackAndPinionAtom(const hkpRackAndPinionConstraintAtom& atom,
    const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB,
    hkpConstraintQueryOut& out) {
  hkpConstraintRuntime* runtime = out.m_constraintRuntime.val();
  float& initialAngleOffset = *reinterpret_cast<float*>(hkAddByteOffset(runtime, atom.m_memOffsetToInitialAngleOffset));
  float& prevAngle = *reinterpret_cast<float*>(hkAddByteOffset(runtime, atom.m_memOffsetToPrevAngle));
  int& revolutionCounter = *reinterpret_cast<int*>(hkAddByteOffset(runtime, atom.m_memOffsetToRevolutionCounter));
  hkpJacobian1dBilateralUserTauSchema* schema =
      reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema + 1);

  hkVector4f contactPositionA = baseA.getTranslation();
  hkVector4f contactPositionB = baseB.getTranslation();
  hkVector4f pinionRotationAxis = baseA.getRotation().getColumn<0>();
  hkVector4f rackShiftAxis = baseB.getRotation().getColumn<0>();
  hkVector4f arbitraryErrorAxisInWOrB, cross;
  cross.setZero();
  if (!atom.m_isScrew) {
    cross.setCross(rackShiftAxis, pinionRotationAxis);
    hkSimdFloat32 length2 = cross.lengthSquared<3>();
    if (length2 < hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()) {
      out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
      return;
    }
    cross.mul(length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
    hkSimdFloat32 f = hkSimdFloat32::fromFloat(atom.m_pinionRadiusOrScrewPitch);
    contactPositionA.addMul(f, cross);
    contactPositionB.addMul(f, cross);
    arbitraryErrorAxisInWOrB = cross;
  } else {
    hkSimdFloat32 cosx;
    cosx.setAbs(pinionRotationAxis.dot<3>(rackShiftAxis));
    const float minCos = DAT_142c5442c;
    if (cosx < hkSimdFloat32::fromFloat(minCos)) {
      out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
      return;
    }
    arbitraryErrorAxisInWOrB = baseB.getRotation().getColumn<1>();
  }

  hkSimdFloat32 sine = baseA.getRotation().getColumn<1>().dot<3>(arbitraryErrorAxisInWOrB);
  hkSimdFloat32 cosine = baseA.getRotation().getColumn<2>().dot<3>(arbitraryErrorAxisInWOrB);
  float computedAngle;
  const float pi = 3.14159265358979323846f;
  hkVector4fUtil::atan2(sine, cosine).store<1>(&computedAngle);
  hkVector4f diff;
  diff.setSub(contactPositionB, contactPositionA);
  float rhs = diff.dot<3>(rackShiftAxis).getReal();
  if (initialAngleOffset == 0) {
    initialAngleOffset = computedAngle - rhs / atom.m_pinionRadiusOrScrewPitch;
    initialAngleOffset = initialAngleOffset == 0 ? DAT_142deffd4 : initialAngleOffset;
    prevAngle = computedAngle;
  }
  if (computedAngle - prevAngle > pi)
    --revolutionCounter;
  if (computedAngle - prevAngle < -pi)
    ++revolutionCounter;
  prevAngle = computedAngle;
  float fullAngle = revolutionCounter * (2.0f * pi);
  fullAngle += computedAngle - initialAngleOffset;
  float f = atom.m_pinionRadiusOrScrewPitch;
  float fullAngularRhs = fullAngle * f;
  {
    hkp1Lin2AngJacobian* __restrict jac = &schema->m_jac;
    jac->m_linear0 = rackShiftAxis;
    if (!atom.m_isScrew) {
      hkVector4f pinionRhsDirection;
      pinionRhsDirection.setCross(pinionRotationAxis, cross);
      fullAngularRhs *= pinionRhsDirection.dot<3>(rackShiftAxis).getReal();
      hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, contactPositionA,
          contactPositionB, rackShiftAxis, in.m_virtMassFactor, in.m_rhsFactor.ref(), *jac);
    } else {
      fullAngularRhs *= 1.0f / (2.0f * pi);
      hkJacobianBuilder::buildLinearAndRhsForScrew(in.m_bodyA, in.m_bodyB, contactPositionA,
          contactPositionB, rackShiftAxis, in.m_rhsFactor, in.m_virtMassFactor, f, *jac);
    }
    const hkpConstraintQueryStepInfo* __restrict step = &in;
    schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
    float jacRhs = (rhs - fullAngularRhs) * step->m_rhsFactor;
    jac->m_linear0(3) = jacRhs;
  }
  schema->setType();
}
}
}   // namespace f4m_1419da4b0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dc280
// NpJacobianBuilder::buildJacobianFromAngFrictionAtom<hkpConstraintQueryIn>   hkpbuildjacobianfromatoms.hxx:925
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419dc290 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const __m128 DAT_143828680;

class hkpVelocityAccumulator {
public:
  unsigned char m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;

  __forceinline const hkMatrix3f &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkMatrix3f *>(&m_scratch0);
  }
};

class hkpConstraintQueryStepInfo {
public:
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
};

struct hkpAngFrictionConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_firstFrictionAxis, m_numFrictionAxes;
  float m_maxFrictionTorque;
  hkUint8 m_padding[4];
  __forceinline int numSolverResults() const { return 2 * m_numFrictionAxes; }
};

class hkpSolverResults {
public:
  float m_impulseApplied, m_internalSolverData;
};

union SchemaHeader {
  float value;
  hkUint8 type;
  __forceinline void setType(hkUint8 tag) {
    value += FLT_EPSILON;
    type = tag;
  }
};
struct AngularFrictionSchema {
  hkVector4f angularA;
  hkVector4f angularB;
  float maxImpulse;
  int axisIndex;
};

class hkpJacobianSchema;
class hkpConstraintRuntime;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};

struct SkipSchema {
  SchemaHeader header;
  unsigned char m_resultCount;
  unsigned char m_reserved[11];
};

static __forceinline void _1dAngularFrictionBuildJacobian(const hkpAngFrictionConstraintAtom &afi,
                                                          const hkVector4f *axis,
                                                          const hkpConstraintQueryIn &in,
                                                          hkpConstraintQueryOut &out) {
  const hkUint8 count = afi.m_numFrictionAxes;
  const float torque = afi.m_maxFrictionTorque;
  const hkpSolverResults *result =
      reinterpret_cast<const hkpSolverResults *>(out.m_constraintRuntime.val());
  AngularFrictionSchema *sc =
      reinterpret_cast<AngularFrictionSchema *>(out.m_jacobianSchemas.val());

  hkLong cursor = 0;
  for (int i = 0; i < count; ++i, ++sc, ++cursor) {
    const float virtualMassFactor = 1.0f;
    const hkVector4f &direction = axis[cursor];
    hkVector4f negAxis;
    negAxis.setNeg<4>(direction);
    hkSimdFloat32 effectiveMass = hkSimdFloat32::fromFloat(virtualMassFactor);
    const hkpVelocityAccumulator &a = *in.m_bodyA, &b = *in.m_bodyB;
    sc->angularA._setRotatedDir(a.getCoreFromWorldMatrix(), direction);
    sc->angularB._setRotatedDir(b.getCoreFromWorldMatrix(), negAxis);
    hkVector4f inertiaA, inertiaB;
    inertiaA.setMul(sc->angularA, sc->angularA);
    inertiaB.setMul(sc->angularB, sc->angularB);
    inertiaA.mul(a.m_invMasses);
    inertiaB.mul(b.m_invMasses);
    inertiaA.add(inertiaB);
    hkSimdFloat32 sum = inertiaA.horizontalAdd<3>() + hkSimdFloat32::convert(DAT_143828680);
    effectiveMass.div(sum);
    sc->angularA.setW(effectiveMass);
    const hkSimdFloat32 target = hkSimdFloat32::fromFloat(result[2 * cursor].m_internalSolverData);
    sc->angularB.setW(hkSimdFloat32::fromFloat(in.m_rhsFactor) * target);
    sc->maxImpulse = torque * in.m_microStepDeltaTime;
    sc->axisIndex = i;
    reinterpret_cast<SchemaHeader *>(sc)->setType(14);
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(sc);
}

static __forceinline void hkSkipSolverResults(int numResults, hkpConstraintQueryOut &out) {
  SkipSchema *skip = reinterpret_cast<SkipSchema *>(out.m_jacobianSchemas.val());
  const float header = skip->header.value + FLT_EPSILON;
  skip->header.value = header;
  skip->header.type = 3;
  skip->m_resultCount = static_cast<hkUint8>(numResults);
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(skip + 1);
}

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngFrictionAtom(const hkpAngFrictionConstraintAtom &, const Query &,
                                      const hkRotationf &, const hkRotationf &, hkpConstraintQueryOut *);

template <>
// src: PC_PDB_2019 0x1419dc290
void buildJacobianFromAngFrictionAtom<hkpConstraintQueryIn>(
    const hkpAngFrictionConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkRotationf &baseA, const hkRotationf &baseB, hkpConstraintQueryOut *out) {
  if (atom.m_isEnabled && atom.m_maxFrictionTorque != 0.0f) {
    _1dAngularFrictionBuildJacobian(atom, &baseA.getColumn(atom.m_firstFrictionAxis), in, *out);
  } else {
    hkSkipSolverResults(atom.numSolverResults(), *out);
  }
}

}
}   // namespace f4m_1419dc290
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
