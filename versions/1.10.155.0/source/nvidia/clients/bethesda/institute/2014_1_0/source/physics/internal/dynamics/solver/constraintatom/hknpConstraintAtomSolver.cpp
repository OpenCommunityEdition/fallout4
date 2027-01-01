#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417a0da0
// hknpConstraintAtomSolver::setupConstraints   hknpconstraintatomsolver.cpp:41
namespace f4m_1417a0db0 {
extern void hknpConstraintAtomSolverSetup_buildJacobiansSt(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);

void hknpConstraintAtomSolver_setupConstraints(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  int64_t value1;

  value1 = *argument2;
  hknpConstraintAtomSolverSetup_buildJacobiansSt((uint64_t)(value1), (uint64_t)(value1 + 0x330), (uint64_t)(*(uint64_t *)(value1 + 0x128)), (uint32_t)(*(int *)(value1 + 0x148) + 1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  return;
}
}   // namespace f4m_1417a0db0

// @f4 0x1417a0df0
// hknpConstraintAtomSolver::solveJacobians   hknpconstraintatomsolver.cpp:794
namespace f4m_1417a0e00 {
struct hknpSimulationThreadContext;
struct hknpSolverStep;
struct hknpSolverInfo;

// src: PC_PDB_2019 0x1417a0e00
struct hknpConstraintAtomSolver
{
    virtual const void* solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                       const hknpSolverStep& solverStep, const void* jacRange, void* solverVelA,
                                       void* solverVelB, const void* motionEntryA, const void* motionEntryB) const;
};

// src: PDB 1.10.155
struct hknpSolverSumVelocity
{
    float m_linear[3];
    float m_angular[3];
    float m_extra[2];
};

// src: PDB 1.10.155 (hkBlockStreamBase::Range)
struct hkBlockStreamRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
};

// src: PDB 1.10.155
struct hknpCsJacRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
    hknpCsJacRange* m_next;
    void* m_reserved;
    unsigned char m_solverId;
    char m_pad[15];
    hkBlockStreamRange m_tempsRange;
};

// src: PDB 1.10.155
struct hknpIdxRange
{
    int m_start;
    int m_size;
};

// src: PDB 1.10.155
struct hknpSolverStepInfo
{
    char m_pad00[0x28];
    const hknpSolverInfo* m_solverInfo;
    char m_pad30[0x58];
    const hknpSolverSumVelocity* m_solverSumVelocities;
};

extern "C"
{
    extern unsigned char HK_flyingcolors_newphysics;
    void hknpCheckKeycode(hknpConstraintAtomSolver* self);
    void hknpProcessFlyingColors(unsigned char* flag);
    const hknpCsJacRange* hknpConstraintAtomSolver_solveJacobiansImpl(const hknpSimulationThreadContext* tl, const hknpSolverInfo* solverInfo,
                                        const hknpSolverStep* solverStep, const hknpCsJacRange* jacRange,
                                        const hkBlockStreamRange* tempsRange,
                                        const hknpSolverSumVelocity* sumVelocitiesA, void* solverVelA,
                                        const hknpSolverSumVelocity* sumVelocitiesB, void* solverVelB);
    void f_8_Impl_solveJacobians();
}

const void* hknpConstraintAtomSolver::solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                                    const hknpSolverStep& solverStep, const void* jacRange,
                                                    void* solverVelA, void* solverVelB,
                                                    const void* motionEntryA, const void* motionEntryB) const
{
    if (HK_flyingcolors_newphysics == 0)
    {
        hknpCheckKeycode(const_cast<hknpConstraintAtomSolver*>(this));
        hknpProcessFlyingColors(&HK_flyingcolors_newphysics);
        if (HK_flyingcolors_newphysics == 0)
            return nullptr;
    }

    const hknpSolverStepInfo* info = static_cast<const hknpSolverStepInfo*>(stepInfo);
    const hknpIdxRange* entryA = static_cast<const hknpIdxRange*>(motionEntryA);
    const hknpIdxRange* entryB = static_cast<const hknpIdxRange*>(motionEntryB);
    const hknpCsJacRange* range = static_cast<const hknpCsJacRange*>(jacRange);
    unsigned char solverId = range->m_solverId;
    do
    {
        if (&f_8_Impl_solveJacobians != nullptr)
        {
            hknpConstraintAtomSolver_solveJacobiansImpl(&tl, info->m_solverInfo, &solverStep, range, &range->m_tempsRange,
                          &info->m_solverSumVelocities[entryA->m_start], solverVelA,
                          &info->m_solverSumVelocities[entryB->m_start], solverVelB);
        }
        range = range->m_next;
    } while (range != nullptr && range->m_solverId == solverId);
    return range;
}
}   // namespace f4m_1417a0e00

