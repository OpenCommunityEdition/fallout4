#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiPoint3;
class SqrLengthFromVerticalSegmentFunctor;

class SqrLengthFromVerticalSegmentFunctor {
    SqrLengthFromVerticalSegmentFunctor(const SqrLengthFromVerticalSegmentFunctor &);
public:
    SqrLengthFromVerticalSegmentFunctor(const NiPoint3 & arCenter, float fHalfHeight);
    float SqrLength(const NiPoint3 & arLocation) const;
private:
    const SqrLengthFromVerticalSegmentFunctor & operator=(const SqrLengthFromVerticalSegmentFunctor &);
    NiPoint3 Top;  // 0x0
    NiPoint3 Bottom;  // 0xc
};

namespace {

struct FindMinimumTurnRadiusFunctor {
private:
    FindMinimumTurnRadiusFunctor(const FindMinimumTurnRadiusFunctor &);
public:
    FindMinimumTurnRadiusFunctor();
    void operator()(float, const NiPoint3 &, const NiPoint3 &);
private:
    FindMinimumTurnRadiusFunctor & operator=(const FindMinimumTurnRadiusFunctor &);
public:
    float fOutRadius;  // 0x0
};

}  // namespace
