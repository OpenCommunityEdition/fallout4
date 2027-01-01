#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/velocityobstacle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace VelocityObstacle {

void Polygon::Invariant() const {}

float ComputeSigned2DArea(const NiPoint3 &arFirstPoint, const NiPoint3 &arSecondPoint, const NiPoint3 &arThirdPoint) {
    return (arSecondPoint.y - arThirdPoint.y) * (arFirstPoint.x - arThirdPoint.x) - (arFirstPoint.y - arThirdPoint.y) * (arSecondPoint.x - arThirdPoint.x);
}

void ObstacleMovingSphere::Write(BSPathingStreamWrite &arStream) const {
    SphereData.Write(arStream);
}

void ObstacleMovingSphere::Read(BSPathingStreamRead &arStream) {
    SphereData.Read(arStream);
}

void ObstacleMovingSphere::SetMovingSphere(const MovingSphere &arSphereData) {
    SphereData.Center = arSphereData.Center;
    SphereData.fRadius = arSphereData.fRadius;
    SphereData.Velocity = arSphereData.Velocity;
}

void ObstaclePolygon::AddVertex(const NiPoint3 &arVert) {
    PolygonData.AddVertex(arVert);
}

void ObstaclePolygon::CreateDebugGeometry(BSGeometryConstructor &arConstructor, const NiColorA &arColor) const {
    PolygonData.CreateDebugGeometry(arConstructor, arColor);
}

}  // namespace VelocityObstacle
