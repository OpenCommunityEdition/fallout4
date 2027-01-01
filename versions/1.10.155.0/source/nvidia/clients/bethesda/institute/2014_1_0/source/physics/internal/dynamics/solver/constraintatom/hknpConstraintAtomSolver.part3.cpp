#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417a2a90
// hknpAtomSolverFunctions::computeInverseVirtualMass3D   hkpsolverfunction.hxx:295
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a2aa0 {
// src: PC_PDB_2019 0x1417a2aa0
#define HK_DISABLE_MATH_CONSTRUCTORS

static inline void _computeCrossProduct(hkVector4f arm, const hkMatrix3f& t, hkMatrix3f& u)
{
	const hkSimdFloat32 x = arm.getComponent<0>();
	const hkSimdFloat32 y = arm.getComponent<1>();
	const hkSimdFloat32 z = arm.getComponent<2>();
	hkVector4f c0; c0.setMul(t.getColumn<1>(), z); c0.subMul(t.getColumn<2>(), y);
	u.getColumn<0>() = c0;
	hkVector4f c1; c1.setMul(t.getColumn<2>(), x); c1.subMul(t.getColumn<0>(), z);
	u.getColumn<1>() = c1;
	hkVector4f c2; c2.setMul(t.getColumn<0>(), y); c2.subMul(t.getColumn<1>(), x);
	u.getColumn<2>() = c2;
}

static inline void _computeInverseBasisTransform(const hkMatrix3f& u, hkVector4fParameter invInertia, hkSymmetricMatrix3f& out)
{
	hkVector4f c0 = u.getColumn<0>();
	hkVector4f c1 = u.getColumn<1>();
	hkVector4f c2 = u.getColumn<2>();
	hkVector4f a0; a0.setMul(c0, invInertia);
	hkVector4f a1; a1.setMul(c1, invInertia);
	hkVector4f a2; a2.setMul(c2, invInertia);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a0, c0, a1, c1, a2, c2, out.m_diag);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(c1, a0, c2, a1, a2, c0, out.m_offDiag);
}

namespace hknpAtomSolverFunctions
{
	void computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB, const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, hkSymmetricMatrix3Impl<float>& outK, hkMatrix3f& UA, hkMatrix3f& UB);
}

void hknpAtomSolverFunctions::computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB, const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, hkSymmetricMatrix3Impl<float>& outK, hkMatrix3f& UA, hkMatrix3f& UB)
{
	hkQuaternionf invRotA; invRotA.setInverse(rotA);
	hkQuaternionf invRotB; invRotB.setInverse(rotB);
	hkRotationf tA; hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(invRotA, tA);
	hkRotationf tB; hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(invRotB, tB);
	_computeCrossProduct(vWorldArmA, tA, UA);
	_computeCrossProduct(vWorldArmB, tB, UB);

	hkSymmetricMatrix3f tmpUA; _computeInverseBasisTransform(UA, invInertiaA, tmpUA);
	hkSymmetricMatrix3f tmpUB; _computeInverseBasisTransform(UB, invInertiaB, tmpUB);
	hkSymmetricMatrix3f K; K.setAdd(tmpUA, tmpUB);
	K.addDiag(invInertiaA.getComponent<3>() + invInertiaB.getComponent<3>());
	outK = K;
}
}   // namespace f4m_1417a2aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a3d40
// hknpAtomSolverFunctions::getFuturePositions<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo>   hkpsolverfunction.hxx:385
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1417a3d50 {
#define g_vectorfConstants g_vectorfConstants_f
// the game's Havok was built without hkVector4f's copy constructor (kit opt-in); it gives the quaternion real-part broadcast its register form
#define HK_DISABLE_MATH_CONSTRUCTORS
// the 23-bit normalize loads hkMath::hkSse_floatHalf / hkSse_floatThree; bind them by address as the submitted havok files do
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

// layout read off the listing: the solver info keeps a vector at +0x40 and the step's delta time at +0x124
struct hkpSolverInfo {
    char m_pad0[0x40];
    hkVector4f m_integrateVelocityFactor;  // +0x40
    char m_pad50[0x124 - 0x50];
    hkFloat32 m_deltaTime;                 // +0x124
};
namespace {
// layout read off the listing: velocities at +0x00/+0x10, the ones scaled by the factor at +0x30/+0x40
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_pad20;
    hkVector4f m_linearVelDelta;
    hkVector4f m_angularVelDelta;
};
} // namespace

