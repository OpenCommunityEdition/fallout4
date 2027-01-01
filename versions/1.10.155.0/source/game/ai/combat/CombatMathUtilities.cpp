#include <float.h>
#include <math.h>
#include "bspathfinding/bsnavmeshprimitives.h"
#include "game/ai/combat/combatmathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace CombatMathUtilities { bool CalculateIntersectionInternal(const LineSegment &, const AABB &, float &, float &); }
namespace CombatMathUtilities { bool CalculateIntersection(const Line &, const Box &, float &, float &); }
namespace CombatMathUtilities { bool CalculateIntersection(const LineSegment &, const Box &, float &, float &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const LineSegment &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const LineSegment &, const LineSegment &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const Cone &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const AABB &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const Box &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const AABB &, const AABB &); }

namespace CombatMathUtilities {

bool CheckIntersection(const Line &arShape1, const Box &arShape2) {
    float fValue = 0.0f;
    float fValue2 = 0.0f;
    return CalculateIntersection(arShape1, arShape2, fValue, fValue2);
}

bool CheckIntersection(const LineSegment &arShape1, const Sphere &arShape2) {
    return CalculateDistanceSquared(arShape1, arShape2.QCenter()) <= arShape2.QRadius() * arShape2.QRadius();
}

bool CheckIntersection(const LineSegment &arShape1, const Box &arShape2) {
    float fValue = 0.0f;
    float fValue2 = 0.0f;
    return CalculateIntersection(arShape1, arShape2, fValue, fValue2);
}

bool CheckIntersection(const Capsule &arShape1, const Point &arShape2) {
    return CalculateDistanceSquared(arShape1.QSegment(), arShape2.QPoint()) <= arShape1.QRadius() * arShape1.QRadius();
}

bool CheckIntersection(const AABB &arShape1, const Point &arShape2) {
    return arShape2.QPoint().x >= arShape1.QMin().x && arShape2.QPoint().x <= arShape1.QMax().x &&
        arShape2.QPoint().y >= arShape1.QMin().y && arShape2.QPoint().y <= arShape1.QMax().y && arShape2.QPoint().z >= arShape1.QMin().z &&
        arShape2.QPoint().z <= arShape1.QMax().z;
}

bool CheckIntersection(const AABB &arShape1, const Sphere &arShape2) {
    return CalculateDistanceSquared(arShape1, arShape2.QCenter()) <= arShape2.QRadius() * arShape2.QRadius();
}

bool CheckIntersection(const AABB &arShape1, const AABB &arShape2) {
    return arShape1.QMax().x >= arShape2.QMin().x && arShape1.QMin().x <= arShape2.QMax().x && arShape1.QMax().y >= arShape2.QMin().y &&
        arShape1.QMin().y <= arShape2.QMax().y && arShape1.QMax().z >= arShape2.QMin().z && arShape1.QMin().z <= arShape2.QMax().z;
}

float CalculateDistance(const LineSegment &arShape1, const Sphere &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QCenter());
    if (fCalculateDistanceSquared <= arShape2.QRadius() * arShape2.QRadius())
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - arShape2.QRadius();
}

float CalculateDistance(const Capsule &arShape1, const Point &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1.QSegment(), arShape2.QPoint());
    if (fCalculateDistanceSquared <= arShape1.QRadius() * arShape1.QRadius())
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - arShape1.QRadius();
}

float CalculateDistance(const Capsule &arShape1, const Sphere &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1.QSegment(), arShape2.QCenter());
    if (fCalculateDistanceSquared <= (arShape1.QRadius() + arShape2.QRadius()) * (arShape1.QRadius() + arShape2.QRadius()))
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - (arShape1.QRadius() + arShape2.QRadius());
}

float CalculateDistance(const Capsule &arShape1, const Capsule &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1.QSegment(), arShape2.QSegment());
    if (fCalculateDistanceSquared <= (arShape1.QRadius() + arShape2.QRadius()) * (arShape1.QRadius() + arShape2.QRadius()))
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - (arShape1.QRadius() + arShape2.QRadius());
}

float CalculateDistance(const Cone &arShape1, const Point &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QPoint());
    return fCalculateDistanceSquared <= 0.0f ? 0.0f : sqrtf(fCalculateDistanceSquared);
}

float CalculateDistance(const Cone &arShape1, const Sphere &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QCenter());
    if (fCalculateDistanceSquared <= arShape2.QRadius() * arShape2.QRadius())
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - arShape2.QRadius();
}

float CalculateDistance(const AABB &arShape1, const Point &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QPoint());
    return fCalculateDistanceSquared <= 0.0f ? 0.0f : sqrtf(fCalculateDistanceSquared);
}

float CalculateDistance(const AABB &arShape1, const Sphere &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QCenter());
    if (fCalculateDistanceSquared <= arShape2.QRadius() * arShape2.QRadius())
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - arShape2.QRadius();
}

float CalculateDistance(const AABB &arShape1, const AABB &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2);
    return fCalculateDistanceSquared <= 0.0f ? 0.0f : sqrtf(fCalculateDistanceSquared);
}

float CalculateDistance(const Box &arShape1, const Point &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QPoint());
    return fCalculateDistanceSquared <= 0.0f ? 0.0f : sqrtf(fCalculateDistanceSquared);
}

float CalculateDistance(const Box &arShape1, const Sphere &arShape2) {
    float fCalculateDistanceSquared = CalculateDistanceSquared(arShape1, arShape2.QCenter());
    if (fCalculateDistanceSquared <= arShape2.QRadius() * arShape2.QRadius())
        return 0.0f;
    return sqrtf(fCalculateDistanceSquared) - arShape2.QRadius();
}

float CalculateXYDistanceSquared(const Line &arPoint1, const NiPoint3 &arPoint2) {
    float fValue = arPoint2.x - arPoint1.QStart().x;
    float fValue2 = arPoint2.y - arPoint1.QStart().y;
    float fValue3 = arPoint1.QVector().x * fValue + arPoint1.QVector().y * fValue2;
    float fValue4 = fValue2 * fValue2 + fValue * fValue - (fValue3 != 0.0f ?
        fValue3 * fValue3 / (arPoint1.QVector().x * arPoint1.QVector().x + arPoint1.QVector().y * arPoint1.QVector().y) : 0);
    if (fValue4 > 0.0f)
        return fValue4;
    return 0.0f;
}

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

NiPoint3 CalculateSupport(const Point &arBox, const NiPoint3 &arDirection) {
    return arBox.QPoint();
}

}  // namespace CombatMathUtilities
