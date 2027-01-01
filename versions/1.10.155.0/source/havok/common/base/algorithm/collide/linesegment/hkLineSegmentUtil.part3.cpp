#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141890ab0
// hkLineSegmentUtil::capsuleCapsuleManifold   hklinesegmentutil.cpp:122
namespace f4m_141890ac0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS

// src: PC_PDB_2019 0x141890ac0 (hkLineSegmentUtil::capsuleCapsuleManifold; parameter and local names)
// src: Havok 2013.2 hkContactPoint.h:47-116 / hkContactPoint.inl:9-82 (size 0x20)
class hkContactPoint
{
public:
    inline void setPosition(const hkVector4& position);
    inline const hkVector4& getNormal() const;
    inline const hkVector4& getSeparatingNormal() const;
    inline void setSeparatingNormal(hkVector4Parameter normal, hkSimdRealParameter dist);
    inline void setSeparatingNormal(const hkVector4& separatingNormal);
    inline hkSimdReal getDistanceSimdReal() const;
    __forceinline void setDistanceSimdReal(hkSimdRealParameter newValue);

    hkVector4 m_position;
    hkVector4 m_separatingNormal; // .w is the distance
};

inline const hkVector4& hkContactPoint::getNormal() const
{
    return m_separatingNormal;
}

inline void hkContactPoint::setPosition(const hkVector4& position)
{
    m_position = position;
}

inline const hkVector4& hkContactPoint::getSeparatingNormal() const
{
    return m_separatingNormal;
}

inline void hkContactPoint::setSeparatingNormal(hkVector4Parameter normal, hkSimdRealParameter dist)
{
    m_separatingNormal.setXYZ_W(normal, dist);
}

inline void hkContactPoint::setSeparatingNormal(const hkVector4& separatingNormal)
{
    m_separatingNormal = separatingNormal;
}

inline hkSimdReal hkContactPoint::getDistanceSimdReal() const
{
    return m_separatingNormal.getComponent<3>();
}

__forceinline void hkContactPoint::setDistanceSimdReal(hkSimdRealParameter newValue)
{
    m_separatingNormal.setW(newValue);
}

// src: Havok 2013.2 hkLineSegmentUtil.h:16-46
class hkLineSegmentUtil
{
public:
    enum ClosestLineSegLineSegResult
    {
        CLSLS_POINTA_START = 1,
        CLSLS_POINTA_END = 2,
        CLSLS_POINTB_START = 4,
        CLSLS_POINTB_END = 8
    };

    static int __cdecl capsuleCapsuleManifold(const hkVector4f* capsAPointsIn, hkReal capsARadius,
                                              const hkVector4f* capsBPoints, hkReal capsBRadius,
                                              hkContactPoint* points);
};