// @f4 0x1417a2910
// hknpAtomSolverFunctions::computeAngularInverseMass   hkpsolverfunction.hxx:154
namespace f4m_1417a2920 {
namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a2920
	void computeAngularInverseMass(
		const hkVector4f& invIA,
		const hkVector4f& invIB,
		const hkMatrix3f& UA,
		const hkMatrix3f& UB,
		hkMatrix3f& K)
	{
		// Q14: binding the column references in interleaved A/B order fixes
		// MSVC 2012's CSE value-numbering and register coloring to 12 XMM
		// registers (xmm0-xmm11, frame 0x68) instead of spilling into xmm12.
		const hkVector4f& ua0 = UA.getColumn<0>();
		const hkVector4f& ub0 = UB.getColumn<0>();
		const hkVector4f& ua1 = UA.getColumn<1>();
		const hkVector4f& ub1 = UB.getColumn<1>();
		const hkVector4f& ua2 = UA.getColumn<2>();
		const hkVector4f& ub2 = UB.getColumn<2>();

		hkVector4f t00, t01, t02, t11, t12, t22;
		t00.setMul(ua0, ua0);
		t01.setMul(ua0, ua1);
		t02.setMul(ua0, ua2);
		t11.setMul(ua1, ua1);
		t12.setMul(ua1, ua2);
		t22.setMul(ua2, ua2);

		t00.mul(invIA);
		t01.mul(invIA);
		t02.mul(invIA);
		t11.mul(invIA);
		t12.mul(invIA);
		t22.mul(invIA);

		hkVector4f q00, q01, q02, q11, q12, q22;
		q00.setMul(ub0, ub0);
		q01.setMul(ub0, ub1);
		q02.setMul(ub0, ub2);
		q11.setMul(ub1, ub1);
		q12.setMul(ub1, ub2);
		q22.setMul(ub2, ub2);

		t00.addMul(q00, invIB);
		t01.addMul(q01, invIB);
		t02.addMul(q02, invIB);
		t11.addMul(q11, invIB);
		t12.addMul(q12, invIB);
		t22.addMul(q22, invIB);

		// Q14: inline expansion of Havok's HK_TRANSPOSE3f macro (matching the
		// _tmp/_ctmp locals); hkVector4UtilImpl::transpose alters register scheduling.
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t00.m_quad, t01.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t00.m_quad, t01.m_quad), t02.m_quad, 0xe4);
			t00.m_quad = _mm_movelh_ps(_tmp, t02.m_quad);
			t01.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t00.m_quad, _tmp), t02.m_quad, 0xd4);
			t02.m_quad = _ctmp;
		}
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t11.m_quad, t12.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t11.m_quad, t12.m_quad), t22.m_quad, 0xe4);
			t11.m_quad = _mm_movelh_ps(_tmp, t22.m_quad);
			t12.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t11.m_quad, _tmp), t22.m_quad, 0xd4);
			t22.m_quad = _ctmp;
		}

		hkVector4f dotsA;
		dotsA.setAdd(t00, t01);
		dotsA.add(t02);

		hkVector4f dotsB;
		dotsB.setAdd(t11, t12);
		dotsB.add(t22);

		K.setColumn<0>(dotsA);

		hkVector4f tmpB;
		t00.setBroadcast<1>(dotsA);
		tmpB.setPermutation<hkVectorPermutation::XXYY>(dotsB);
		tmpB.setSelect<hkVector4ComparisonMask::MASK_X>(t00, tmpB);
		K.setColumn<1>(tmpB);

		dotsA.setBroadcast<2>(dotsA);
		dotsB.setSelect<hkVector4ComparisonMask::MASK_X>(dotsA, dotsB);
		K.setColumn<2>(dotsB);
	}
}
}   // namespace f4m_1417a2920

// @f4 0x1417a2e20
// `hknpConstraintAtomSolver::solveJacobians'::`8'::Impl::solveJacobians   hknpconstraintatomsolver.cpp:816
namespace f4m_1417a2e30 {
extern void hknpConstraintAtomSolver_solveJacobiansImpl(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void f_8_Impl_solveJacobians(uint64_t argument1,int64_t argument2,uint64_t argument3,int64_t argument4, uint64_t argument5,uint64_t argument6,int *argument7,int *argument8)
{
  hknpConstraintAtomSolver_solveJacobiansImpl((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x28)), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument4 + 0x30), (uint64_t)((int64_t)*argument7 * 0x20 + *(int64_t *)(argument2 + 0x88)), (uint64_t)(argument5), (uint64_t)((int64_t)*argument8 * 0x20 + *(int64_t *)(argument2 + 0x88)), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1417a2e30

// @f4 0x1417a2ea0
// hkSymmetricMatrixUtilImpl<float>::_solve<4>   hksymmetricmatrix3util.inl:144
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a2eb0 {
// hkSymmetricMatrixUtilImpl<float>::_solve<4>  // src: PC_PDB_2019 0x1417a2eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Solves mtx * x = b for x with |x| <= vMax per component: the unbounded solution, then four Jacobi iterations that
// clamp it to the interval.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the ones it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Solves the linear system: mtx * v = b, for v.
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Computes vOut = t * vIn
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut);

    /// Solves the linear system: mtx * v = b for v, where |v| < vMax per component.
    /// The problem is a LCP and the returned solution is an approximation computed via Jacobi iterations.
    /// The number of iterations is given as a template parameter
    template <int NIter>
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl (this and the members below)
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
{
    typename hkRealTypes<FT>::Vector tmp0; tmp0.setMul(t.m_diag, vIn);       // [m00 * x, m11 * y, m22 * z]
    typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(t.m_offDiag, vIn);    // [m01 * x, m12 * y, m20 * z]
    typename hkRealTypes<FT>::Vector tmp2;
    tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);             // [y, z, x, w]
    tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]