namespace hknpAtomSolverFunctions {
// src: PC_PDB_2019 0x1417a3d50
template <class Accumulator, class SolverInfo>
void getFuturePositions(const SolverInfo &info, const Accumulator *accA, const hkVector4f &comA,
                        const hkQuaternionf &rotA, const Accumulator *accB, const hkVector4f &comB,
                        const hkQuaternionf &rotB, hkQTransform *__restrict outA, hkQTransform *__restrict outB) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkVector4f factor;
    factor.setSub(info.m_integrateVelocityFactor, one);
    hkSimdFloat32 dt;
    dt.load<1>(&info.m_deltaTime);

    hkVector4f linA, linB;
    linA.setAddMul(accA->m_linearVel, accA->m_linearVelDelta, factor);
    linB.setAddMul(accB->m_linearVel, accB->m_linearVelDelta, factor);
    outA->m_translation.setAddMul(comA, linA, dt);
    outB->m_translation.setAddMul(comB, linB, dt);

    const hkSimdFloat32 halfDt = dt * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f angA, angB;
    angA.setAddMul(accA->m_angularVel, accA->m_angularVelDelta, factor);
    angA.mul(halfDt);
    angB.setAddMul(accB->m_angularVel, accB->m_angularVelDelta, factor);
    angB.mul(halfDt);
    angA.setXYZ_W(angA, one);
    angB.setXYZ_W(angB, one);

    hkQuaternionf qA, qB;
    qA.setInverseMul(rotA, reinterpret_cast<const hkQuaternionf &>(angA));
    qB.setInverseMul(rotB, reinterpret_cast<const hkQuaternionf &>(angB));
    qA.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    qB.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    outA->m_rotation = qA;
    outB->m_rotation = qB;
}
template void getFuturePositions<hknpVelocityAccumulator, hkpSolverInfo>(
    const hkpSolverInfo &, const hknpVelocityAccumulator *, const hkVector4f &, const hkQuaternionf &,
    const hknpVelocityAccumulator *, const hkVector4f &, const hkQuaternionf &, hkQTransform *__restrict,
    hkQTransform *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a3d50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1417a5d30
// hknpAtomSolverFunctions::solveDeformableLinConstraint<`anonymous namespace'::hknpVelocityAccumulator>   hkpsolverfunction.hxx:777
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a5d40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpSolverElemTemp {
    float m_impulseApplied;
};

namespace {
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invInertia;
};
}

static __forceinline void multiplySymmetric(const hkVector4f& diag, const hkVector4f& offDiag,
                                            const hkVector4f& v, hkVector4f& result)
{
    result.setMul(diag, v);
    hkVector4f next, previous;
    next.setPermutation<hkVectorPermutation::YZXW>(v);
    previous.setMul(offDiag, v);
    previous.setPermutation<hkVectorPermutation::ZXYW>(previous);
    result.addMul(offDiag, next);
    result.add(previous);
}

class hkpDeformableLinSchema {
public:
    hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
    hkVector4f m_pivotA, m_pivotB;
    hkVector4f m_offsetA, m_offsetB;

    __forceinline hkSimdFloat32 getArmLengthA() const { return m_pivotA.getComponent<3>(); }
    __forceinline hkSimdFloat32 getArmLengthB() const { return m_pivotB.getComponent<3>(); }
    __forceinline hkSimdFloat32 getErp() const { return m_ultimateStrengthOffDiag.getComponent<3>(); }

