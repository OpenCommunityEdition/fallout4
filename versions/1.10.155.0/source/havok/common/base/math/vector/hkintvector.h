#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/header/hkmathheaderunions.h"

class hkIntVector;
class hkVector4d;
class hkVector4dComparison;
class hkVector4f;
class hkVector4fComparison;

namespace hkCompileError {

template <int T>
struct HK_INT_VECTOR_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int T>
struct HK_INT_VECTOR_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

template <int T>
struct HK_INT_VECTOR_UNSUPPORTED_VECTOR_LENGTH {
};

template <int T>
struct HK_INT_VECTOR_ILLEGAL_VALUE_FOR_IMM_SPLAT {
};

template <int T>
struct HK_INT_VECTOR_UNKNOWN_CONSTANT {
};

}  // namespace hkCompileError

class hkIntVector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setZero();
    void setAll(const int &);
    void setFirstComponent(int);
    void setComponent(int I, int value);
    void set(int x, int y, int z, int w);
    int getComponent(int) const;
    void loadAsFloat32BitRepresentation(const hkVector4d &);
    void loadAsFloat32BitRepresentation(const hkVector4f &);
    void storeAsFloat32BitRepresentation(hkVector4d &) const;
    void storeAsFloat32BitRepresentation(hkVector4f &) const;
    void storeInto24LowerBitsOfReal(hkVector4d &);
    void storeInto24LowerBitsOfReal(hkVector4f &);
    void setNot(const hkIntVector &);
    void setOr(const hkIntVector & a, const hkIntVector & b);
    void setAnd(const hkIntVector & a, const hkIntVector & b);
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
    void setMinS32(const hkIntVector & a, const hkIntVector & b);
    void setMaxS32(const hkIntVector & a, const hkIntVector & b);
    void setMinS16(const hkIntVector & a, const hkIntVector & b);
    void setMaxS16(const hkIntVector & a, const hkIntVector & b);
    void setShiftLeft16(const hkIntVector &, const hkIntVector &);
    void setShiftLeft16(const hkIntVector &, int);
    void setShiftRight16(const hkIntVector &, int);
    void setShiftLeft32(const hkIntVector &, const hkIntVector &);
    void setShiftLeft32(const hkIntVector &, int);
    void setShiftRight32(const hkIntVector &, const hkIntVector &);
    void setShiftRight32(const hkIntVector &, int);
    void setShiftRightS16(const hkIntVector &, const hkIntVector &);
    void setBitShiftLeft128(const hkIntVector &, const hkIntVector &);
    void setBitShiftRight128(const hkIntVector &, const hkIntVector &);
    void setMergeHead32(const hkIntVector &, const hkIntVector &);
    void setMergeTail32(const hkIntVector & a, const hkIntVector & b);
    void setMergeHead16(const hkIntVector & a, const hkIntVector & b);
    void setMergeTail16(const hkIntVector & a, const hkIntVector & b);
    void setMergeHead8(const hkIntVector & a, const hkIntVector & b);
    void setMergeTail8(const hkIntVector &, const hkIntVector &);
    void setCombineHead16To32(const hkIntVector & highShorts, const hkIntVector & lowShorts);
    void setCombineTail16To32(const hkIntVector & highShorts, const hkIntVector & lowShorts);
    void setCombineHead8To16(const hkIntVector & highShorts, const hkIntVector & lowShorts);
    void setCombineTail8To16(const hkIntVector &, const hkIntVector &);
    void setCombine16To32(const hkIntVector &);
    void setCombine8To16(const hkIntVector &);
    void setSplit8To32(const hkIntVector & bytes);
    void setConvertU32ToU16(const hkIntVector & a, const hkIntVector & b);
    void setConvertLowerU16ToU32(const hkIntVector & a);
    void setConvertUpperU16ToU32(const hkIntVector & a);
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
    void convertU32ToF32(hkVector4d & vOut) const;
    void convertU32ToF32(hkVector4f & vOut) const;
    void convertS32ToF32(hkVector4d & vOut) const;
    void convertS32ToF32(hkVector4f & vOut) const;
    void setConvertF32toU32(const hkVector4d & vIn);
    void setConvertF32toU32(const hkVector4f & vIn);
    void setConvertF32toS32(const hkVector4d & vIn);
    void setConvertF32toS32(const hkVector4f & vIn);
    unsigned int getU32(int idx) const;
    void broadcastComponentAtVectorMax(const hkVector4d & vIn);
    void broadcastComponentAtVectorMax(const hkVector4f & vIn);
    int getComponentAtVectorMax(const hkVector4d &) const;
    int getComponentAtVectorMax(const hkVector4f &) const;
    int getFirstComponentAtVectorMax(const hkVector4d &) const;
    int getFirstComponentAtVectorMax(const hkVector4f &) const;
    static const hkIntVector & getConstant(hkIntVectorConstant);
    void setAbsS32(const hkIntVector &);
    void setFlipSignS32(const hkIntVector &, const hkVector4fComparison &);
    void setMul(const hkIntVector &, const hkIntVector &);
    __m128i m_quad;  // 0x0
};

union hkIntVectorConstantU32_ {
    union {
        hkQuadUintUnion q;  // 0x0
        hkIntVector v;  // 0x0
    };
};

union hkIntVectorConstantU16_ {
    union {
        hkQuadUshortUnion q;  // 0x0
        hkIntVector v;  // 0x0
    };
};

union hkIntVectorConstantU8_ {
    union {
        hkQuadUcharUnion q;  // 0x0
        hkIntVector v;  // 0x0
    };
};