    tmp0.addMul(t.m_offDiag, tmp2);                                           // [m00 * x + m01 * y, m11 * y + m12 * z, m22 * z + m20 * x]
    vOut.setAdd(tmp0, tmp1);                                                  // [m00 * x + m01 * y + m20 * z, m01 * x + m11 * y + m12 * z, m20 * x + m12 * y + m22 * z]
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut)
{
    typename hkRealTypes<FT>::SymmetricMatrix3 inv;
    _computeInverse(mtx, inv);
    _multiply(inv, b, solutionOut);
}

template <typename FT>
template <int NIter>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut)
{
    // Compute the unbounded solution
    typename hkRealTypes<FT>::Vector x; _solve(mtx, b, x);
    typename hkRealTypes<FT>::Vector vMin; vMin.template setNeg<3>(vMax);

    // Applying the limit makes the problem a LCP. Run a few Jacobi iterations
    // to compute an approximate solution that obeys the limits.
    typename hkRealTypes<FT>::Vector invD; invD.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(mtx.m_diag);
    for (int iter = NIter - 1; iter >= 0; iter--)
    {
        // Compute new solution
        typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(mtx.m_offDiag, x);    // [m01 * x, m12 * y, m20 * z]
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(x);               // [y, z, x, w]
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]
        x.setAddMul(tmp1, mtx.m_offDiag, tmp2);                                   // [m01 * y + m20 * z, m01 * x + m12 * z, m20 * x + m12 * y]
        x.setSub(b, x);
        x.mul(invD);

        // Clamp to interval
        x.setMin(x, vMax);
        x.setMax(x, vMin);
    }

    solutionOut = x;
}

template void hkSymmetricMatrixUtilImpl<float>::_solve<4>(const hkSymmetricMatrix3f& mtx, const hkVector4f& b, const hkVector4f& vMax, hkVector4f& solutionOut);
}   // namespace f4m_1417a2eb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a3360
// hknpAtomSolverFunctions::computeInverseVirtualMass3D<`anonymous namespace'::hknpVelocityAccumulator>   hkpsolverfunction.hxx:231
namespace f4m_1417a3370 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace {
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
};
}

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

template <class Accumulator>
void computeInverseVirtualMass3D(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                                 const hkQuaternionf &rotA, const hkQuaternionf &rotB,
                                 const hkVector4f &localArmDirA, const hkVector4f &localArmDirB,
                                 const Accumulator *__restrict mA, const Accumulator *__restrict mB,
                                 hkMatrix3f &outK, hkMatrix3f &UA, hkMatrix3f &UB);

// src: PC_PDB_2019 0x1417a3370
template <>
void computeInverseVirtualMass3D<hknpVelocityAccumulator>(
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

}
}   // namespace f4m_1417a3370

// @f4 0x1417a4210
// hknpConstraintSolver::iterateSolveJacobians<hknpCsAtomJacRange,void (__cdecl*)(hknpSimulationThreadContext const &,hknpSolverStepInfo const &,hknpSolverStep const &,hknpCsAtomJacRange const *,hknpSolv   hknpconstraintsolver.inl:65
namespace f4m_1417a4220 {
typedef uint64_t vfunc_t(...);

uint8_t * hknpConstraintSolver_iterateSolveJacobians(vfunc_t *a1,uint8_t *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6, uint8_t *a7,uint8_t *a8,uint8_t *a9)
{
    uint8_t v1;

    v1 = a5[0x20];
    do {
        if (a1 != (vfunc_t *)0x0) {
            (*(vfunc_t *)(a1))(a2,a3,a4,(uint8_t *)a5,a6,a7,a8, a9);
        }
        a5 = *(uint8_t **)(a5 + 0x10);
    } while ((a5 != (uint8_t *)0x0) && (a5[0x20] == v1));
    return a5;
}
}   // namespace f4m_1417a4220

// @f4 0x1417a4640
// hknpAtomSolverFunctions::solve1dAngular<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo,hknpAtomSolverStep>   hkpsolverfunction.hxx:1100
namespace f4m_1417a4650 {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getAngularDv0() const { return m_angular[1].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};

namespace hkpJacobianSchemaInfo
{
	struct Angular1D {};
}

class hkpJacobian1dAngularSchema : public hkpJacobianSchemaInfo::Angular1D
{
public:
	hkp2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		hkReal m_impulseApplied;
		hkReal m_usedImpulseFactor;
	};
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hknpAtomSolverFunctions
{
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a4650
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		const hkp2AngJacobian& jac = schema.m_jac;

		hkVector4f dv;
		dv.setMul(jac.m_angular[0], mA->m_angularVel);
		dv.addMul(jac.m_angular[1], mB->m_angularVel);

		hkSimdFloat32 impulse = (jac.getAngularDv0() - dv.horizontalAdd<3>()) * jac.getEffMassSr();

		hkVector4f impA; impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB; impB.setMul(mB->m_invMasses, impulse);
		mA->m_angularVel.addMul(impA, jac.m_angular[0]);
		mB->m_angularVel.addMul(impB, jac.m_angular[1]);

		hkSimdFloat32 applied; applied.load<1>(&temps->m_impulseApplied);
		applied.add(impulse);
		applied.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dAngular<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo&, const hknpAtomSolverStep&,
		const hkpJacobian1dAngularSchema&, hknpVelocityAccumulator* __restrict, hknpVelocityAccumulator* __restrict, hkpSolverElemTemp* __restrict);
}
}   // namespace f4m_1417a4650