    __forceinline void computeMaxImpulse(const hkVector4f& error, hkVector4f& limit) const
    {
        hkSimdFloat32 length2 = error.lengthSquared<3>();
        hkSimdFloat32 invLength = length2.sqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>();
        hkVector4f direction;
        direction.setMul(error, invLength);
        direction.setSelect(length2.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()),
                            direction, hkVector4f::getConstant<HK_QUADREAL_1000>());
        hkSymmetricMatrix3f yieldStrength, ultimateStrength;
        hkSimdFloat32 length = length2 * invLength;
        hkVector4f yield, ultimate;
        hkSimdFloat32 extension = length - m_offsetA.getComponent<3>();
        yieldStrength.m_diag = m_yieldStrengthDiag;
        ultimateStrength.m_diag = m_ultimateStrengthDiag;
        ultimateStrength.m_offDiag = m_ultimateStrengthOffDiag;
        yieldStrength.m_offDiag = m_yieldStrengthOffDiag;
        multiplySymmetric(yieldStrength.m_diag, yieldStrength.m_offDiag, direction, yield);
        yield.setAbs(yield);
        multiplySymmetric(ultimateStrength.m_diag, ultimateStrength.m_offDiag, direction, ultimate);
        ultimate.setAbs(ultimate);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        hkSimdFloat32 ratio;
        ratio.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(length, m_offsetB.getComponent<3>());
        ratio.sub(m_ultimateStrengthDiag.getComponent<3>());
        ratio.setMax(ratio, zero);
        ratio.zeroIfFalse(extension.greaterZero());
        limit.setInterpolate(yield, ultimate, ratio);
    }
};

static __forceinline void solveBounded(const hkSymmetricMatrix3f& K, const hkVector4f& error,
                                       const hkVector4f& limit, hkVector4f& impulse)
{
    hkVector4f diagAbs, offAbs;
    diagAbs.setAbs(K.m_diag);
    offAbs.setAbs(K.m_offDiag);
    diagAbs.setMax(diagAbs, offAbs);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(diagAbs.horizontalMax<3>());
    hkSymmetricMatrix3f scaled;
    scaled.m_offDiag.setMul(K.m_offDiag, scale);
    scaled.m_diag.setMul(K.m_diag, scale);

    // The independent off-diagonal elements are xy, yz and zx.
    hkVector4f detProducts, diagPrev, offNext, offPrev;
    detProducts.setPermutation<hkVectorPermutation::YZXW>(scaled.m_diag);
    diagPrev.setPermutation<hkVectorPermutation::ZXYW>(scaled.m_diag);
    offNext.setPermutation<hkVectorPermutation::YZXW>(scaled.m_offDiag);
    offPrev.setPermutation<hkVectorPermutation::ZXYW>(scaled.m_offDiag);
    hkVector4f diagPair, offPair, offSquare;
    diagPair.setMul(detProducts, diagPrev);
    offSquare.setMul(offNext, offNext);
    offPair.setMul(offPrev, offNext);
    // The cyclic diagonal is dead once diagPair holds its product. Accumulate the determinant here.
    detProducts.setMul(offPair, scaled.m_offDiag);
    detProducts.add(detProducts);
    detProducts.addMul(diagPair, scaled.m_diag);
    hkVector4f invDiag, invOff;
    hkSymmetricMatrix3f inverse;
    invDiag.setSub(diagPair, offSquare);
    invOff.setSubMul(offPair, diagPrev, scaled.m_offDiag);
    hkSimdFloat32 determinant = detProducts.getComponent<0>() - offSquare.dot<3>(scaled.m_diag);
    hkSimdFloat32 magnitude, invDet;
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    magnitude.setAbs(determinant);
    invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(magnitude.greater(epsilon));
    invDet.mul(scale);

    inverse.m_diag.setMul(invDiag, invDet);
    inverse.m_offDiag.setMul(invOff, invDet);
    hkVector4f current;
    multiplySymmetric(inverse.m_diag, inverse.m_offDiag, error, current);

    hkVector4f inverseDiagonal, lower;
    inverseDiagonal.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(K.m_diag);
    lower.setNeg<3>(limit);
    for (int iter = 3; iter >= 0; --iter) {
        hkVector4f adjacent, next;
        adjacent.setMul(K.m_offDiag, current);
        adjacent.setPermutation<hkVectorPermutation::ZXYW>(adjacent);
        next.setPermutation<hkVectorPermutation::YZXW>(current);
        adjacent.addMul(next, K.m_offDiag);
        current.setSub(error, adjacent);
        current.mul(inverseDiagonal);
        current.setMin(current, limit);
        current.setMax(current, lower);
    }
    impulse = current;
}

namespace hknpAtomSolverFunctions {
extern void computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB,
    const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA,
    const hkVector4f& invInertiaB, hkSymmetricMatrix3f& outK, hkMatrix3f& UA, hkMatrix3f& UB);

template <class Accumulator>
void solveDeformableLinConstraint(const hkQTransform&, const hkQTransform&, const hkpDeformableLinSchema&,
    Accumulator* __restrict, Accumulator* __restrict, hkpSolverElemTemp* __restrict);

