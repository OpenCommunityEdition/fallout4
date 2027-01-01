#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkAabb;
class hkClass;
class hkFourTransposedPointsf;
class hkcdVertex;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class Allocator> class hkArray;

class hkFourTransposedPointsf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFourTransposedPointsf);
    static const hkClass &staticClass();
    HK_DECLARE_POD_TYPE();
    hkFourTransposedPointsf();
    void set(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void extract(int, hkVector4f &) const;
    void extract(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    void extractWithW(const hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setAll(const hkVector4f &v);
    void setSub(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a);
    void setSub(const hkVector4f &v, const hkFourTransposedPointsf &a);
    void setSub(const hkFourTransposedPointsf &v, const hkVector4f &a);
    void setAdd(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setMulC(const hkFourTransposedPointsf &v, const hkVector4f &a);
    void setMulT(const hkFourTransposedPointsf &, const hkVector4f &);
    void setMul(const hkFourTransposedPointsf &, const hkSimdFloat32 &);
    void setMul(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setMin(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a);
    void setMax(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a);
    void horizontalMin(hkVector4f &) const;
    void horizontalMax(hkVector4f &) const;
    void setOuterProduct(const hkVector4f &, const hkVector4f &);
    void addOuterProduct(const hkVector4f &, const hkVector4f &);
    void subOuterProduct(const hkVector4f &, const hkVector4f &);
    void dot3(const hkFourTransposedPointsf &a, hkVector4f &dotOut) const;
    void dot3(const hkVector4f &a, hkVector4f &dotOut) const;
    void setAddMul(const hkFourTransposedPointsf &, const hkVector4f &, const hkVector4f &);
    void setAabbProjection(const hkFourTransposedPointsf &, const hkAabb &);
    void computeAabbDistanceSq(const hkAabb &, hkVector4f &) const;
    void setSubMul(const hkFourTransposedPointsf &, const hkVector4f &, const hkVector4f &);
    void dot4xyz1(const hkVector4f &, hkVector4f &) const;
    void add(const hkFourTransposedPointsf &);
    void add(const hkVector4f &);
    void sub(const hkFourTransposedPointsf &);
    void sub(const hkVector4f &);
    void mul(const hkFourTransposedPointsf &);
    void mul(const hkSimdFloat32 &);
    void setAddMulT(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &u, const hkVector4f &a);
    void setSubMulT(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &, const hkVector4f &);
    void addMulT(const hkFourTransposedPointsf &, const hkVector4f &);
    void subMulT(const hkFourTransposedPointsf &, const hkVector4f &);
    void mulT(const hkVector4f &);
    void setCross(const hkFourTransposedPointsf &n, const hkVector4f &v);
    void setCross(const hkVector4f &n, const hkFourTransposedPointsf &v);
    void flipSigns(const hkVector4f &a);
    void setSelect(const hkVector4fComparison &mask, const hkFourTransposedPointsf &trueVecs, const hkFourTransposedPointsf &falseVecs);
    void setTransformedInverseDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void _setTransformedInverseDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void setTransformedInversePos(const hkTransformf &, const hkFourTransposedPointsf &);
    void _setTransformedInversePos(const hkTransformf &, const hkFourTransposedPointsf &);
    void setRotatedDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void _setRotatedDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void normalize();
    static void copyVertexData(const hkVector4f *, const int, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> &);
    static void getOriginalVertices(const hkFourTransposedPointsf *, int, hkcdVertex *);
    void computeAverage(hkVector4f &) const;
    static const hkInternalClassMember Members[];
    hkVector4f m_vertices[3];
};

#include "havok/common/base/math/vector/hkfourtransposedpointsf.inl"