// @f4 0x1417a4ad0
// hknpAtomSolverFunctions::solve1dBilateralWithImpulseLimit<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo,hknpAtomSolverStep>   hkpsolverfunction.hxx:1070
namespace f4m_1417a4ae0 {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

struct hkpSolverElemTemp
{
    float m_impulseApplied;
};

namespace
{
    // Field names inferred from the velocity updates.
    struct hknpVelocityAccumulator
    {
        hkVector4f linearVelocity;
        hkVector4f angularVelocity;
        hkVector4f invMasses;
    };
}

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    template <class Accumulator>
    hkSimdFloat32 getLinearDv0(const Accumulator* mA, const Accumulator* mB) const
    {
        hkVector4f linear, angular;
        linear.setSub(mA->linearVelocity, mB->linearVelocity);
        linear.mul(m_linear0);
        angular.setMul(m_angular[0], mA->angularVelocity);
        angular.addMul(m_angular[1], mB->angularVelocity);
        angular.add(linear);
        return m_linear0.getComponent<3>() - angular.horizontalAdd<3>();
    }

    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }

    template <class Accumulator>
    void applyImpulse(hkSimdFloat32Parameter impulse, Accumulator* mA, Accumulator* mB) const
    {
        hkVector4f scaleA, scaleB;
        scaleA.setMul(mA->invMasses, impulse);
        scaleB.setMul(mB->invMasses, impulse);
        mA->linearVelocity.addMul(scaleA.getComponent<3>(), m_linear0);
        mB->linearVelocity.subMul(scaleB.getComponent<3>(), m_linear0);
        mB->angularVelocity.addMul(scaleB, m_angular[1]);
        mA->angularVelocity.addMul(scaleA, m_angular[0]);
    }
};

class hkpJacobian1dBilateralSchema
{
public:
    hkp1Lin2AngJacobian m_jac;
};

namespace hknpAtomSolverFunctions
{
    template <class Accumulator, class SolverInfo, class SolverStep>
    void solve1dBilateralWithImpulseLimit(const SolverInfo& info, const SolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps);

    // src: PC_PDB_2019 0x1417a4ae0
    template <>
    void solve1dBilateralWithImpulseLimit<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps)
    {
        const hkSimdFloat32 vel = schema.m_jac.getLinearDv0(mA, mB);
        hkSimdFloat32 impulse = vel * schema.m_jac.getEffMassSr();
        hkSimdFloat32 applied;
        applied.load<1>(&temps->m_impulseApplied);
        const hkSimdFloat32 limit = schema.m_jac.getUserValueSr();
        const hkSimdFloat32 minImpulse = -limit - applied;
        const hkSimdFloat32 maxImpulse = limit - applied;
        impulse.setMax(minImpulse, impulse);
        impulse.setMin(maxImpulse, impulse);
        schema.m_jac.applyImpulse(impulse, mA, mB);
        applied.add(impulse);
        applied.store<1>(&temps->m_impulseApplied);
    }
}
}   // namespace f4m_1417a4ae0

