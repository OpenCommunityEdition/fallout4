#include "f4_common.h"
#include <math.h>

// @f4 0x1404c6bf0
// CombatUtilities::CalculateMeleeRange   combatutilities.h:143
namespace f4m_1404c6c00 {
float CombatUtilities_CalculateMeleeDistanceSquared(void* aA);
float CombatUtilities_GetAttackerTargetExtents(void* aA, void* aB);

// The positive square root of the difference between the two measures.
// src: reasoned name
float CombatUtilities_CalculateMeleeRange(void* aA, void* aB)
{
    float first = CombatUtilities_CalculateMeleeDistanceSquared(aA);
    float second = CombatUtilities_GetAttackerTargetExtents(aA, aB);
    float root = sqrtf(first - second);
    float result = 0.0f;
    if (root > 0.0f)
        result = root;
    return result;
}
}   // namespace f4m_1404c6c00
