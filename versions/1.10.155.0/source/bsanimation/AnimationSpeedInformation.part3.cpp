#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1416ebf80
// `anonymous namespace'::AreDirectionsCloseEnough   animationspeedinformation.cpp:25
namespace f4m_1416ebf90 {
// Answers whether two directions (angles in radians) are close enough: their difference, wrapped into -pi..pi, must be
// smaller than the tolerance in fMaxDirectionAngleDifferenceToConsiderForSpeedSC_f.
// Names from the PDB (src: PDB 1.10.155): AreDirectionsCloseEnough and the tolerance global
// fMaxDirectionAngleDifferenceToConsiderForSpeedSC (in a comment; it keeps its placeholder).

extern const float fMaxDirectionAngleDifferenceToConsiderForSpeedSC_f;   // fMaxDirectionAngleDifferenceToConsiderForSpeedSC (src: PDB 1.10.155)

namespace {
bool AreDirectionsCloseEnough(const float direction1, const float direction2)
{
    const float minimum = -3.14159265f;
    const float maximum = 3.14159265f;
    float difference = direction1 - direction2;
    if (difference > maximum)
        difference = fmodf(difference - minimum, maximum - minimum) + minimum;
    else if (difference < minimum)
        difference = fmodf(difference - minimum, maximum - minimum) + maximum;
    return fabsf(difference) < fMaxDirectionAngleDifferenceToConsiderForSpeedSC_f;
}

}
}   // namespace f4m_1416ebf90

// @f4 0x1416ec010
// `anonymous namespace'::AreDirectionsAligned   animationspeedinformation.cpp:164
namespace f4m_1416ec020 {
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC;

bool AreDirectionsAligned_f(float angle, float reference)
{
    const float pi = 3.14159274f;
    const float lowerLimit = -pi;
    const float fullTurn = 6.28318548f;
    float difference = angle - reference;
    if (difference > pi)
    {
        difference = fmodf(difference - lowerLimit, fullTurn) - pi;
    }
    else if (difference < lowerLimit)
    {
        difference = fmodf(difference - lowerLimit, fullTurn) + pi;
    }
    return fabsf(difference) < fMaxDirectionAngleDifferenceToDetermineAlignedSC;
}
}   // namespace f4m_1416ec020
