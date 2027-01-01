#pragma once
#include "havok/common/base/math/vector/hkvector4d.h"

class hkFourTransposedPointsd;
class hkMatrix3d;
class hkSimdDouble64;
class hkTransformd;
class hkVector4dComparison;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
namespace hkTrait { template <int T> struct TraitBool; }

class hkFourTransposedPointsd {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkFourTransposedPointsd();
    void set(const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void extract(int, hkVector4d &) const;
    void extract(hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &) const;
    void extractWithW(const hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setAll(const hkVector4d &);
    void setSub(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &);
    void setSub(const hkVector4d &, const hkFourTransposedPointsd &);
    void setSub(const hkFourTransposedPointsd &, const hkVector4d &);
    void setAdd(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &);
    void setMulC(const hkFourTransposedPointsd &, const hkVector4d &);
    void setMulT(const hkFourTransposedPointsd &, const hkVector4d &);
    void setMul(const hkFourTransposedPointsd &, const hkSimdDouble64 &);
    void setMul(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &);
    void setMin(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &);
    void setMax(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &);
    void horizontalMin(hkVector4d &) const;
    void horizontalMax(hkVector4d &) const;
    void setOuterProduct(const hkVector4d &, const hkVector4d &);
    void addOuterProduct(const hkVector4d &, const hkVector4d &);
    void subOuterProduct(const hkVector4d &, const hkVector4d &);
    void dot3(const hkFourTransposedPointsd &, hkVector4d &) const;
    void dot3(const hkVector4d &, hkVector4d &) const;
    void setAddMul(const hkFourTransposedPointsd &, const hkVector4d &, const hkVector4d &);
    void setSubMul(const hkFourTransposedPointsd &, const hkVector4d &, const hkVector4d &);
    void dot4xyz1(const hkVector4d &, hkVector4d &) const;
    void add(const hkFourTransposedPointsd &);
    void add(const hkVector4d &);
    void sub(const hkFourTransposedPointsd &);
    void sub(const hkVector4d &);
    void mul(const hkFourTransposedPointsd &);
    void mul(const hkSimdDouble64 &);
    void setAddMulT(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &, const hkVector4d &);
    void setSubMulT(const hkFourTransposedPointsd &, const hkFourTransposedPointsd &, const hkVector4d &);
    void addMulT(const hkFourTransposedPointsd &, const hkVector4d &);
    void subMulT(const hkFourTransposedPointsd &, const hkVector4d &);
    void mulT(const hkVector4d &);
    void setCross(const hkFourTransposedPointsd &, const hkVector4d &);
    void setCross(const hkVector4d &, const hkFourTransposedPointsd &);
    void flipSigns(const hkVector4d &);
    void setSelect(const hkVector4dComparison &, const hkFourTransposedPointsd &, const hkFourTransposedPointsd &);
    void setTransformedInverseDir(const hkMatrix3d &, const hkFourTransposedPointsd &);
    void _setTransformedInverseDir(const hkMatrix3d &, const hkFourTransposedPointsd &);
    void setTransformedInversePos(const hkTransformd &, const hkFourTransposedPointsd &);
    void _setTransformedInversePos(const hkTransformd &, const hkFourTransposedPointsd &);
    void setRotatedDir(const hkMatrix3d &, const hkFourTransposedPointsd &);
    void _setRotatedDir(const hkMatrix3d &, const hkFourTransposedPointsd &);
    void normalize();
    static void copyVertexData(const hkVector4d *, const int, hkArray<hkFourTransposedPointsd, hkContainerHeapAllocator> &);
    void computeAverage(hkVector4d &) const;
    hkVector4d m_vertices[3];  // 0x0
};