// src: PC_PDB_2019 0x1417a5d40
template <>
void solveDeformableLinConstraint<hknpVelocityAccumulator>(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB,
    const hkpDeformableLinSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
    hkpSolverElemTemp* __restrict temps)
{
    hkQuaternionf qB = coreToWorldB.m_rotation;
    hkQuaternionf qA = coreToWorldA.m_rotation;
    hkQuaternionf rotA, rotB;
    rotA = qA;
    rotB = qB;
    hkVector4f vWorldArmA, vWorldArmB, armA, armB;
    vWorldArmA._setRotatedDir(qA, schema.m_pivotA);
    armA = vWorldArmA;
    vWorldArmB._setRotatedDir(qB, schema.m_pivotB);
    armB = vWorldArmB;
    hkSymmetricMatrix3f K;
    hkMatrix3f UA, UB;
    computeInverseVirtualMass3D(rotA, rotB, armA, armB, mA->m_invInertia, mB->m_invInertia, K, UA, UB);

    hkVector4f vLinError, vMaxLinImpulse;
    vLinError.setSub(vWorldArmB, vWorldArmA);
    vLinError.add(coreToWorldB.m_translation);
    vLinError.sub(coreToWorldA.m_translation);
    schema.computeMaxImpulse(vLinError, vMaxLinImpulse);
    hkVector4f vPivotOffsetA, vPivotOffsetB;
    vPivotOffsetA._setRotatedDir(qA, schema.m_offsetA);
    vPivotOffsetB._setRotatedDir(qB, schema.m_offsetB);
    vLinError.sub(vPivotOffsetA);
    vLinError.sub(vPivotOffsetB);
    vLinError.mul(schema.getErp());

    hkVector4f vAngImpulseA, vAngImpulseB;
    solveBounded(K, vLinError, vMaxLinImpulse, vLinError);
    const hkSimdFloat32 y = vLinError.getComponent<1>();
    const hkSimdFloat32 x = vLinError.getComponent<0>();
    const hkSimdFloat32 z = vLinError.getComponent<2>();
    vAngImpulseA.setMul(x, UA.getColumn<0>());
    vAngImpulseA.addMul(y, UA.getColumn<1>());
    vAngImpulseA.addMul(z, UA.getColumn<2>());
    vAngImpulseB.setMul(x, UB.getColumn<0>());
    vAngImpulseB.addMul(y, UB.getColumn<1>());
    vAngImpulseB.addMul(z, UB.getColumn<2>());
    vAngImpulseA.mul(schema.getArmLengthA());
    vAngImpulseB.mul(schema.getArmLengthB());
    hkVector4f impApplied;
    impApplied.load<3, HK_IO_BYTE_ALIGNED>(&temps->m_impulseApplied);
    impApplied.add(vLinError);
    hkVector4f deltaA;
    deltaA.setMul(mA->m_invInertia, vAngImpulseA);
    hkVector4f deltaB;
    deltaB.setMul(mB->m_invInertia, vAngImpulseB);
    impApplied.store<3, HK_IO_BYTE_ALIGNED>(&temps->m_impulseApplied);
    mA->m_angularVel.add(deltaA);
    mB->m_angularVel.sub(deltaB);
    mA->m_linearVel.addMul(vLinError, mA->m_invInertia.getComponent<3>());
    mB->m_linearVel.subMul(vLinError, mB->m_invInertia.getComponent<3>());
}

}
}   // namespace f4m_1417a5d40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a64d0
// hknpAtomSolverFunctions::solveLinear3D<`anonymous namespace'::hknpVelocityAccumulator * __restrict>   hkpsolverfunction.hxx:327
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a64e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpSolverElemTemp {
    hkReal m_impulseApplied;
};

namespace {
class hknpVelocityAccumulator {
  public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
};
} // namespace