// src: Havok 2013.2 hkLineSegmentUtil.cpp:121-433
int __cdecl hkLineSegmentUtil::capsuleCapsuleManifold(const hkVector4f* capsAPointsIn, hkReal capsARadius,
                                                      const hkVector4f* capsBPoints, hkReal capsBRadius,
                                                      hkContactPoint* points)
{
    hkVector4 dA; dA.setSub(capsAPointsIn[1], capsAPointsIn[0]);
    hkVector4 dB; dB.setSub(capsBPoints[1], capsBPoints[0]);

    // Orient segment A so that both directions point the same way.
    hkSimdReal R = dA.dot<3>(dB);
    hkVector4 capsAPoints[2];
    if (R.isLessZero())
    {
        R = -R;
        dA.setNeg<4>(dA);
        capsAPoints[0] = capsAPointsIn[1];
        capsAPoints[1] = capsAPointsIn[0];
    }
    else
    {
        capsAPoints[0] = capsAPointsIn[0];
        capsAPoints[1] = capsAPointsIn[1];
    }

    const hkVector4& A = capsAPoints[0];
    const hkVector4& B = capsBPoints[0];

    // Closest points between the two segments (parameters t on A, u on B).
    hkSimdReal denom;
    hkSimdReal D1;
    hkSimdReal D2;
    hkSimdReal t;
    hkSimdReal u;
    hkSimdReal S1;
    hkSimdReal S2;
    int returnValue;
    {
        hkVector4 d12; d12.setSub(B, A);
        S1 = dA.dot<3>(d12);
        S2 = dB.dot<3>(d12);
        D1 = dA.lengthSquared<3>();
        D2 = dB.lengthSquared<3>();

        hkSimdReal d1d2 = D1 * D2;
        denom.setAbs(d1d2 - R * R);
        d1d2.setAbs(d1d2);
        hkSimdReal eps = (d1d2 + R * R) * (hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::getConstant<HK_QUADREAL_8>());

        t = S1 * D2 - S2 * R;
        if (t * denom >= denom * denom)
        {
            t = hkSimdReal::getConstant<HK_QUADREAL_1>();
            returnValue = CLSLS_POINTA_START;
        }
        else if (t.isLessEqualZero())
        {
            t.setZero();
            returnValue = CLSLS_POINTA_END;
        }
        else
        {
            if (denom > eps)
            {
                t = t / denom;
                returnValue = 0;
            }
            else
            {
                t = hkSimdReal::getConstant<HK_QUADREAL_1>();
                returnValue = CLSLS_POINTA_START;
            }
        }

        u = t * R - S2;
        if (u >= D2)
        {
            u = hkSimdReal::getConstant<HK_QUADREAL_1>();
            returnValue = CLSLS_POINTB_START;
        }
        else if (u.isLessEqualZero())
        {
            u.setZero();
            returnValue = CLSLS_POINTB_END;
        }
        else
        {
            u.div(D2);
            goto end;
        }

        t = u * R + S1;
        if (t.isLessEqualZero())
        {
            t.setZero();
            returnValue |= CLSLS_POINTA_END;
        }
        else if (t >= D1)
        {
            t = hkSimdReal::getConstant<HK_QUADREAL_1>();
            returnValue |= CLSLS_POINTA_START;
        }
        else
        {
            t.div(D1);
        }
end:;
    }

    // First contact: the closest points.
    {
        hkVector4 a; a.setAddMul(A, dA, t);
        hkVector4 b; b.setAddMul(B, dB, u);
        hkVector4 aMinusB; aMinusB.setSub(a, b);

        hkContactPoint& cpoint = points[0];

        const hkReal radiusSum = capsARadius + capsBRadius;
        hkSimdReal refDist; refDist.setMax(hkSimdReal::getConstant<HK_QUADREAL_EPS>(), cpoint.getDistanceSimdReal());

        hkSimdReal dist = aMinusB.length<3>();
        const hkSimdReal contactDist = dist - hkSimdReal::fromFloat(radiusSum);
        cpoint.setSeparatingNormal(aMinusB);

        if (contactDist < refDist)
        {
            hkVector4 sepNormal;
            if (dist.isLess(hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
            {
                dist.setZero();
                hkVector4Util::calculatePerpendicularVector(dA, sepNormal);
                sepNormal.normalize<3>();
            }
            else
            {
                hkSimdReal lengthInv; lengthInv.setReciprocal(dist);
                sepNormal = cpoint.getSeparatingNormal();
                sepNormal.mul(lengthInv);
            }
            cpoint.setSeparatingNormal(sepNormal);

            hkVector4 cpPos; cpPos.setAddMul(a, cpoint.getNormal(), hkSimdReal::fromFloat(capsBRadius) - dist);
            cpoint.setPosition(cpPos);
            cpoint.setDistanceSimdReal(contactDist);
        }
        else
        {
            hkSimdReal lengthInv; lengthInv.setReciprocal(dist);
            hkVector4 sepNormal = cpoint.getSeparatingNormal();
            sepNormal.mul(lengthInv);
            cpoint.setSeparatingNormal(sepNormal, contactDist);
            return returnValue;
        }
    }

    // Only nearly parallel segments get the two extra end contacts.
    if (denom > hkSimdReal::getConstant<HK_QUADREAL_INV_5>() * D1 * D2)
    {
        return returnValue;
    }

    hkSimdReal invD12; invD12.setReciprocal(D1 * D2);
    const hkSimdReal invD1 = D2 * invD12;
    const hkSimdReal invD2 = D1 * invD12;

    {
        hkContactPoint* point = points + 1;
        hkVector4 closestA = capsAPoints[0];
        hkVector4 closestB = capsBPoints[0];
        hkSimdReal pAonB = -S2;
        hkSimdReal pBonA = S1;
        int i = 0;
        int mask = CLSLS_POINTA_END | CLSLS_POINTB_END;
        while (1)
        {
            if ((returnValue & mask) == 0)
            {
                if (pAonB.isGreaterZero())
                {
                    if (pAonB > D2)
                    {
                        goto nextPoint;
                    }
                    if (pBonA.isGreaterZero())
                    {
                        if (pBonA > D1)
                        {
                            goto nextPoint;
                        }
                        if (pAonB * pAonB * invD2 > pBonA * pBonA * invD1)
                        {
                            closestA.addMul(pBonA * invD1, dA);
                        }
                        else
                        {
                            closestB.addMul(pAonB * invD2, dB);
                        }
                    }
                    else
                    {
                        closestB.addMul(pAonB * invD2, dB);
                    }
                }
                else if (pBonA.isGreaterZero())
                {
                    if (pBonA > D1)
                    {
                        goto nextPoint;
                    }
                    closestA.addMul(pBonA * invD1, dA);
                }

                {
                    hkVector4 aMinusB; aMinusB.setSub(closestA, closestB);
                    hkContactPoint& cpoint = *point;

                    const hkSimdReal radiusSum = hkSimdReal::fromFloat(capsARadius + capsBRadius);
                    const hkSimdReal refDist = radiusSum + cpoint.getDistanceSimdReal();

                    const hkSimdReal distSquared = aMinusB.lengthSquared<3>();
                    if (distSquared < refDist * refDist)
                    {
                        const hkSimdReal dist = distSquared.sqrt();
                        hkVector4 sepNormal = aMinusB;
                        if (distSquared > hkSimdReal::getConstant<HK_QUADREAL_EPS>())
                        {
                            sepNormal.normalize<3>();
                        }
                        else
                        {
                            sepNormal = points->getSeparatingNormal();
                        }
                        cpoint.setSeparatingNormal(sepNormal);

                        hkVector4 cpPos; cpPos.setAddMul(closestA, cpoint.getNormal(), hkSimdReal::fromFloat(capsBRadius) - dist);
                        cpoint.setPosition(cpPos);
                        cpoint.setDistanceSimdReal(dist - radiusSum);
                    }
                }
            }
nextPoint:
            if (i == 1)
            {
                break;
            }
            closestA = capsAPoints[1];
            closestB = capsBPoints[1];
            pAonB = D2 - pAonB - R;
            pBonA = D1 - pBonA - R;
            dA.setNeg<4>(dA);
            dB.setNeg<4>(dB);
            point++;
            i++;
            mask = CLSLS_POINTA_START | CLSLS_POINTB_START;
        }
    }
    return returnValue;
}
}   // namespace f4m_141890ac0

// @f4 0x141891310
// hkLineSegmentUtil::closestPointInfLineInfLine   hklinesegmentutil.cpp:469
namespace f4m_141891320 {
class hkLineSegmentUtil
{
public:
    struct ClosestPointInfLineInfLineResult
    {
        hkPadSpu<float> m_distanceSquared;
        hkPadSpu<float> m_fractionA;
        hkPadSpu<float> m_fractionB;
        hkVector4f m_closestPointA;
        hkVector4f m_closestPointB;
    };

    static hkResult closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
        const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result);
};

// src: PC_PDB_2019 0x141891320
hkResult hkLineSegmentUtil::closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
    const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result)
{
    hkVector4f offset;
    offset.setSub(B, A);
    const hkSimdFloat32 ab = dA.dot<3>(dB);
    const hkSimdFloat32 alongB = dB.dot<3>(offset);
    const hkSimdFloat32 alongA = dA.dot<3>(offset);
    const hkSimdFloat32 aa = dA.lengthSquared<3>();
    const hkSimdFloat32 bb = dB.lengthSquared<3>();
    const hkSimdFloat32 crossSquared = ab * ab;
    const hkSimdFloat32 determinant = aa * bb - crossSquared;
    hkSimdFloat32 absProduct, absDeterminant;
    absProduct.setAbs(aa * bb);
    absDeterminant.setAbs(determinant);
    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
        hkSimdFloat32::getConstant<HK_QUADREAL_8>();
    hkResult status;
    hkSimdFloat32 fractionA;
    if (absDeterminant.isGreater(tolerance * (crossSquared + absProduct)))
    {
        status = HK_SUCCESS;
        fractionA.setDiv(alongA * bb - alongB * ab, determinant);
    }
    else
    {
        fractionA.setZero();
        status = HK_FAILURE;
    }
    const hkSimdFloat32 fractionB = (ab * fractionA - alongB) / bb;
    hkVector4f pointA, pointB;
    pointA.setAddMul(A, dA, fractionA);
    pointB.setAddMul(B, dB, fractionB);
    hkVector4f separation;
    separation.setSub(pointA, pointB);
    result.m_closestPointA = pointA;
    result.m_closestPointB = pointB;
    const hkSimdFloat32 distance = separation.lengthSquared<3>();
    distance.store<1>(&result.m_distanceSquared.ref());
    fractionA.store<1>(&result.m_fractionA.ref());
    fractionB.store<1>(&result.m_fractionB.ref());
    return status;
}
}   // namespace f4m_141891320