// @f4 0x1417a5c90
// hknpAtomSolverFunctions::solveDeformableAngConstraintNpStub<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo,hknpAtomSolverStep>   hkpsolverfunction.hxx:986
namespace f4m_1417a5ca0 {
extern void hknpAtomSolverFunctions_getFuturePositions(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpAtomSolverFunctions_solveDeformableAngConstraint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpAtomSolverFunctions_solveDeformableAngConstraintNpStub(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hknpAtomSolverFunctions_getFuturePositions((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument3 + 0x80), (uint64_t)(argument3 + 0xa0), (uint64_t)(argument5), (uint64_t)(argument3 + 0x90), (uint64_t)(argument3 + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  hknpAtomSolverFunctions_solveDeformableAngConstraint((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1417a5ca0

// @f4 0x1417a6430
// hknpAtomSolverFunctions::solveDeformableLinConstraintNpStub<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo,hknpAtomSolverStep>   hkpsolverfunction.hxx:966
namespace f4m_1417a6440 {
extern void hknpAtomSolverFunctions_getFuturePositions(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpAtomSolverFunctions_solveDeformableLinConstraint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpAtomSolverFunctions_solveDeformableLinConstraintNpStub(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hknpAtomSolverFunctions_getFuturePositions((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument3 + 0x80), (uint64_t)(argument3 + 0xa0), (uint64_t)(argument5), (uint64_t)(argument3 + 0x90), (uint64_t)(argument3 + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  hknpAtomSolverFunctions_solveDeformableLinConstraint((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1417a6440

// @f4 0x1417a73a0
// hknpAtomSolverFunctions::solveStableAngularConstraint3d<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo,hknpAtomSolverStep>   hkpsolverfunction.hxx:730
namespace f4m_1417a73b0 {
struct __declspec(align(16)) Vec4_1417a73b0
{
    float x;
    float y;
    float z;
    float w;
};

struct __declspec(align(16)) Future_1417a73b0
{
    Vec4_1417a73b0 v0;
    Vec4_1417a73b0 v1;
};

struct Node_1417a73b0
{
    Vec4_1417a73b0 unk00;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Vec4_1417a73b0 unk30;
    Vec4_1417a73b0 unk40;
    Vec4_1417a73b0 unk50;
    Vec4_1417a73b0 unk60;
};

void hknpAtomSolverFunctions_getFuturePositions(void* context, void* argument, Vec4_1417a73b0* first, Vec4_1417a73b0* second, void* fifth, Vec4_1417a73b0* sixth, Vec4_1417a73b0* seventh, Future_1417a73b0* out1, Future_1417a73b0* out2);
void hknpAtomSolverFunctions_solveQuatAngular3D(Vec4_1417a73b0* first, Vec4_1417a73b0* second, void** third, void** fourth, Vec4_1417a73b0* fifth, Vec4_1417a73b0* sixth, void* seventh, void* eighth, void* ninth, Vec4_1417a73b0* tenth);

// Solve the stable angular 3D constraint atom.
// src: PC_PDB_2019 0x1417a73b0
void hknpAtomSolverFunctions_solveStableAngularConstraint3d(void* context, void* argument2, Node_1417a73b0* node, void* argument4, void* argument5, void* argument6)
{
    Future_1417a73b0 out1;
    Future_1417a73b0 out2;
    hknpAtomSolverFunctions_getFuturePositions(context, argument4, &node->unk30, &node->unk50, argument5, &node->unk40, &node->unk60, &out1, &out2);

    Vec4_1417a73b0 saved1 = out1.v0;
    Vec4_1417a73b0 saved2 = out2.v0;

    Vec4_1417a73b0 packed;
    __m128 source = _mm_load_ps(&node->unk30.x);
    __m128 wide = _mm_shuffle_ps(source, source, 0xff);
    __m128 other = _mm_load_ps(&node->unk00.x);
    _mm_store_ps(&packed.x, wide);
    __m128 mixed = _mm_shuffle_ps(other, other, 0xaa);
    __m128 yBroadcast = _mm_shuffle_ps(other, other, 0x55);
    _mm_store_ps(&out2.v0.x, mixed);
    _mm_store_ps(&out1.v0.x, yBroadcast);

    hknpAtomSolverFunctions_solveQuatAngular3D(&out1.v0, &out2.v0, &node->unk10, &node->unk20, &saved1, &saved2, argument4, argument5, argument6, &packed);
}
}   // namespace f4m_1417a73b0

// @f4 0x1417a74b0
// hknpAtomSolverFunctions::solveStableBallSocket<`anonymous namespace'::hknpVelocityAccumulator * __restrict,hkpSolverInfo,hknpAtomSolverStep>   hkpsolverfunction.hxx:1010
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417a74c0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkpSolverInfo;
struct hknpAtomSolverStep;
struct hkpSolverElemTemp;
class hknpVelocityAccumulator;
class hknpStableBallSocketSchema {
public:
  hkVector4f m_data0, m_armVecA, m_armVecB, m_data1;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void hknpAtomSolverFunctions_getFuturePositions(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);
extern void hknpAtomSolverFunctions_solveLinear3D(const hkMatrix3f &, const hkSimdFloat32 &,
                          const hkSimdFloat32 &, const hkVector4f &,
                          const hkVector4f &, const hkVector4f &,
                          const hkSimdFloat32 &, const hkSimdFloat32 &,
                          const hkQuaternionf &, const hkQuaternionf &,
                          hknpVelocityAccumulator *__restrict &,
                          hknpVelocityAccumulator *__restrict &,
                          hkpSolverElemTemp *__restrict, const hkSimdFloat32 &);
namespace hknpAtomSolverFunctions {
// src: PC_PDB_2019 0x1417a74c0
template <class Accumulator, class SolverInfo, class SolverStep>
void solveStableBallSocket(const SolverInfo &solverInfo, const SolverStep &temp,
                           const hknpStableBallSocketSchema &schema,
                           Accumulator &regA, Accumulator &regB,
                           hkpSolverElemTemp *__restrict temps) {
  hkQTransform coreToWorldA, coreToWorldB;
  hknpAtomSolverFunctions_getFuturePositions(solverInfo, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &coreToWorldA,
                &coreToWorldB);
  hkVector4f vArmA, vArmB;
  vArmA._setRotatedDir(coreToWorldA.getRotation(), schema.m_armVecA);
  vArmB._setRotatedDir(coreToWorldB.getRotation(), schema.m_armVecB);
  hkSimdFloat32 armLenA = schema.m_armVecA.getComponent<3>(),
                armLenB = schema.m_armVecB.getComponent<3>();
  hkVector4f vComAB, dA, dB, vError;
  vComAB.setSub(coreToWorldB.getTranslation(), coreToWorldA.getTranslation());
  dA.setMul(vArmA, armLenA);
  dB.setMul(vArmB, armLenB);
  vError.setSub(dB, dA);
  vError.add(vComAB);
  vError.mul(schema.m_data1.getComponent<0>());
  hkMatrix3f axes;
  axes.setIdentity();
  const hkSimdFloat32 fA = schema.m_data1.getComponent<2>(),
                      fB = schema.m_data1.getComponent<3>();
  vArmA.setXYZ_W(vArmA, armLenA);
  vArmB.setXYZ_W(vArmB, armLenB);
  const hkSimdFloat32 impulseMultiplier =
      schema.m_comAinWorld.getComponent<3>();
  hknpAtomSolverFunctions_solveLinear3D(
      axes, fA, fB, vArmA, vArmB, vError, schema.m_data0.getComponent<2>(),
      schema.m_data1.getComponent<1>(), coreToWorldA.getRotation(),
      coreToWorldB.getRotation(), regA, regB, temps, impulseMultiplier);
}
template void solveStableBallSocket<hknpVelocityAccumulator *__restrict,
                                    hkpSolverInfo, hknpAtomSolverStep>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableBallSocketSchema &, hknpVelocityAccumulator *__restrict &,
    hknpVelocityAccumulator *__restrict &, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a74c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417a7760
// hknpAtomSolverFunctions::solveStableStiffSpring<`anonymous namespace'::hknpVelocityAccumulator,hkpSolverInfo,hknpAtomSolverStep,hknpStableStiffSpringSchema>   hkpsolverfunction.hxx:499
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417a7770 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkpSolverInfo;
struct hknpAtomSolverStep;
struct hkpSolverElemTemp {
  hkFloat32 m_impulseApplied;
};
class hknpVelocityAccumulator {
public:
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
};
class hknpStableStiffSpringSchema {
public:
  hkVector4f m_limits, m_armVecA, m_armVecB;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void hknpAtomSolverFunctions_getFuturePositions(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);

static inline hkVector4f rotateArm(const hkQuaternionf &rotation,
                                   const hkVector4f &localArm) {
  hkVector4f result;
  result._setRotatedDir(rotation, localArm);
  result.mul(localArm.getComponent<3>());
  return result;
}

static inline hkVector4f localAngular(hkQuaternionf rotation,
                                      const hkVector4f &impulse) {
  hkVector4f delta;
  delta._setRotatedInverseDir(rotation, impulse);
  return delta;
}
namespace hknpAtomSolverFunctions {
// src: SYMBOL_MAP 0x1417a7770
template <class Accumulator, class SolverInfo, class SolverStep, class Schema>
void solveStableStiffSpring(const SolverInfo &solverInfo, const SolverStep &,
                            const Schema &schema, Accumulator *__restrict regA,
                            Accumulator *__restrict regB,
                            hkpSolverElemTemp *__restrict temps) {
  hkQTransform futureA, futureB;
  hknpAtomSolverFunctions_getFuturePositions(solverInfo, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &futureA,
                &futureB);
  hkVector4f armA = rotateArm(futureA.getRotation(), schema.m_armVecA);
  hkVector4f armB = rotateArm(futureB.getRotation(), schema.m_armVecB);
  const hkVector4f &weightsA = regA->m_invMasses;
  hkVector4f pivotA, pivotB, delta, direction;
  pivotA.setAdd(futureA.getTranslation(), armA);
  pivotB.setAdd(futureB.getTranslation(), armB);
  delta.setSub(pivotA, pivotB);
  hkSimdFloat32 length = direction.setNormalizedEnsureUnitLength<3>(delta);
  const hkVector4f &limits = schema.m_limits;
  hkSimdFloat32 high = limits.getComponent<2>();
  hkSimdFloat32 low = limits.getComponent<1>();
  hkSimdFloat32 upper, bounded;
  hkVector4fComparison below = length.less(low);
  upper.setSelect(high.less(length), high, length);
  bounded.setSelect(below, low, upper);
  hkSimdFloat32 error = bounded - length;
  if (error.isNotEqualZero()) {
    hkVector4f torqueA, torqueB;
    const hkVector4f &weightsB = regB->m_invMasses;
    torqueA.setCross(armA, direction);
    torqueB.setCross(armB, direction);
    hkVector4f linearMass, angularA, angularB;
    linearMass.setAdd(weightsA, weightsB);
    linearMass.setMax(linearMass,
                      hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    angularA.setMul(torqueA, torqueA);
    angularA.mul(weightsA);
    angularB.setMul(torqueB, torqueB);
    angularB.mul(weightsB);
    hkVector4f combined;
    combined.setAdd(angularA, angularB);
    combined.setW(linearMass);
    hkSimdFloat32 effectiveMass;
    effectiveMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(
        combined.horizontalAdd<4>());
    hkSimdFloat32 impulse =
        (schema.m_limits.template getComponent<3>() * error) * effectiveMass;
    impulse.mul(schema.m_comAinWorld.template getComponent<3>());
    torqueA.mul(impulse);
    torqueB.mul(impulse);
    direction.mul(impulse);
    hkVector4f localDeltaA = localAngular(futureA.getRotation(), torqueA);
    hkVector4f localDeltaB = localAngular(futureB.getRotation(), torqueB);
    hkVector4f weightedA;
    weightedA.setMul(weightsA, localDeltaA);
    regA->m_angularVel.add(weightedA);
    hkVector4f weightedB;
    weightedB.setMul(weightsB, localDeltaB);
    regB->m_angularVel.sub(weightedB);
    regA->m_linearVel.addMul(direction,
                             regA->m_invMasses.template getComponent<3>());
    regB->m_linearVel.subMul(direction,
                             regB->m_invMasses.template getComponent<3>());
    hkSimdFloat32 accumulated;
    accumulated.load<1>(&temps->m_impulseApplied);
    accumulated.add(impulse);
    accumulated.store<1>(&temps->m_impulseApplied);
  }
}
template void
solveStableStiffSpring<hknpVelocityAccumulator, hkpSolverInfo,
                       hknpAtomSolverStep, hknpStableStiffSpringSchema>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableStiffSpringSchema &, hknpVelocityAccumulator *__restrict,
    hknpVelocityAccumulator *__restrict, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a7770
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417a7ea0
// hkSymmetricMatrixUtilImpl<float>::_computeInverse   hksymmetricmatrix3util.inl:73
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a7eb0 {
// hkSymmetricMatrixUtilImpl<float>::_computeInverse  // src: PC_PDB_2019 0x1417a7eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Sets inverseOut to the inverse of the symmetric matrix origT, computed on a copy scaled by its largest element; a
// determinant below epsilon gives a zero matrix.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the one it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template class hkSymmetricMatrixUtilImpl<float>;
}   // namespace f4m_1417a7eb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a81c0
// hkSymmetricMatrixUtilImpl<float>::_solve   hksymmetricmatrix3util.inl:130
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417a81d0 {
// Bind the Havok constant tables to the game's data symbols.
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// hkSymmetricMatrixUtilImpl<float>::_solve  // src: PC_PDB_2019 0x1417a81d0
// Solves mtx * x = b by inverting the symmetric matrix and multiplying.
void hkSymmetricMatrixUtilImpl_solve(const hkSymmetricMatrix3Impl<float>& mtx, const hkVector4f& b, hkVector4f& solutionOut)
{
	// Largest absolute matrix element; scale by its reciprocal first.
	hkVector4f d;
	d.setAbs(mtx.m_diag);
	hkVector4f od;
	od.setAbs(mtx.m_offDiag);
	d.setMax(d, od);
	hkSimdFloat32 pivot = d.horizontalMax<3>();

	hkSimdFloat32 invPivot;
	invPivot.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

	hkVector4f d_xyz;
	d_xyz.setMul(invPivot, mtx.m_diag);
	hkVector4f od_xyz;
	od_xyz.setMul(invPivot, mtx.m_offDiag);
	hkVector4f d_yzx;
	d_yzx.setPermutation<hkVectorPermutation::YZXW>(d_xyz);
	hkVector4f d_zxy;
	d_zxy.setPermutation<hkVectorPermutation::ZXYW>(d_xyz);
	hkVector4f diag;
	diag.setMul(d_yzx, d_zxy);
	hkVector4f det;
	det.setMul(d_xyz, diag);

	hkVector4f od_yzx;
	od_yzx.setPermutation<hkVectorPermutation::YZXW>(od_xyz);
	hkVector4f od_zxy;
	od_zxy.setPermutation<hkVectorPermutation::ZXYW>(od_xyz);
	hkVector4f od_yzx_Sq;
	od_yzx_Sq.setMul(od_yzx, od_yzx);
	diag.sub(od_yzx_Sq);

	hkVector4f offDiag;
	offDiag.setMul(od_yzx, od_zxy);
	hkVector4f offDiagProd;
	offDiagProd.setMul(od_xyz, offDiag);
	det.m_quad = _mm_add_ps(det.m_quad, _mm_add_ps(offDiagProd.m_quad, offDiagProd.m_quad));
	offDiag.subMul(d_zxy, od_xyz);

	hkSimdFloat32 determinant = det.getComponent<0>() - d_xyz.dot<3>(od_yzx_Sq);
	hkSimdFloat32 absDet;
	absDet.setAbs(determinant);
	hkSimdFloat32 invDet;
	invDet.setReciprocal(determinant);
	invDet.zeroIfFalse(absDet.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
	invDet.mul(invPivot);

	hkSymmetricMatrix3Impl<float> inv;
	inv.m_diag.setMul(diag, invDet);
	inv.m_offDiag.setMul(offDiag, invDet);

	// inv * b
	hkVector4f tmp0;
	tmp0.setMul(inv.m_diag, b);
	hkVector4f tmp1;
	tmp1.setMul(inv.m_offDiag, b);
	hkVector4f tmp2;
	tmp2.setPermutation<hkVectorPermutation::YZXW>(b);
	tmp1.setPermutation<hkVectorPermutation::ZXYW>(tmp1);
	tmp0.addMul(inv.m_offDiag, tmp2);
	solutionOut.setAdd(tmp0, tmp1);
}
}   // namespace f4m_1417a81d0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417a83b0
// hkBlockStreamCommandWriter::allocBuffer   hkcommandstream.inl:25
namespace f4m_1417a83c0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/CommandStream/hkCommandStream.h and hkCommandStream.inl,
// Common/Base/Container/BlockStream/hkBlockStream.h and hkBlockStream.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h and hkBlockStreamBaseBlock.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h and hkBlockStreamBaseIterators.inl,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/hkBaseTypes.h

typedef unsigned char hkUchar;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef signed __int64 hkLong;

template <typename TYPE>
inline TYPE* hkAddByteOffset(TYPE* base, hkLong offset)
{
    return reinterpret_cast<TYPE*>(reinterpret_cast<hkUlong>(base) + offset);
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
private:
    hkUint32 m_memSizeAndRefCount;
};

class hkBlockStreamAllocator;
struct hkCommand;

namespace hkBlockStreamBase
{
    class Stream;

    struct Block
    {
    public:
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
        };

        void* begin();

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUchar m_data[BLOCK_DATA_SIZE];
    };

    inline void* Block::begin()
    {
        return m_data;
    }

    class Writer
    {
    public:
        void advance(int numBytes);
        void* reserveBytes(int numBytes);

    protected:
        // src: PC_PDB_2019 0x14175e7b0
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;

    protected:
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    inline void Writer::advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;

        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }

    inline void* Writer::reserveBytes(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        if (nextLocation <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        else
        {
            return allocateAndAccessNewBlock();
        }
    }
}

template <typename T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* reserve(int numBytes);
    };
};

template <typename T>
inline T* hkBlockStream<T>::Writer::reserve(int numBytes)
{
    return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
}

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    // src: PC_PDB_2019 0x1417a83c0
    void* allocBuffer(int size);

public:
    hkBlockStream<hkCommand>::Writer m_writer;
};

// src: PC_PDB_2019 0x1417a83c0 (function name)
void* hkBlockStreamCommandWriter::allocBuffer(int size)
{
    size = (size + 15) & ~15;
    void* data = m_writer.reserve(size);
    m_writer.advance(size);
    return data;
}
}   // namespace f4m_1417a83c0

// @f4 0x1417a8450
// hknpSimulationThreadContext::beginCommand   hknpsimulationthreadcontext.inl:37
namespace f4m_1417a8460 {
class hkCommand;
struct hkBlockStreamBase {
    struct Block {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint8_t m_data[0xfe0];   // 20
    };
    class Writer {
    public:
        void* reserve(int numBytes) {
            int loc = m_currentByteLocation;
            if (loc + numBytes <= 0xfe0)
                return &m_currentBlock->m_data[loc];
            return allocateAndAccessNewBlock();
        }
        void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_numElementsInCurrentBlock++;
        }
    protected:
        void* allocateAndAccessNewBlock();
    public:
        void* m_blockStream;               // 00
        Block* m_currentBlock;             // 08
        int m_currentByteLocation;         // 10
        int m_numElementsInCurrentBlock;   // 14
    };
};
struct hkBlockStreamCommandWriter {
    void* m_vtable;   // 00
    void* m_unk08;    // 08
    hkBlockStreamBase::Writer m_writer;   // 10
};
class hknpSimulationThreadContext {
public:
    hkCommand* beginCommand(int size) const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    hkBlockStreamCommandWriter* m_commandWriter;   // 3a0
};

// src: PC_PDB_2019 0x1417a8460
hkCommand* hknpSimulationThreadContext::beginCommand(int size) const {
    hkBlockStreamBase::Writer& w = m_commandWriter->m_writer;
    size = (size + 15) & ~15;
    hkCommand* cmd = static_cast<hkCommand*>(w.reserve(size));
    w.advance(size);
    return cmd;
}
}   // namespace f4m_1417a8460

// @f4 0x1417a8bd0
// hkMatrix3f::setMul   hkmatrix3f.inl:186
namespace f4m_1417a8be0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkMatrix3f::*force_emit)(hkQuaternionfParameter, const hkMatrix3f&) = &hkMatrix3f::setMul;
}   // namespace f4m_1417a8be0

// @f4 0x1417a90e0
// hkPadSpu<hknpSolverVelocity *>::val   hkbasetypes.h:868
namespace f4m_1417a90f0 {
// src: PC_PDB_2019 0x1417a90f0  hkPadSpu<hknpSolverSumVelocity const*>::hkPadSpu_val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_val() const;
};

void* hkPadSpu::hkPadSpu_val() const
{
    return ptr;
}
}   // namespace f4m_1417a90f0

// @f4 0x1417a90f0
// hkPadSpu<hknpSolverSumVelocity const *>::val   hkbasetypes.h:868
namespace f4m_1417a9100 {
// src: PC_PDB_2019 0x1417a9100  hkPadSpu<hknpSolverSumVelocity const*>::hkPadSpu_val_2
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_val_2() const;
};

void* hkPadSpu::hkPadSpu_val_2() const
{
    return ptr;
}
}   // namespace f4m_1417a9100

// @f4 0x1417a9100
// hkSimdFloat32::zeroIfTrue   hkssesimdreal.inl:351
namespace f4m_1417a9110 {
void hkSimdFloat32_zeroIfTrue(__m128* dst, const __m128* src)
{
    *dst = _mm_andnot_ps(*src, *dst);
}
}   // namespace f4m_1417a9110
