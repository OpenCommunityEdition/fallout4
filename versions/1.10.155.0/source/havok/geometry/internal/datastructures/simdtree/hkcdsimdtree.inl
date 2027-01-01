#pragma once
#include "havok/common/base/math/header/hkmathheaderenums.h"

class hkIntVector;
class hkVector4fComparison;
union hkIntVectorConstantU32_;

namespace hkcdSimdTreeUtils {

namespace CountBitsSet {

enum _ {
    VALUE = 1,
};

}  // namespace CountBitsSet

struct CompactAndCount_GenericSimd {
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn, hkIntVector *vOut);
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn, hkIntVector *vOut);
};

struct CompactAndCount_SSE_Base {
    static const hkIntVectorConstantU32_ g_compactVectorTable[16];
};

struct CompactAndCount_SSE31 : public hkcdSimdTreeUtils::CompactAndCount_SSE_Base {
    static int compactAndCount(const hkVector4fComparison &, const hkIntVector &, const hkIntVector &, hkIntVector *, hkIntVector *);
    static int compactAndCount(const hkVector4fComparison &, const hkIntVector &, hkIntVector *);
    static int compactAndCount(hkVector4ComparisonMask::Mask, const hkIntVector &, const hkIntVector &, hkIntVector *, hkIntVector *);
    static int compactAndCount(hkVector4ComparisonMask::Mask, const hkIntVector &, hkIntVector *);
};

struct CompactAndCount_SSE42 : public hkcdSimdTreeUtils::CompactAndCount_SSE_Base {
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn, hkIntVector *vOut);
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn, hkIntVector *vOut);
};

template <class T>
struct processA_leaves {
    template <class T>
    static void process(const hkcdSimdTree::TransposedAabb &, const hkcdSimdTree::Node *, const hkcdSimdTree::Node *, T &, unsigned int *__restrict &);
};

struct queryHasNoFlush {
    template <class T>
    static void flushIfNeeded(T &);
};

}  // namespace hkcdSimdTreeUtils
