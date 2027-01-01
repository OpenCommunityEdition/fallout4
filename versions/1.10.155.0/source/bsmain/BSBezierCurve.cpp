#include <math.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsbeziercurve.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace { template <class T> void GenerateCurveHelper(const BSTArray<NiPoint3> &, unsigned int, BSBezierCurve &, BSTArray<BSBezierCurve::Sample> &, BSTArray<NiPoint3> &); }
namespace { template <class T> void GenerateCurveHelper(const BSTArray<NiPoint3, T> &, unsigned int, BSBezierCurve &, BSTArray<BSBezierCurve::Sample> &, BSTArray<NiPoint3> &); }

BSBezierCurve::BSBezierCurve() {}

float BSBezierCurve::GetBernsteinValue(unsigned int auiN, unsigned int auiI, float afTime) const {
    float fti = 1.0f;
    float fbasis;
    if (afTime == 0.0f && auiI == 0.0f)
        fbasis = 1.0f;
    else
        fbasis = powf(afTime, auiI);
    if (auiN != auiI || afTime != 1.0f)
        fti = powf(1.0f - afTime, auiN - auiI);
    return stFactorialTableS[auiN] / (stFactorialTableS[auiN - auiI] * stFactorialTableS[auiI]) * fbasis * fti;
}

void BSBezierCurve::GenerateCurve(const BSTArray<NiPoint3> &aPointsA, unsigned int auiNumSamples) {
    GenerateCurveHelper(aPointsA, auiNumSamples, *this, SamplesA, PointsA);
}

void BSBezierCurve::GenerateCurve(const BSScrapArray<NiPoint3> &aPointsA, unsigned int auiNumSamples) {
    GenerateCurveHelper(aPointsA, auiNumSamples, *this, SamplesA, PointsA);
}

void BSBezierCurve::Clear() {
    PointsA.Clear(true);
    SamplesA.Clear(true);
}

float BSBezierCurve::QApproximateLength() const {
    if (SamplesA.QSize())
        return SamplesA[SamplesA.QSize() - 1].QApproximateDistance();
    return 0.0f;
}
