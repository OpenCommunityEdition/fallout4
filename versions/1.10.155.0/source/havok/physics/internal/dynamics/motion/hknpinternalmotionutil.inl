#pragma once

struct hknpInternalMotionUtilFunctions2 {
    template <int N>
    static void updateBodyTransforms(const hknpSolverInfo *__restrict, hknpBody *__restrict *const, const hknpShape *__restrict *const, const hknpMotion *__restrict *const, const hkMxVector<1> &, const hkMxVector<1> &);
};
