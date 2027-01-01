#include "bscore/bstsmallarray.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/velocityobstacle.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace VelocityObstacle {

Polygon::~Polygon() {}

const Polygon &Polygon::operator=(const Polygon &arPoly) {
    BoundsMin = arPoly.BoundsMin;
    BoundsMax = arPoly.BoundsMax;
    arPoly.Vertices.CopyTo(Vertices);
    return *this;
}

void Polygon::Invariant() const {}

unsigned int Polygon::CheckRay(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd) const {
    Polygon::CheckRayResult kCheckRayResult;
    return CheckRay(arRayStart, arRayEnd, true, kCheckRayResult);
}

float ComputeSigned2DArea(const NiPoint3 &arFirstPoint, const NiPoint3 &arSecondPoint, const NiPoint3 &arThirdPoint) {
    return (arSecondPoint.y - arThirdPoint.y) * (arFirstPoint.x - arThirdPoint.x) - (arFirstPoint.y - arThirdPoint.y) * (arSecondPoint.x - arThirdPoint.x);
}

ObstacleMovingSphere::ObstacleMovingSphere() {}

ObstacleMovingSphere::~ObstacleMovingSphere() {}

void ObstacleMovingSphere::Write(BSPathingStreamWrite &arStream) const {
    SphereData.Write(arStream);
}

void ObstacleMovingSphere::Read(BSPathingStreamRead &arStream) {
    SphereData.Read(arStream);
}

void ObstacleMovingSphere::CreateDebugGeometry(BSGeometryConstructor &arConstructor, const NiColorA &arColor) const {
    arConstructor.AddCircle(SphereData.fRadius, SphereData.Center, arColor, NiMatrix3::IDENTITY);
    NiPoint3 kPoint3(SphereData.Velocity.x + SphereData.Center.x, SphereData.Velocity.y + SphereData.Center.y,
        SphereData.Velocity.z + SphereData.Center.z);
    arConstructor.AddCircle(SphereData.fRadius, kPoint3, arColor, NiMatrix3::IDENTITY);
}

void ObstacleMovingSphere::SetMovingSphere(const MovingSphere &arSphereData) {
    SphereData.Center = arSphereData.Center;
    SphereData.fRadius = arSphereData.fRadius;
    SphereData.Velocity = arSphereData.Velocity;
}

ObstaclePolygon::~ObstaclePolygon() {}

void ObstaclePolygon::AddVertex(const NiPoint3 &arVert) {
    PolygonData.AddVertex(arVert);
}

void ObstaclePolygon::CreateDebugGeometry(BSGeometryConstructor &arConstructor, const NiColorA &arColor) const {
    PolygonData.CreateDebugGeometry(arConstructor, arColor);
}

void ObstaclePolygon::Invariant() const {}

}  // namespace VelocityObstacle

namespace VelocityObstacle { namespace Utilities {

unsigned int RaySphereIntersection(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd, const NiPoint3 &arSphereCenter,
                                   float afSphereRadius, float &arfRetTOI, float &arfRetTOE) {
    NiPoint3 kPoint3(arRayEnd.x - arRayStart.x, arRayEnd.y - arRayStart.y, arRayEnd.z - arRayStart.z);
    return BSNavmeshMath::RaySphereIntersection(arRayStart, kPoint3, arSphereCenter, afSphereRadius, arfRetTOI, arfRetTOE);
}

}}  // namespace VelocityObstacle::Utilities
