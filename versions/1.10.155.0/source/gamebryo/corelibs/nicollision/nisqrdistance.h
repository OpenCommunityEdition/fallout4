#pragma once

class NiBox;
class NiParallelogram;
class NiPoint3;
class NiSegment;
class NiTrigon;

class NiSqrDistance {
public:
    static float Compute(const NiTrigon & kSeg, const NiParallelogram & kBox, float & fSegParam, float & fBoxParam0, float & fBoxParam1, float & fBoxParam2);
    static float Compute(const NiTrigon & kSeg, const NiTrigon & kBox, float & fSegParam, float & fBoxParam0, float & fBoxParam1, float & fBoxParam2);
    static float Compute(const NiSegment & kPoint, const NiParallelogram & kBox, float & fBoxParam0, float & fBoxParam1, float & fBoxParam2);
    static float Compute(const NiSegment & kSeg, const NiBox & kBox, float & fSegParam, float & fBoxParam0, float & fBoxParam1, float & fBoxParam2);
    static float Compute(const NiSegment & kPoint, const NiTrigon & kBox, float & fBoxParam0, float & fBoxParam1, float & fBoxParam2);
    static float Compute(const NiSegment & kPnt, const NiSegment & kPgm, float & fPgmParam0, float & fPgmParam1);
    static float Compute(const NiPoint3 & kPnt, const NiParallelogram & kPgm, float & fPgmParam0, float & fPgmParam1);
    static float Compute(const NiPoint3 & kPoint, const NiBox & kBox, float & fBoxParam0, float & fBoxParam1, float & fBoxParam2);
    static float Compute(const NiPoint3 & kPnt, const NiTrigon & kPgm, float & fPgmParam0, float & fPgmParam1);
    static float Compute(const NiPoint3 & kPnt, const NiSegment & kSeg, float & fSegParam);
    static float Compute(const NiPoint3 &, const NiPoint3 &);
};
