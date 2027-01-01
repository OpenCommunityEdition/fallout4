#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/header/hkmathheaderunions.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkIntVector;
class hkVector4d;
class hkVector4dComparison;
class hkVector4f;
class hkVector4fComparison;

namespace hkCompileError {

template <int N>
struct HK_INT_VECTOR_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int N>
struct HK_INT_VECTOR_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

template <int N>
struct HK_INT_VECTOR_UNSUPPORTED_VECTOR_LENGTH {
};

template <int N>
struct HK_INT_VECTOR_ILLEGAL_VALUE_FOR_IMM_SPLAT {
};

template <int N>
struct HK_INT_VECTOR_UNKNOWN_CONSTANT {
};

}  // namespace hkCompileError

// Every vector of hkIntVectorConstant.
extern const __declspec(align(16)) unsigned int g_intVectorConstants[][4];

class hkIntVector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkIntVector);
    void setZero();
    void setAll(const int &i);
    void setFirstComponent(int value);
    void setComponent(int I, int value);
    void set(int x, int y, int z, int w);
    int getComponent(int i) const;
    void loadAsFloat32BitRepresentation(const hkVector4d &);
    void loadAsFloat32BitRepresentation(const hkVector4f &);
    void storeAsFloat32BitRepresentation(hkVector4d &) const;
    void storeAsFloat32BitRepresentation(hkVector4f &) const;
    void storeInto24LowerBitsOfReal(hkVector4d &);
    void storeInto24LowerBitsOfReal(hkVector4f &);
    void setNot(const hkIntVector &);
    void setOr(const hkIntVector &a, const hkIntVector &b);
    void setAnd(const hkIntVector &a, const hkIntVector &b);
    void setXor(const hkIntVector &, const hkIntVector &);
    void setAndNot(const hkIntVector &, const hkIntVector &);
    unsigned int isNegativeAssumingAllValuesEqual() const;
    const hkVector4fComparison compareLessThanS32(const hkIntVector &) const;
    const hkVector4fComparison compareEqualS32(const hkIntVector &) const;
    const hkVector4fComparison lessZeroS32() const;
    const hkVector4fComparison greaterZeroS32() const;
    const hkVector4fComparison equalZeroS32() const;
    const hkVector4fComparison greaterEqualS32(const hkIntVector &) const;
    const hkVector4fComparison equalS32(const hkIntVector &) const;
    void setCompareGreaterS16(const hkIntVector &, const hkIntVector &);
    void setSubU16(const hkIntVector &, const hkIntVector &);
    void setAddU16(const hkIntVector &, const hkIntVector &);
    void setAddU32(const hkIntVector &, const hkIntVector &);
    void setSubU32(const hkIntVector &, const hkIntVector &);
    void setAddU64(const hkIntVector &, const hkIntVector &);
    void setSubU64(const hkIntVector &, const hkIntVector &);
    void setAddSaturateU32(const hkIntVector &, const hkIntVector &);
    void setAddSaturateS16(const hkIntVector &, const hkIntVector &);
    void setAddSaturateU16(const hkIntVector &, const hkIntVector &);
    void setSubSaturateU32(const hkIntVector &, const hkIntVector &);
    void setSubSaturateS16(const hkIntVector &, const hkIntVector &);
    void setSubSaturateU16(const hkIntVector &, const hkIntVector &);
    void setAddS32(const hkIntVector &, const hkIntVector &);
    void setSubS32(const hkIntVector &, const hkIntVector &);
    void setMinU8(const hkIntVector &, const hkIntVector &);
    void setMinS32(const hkIntVector &a, const hkIntVector &b);
    void setMaxS32(const hkIntVector &a, const hkIntVector &b);
    void setMinS16(const hkIntVector &a, const hkIntVector &b);
    void setMaxS16(const hkIntVector &a, const hkIntVector &b);
    void setShiftLeft16(const hkIntVector &, const hkIntVector &);
    void setShiftLeft16(const hkIntVector &, int);
    void setShiftRight16(const hkIntVector &, int);
    void setShiftLeft32(const hkIntVector &, const hkIntVector &);
    void setShiftLeft32(const hkIntVector &a, int shift);
    void setShiftRight32(const hkIntVector &, const hkIntVector &);
    void setShiftRight32(const hkIntVector &a, int shift);
    void setShiftRightS16(const hkIntVector &, const hkIntVector &);
    void setBitShiftLeft128(const hkIntVector &, const hkIntVector &);
    void setBitShiftRight128(const hkIntVector &, const hkIntVector &);
    void setMergeHead32(const hkIntVector &, const hkIntVector &);
    void setMergeTail32(const hkIntVector &a, const hkIntVector &b);
    void setMergeHead16(const hkIntVector &a, const hkIntVector &b);
    void setMergeTail16(const hkIntVector &a, const hkIntVector &b);
    void setMergeHead8(const hkIntVector &a, const hkIntVector &b);
    void setMergeTail8(const hkIntVector &, const hkIntVector &);
    void setCombineHead16To32(const hkIntVector &highShorts, const hkIntVector &lowShorts);
    void setCombineTail16To32(const hkIntVector &highShorts, const hkIntVector &lowShorts);
    void setCombineHead8To16(const hkIntVector &highShorts, const hkIntVector &lowShorts);
    void setCombineTail8To16(const hkIntVector &, const hkIntVector &);
    void setCombine16To32(const hkIntVector &);
    void setCombine8To16(const hkIntVector &);
    void setSplit8To32(const hkIntVector &bytes);
    void setConvertU32ToU16(const hkIntVector &a, const hkIntVector &b);
    void setConvertLowerU16ToU32(const hkIntVector &a);
    void setConvertUpperU16ToU32(const hkIntVector &a);
    void setConvertHeadU16ToU32(const hkIntVector &);
    void setConvertSaturateS32ToU16(const hkIntVector &, const hkIntVector &);
    void setConvertSaturateS32ToS16(const hkIntVector &, const hkIntVector &);
    void setConvertSaturateS16ToU8(const hkIntVector &, const hkIntVector &);
    void setConvertHeadS16ToS32(const hkIntVector &);
    void setConvertTailU16ToU32(const hkIntVector &);
    void setConvertTailS16ToS32(const hkIntVector &);
    void setSignExtendS16ToS32(const hkIntVector &);
    void setSelect(const hkVector4dComparison &, const hkIntVector &, const hkIntVector &);
    void setSelect(const hkVector4fComparison &, const hkIntVector &, const hkIntVector &);
    void setPermuteU8(const hkIntVector &, const hkIntVector &, const hkIntVector &);
    void setPermuteU8(const hkIntVector &, const hkIntVector &);
    void convertU32ToF32(hkVector4d &vOut) const;
    void convertU32ToF32(hkVector4f &vOut) const;
    void convertS32ToF32(hkVector4d &vOut) const;
    void convertS32ToF32(hkVector4f &vOut) const;
    void setConvertF32toU32(const hkVector4d &vIn);
    void setConvertF32toU32(const hkVector4f &vIn);
    void setConvertF32toS32(const hkVector4d &vIn);
    void setConvertF32toS32(const hkVector4f &vIn);
    unsigned int getU32(int idx) const;
    void broadcastComponentAtVectorMax(const hkVector4d &vIn);
    void broadcastComponentAtVectorMax(const hkVector4f &vIn);
    int getComponentAtVectorMax(const hkVector4d &) const;
    int getComponentAtVectorMax(const hkVector4f &) const;
    int getFirstComponentAtVectorMax(const hkVector4d &) const;
    int getFirstComponentAtVectorMax(const hkVector4f &) const;
    static const hkIntVector &getConstant(hkIntVectorConstant);
    void setAbsS32(const hkIntVector &);
    void setFlipSignS32(const hkIntVector &, const hkVector4fComparison &);
    void setMul(const hkIntVector &, const hkIntVector &);
    template <int I> void setComponent(int value);
    template <int I> int getComponent() const;
    template <int I> unsigned char getU8() const;
    template <int I> unsigned short getU16() const;
    template <int I> unsigned int getU32() const;
    template <int N, hkMathIoMode A> void load(const unsigned int *p);
    template <int N> void load(const unsigned int *p);
    template <int N> void loadNotAligned(const unsigned int *p);
    template <int N, hkMathIoMode A> void store(unsigned int *p) const;
    template <int N> void store(unsigned int *p) const;
    template <int N> void store(int *p) const;
    template <int N> void storeNotAligned(unsigned int *p) const;
    template <int I> void setShiftLeft16(const hkIntVector &a);
    template <int I> void setShiftRight16(const hkIntVector &a);
    template <int I> void setShiftLeft32(const hkIntVector &a);
    template <int I> void setShiftRight32(const hkIntVector &a);
    template <int I> void setShiftRightS32(const hkIntVector &a);
    template <int I> void setShiftLeft128(const hkIntVector &a);
    template <int I> void setShiftRight128(const hkIntVector &a);
    template <hkVectorPermutation::Permutation P> void setPermutation(const hkIntVector &a);
    template <int I> void setBroadcast(const hkIntVector &a);
    template <int I> void splatImmediate32();
    template <int M> void setSelect(const hkIntVector &trueValue, const hkIntVector &falseValue);
    template <int vectorConstant> static const hkIntVector &getConstant();
    template <int N> void setNegS32(const hkIntVector &a);
    template <int N> int horizontalMinS32() const;
    template <int N> int horizontalMaxS32() const;
    template <int N> int horizontalXorS32() const;
    template <int N> void setHorizontalMinS32(const hkIntVector &a);
    template <int N> void setHorizontalMaxS32(const hkIntVector &a);
    template <int N, hkMathSortDir D> void setSortS32(const hkIntVector &a);
    __m128i m_quad;
};

union hkIntVectorConstantU32_ {
    union {
        hkQuadUintUnion q;
        hkIntVector v;
    };
};

union hkIntVectorConstantU16_ {
    union {
        hkQuadUshortUnion q;
        hkIntVector v;
    };
};

union hkIntVectorConstantU8_ {
    union {
        hkQuadUcharUnion q;
        hkIntVector v;
    };
};

#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/sse/hksseintvector.inl"
#include "havok/common/base/math/vector/hkintvector.inl"
