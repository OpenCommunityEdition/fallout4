#include <float.h>
#include <math.h>
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "bsmain/bsgeometryconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

static unsigned int uiShapeTypeCounter = 0;
extern SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset;
namespace CombatMathUtilities { bool CalculateIntersectionInternal(const LineSegment &, const AABB &, float &, float &); }
namespace CombatMathUtilities { bool CalculateIntersection(const Line &, const Box &, float &, float &); }
namespace CombatMathUtilities { bool CalculateIntersection(const LineSegment &, const Box &, float &, float &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const LineSegment &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const LineSegment &, const LineSegment &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const Cone &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const AABB &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const Box &, const NiPoint3 &); }
namespace CombatMathUtilities { float CalculateDistanceSquared(const AABB &, const AABB &); }

#ifdef BETAVERSION
namespace CombatMathUtilities { extern ShapeData *pShapeDataArray; }
#endif

namespace CombatMathUtilities {

bool CheckIntersection(const Line &arShape1, const Box &arShape2) {
    float fValue = 0.0f;
    float fValue2 = 0.0f;
    return CalculateIntersection(arShape1, arShape2, fValue, fValue2);
}

bool CheckIntersection(const LineSegment &arShape1, const Sphere &arShape2) {
    return CalculateDistanceSquared(arShape1, arShape2.QCenter()) <= arShape2.QRadius() * arShape2.QRadius();
}

bool CheckIntersection(const LineSegment &arLineSegment, const Plane &arPlane) {
    bool bresult = false;
    float fdot = arLineSegment.QVector().Dot(arPlane.QNormal());
    if (fabsf(fdot) > 0.0f) {
        float fsignedDistance = -((arLineSegment.QStart().Dot(arPlane.QNormal()) - arPlane.QPosition()) / fdot);
        if (fsignedDistance < 1.0f)
            bresult = true;
    }
    return bresult;
}

bool CheckIntersection(const LineSegment &arShape1, const Box &arShape2) {
    float fValue = 0.0f;
    float fValue2 = 0.0f;
    return CalculateIntersection(arShape1, arShape2, fValue, fValue2);
}

bool CheckIntersection(const Capsule &arShape1, const Point &arShape2) {
    return CalculateDistanceSquared(arShape1.QSegment(), arShape2.QPoint()) <= arShape1.QRadius() * arShape1.QRadius();
}

bool CheckIntersection(const Capsule &arCapsule, const Sphere &arSphere) {
    float fdistanceSquared = arCapsule.QRadius() + arSphere.QRadius();
    return CalculateDistanceSquared(arCapsule.QSegment(), arSphere.QCenter()) <= fdistanceSquared * fdistanceSquared;
}

bool CheckIntersection(const Capsule &arCapsule1, const Capsule &arCapsule2) {
    float fdistanceSquared = arCapsule1.QRadius() + arCapsule2.QRadius();
    return CalculateDistanceSquared(arCapsule1.QSegment(),
        arCapsule2.QSegment()) <= fdistanceSquared * fdistanceSquared;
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

float CalculateDistanceSquared(const AABB &arAABB1, const AABB &arAABB2) {
    float fdistanceSquared;
    float gapSquared;
    if (arAABB1.QMax().x < arAABB2.QMin().x) {
        float gap = arAABB2.QMin().x - arAABB1.QMax().x;
        fdistanceSquared = gap * gap;
    } else if (arAABB1.QMin().x > arAABB2.QMax().x) {
        float fValue = arAABB1.QMin().x - arAABB2.QMax().x;
        fdistanceSquared = fValue * fValue;
    } else {
        fdistanceSquared = 0.0f;
    }
    if (arAABB1.QMax().y < arAABB2.QMin().y) {
        float otherGap = arAABB2.QMin().y - arAABB1.QMax().y;
        gapSquared = otherGap * otherGap;
    } else if (arAABB1.QMin().y > arAABB2.QMax().y) {
        float newGap = arAABB1.QMin().y - arAABB2.QMax().y;
        gapSquared = newGap * newGap;
    } else {
        gapSquared = 0.0f;
    }
    fdistanceSquared += gapSquared;
    if (arAABB1.QMax().z < arAABB2.QMin().z) {
        float nextGap = arAABB2.QMin().z - arAABB1.QMax().z;
        gapSquared = nextGap * nextGap;
    } else if (arAABB1.QMin().z > arAABB2.QMax().z) {
        float lastGap = arAABB1.QMin().z - arAABB2.QMax().z;
        gapSquared = lastGap * lastGap;
    } else {
        gapSquared = 0.0f;
    }
    return gapSquared + fdistanceSquared;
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

bool CalculateIntersection(const Line &arLine, const Plane &arPlane, float &arfIntersection) {
    float fdot = arPlane.QNormal().Dot(arLine.QVector());
    if ((fdot < 0.0f ? -fdot : fdot) > 0.0f) {
        arfIntersection = -((arPlane.QNormal().Dot(arLine.QStart()) - arPlane.QPosition()) / fdot);
        return true;
    }
    return false;
}

bool CalculateIntersection(const LineSegment &arSegment, const Plane &arPlane,
    float &arfIntersection) {
    float fdot = arPlane.QNormal().Dot(arSegment.QVector());
    if ((fdot < 0.0f ? -fdot : fdot) > 0.0f) {
        float fsignedDistance = -((arPlane.QNormal().Dot(arSegment.QStart()) - arPlane.QPosition()) / fdot);
        if (fsignedDistance < 1.0f) {
            arfIntersection = fsignedDistance;
            return true;
        }
    }
    return false;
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

void CreateCapsule(Actor *apActor, const NiPoint3 &arLocation, Capsule &arCapsule, float afRadiusOffset) {
    float factorHeight = apActor->GetRadius();
    float fheightOffset = apActor->GetCurrentHeight();
    float factorRadius = apActor->IsFloating() ? fCombatPathingFloatHeightOffset.uValue.f : 0.0f;
    if (factorHeight * 2.0f <= fheightOffset + factorRadius) {
        NiPoint3 start = arLocation + NiPoint3(0.0f, 0.0f, factorHeight - factorRadius);
        NiPoint3 end = arLocation + NiPoint3(0.0f, 0.0f, fheightOffset - factorHeight);
        arCapsule = Capsule(start, end, BSMAX(factorHeight + afRadiusOffset, 0.0001f));
    } else {
        float fradius = (fheightOffset + factorRadius) * 0.5f;
        NiPoint3 center(arLocation.x, arLocation.y, arLocation.z + fradius);
        NiPoint3 headingVector;
        CombatUtilities::CalculateHeadingVector(apActor->GetHeading(), apActor->GetLooking(), headingVector);
        headingVector *= factorHeight - fradius;
        arCapsule = Capsule(center - headingVector, center + headingVector, BSMAX(fradius + afRadiusOffset, 0.0001f));
    }
}

NiPoint3 CalculateSupport(const Point &arBox, const NiPoint3 &arDirection) {
    return arBox.QPoint();
}

void Shutdown() {
    unsigned int i = 0;
    if (i < uiShapeTypeCounter) {
        do {
            delete[] pCheckIntersectionFunctionArray[i];
            delete[] pCalculateDistanceFunctionArray[i];
            ++i;
        } while (i < uiShapeTypeCounter);
    }
    delete[] pCheckIntersectionFunctionArray;
    delete[] pCalculateDistanceFunctionArray;
    delete[] pShapeDataArray;
}

void Load(BGSLoadGameBuffer *apLoadGameBuffer, Shape &arShape) {
    unsigned int uishapeTypeID = 0;
    apLoadGameBuffer->LoadData(&uishapeTypeID, 4);
    if (uishapeTypeID != 0xFFFFFFFF) {
        unsigned int uishapeType = 0;
        unsigned int i = 0;
        if (uiShapeTypeCounter) {
            ShapeData *pShapeData = pShapeDataArray;
            for (; i < uiShapeTypeCounter; ++i) {
                if (pShapeData->uiShapeTypeID == uishapeTypeID) {
                    uishapeType = i;
                    break;
                }
                ++pShapeData;
            }
        }
        arShape.SetType(uishapeType);
        unsigned short usshapeID = 0;
        apLoadGameBuffer->LoadData(&usshapeID, 2);
        arShape.SetID(usshapeID);
        arShape.QFlags().LoadGame(apLoadGameBuffer);
        ShapeData *pOtherShapeData = pShapeDataArray;
        pOtherShapeData[arShape.QType()].pLoadFunction(apLoadGameBuffer, arShape);
    } else {
        arShape.SetType(255);
    }
}

#ifdef BETAVERSION
void CreateDebugGeometry(BSGeometryConstructor &arConstructor, const Shape &arShape, const NiColorA &arColor, bool abWireFrame) {
    if (arShape.QType() < 255)
        pShapeDataArray[arShape.QType()].pCreateDebugGeometryFunction(arConstructor, arShape, arColor, abWireFrame);
}
#endif

}  // namespace CombatMathUtilities
