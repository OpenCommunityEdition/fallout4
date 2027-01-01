#pragma once
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSGeometryConstructor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiColorA;
class NiPoint3;
namespace VelocityObstacle { class Polygon; struct MovingSphere; }

namespace VelocityObstacle {

struct MovingSphere : public Sphere {
    MovingSphere(const VelocityObstacle::MovingSphere & arSphere) {
        Center = arSphere.Center;
        fRadius = arSphere.fRadius;
        Velocity = arSphere.Velocity;
    }
    MovingSphere(const NiPoint3 & arCenter, float afRadius, const NiPoint3 & arVelocity) {
        Center = arCenter;
        fRadius = afRadius;
        Velocity = arVelocity;
    }
    MovingSphere() {}
    const VelocityObstacle::MovingSphere & operator=(const VelocityObstacle::MovingSphere & arSphere) {
        Center.x = arSphere.Center.x;
        Center.y = arSphere.Center.y;
        Center.z = arSphere.Center.z;
        fRadius = arSphere.fRadius;
        Velocity.x = arSphere.Velocity.x;
        Velocity.y = arSphere.Velocity.y;
        Velocity.z = arSphere.Velocity.z;
        return *this;
    }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPoint3 Velocity;  // 0x10
};

class Polygon {
public:
    struct CheckRayResult {
        float fRetFirstIntersection;  // 0x0
        float fRetLastIntersection;  // 0x4
        unsigned int uiRetFirstIntersectionEdge;  // 0x8
        unsigned int uiRetLastIntersectionEdge;  // 0xc
        bool bRetFirstIntersectionSign;  // 0x10
        bool bRetLastIntersectionSign;  // 0x11
    };
    Polygon(const VelocityObstacle::Polygon & arPoly);
    Polygon();
    ~Polygon();
    const VelocityObstacle::Polygon & operator=(const VelocityObstacle::Polygon & arPoly);
    void AddVertex(const NiPoint3 & arVertex);
    unsigned int QCount() const { return Vertices.QSize(); }
    const NiPoint3 & QVert(unsigned int aiIndex) const { return Vertices[aiIndex]; }
    const NiPoint3 & QBoundsMax() const { return BoundsMax; }
    const NiPoint3 & QBoundsMin() const { return BoundsMin; }
    bool GetSide(const NiPoint3 & arPointToTest) const;
    unsigned int CheckRay(const NiPoint3 & arRayStart, const NiPoint3 & arRayEnd, bool abPositiveOnly, VelocityObstacle::Polygon::CheckRayResult & arResult) const;
    unsigned int CheckRay(const NiPoint3 & arRayStart, const NiPoint3 & arRayEnd) const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor, const NiColorA & arColor) const;
    void Invariant() const;
private:
    NiPoint3 BoundsMin;  // 0x0
    NiPoint3 BoundsMax;  // 0xc
    BSTSmallArray<NiPoint3, 10> Vertices;  // 0x18
};

class ObstacleMovingSphere {
public:
    ObstacleMovingSphere();
    ~ObstacleMovingSphere();
    bool CheckVelocity(const NiPoint3 & arActorPos, const NiPoint3 & arVector, float & arfRetFirstIntersection, float & arfRetLastIntersection) const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor, const NiColorA & arColor) const;
    void SetMovingSphere(const VelocityObstacle::MovingSphere & arSphereData);
    const VelocityObstacle::MovingSphere & QSphereData() const { return SphereData; }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
private:
    VelocityObstacle::MovingSphere SphereData;  // 0x0
};

class ObstaclePolygon {
public:
    enum VO_TYPE {
        VO_TYPE_INVALID = -1,
        VO_TYPE_CLOSED,
        VO_TYPE_OPEN,
    };
    ObstaclePolygon();
    ~ObstaclePolygon();
    bool CheckVelocity(const NiPoint3 & arActorPos, const NiPoint3 & arVector, float & arfRetFirstIntersection, float & arfRetLastIntersection) const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor, const NiColorA & arColor) const;
    void ClosePolygon();
    void AddVertex(const NiPoint3 & arVert);
    bool IsPointInside(const NiPoint3 & arPointToTest) const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void Invariant() const;
    const VelocityObstacle::Polygon & QPolygon() const { return PolygonData; }
    VelocityObstacle::ObstaclePolygon::VO_TYPE QPolygonType() const;
private:
    VelocityObstacle::Polygon PolygonData;  // 0x0
    VelocityObstacle::ObstaclePolygon::VO_TYPE eType;  // 0xa0
};

}  // namespace VelocityObstacle