// @f4 0x141891510
// hkLineSegmentUtil::intersectionInfLinePlane   hklinesegmentutil.cpp:521
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141891520 {
// hkLineSegmentUtil::intersectionInfLinePlane  // src: PC_PDB_2019 0x141891520
// Written after the Havok 2014.1.0 SDK (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h).
// Intersects the infinite line A + t * dA with a plane: the fraction t and the point on the plane; fails (with t = 0)
// when the line is parallel to the plane.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h (the members this file
// uses); a private stand-in until include/ has the class
class hkLineSegmentUtil
{
	public:
		struct IntersectionInfLinePlaneResult
		{
			hkPadSpu<hkReal> m_fractionA;
			hkVector4 m_pointOnPlane;
		};

		static hkResult __cdecl intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result );
};

// src: Havok 2014.1.0 SDK, hkBase.lib (hkLineSegmentUtil.obj): the .cpp is not shipped; the body follows its debug
// build (statement order, calls and variable names)
hkResult __cdecl hkLineSegmentUtil::intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result )
{
	const hkSimdReal denom = dA.dot<3>( planeEquation );
	hkSimdReal denomAbs; denomAbs.setAbs( denom );

	hkResult returnVal;

	hkVector4Comparison denomBad = denomAbs.less( hkSimdReal::getConstant<HK_QUADREAL_EPS>() );
	hkSimdReal t;
	t = -planeEquation.dot4xyz1( A ) * denom.reciprocal();
	t.zeroIfTrue( denomBad );

	returnVal = denomBad.anyIsSet() ? HK_FAILURE : HK_SUCCESS;

	result.m_pointOnPlane.setAddMul( A, dA, t );
	t.store<1>( (hkReal*)&result.m_fractionA );

	return returnVal;
}
}   // namespace f4m_141891520
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
