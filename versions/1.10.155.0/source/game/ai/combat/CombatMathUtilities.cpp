#include <float.h>
#include "game/ai/combat/combatmathutilities.h"

namespace CombatMathUtilities { bool CalculateIntersectionInternal(const LineSegment &, const AABB &, float &, float &); }

namespace CombatMathUtilities {

bool CalculateIntersection(const Line &arLine, const AABB &arSphere, float &arfIntersection1, float &arfIntersection2) {
    arfIntersection1 = -FLT_MAX;
    arfIntersection2 = FLT_MAX;
    return CalculateIntersectionInternal(arLine, arSphere, arfIntersection1, arfIntersection2);
}

bool CalculateIntersection(const LineSegment &arLine, const AABB &arSphere, float &arfIntersection1, float &arfIntersection2) {
    arfIntersection1 = 0.0f;
    arfIntersection2 = 1.0f;
    return CalculateIntersectionInternal(arLine, arSphere, arfIntersection1, arfIntersection2);
}

}  // namespace CombatMathUtilities