namespace hknpAtomSolverFunctions {

static __forceinline void _computeCrossMul(hkVector4f arm, hkMatrix3f columns, hkMatrix3f &out) {
    hkVector4f armYZX, armZXY;
    armYZX.setPermutation<hkVectorPermutation::YZXW>(arm);
    armZXY.setPermutation<hkVectorPermutation::ZXYW>(arm);

    const hkVector4f &axis0 = columns.getColumn<0>();
    const hkVector4f &axis1 = columns.getColumn<1>();
    const hkVector4f &axis2 = columns.getColumn<2>();

    hkVector4f y0, y1, y2, z0, z1, z2;
    y0.setPermutation<hkVectorPermutation::YZXW>(axis0);
    y1.setPermutation<hkVectorPermutation::YZXW>(axis1);
    y2.setPermutation<hkVectorPermutation::YZXW>(axis2);
    z0.setPermutation<hkVectorPermutation::ZXYW>(axis0);
    z1.setPermutation<hkVectorPermutation::ZXYW>(axis1);
    z2.setPermutation<hkVectorPermutation::ZXYW>(axis2);
    z0.mul(armYZX);
    z1.mul(armYZX);
    z2.mul(armYZX);

    out.getColumn<0>().setSubMul(z0, armZXY, y0);
    out.getColumn<1>().setSubMul(z1, armZXY, y1);
    out.getColumn<2>().setSubMul(z2, armZXY, y2);
}

static __forceinline void angularEntry(const hkVector4f &a, const hkVector4f &aOther,
                                       const hkVector4f &b, const hkVector4f &bOther,
                                       hkVector4f invIA, hkVector4f invIB,
                                       hkVector4f &entry) {
    hkVector4f left, right;
    left.setMul(a, aOther);
    right.setMul(b, bOther);
    left.mul(invIA);
    right.mul(invIB);
    entry.setAdd(left, right);
}

static __forceinline void computeAngularInverseMass(hkVector4f invIA, hkVector4f invIB,
                                                    const hkMatrix3f &UA, const hkMatrix3f &UB, hkMatrix3f &K) {
    const hkVector4f &a0 = UA.getColumn<0>(), &a1 = UA.getColumn<1>(), &a2 = UA.getColumn<2>();
    const hkVector4f &b0 = UB.getColumn<0>(), &b1 = UB.getColumn<1>(), &b2 = UB.getColumn<2>();
    hkVector4f xx, xy, xz, yy, yz, zz;
    angularEntry(a0, a0, b0, b0, invIA, invIB, xx);
    angularEntry(a0, a1, b0, b1, invIA, invIB, xy);
    angularEntry(a0, a2, b0, b2, invIA, invIB, xz);
    angularEntry(a1, a1, b1, b1, invIA, invIB, yy);
    angularEntry(a2, a1, b2, b1, invIA, invIB, yz);
    angularEntry(a2, a2, b2, b2, invIA, invIB, zz);
    hkVector4f first, last;

    // The transposes put three matrix entries in parallel lanes for the sums.
    hkVector4Util::transpose(xx, xy, xz);
    hkVector4Util::transpose(yy, yz, zz);
    first.m_quad = _mm_add_ps(xx.m_quad, xy.m_quad);
    last.m_quad = _mm_add_ps(yy.m_quad, yz.m_quad);
    first.m_quad = _mm_add_ps(xz.m_quad, first.m_quad);
    last.m_quad = _mm_add_ps(zz.m_quad, last.m_quad);
    hkVector4f middle;
    middle.m_quad = _mm_unpacklo_ps(last.m_quad, last.m_quad);
    middle.setComponent<0>(first.getComponent<1>());
    hkVector4f third = last;
    third.setComponent<0>(first.getComponent<2>());
    K.setCols(first, middle, third);
}

// Both accumulator arguments use the same concrete specialization of computeInverseVirtualMass3D.
// @f4-second-body 0x1417a3370
void hknpAtomSolverFunctions_computeInverseVirtualMass3D(
    const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
    const hkQuaternionf &rotA, const hkQuaternionf &rotB,
    const hkVector4f &localArmDirA, const hkVector4f &localArmDirB,
    const hknpVelocityAccumulator *__restrict mA, const hknpVelocityAccumulator *__restrict mB,
    hkMatrix3f &outK, hkMatrix3f &UA, hkMatrix3f &UB) {
    hkVector4f dA, dB;
    dA = localArmDirA;
    dB = localArmDirB;

    hkVector4f invIA, invIB;
    invIA = mA->m_invMasses;
    invIB = mB->m_invMasses;
    hkSimdFloat32 invMassAB = invIA.getComponent<3>() + invIB.getComponent<3>();
    hkSimdFloat32 armLenA = dA.getComponent<3>();
    hkSimdFloat32 armLenB = dB.getComponent<3>();
    invIA.mul(armLenA * fA);
    invIB.mul(armLenB * fB);

    hkMatrix3f tmpA, tmpB;
    _computeCrossMul(dA, axes, tmpA);
    _computeCrossMul(dB, axes, tmpB);

    hkQuaternionf invRotA, invRotB;
    invRotA.setInverse(rotA);
    invRotB.setInverse(rotB);
    UA.setMul(invRotA, tmpA);
    UB.setMul(invRotB, tmpB);

    hkMatrix3f K;
    computeAngularInverseMass(invIA, invIB, UA, UB, K);
    K.addDiagonal(invMassAB);
    outK = K;
}

template <class AccumulatorPtr>
void solveLinear3D(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                   const hkVector4f &armDirA, const hkVector4f &armDirB, const hkVector4f &bias,
                   const hkSimdFloat32 &maxLinearImpulse, const hkSimdFloat32 &maxAngularImpulse,
                   const hkQuaternionf &rotA, const hkQuaternionf &rotB, AccumulatorPtr &regA,
                   AccumulatorPtr &regB, hkpSolverElemTemp *__restrict temps,
                   const hkSimdFloat32 &impulseMultiplier);
typedef hknpVelocityAccumulator *__restrict AccumulatorPtr;
static __forceinline void applyLinearImpulse(hknpVelocityAccumulator *__restrict a,
                                             hknpVelocityAccumulator *__restrict b, const hkVector4f &world,
                                             const hkVector4f &angA, const hkVector4f &angB) {
    hkVector4f torqueA;
    torqueA.setMul(angA, a->m_invMasses);
    hkVector4f torqueB;
    torqueB.setMul(angB, b->m_invMasses);
    a->m_angularVel.add(torqueA);
    b->m_angularVel.sub(torqueB);
    const hkSimdFloat32 invMassA = a->m_invMasses.getComponent<3>();
    const hkSimdFloat32 invMassB = b->m_invMasses.getComponent<3>();
    hkVector4f dvA;
    dvA.setMul(invMassA, world);
    hkVector4f dvB;
    dvB.setMul(invMassB, world);
    a->m_linearVel.add(dvA);
    b->m_linearVel.sub(dvB);
}
// src: PC_PDB_2019 0x1417a64e0
template <>
void solveLinear3D<AccumulatorPtr>(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                                   const hkVector4f &armDirA, const hkVector4f &armDirB,
                                   const hkVector4f &bias, const hkSimdFloat32 &maxLinearImpulse,
                                   const hkSimdFloat32 &maxAngularImpulse, const hkQuaternionf &rotA,
                                   const hkQuaternionf &rotB, AccumulatorPtr &regA, AccumulatorPtr &regB,
                                   hkpSolverElemTemp *__restrict temps,
                                   const hkSimdFloat32 &impulseMultiplier) {
    hkMatrix3f K, UA, UB;
    hknpAtomSolverFunctions_computeInverseVirtualMass3D(axes, fA, fB, rotA, rotB, armDirA, armDirB, regA, regB, K, UA, UB);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(K.getColumn<0>().getComponent<0>());
    scale.setMax(scale, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setMin(scale, hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());
    K.mul(scale);
    hkVector4f vFullLambda;
    K.solveSymmetric(bias, vFullLambda);
    vFullLambda.mul(scale);
    vFullLambda.mul(impulseMultiplier);
    hkVector4f vLinLambda, vAngLambda;
    vLinLambda.setClampedToMaxLength(vFullLambda, maxLinearImpulse);
    vAngLambda.setClampedToMaxLength(vFullLambda, maxAngularImpulse);
    hkVector4f vLinImpulse, vLocalAngImpulseA, vLocalAngImpulseB;
    vLinImpulse._setRotatedDir(axes, vLinLambda);
    vLocalAngImpulseA._setRotatedDir(UA, vAngLambda);
    vLocalAngImpulseB._setRotatedDir(UB, vAngLambda);
    vLocalAngImpulseA.mul(fA);
    vLocalAngImpulseB.mul(fB);
    hkVector4f impApplied;
    impApplied.load<3>(&temps->m_impulseApplied);
    impApplied.add(vFullLambda);
    applyLinearImpulse(regA, regB, vLinImpulse, vLocalAngImpulseA, vLocalAngImpulseB);
    impApplied.store<3>(&temps->m_impulseApplied);
}
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a64e0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a7e30
// hkMatrix3UtilImpl<float>::_computeCrossProduct   hkmatrix3util.inl:198
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a7e40 {
// hkMatrix3UtilImpl<float>::_computeCrossProduct  // src: PC_PDB_2019 0x1417a7e40
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Matrix/hkMatrix3Util.h and hkMatrix3Util.inl).
// Sets each column of matrixOut to the cross product of the same column of matrixIn with v.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h (the one member this file defines); a private
// stand-in until include/ has the class
template <typename FT>
class hkMatrix3UtilImpl
{
public:
    static __forceinline void _computeCrossProduct(const typename hkRealTypes<FT>::Matrix3& matrixIn, typename hkRealTypes<FT>::VectorParameter v,
                                                   typename hkRealTypes<FT>::Matrix3& matrixOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.inl
template <typename FT>
__forceinline void hkMatrix3UtilImpl<FT>::_computeCrossProduct(const typename hkRealTypes<FT>::Matrix3& matrixIn, typename hkRealTypes<FT>::VectorParameter v,
                                                               typename hkRealTypes<FT>::Matrix3& matrixOut)
{
    const typename hkRealTypes<FT>::Scalar x = v.template getComponent<0>();
    const typename hkRealTypes<FT>::Scalar y = v.template getComponent<1>();
    const typename hkRealTypes<FT>::Scalar z = v.template getComponent<2>();

    // the three columns of the source matrix
    const typename hkRealTypes<FT>::Vector sc0 = matrixIn.template getColumn<0>();
    const typename hkRealTypes<FT>::Vector sc1 = matrixIn.template getColumn<1>();
    const typename hkRealTypes<FT>::Vector sc2 = matrixIn.template getColumn<2>();

    // each destination column is a difference of two scaled source columns
    typename hkRealTypes<FT>::Vector dc0;
    dc0.setMul(sc1, z);
    dc0.subMul(sc2, y);
    typename hkRealTypes<FT>::Vector dc1;
    dc1.setMul(sc2, x);
    dc1.subMul(sc0, z);
    typename hkRealTypes<FT>::Vector dc2;
    dc2.setMul(sc0, y);
    dc2.subMul(sc1, x);
    matrixOut.setCols(dc0, dc1, dc2);
}

template class hkMatrix3UtilImpl<float>;
}   // namespace f4m_1417a7e40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a7fe0
// hkSymmetricMatrixUtilImpl<float>::_computeInverseBasisTransform   hksymmetricmatrix3util.inl:42
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a7ff0 {
// hkSymmetricMatrixUtilImpl<float>::_computeInverseBasisTransform  // src: PC_PDB_2019 0x1417a7ff0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Sets mtxOut to Transpose(R) * Diag(vD) * R, the symmetric matrix of R's basis scaled by the diagonal vD.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the one member this file
// defines); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _computeInverseBasisTransform(const typename hkRealTypes<FT>::Matrix3& R, typename hkRealTypes<FT>::VectorParameter vD,
                                                            typename hkRealTypes<FT>::SymmetricMatrix3& mtxOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverseBasisTransform(const typename hkRealTypes<FT>::Matrix3& R, typename hkRealTypes<FT>::VectorParameter vD,
                                                                                typename hkRealTypes<FT>::SymmetricMatrix3& mtxOut)
{
    // the columns of R
    const typename hkRealTypes<FT>::Vector c0 = R.template getColumn<0>();
    const typename hkRealTypes<FT>::Vector c1 = R.template getColumn<1>();
    const typename hkRealTypes<FT>::Vector c2 = R.template getColumn<2>();

    typename hkRealTypes<FT>::Vector dc0; dc0.setMul(c0, vD);
    typename hkRealTypes<FT>::Vector dc1; dc1.setMul(c1, vD);
    typename hkRealTypes<FT>::Vector dc2; dc2.setMul(c2, vD);

    hkVector4UtilImpl<FT>::dot3_3vs3(dc0, c0, dc1, c1, dc2, c2, mtxOut.m_diag);
    hkVector4UtilImpl<FT>::dot3_3vs3(dc0, c1, dc1, c2, dc2, c0, mtxOut.m_offDiag);
}

template class hkSymmetricMatrixUtilImpl<float>;
}   // namespace f4m_1417a7ff0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
