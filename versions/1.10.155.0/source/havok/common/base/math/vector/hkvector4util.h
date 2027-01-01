#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkHalf;
class hkStringBuf;
struct hkResult;
union hkIntUnion64;

template <class T>
class hkVector4UtilImpl {
public:
    typedef hkVector4UtilImpl<T> ThisType;
    typedef typename hkRealTypes<T>::Comparison Comparison;
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Scalar Scalar;
    typedef typename hkRealTypes<T>::Quaternion Quaternion;
    typedef typename hkRealTypes<T>::Matrix3 Matrix3;
    typedef typename hkRealTypes<T>::Rotation Rotation;
    typedef typename hkRealTypes<T>::Transform Transform;
    typedef typename hkRealTypes<T>::QTransform QTransform;
    typedef typename hkRealTypes<T>::QsTransform QsTransform;
    typedef typename hkRealTypes<T>::VectorParameter VectorParameter;
    typedef typename hkRealTypes<T>::ScalarParameter ScalarParameter;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVector4UtilImpl);
    static void setNormalOfTriangle(Vector &result, const Vector &a, const Vector &b, const Vector &c);
    static bool computeAffineTransformFromTriangles(const Vector &, const Vector &, const Vector &, const Vector &, const Vector &, const Vector &, Transform &);
    static Scalar atan2(const Vector &);
    static void atan2(const Vector &y, const Vector &x, Vector &result);
    static Scalar atan2(const Scalar &, const Scalar &);
    static void linearAtan2Approximation(const Vector &, const Vector &, Vector &);
    static Scalar linearAtan2Approximation(const Scalar &, const Scalar &);
    static void linearAtan2ApproximationRough(const Vector &, const Vector &, Vector &);
    static Scalar linearAtan2ApproximationRough(const Scalar &, const Scalar &);
    static void logApproximation(const Vector &, Vector &);
    static void convertQuaternionToRotation(const Quaternion &, Rotation &);
    static void convertQuaternionToRotationNoInline(const Quaternion &, Rotation &);
    static void convert4QuaternionsToRotations(const Quaternion *, Rotation *, Rotation *, Rotation *, Rotation *);
    static void convertFromHalf(const hkHalf &, const hkHalf &, const hkHalf &, const hkHalf &, Vector &);
    static void convertToUint16WithClip(const Vector &, const Vector &, const Vector &, const Vector &, const Vector &, hkIntUnion64 &);
    static void getFloatToInt16FloorCorrection(T &);
    static void convertToUint32(const Vector &, const Vector &, const Vector &, unsigned int *);
    static void convertToUint32WithClip(const Vector &, const Vector &, const Vector &, const Vector &, const Vector &, unsigned int *);
    static void getFloatToInt32FloorCorrection(T &);
    static void convertComparison(const Comparison &, hkVector4fComparison &);
    static void convertComparison(const Comparison &, hkVector4dComparison &);
    static void convertVector(const Vector &, hkVector4f &);
    static void convertVector(const Vector &, hkVector4d &);
    static void calculatePerpendicularVector(const Vector &, Vector &);
    static void transpose(Vector &, Vector &, Vector &, Vector &);
    static void transpose(Vector &, Vector &, Vector &);
    static void transformPoints(const QsTransform &, const Vector *, int, Vector *);
    static void transformPoints(const QTransform &, const Vector *, int, Vector *);
    static void transformPoints(const Transform &, const Vector *, int, Vector *);
    static void mul4xyz1Points(const Transform &, const Vector *, int, Vector *);
    static void transformSpheres(const QsTransform &, const Vector *, int, Vector *);
    static void transformSpheres(const Transform &, const Vector *, int, Vector *);
    static void transformPlaneEquation(const Transform &transform, const Vector &plane, Vector &planeOut);
    static void transformPlaneEquations(const Transform &, const Vector *, int, Vector *);
    static void transformAndScalePlane(const Transform &, const Vector &, Vector &);
    static void scalePlane(const Vector &, Vector &);
    static void translatePlane(const Vector &, Vector &);
    static void rotatePoints(const Matrix3 &t, const Vector *vectorsIn, int numVectors, Vector *vectorsOut);
    static void rotateInversePoints(const Rotation &, const Vector *, int, Vector *);
    static void setMul(const Matrix3 &, const Matrix3 &, Matrix3 &);
    static void setInverseMul(const Rotation &, const Matrix3 &, Matrix3 &);
    static void _setMulInverseMul(const Transform &, const Transform &, Transform *);
    static hkResult invert2x2Matrix(const Vector &, const Scalar &, Vector &);
    static void sinCos(const Scalar &, Scalar &, Scalar &);
    static void sinCos(const Scalar &, Vector &);
    static void sinCos(const Vector &, Vector &);
    static void sinCos(const Vector &, Vector &, Vector &);
    static void sinCosApproximation(const Scalar &, Scalar &, Scalar &);
    static void sinCosApproximation(const Scalar &, Vector &);
    static void sinCosApproximation(const Vector &, Vector &);
    static Scalar aSin(const Scalar &);
    static void aSin(const Vector &, Vector &);
    static Scalar aCos(const Scalar &);
    static void aCos(const Vector &, Vector &);
    static void aSinAcos(const Scalar &, Scalar &, Scalar &);
    static void aSinAcos(const Scalar &, Vector &);
    static void aSinAcos(const Vector &, Vector &);
    static const Scalar toRange(const Scalar &v, const Scalar &radius, const Scalar &diameter, const Scalar &diameterReciprocal, Scalar &k);
    static const Scalar toRange(const Scalar &v, const Scalar &radius, const Scalar &diameter, Scalar &k);
    static const Scalar toRange(const Scalar &, const Scalar &, Scalar &);
    static void dot3_3vs3(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1, const Vector &a2, const Vector &b2, Vector &dotsOut);
    static void dot3_4vs4(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1, const Vector &a2, const Vector &b2, const Vector &a3, const Vector &b3, Vector &dotsOut);
    static void dot4_4vs4(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1, const Vector &a2, const Vector &b2, const Vector &a3, const Vector &b3, Vector &dotsOut);
    static void dot3_1vs3(const Vector &vectorIn, const Vector &a0, const Vector &a1, const Vector &a2, Vector &dotsOut);
    static void dot3_1vs4(const Vector &vectorIn, const Vector &a0, const Vector &a1, const Vector &a2, const Vector &a3, Vector &dotsOut);
    static void dot4_1vs4(const Vector &, const Vector &, const Vector &, const Vector &, const Vector &, Vector &);
    static void dot4_1vs3(const Vector &, const Vector &, const Vector &, const Vector &, Vector &);
    static void dot4xyz1_1vs4(const Vector &vectorIn, const Vector &a0, const Vector &a1, const Vector &a2, const Vector &a3, Vector &dotsOut);
    static void dot3_2vs2(const Vector &, const Vector &, const Vector &, const Vector &, Vector &);
    static void dot4xyz1_2vs2(const Vector &, const Vector &, const Vector &, const Vector &, Vector &);
    static void cross_3vs1(const Vector &a, const Vector &b, const Vector &c, const Vector &n, Vector &an, Vector &bn, Vector &cn);
    static void cross_4vs1(const Vector &a, const Vector &b, const Vector &c, const Vector &d, const Vector &n, Vector &an, Vector &bn, Vector &cn, Vector &dn);
    static void computeCyclicCrossProducts(const Vector &, const Vector &, const Vector &, Vector &, Vector &, Vector &);
    static void computeQuadEdgePlanes(const Vector &vA, const Vector &vB, const Vector &vC, const Vector &vD, Vector *normalOut, Transform *edgesOut);
    static void buildOrthonormal(const Vector &, const Vector &, Matrix3 &);
    static void buildOrthonormal(const Vector &, Matrix3 &);
    static const Scalar distToLineSquared(const Vector &, const Vector &, const Vector &);
    static void setMax44(const Vector &, const Vector &, const Vector &, const Vector &, Vector &);
    static void setMin44(const Vector &, const Vector &, const Vector &, const Vector &, Vector &);
    static void setXAtVectorMax(const Vector &check, hkIntVector &iVinOut, Vector &v0InOut, Vector &v1InOut);
    static void setLength(const Scalar &, Vector &);
    static void setProjectedLength(const Scalar &, const Vector &, const Scalar &, Vector &);
    static const char *toString3(const Vector &, hkStringBuf &, char);
    static const char *toString4(const Vector &, hkStringBuf &, char);
    static unsigned int packQuaternionIntoInt32(const Vector &);
    static void unPackInt32IntoQuaternion(unsigned int, Vector &);
    static void sortVectorIncreasing(Vector &);
    static void sortVectorDecreasing(Vector &);
    template <int N> static Scalar dot2X(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1);
    template <int N> static Scalar dot3X(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1, const Vector &a2, const Vector &b2);
    template <bool IS_NORMALIZED> static void calculatePerpendicularNormalizedVectors(const Vector &vIn, Vector &v1Out, Vector &v2Out);
};

typedef hkVector4UtilImpl<float> hkVector4fUtil;
typedef hkVector4UtilImpl<double> hkVector4dUtil;
typedef hkVector4UtilImpl<float> hkVector4Util;

#include "havok/common/base/math/vector/hkvector4util.inl"
#include "havok/common/base/math/vector/sse/hkssevector4util.inl"
#include "havok/common/base/math/vector/sse/hkssevector4util_d.inl"
