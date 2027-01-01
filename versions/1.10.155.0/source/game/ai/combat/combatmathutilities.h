#pragma once
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatdefs.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatMathUtilities.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class NiColorA;
template <class T> class BSScrapArray;

// Shapes for the combat AI: whether two of them intersect, and how far apart they are. A swept shape is the volume that another shape
// covers when it moves along a vector.
namespace CombatMathUtilities {

enum AXIS {
    AXIS_X,
    AXIS_Y,
    AXIS_Z,
    AXIS_COUNT,
};

class LineSegment {
public:
    LineSegment() : Start(NiPoint3::ZERO), Vector(NiPoint3::ZERO), fSquaredLength(0.0f) {}
    LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd) : Start(arStart), Vector(arEnd - arStart) {
        fSquaredLength = Vector.SqrLength();
    }

    LineSegment(const NiPoint3 &arStart, const NiPoint3 &arVector, float afSquaredLength)
        : Start(arStart), Vector(arVector), fSquaredLength(afSquaredLength) {}

    const NiPoint3 &QStart() const { return Start; }
    const NiPoint3 &QVector() const { return Vector; }
    NiPoint3 QEnd() const { return Start + Vector; }
    float QSquaredLength() const { return fSquaredLength; }
    NiPoint3 GetLocation(float afPosition) const { return Start + Vector * afPosition; }
    float GetPosition(const NiPoint3 &arLocation) const { return (arLocation - Start).Dot(Vector) / fSquaredLength; }

    void SetStart(const NiPoint3 &arStart) { Start = arStart; }

protected:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// A line without ends.
class Line : public LineSegment {
public:
    Line() {}
    Line(const NiPoint3 &arStart, const NiPoint3 &arEnd) : LineSegment(arStart, arEnd) {}
    Line(const NiPoint3 &arStart, const NiPoint3 &arVector, float afSquaredLength) : LineSegment(arStart, arVector, afSquaredLength) {}
    Line(const LineSegment &arSegment) : LineSegment(arSegment) {}
};

class Parallelogram {
public:
    Parallelogram() : Vector(NiPoint3::ZERO) {}
    Parallelogram(const LineSegment &arSegment, const NiPoint3 &arVector) : Segment(arSegment), Vector(arVector) {}

    const LineSegment &QSegment() const { return Segment; }
    const NiPoint3 &QVector() const { return Vector; }

protected:
    LineSegment Segment;
    NiPoint3 Vector;
};

class Plane {
public:
    Plane() : Normal(NiPoint3::ZERO), fPosition(0.0f) {}
    Plane(const NiPoint3 &arPoint, const NiPoint3 &arVector) : Normal(arVector) {
        Normal.Unitize();
        fPosition = Normal.Dot(arPoint);
    }

    Plane(const NiPoint3 &arPoint, float afAngle) : Normal(NiPoint3::ZERO) {
        Normal.x = sinf(afAngle);
        Normal.y = cosf(afAngle);
        fPosition = Normal.Dot(arPoint);
    }

    const NiPoint3 &QNormal() const { return Normal; }
    float QPosition() const { return fPosition; }
    bool CheckSide(const NiPoint3 &arPoint) const { return Normal.Dot(arPoint) >= fPosition; }

    void SetPosition(float afPosition) { fPosition = afPosition; }

protected:
    NiPoint3 Normal;
    float fPosition;
};

class Triangle {
public:
    Triangle(const NiPoint3 &arVertex1, const NiPoint3 &arVertex2, const NiPoint3 &arVertex3) {
        VertexArray[0] = arVertex1;
        VertexArray[1] = arVertex2;
        VertexArray[2] = arVertex3;
    }

    const NiPoint3 &QVertex(unsigned int auiIndex) const { return VertexArray[auiIndex]; }

protected:
    NiPoint3 VertexArray[3];
};

class Shape {
public:
    enum FLAGS {
        NEGATIVE = 1,
        MOVING,
    };

    Shape(unsigned int auiType) : usID(0), ucType(auiType), Flags(0) {}

    bool QFlag(char aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(char aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(char aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

    unsigned char QType() const { return ucType; }
    void SetType(unsigned int auiType) { ucType = auiType; }

    unsigned short QID() const { return usID; }
    void SetID(unsigned short ausID) { usID = ausID; }

    const CombatFlagsT<char> &QFlags() const { return Flags; }
    CombatFlagsT<char> &QFlags() { return Flags; }

    void SetInvalid() { ucType = INVALID_TYPE; }
    bool QValid() const { return ucType < INVALID_TYPE; }

protected:
    enum {
        INVALID_TYPE = 0xFF
    };

    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// The part of a shape that depends on its class: each has a number, and its data, which are what follows the members of Shape.
template <class T>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(uiShapeType) {}

    static unsigned int QShapeType() { return uiShapeType; }
    float *QShapeData() const { return reinterpret_cast<float *>(const_cast<ShapeT<T> *>(this + 1)); }
    unsigned int QShapeDataSize() const { return sizeof(T) - sizeof(Shape); }

protected:
    static unsigned int uiShapeType;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    SweptShape() : Translation(NiPoint3::ZERO) {}
    SweptShape(const T &arShape, const NiPoint3 &arTranslation, bool abMoving) : mShape(arShape), Translation(arTranslation) {
        SetFlag(MOVING, abMoving);
    }

    const T &QShape() const { return mShape; }
    const NiPoint3 &QTranslation() const { return Translation; }

    void GetLocation(NiPoint3 &arLocation) const { mShape.GetLocation(arLocation); }
    void SetLocation(const NiPoint3 &arLocation) { mShape.SetLocation(arLocation); }

protected:
    T mShape;
    NiPoint3 Translation;
};

class Point : public ShapeT<Point> {
public:
    Point() : m_Point(NiPoint3::ZERO) {}
    Point(const NiPoint3 &arPoint) : m_Point(arPoint) {}

    const NiPoint3 &QPoint() const { return m_Point; }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = m_Point; }
    void SetLocation(const NiPoint3 &arLocation) { m_Point = arLocation; }

protected:
    NiPoint3 m_Point;
};

class Sphere : public ShapeT<Sphere> {
public:
    Sphere() : Center(NiPoint3::ZERO), fRadius(0.0f) {}
    Sphere(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), fRadius(afRadius) {}

    const NiPoint3 &QCenter() const { return Center; }
    float QRadius() const { return fRadius; }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = Center; }
    void SetLocation(const NiPoint3 &arLocation) { Center = arLocation; }

protected:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    Capsule() : fRadius(0.0f) {}
    Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius) : Segment(arStart, arEnd), fRadius(afRadius) {}
    Capsule(const LineSegment &arSegment, float afRadius) : Segment(arSegment), fRadius(afRadius) {}
    Capsule(const Sphere &arSphere, const NiPoint3 &arVector)
        : Segment(arSphere.QCenter(), arSphere.QCenter() + arVector), fRadius(arSphere.QRadius()) {}
    Capsule(const SweptShape<Sphere> &arSphere)
        : Segment(arSphere.QShape().QCenter(), arSphere.QShape().QCenter() + arSphere.QTranslation()),
          fRadius(arSphere.QShape().QRadius()) {}

    const LineSegment &QSegment() const { return Segment; }
    const NiPoint3 &QBase() const { return Segment.QStart(); }
    const NiPoint3 &QVector() const { return Segment.QVector(); }
    float QRadius() const { return fRadius; }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = Segment.QStart(); }
    void SetLocation(const NiPoint3 &arLocation) { Segment.SetStart(arLocation); }

protected:
    LineSegment Segment;
    float fRadius;
};

class Cone : public ShapeT<Cone> {
public:
    Cone() : fRadius1(0.0f), fRadius2(0.0f) {}
    Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius);
    Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius1, float afRadius2)
        : Segment(arStart, arEnd), fRadius1(afRadius1), fRadius2(afRadius2) {}

    const LineSegment &QSegment() const { return Segment; }
    const NiPoint3 &QBase() const { return Segment.QStart(); }
    float QRadius1() const { return fRadius1; }
    float QRadius2() const { return fRadius2; }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = Segment.QStart(); }
    void SetLocation(const NiPoint3 &arLocation) { Segment.SetStart(arLocation); }

protected:
    LineSegment Segment;
    float fRadius1;
    float fRadius2;
};

class Cylinder : public Cone {
public:
    Cylinder() {}
    Cylinder(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius) : Cone(arStart, arEnd, afRadius, afRadius) {}
};

class AABB : public ShapeT<AABB> {
public:
    AABB() : Min(NiPoint3::ZERO), Max(NiPoint3::ZERO) {}
    AABB(const NiPoint3 &arMin, const NiPoint3 &arMax) : Min(arMin), Max(arMax) {
        BSASSERT(258, Max.x >= Min.x && Max.y >= Min.y && Max.z >= Min.z, "Invalid AABB created");
    }

    const NiPoint3 &QMin() const { return Min; }
    const NiPoint3 &QMax() const { return Max; }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = (Min + Max) * 0.5f; }
    void SetLocation(const NiPoint3 &arLocation) {
        NiPoint3 halfExtents = (Max - Min) * 0.5f;
        Min = arLocation - halfExtents;
        Max = arLocation + halfExtents;
    }

protected:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Box : public ShapeT<Box> {
public:
    Box() : Orientation(NiMatrix3::IDENTITY), Center(NiPoint3::ZERO), HalfExtents(NiPoint3::ZERO) {}
    Box(const AABB &arAABB, const NiMatrix3 &arOrientation)
        : Orientation(arOrientation) {
        Center = (arAABB.QMin() + arAABB.QMax()) * 0.5f;
        HalfExtents = (arAABB.QMax() - arAABB.QMin()) * 0.5f;
    }

    Box(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtents, const NiMatrix3 &arOrientation)
        : Orientation(arOrientation), Center(arCenter), HalfExtents(arHalfExtents) {}
    Box(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2, float afWidth, float afHeight);
    Box(const NiPoint3 &arPoint, const NiPoint3 &arMinOffset, const NiPoint3 &arMaxOffset, float afRotation);

    const NiPoint3 &QCenter() const { return Center; }
    const NiMatrix3 &QOrientation() const { return Orientation; }
    const NiPoint3 &QHalfExtents() const { return HalfExtents; }
    void SetHalfExtents(const NiPoint3 &arHalfExtents) { HalfExtents = arHalfExtents; }

    void AddPoint(const NiPoint3 &arPoint, float afOffset);
    NiPoint3 TransformPoint(const NiPoint3 &arPoint) const {
        NiPoint3 transformedPoint;
        Orientation.MultiplyTranspose(arPoint - Center, transformedPoint);
        return transformedPoint;
    }

    NiPoint3 TransformVector(const NiPoint3 &arVector) const {
        NiPoint3 transformedVector;
        Orientation.MultiplyTranspose(arVector, transformedVector);
        return transformedVector;
    }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = Center; }
    void SetLocation(const NiPoint3 &arLocation) { Center = arLocation; }

protected:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

// A cylinder that moves is a cone whose ends are equal.
template <>
class SweptShape<Cylinder> : public SweptShape<Cone> {
public:
    SweptShape(const Cylinder &arCylinder, const NiPoint3 &arTranslation, bool abMoving)
        : SweptShape<Cone>(Cone(arCylinder.QSegment().QStart(), arCylinder.QSegment().QEnd(), arCylinder.QRadius1(), arCylinder.QRadius2()),
                           arTranslation, abMoving) {}
};

// Everything on one side of a plane.
class HalfSpace : public ShapeT<HalfSpace> {
public:
    HalfSpace() : Point(NiPoint3::ZERO) {}
    HalfSpace(const NiPoint3 &arPoint, const NiPoint3 &arVector) : m_Plane(arPoint, arVector), Point(arPoint) {}
    HalfSpace(const NiPoint3 &arPoint, float afAngle) : m_Plane(arPoint, afAngle), Point(arPoint) {}

    const NiPoint3 &QNormal() const { return m_Plane.QNormal(); }
    float QPosition() const { return m_Plane.QPosition(); }
    const NiPoint3 QPoint() const { return Point; }

    void GetLocation(NiPoint3 &arLocation) const { arLocation = Point; }
    void SetLocation(const NiPoint3 &arLocation) {
        Point = arLocation;
        m_Plane.SetPosition(m_Plane.QNormal().Dot(arLocation));
    }

protected:
    Plane m_Plane;
    NiPoint3 Point;
};

// Room for a shape of any class.
class GenericShape {
public:
    GenericShape() { GetShape().SetInvalid(); }
    template <class T> GenericShape(const ShapeT<T> &arShape) { memcpy_s(pBuffer, sizeof(pBuffer), &arShape, sizeof(T)); }
    template <class T> GenericShape &operator=(const ShapeT<T> &arShape) {
        memcpy_s(pBuffer, sizeof(pBuffer), &arShape, sizeof(T));
        return *this;
    }

    operator const Shape &() const { return QShape(); }
    operator Shape &() { return GetShape(); }
    Shape &GetShape() { return *reinterpret_cast<Shape *>(pBuffer); }
    const Shape &QShape() const { return *reinterpret_cast<const Shape *>(pBuffer); }
    bool QInitialized() const { return QShape().QValid(); }
    unsigned char QType() const { return QShape().QType(); }
    bool QFlag(CombatFlagsT<char> aFlag) const { return QShape().QFlag(aFlag); }

    static const unsigned int uiMaxShapeSize;

protected:
    unsigned char pBuffer[160];
};

class ShapeCollection {
public:
    template <class T> void AddShape(const T &arShape) { ShapeArray.Add(arShape); }

    template <class T> void AddShape(const T &arShape, unsigned short ausID) {
        unsigned int uiIndex = ShapeArray.Add(arShape);
        ShapeArray[uiIndex].GetShape().SetID(ausID);
    }

    template <class T> void AddShape(const T &arShape, unsigned short ausID, CombatFlagsT<char> aFlags) {
        unsigned int uiIndex = ShapeArray.Add(arShape);
        ShapeArray[uiIndex].GetShape().SetID(ausID);
        ShapeArray[uiIndex].GetShape().SetFlag(aFlags, true);
    }

    const GenericShape &QShape(unsigned int auiIndex) const { return ShapeArray[auiIndex]; }
    unsigned int QShapeCount() const { return ShapeArray.QSize(); }
    unsigned int GetShapeIndex(unsigned short ausID) const {
        return Find(ShapeArray, ausID, 0, [](const GenericShape &arShape, unsigned short ausShapeID) { return arShape.QShape().QID() == ausShapeID; });
    }
    void Clear() { ShapeArray.Clear(); }
    void CopyTo(ShapeCollection &arShapeCollection) const { ShapeArray.CopyTo(arShapeCollection.ShapeArray); }
    void AppendTo(ShapeCollection &arShapeCollection) const { ShapeArray.AppendTo(arShapeCollection.ShapeArray); }
    void RemoveShapes(unsigned short ausShapeID);

    bool CheckIntersection(const Shape &arShape) const;
    bool CheckIntersectionAny(const Shape &arShape) const;

    template <class Functor> BSContainer::ForEachResult ForEachShape(const Functor &arFunctor) const {
        return ShapeArray.ForEach(arFunctor);
    }

protected:
    BSTSmallArray<GenericShape, 2> ShapeArray;
};

// What can be done with a shape of each type.
struct ShapeData {
    unsigned int uiShapeTypeID;
    void (*pGetLocationFunction)(const Shape &, NiPoint3 &);
    void (*pSetLocationFunction)(Shape &, const NiPoint3 &);
    bool (*pCalculateLineIntersectionFunction)(const Line &, const Shape &, float &, float &);
    bool (*pCalculateSegmentIntersectionFunction)(const LineSegment &, const Shape &, float &, float &);
    void (*pSaveFunction)(BGSSaveGameBuffer *, const Shape &);
    void (*pLoadFunction)(BGSLoadGameBuffer *, Shape &);
    void (*pCreateDebugGeometryFunction)(BSGeometryConstructor &, const Shape &, const NiColorA &, bool);
};

typedef bool (*CheckIntersectionFunction)(const Shape &, const Shape &);
typedef float (*CalculateDistanceFunction)(const Shape &, const Shape &);

// By the types of the shapes.
extern ShapeData *pShapeDataArray;
extern CheckIntersectionFunction **pCheckIntersectionFunctionArray;
extern CalculateDistanceFunction **pCalculateDistanceFunctionArray;

void Init();
void Shutdown();
unsigned int GetShapeType(unsigned int auiShapeTypeID);
#ifdef BETAVERSION
void CreateDebugGeometry(BSGeometryConstructor &arConstructor, const Shape &arShape, const NiColorA &arColor, bool abWireFrame);
void CreateDebugGeometry(BSGeometryConstructor &arConstructor, const ShapeCollection &arShapeCollection, const NiColorA &arColor);
#endif

inline bool CheckIntersection(const Shape &arShape1, const Shape &arShape2) {
    return pCheckIntersectionFunctionArray[arShape1.QType()][arShape2.QType()](arShape1, arShape2);
}

inline bool CheckIntersection(const GenericShape &arShape1, const Shape &arShape2) {
    return CheckIntersection(arShape1.QShape(), arShape2);
}

inline bool CheckIntersection(const GenericShape &arShape1, const GenericShape &arShape2) {
    return CheckIntersection(arShape1.QShape(), arShape2.QShape());
}

bool CheckIntersection(const Line &arLine, const Sphere &arSphere);
bool CheckIntersection(const Line &arLine, const Plane &arPlane);
bool CheckIntersection(const Line &arLine, const AABB &arAABB);
bool CheckIntersection(const Line &arLine, const Box &arBox);
bool CheckIntersection(const Line &arLine, const HalfSpace &arHalfSpace);
bool CheckIntersection(const LineSegment &arLineSegment, const Sphere &arSphere);
bool CheckIntersection(const LineSegment &arLineSegment, const Plane &arPlane);
bool CheckIntersection(const LineSegment &arLineSegment, const AABB &arAABB);
bool CheckIntersection(const LineSegment &arLineSegment, const Box &arBox);
bool CheckIntersection(const LineSegment &arLineSegment, const HalfSpace &arHalfSpace);
bool CheckIntersection(const Sphere &arSphere, const Point &arPoint);
bool CheckIntersection(const Sphere &arSphere1, const Sphere &arSphere2);
bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint);
bool CheckIntersection(const Capsule &arCapsule, const Sphere &arSphere);
bool CheckIntersection(const Capsule &arCapsule1, const Capsule &arCapsule2);
bool CheckIntersection(const SweptShape<Capsule> &arSweptCapsule, const Capsule &arCapsule);
bool CheckIntersection(const Cone &arCone, const Point &arPoint);
bool CheckIntersection(const Cone &arCone, const Sphere &arSphere);
bool CheckIntersection(const AABB &arAABB, const Point &arPoint);
bool CheckIntersection(const AABB &arAABB, const Sphere &arSphere);
bool CheckIntersection(const AABB &arAABB1, const AABB &arAABB2);
bool CheckIntersection(const Box &arBox, const Point &arPoint);
bool CheckIntersection(const Box &arBox, const Sphere &arSphere);
bool CheckIntersection(const HalfSpace &arHalfSpace, const Point &arPoint);
bool CheckIntersection(const HalfSpace &arHalfSpace, const Sphere &arSphere);

// The same with the shapes the other way round.
inline bool CheckIntersection(const Point &arPoint, const Sphere &arSphere) { return CheckIntersection(arSphere, arPoint); }
inline bool CheckIntersection(const Point &arPoint, const Capsule &arCapsule) { return CheckIntersection(arCapsule, arPoint); }
inline bool CheckIntersection(const Sphere &arSphere, const Capsule &arCapsule) { return CheckIntersection(arCapsule, arSphere); }
inline bool CheckIntersection(const Capsule &arCapsule, const SweptShape<Capsule> &arSweptCapsule) {
    return CheckIntersection(arSweptCapsule, arCapsule);
}

inline bool CheckIntersection(const Point &arPoint, const Cone &arCone) { return CheckIntersection(arCone, arPoint); }
inline bool CheckIntersection(const Sphere &arSphere, const Cone &arCone) { return CheckIntersection(arCone, arSphere); }
inline bool CheckIntersection(const Point &arPoint, const AABB &arAABB) { return CheckIntersection(arAABB, arPoint); }
inline bool CheckIntersection(const Sphere &arSphere, const AABB &arAABB) { return CheckIntersection(arAABB, arSphere); }
inline bool CheckIntersection(const Point &arPoint, const Box &arBox) { return CheckIntersection(arBox, arPoint); }
inline bool CheckIntersection(const Sphere &arSphere, const Box &arBox) { return CheckIntersection(arBox, arSphere); }
inline bool CheckIntersection(const Point &arPoint, const HalfSpace &arHalfSpace) { return CheckIntersection(arHalfSpace, arPoint); }
inline bool CheckIntersection(const Sphere &arSphere, const HalfSpace &arHalfSpace) { return CheckIntersection(arHalfSpace, arSphere); }

inline float CalculateDistance(const Shape &arShape1, const Shape &arShape2) {
    return pCalculateDistanceFunctionArray[arShape1.QType()][arShape2.QType()](arShape1, arShape2);
}

inline float CalculateDistance(const GenericShape &arShape1, const Shape &arShape2) {
    return CalculateDistance(arShape1.QShape(), arShape2);
}

inline float CalculateDistance(const GenericShape &arShape1, const GenericShape &arShape2) {
    return CalculateDistance(arShape1.QShape(), arShape2.QShape());
}

float CalculateDistance(const Line &arLine, const Sphere &arSphere);
float CalculateDistance(const LineSegment &arLineSegment, const Sphere &arSphere);
float CalculateDistance(const Sphere &arSphere, const Point &arPoint);
float CalculateDistance(const Sphere &arSphere1, const Sphere &arSphere2);
float CalculateDistance(const Capsule &arCapsule, const Point &arPoint);
float CalculateDistance(const Capsule &arCapsule, const Sphere &arSphere);
float CalculateDistance(const Capsule &arCapsule1, const Capsule &arCapsule2);
float CalculateDistance(const SweptShape<Capsule> &arSweptCapsule, const Capsule &arCapsule);
float CalculateDistance(const Cone &arCone, const Point &arPoint);
float CalculateDistance(const Cone &arCone, const Sphere &arSphere);
float CalculateDistance(const AABB &arAABB, const Point &arPoint);
float CalculateDistance(const AABB &arAABB, const Sphere &arSphere);
float CalculateDistance(const AABB &arAABB1, const AABB &arAABB2);
float CalculateDistance(const Box &arBox, const Point &arPoint);
float CalculateDistance(const Box &arBox, const Sphere &arSphere);
float CalculateDistance(const HalfSpace &arHalfSpace, const Point &arPoint);
float CalculateDistance(const HalfSpace &arHalfSpace, const Sphere &arSphere);

// The same with the shapes the other way round.
inline float CalculateDistance(const Point &arPoint, const Sphere &arSphere) { return CalculateDistance(arSphere, arPoint); }
inline float CalculateDistance(const Point &arPoint, const Capsule &arCapsule) { return CalculateDistance(arCapsule, arPoint); }
inline float CalculateDistance(const Sphere &arSphere, const Capsule &arCapsule) { return CalculateDistance(arCapsule, arSphere); }
inline float CalculateDistance(const Capsule &arCapsule, const SweptShape<Capsule> &arSweptCapsule) {
    return CalculateDistance(arSweptCapsule, arCapsule);
}

inline float CalculateDistance(const Point &arPoint, const Cone &arCone) { return CalculateDistance(arCone, arPoint); }
inline float CalculateDistance(const Sphere &arSphere, const Cone &arCone) { return CalculateDistance(arCone, arSphere); }
inline float CalculateDistance(const Point &arPoint, const AABB &arAABB) { return CalculateDistance(arAABB, arPoint); }
inline float CalculateDistance(const Sphere &arSphere, const AABB &arAABB) { return CalculateDistance(arAABB, arSphere); }
inline float CalculateDistance(const Point &arPoint, const Box &arBox) { return CalculateDistance(arBox, arPoint); }
inline float CalculateDistance(const Sphere &arSphere, const Box &arBox) { return CalculateDistance(arBox, arSphere); }
inline float CalculateDistance(const Point &arPoint, const HalfSpace &arHalfSpace) { return CalculateDistance(arHalfSpace, arPoint); }
inline float CalculateDistance(const Sphere &arSphere, const HalfSpace &arHalfSpace) { return CalculateDistance(arHalfSpace, arSphere); }

inline bool GetShapeLocation(const Shape &arShape, NiPoint3 &arLocation) {
    if (arShape.QValid())
        pShapeDataArray[arShape.QType()].pGetLocationFunction(arShape, arLocation);
    else
        arLocation = NiPoint3::ZERO;
    return arShape.QValid();
}

inline void SetShapeLocation(Shape &arShape, const NiPoint3 &arLocation) {
    if (arShape.QValid())
        pShapeDataArray[arShape.QType()].pSetLocationFunction(arShape, arLocation);
}

float CalculateDistanceSquared(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2);
float CalculateDistanceSquared(const Line &arLine, const NiPoint3 &arPoint);
float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
float CalculateDistanceSquared(const LineSegment &arSegment1, const LineSegment &arSegment2);
float CalculateDistanceSquared(const Parallelogram &arParallelogram, const LineSegment &arSegment);
float CalculateDistanceSquared(const Cone &arCone, const NiPoint3 &arPoint);
float CalculateDistanceSquared(const AABB &arAABB, const NiPoint3 &arPoint);
float CalculateDistanceSquared(const AABB &arAABB1, const AABB &arAABB2);
float CalculateDistanceSquared(const Box &arBox, const NiPoint3 &arPoint);
float CalculateDistanceSquared(const Triangle &arTriangle, const NiPoint3 &arPoint);
float CalculateXYDistanceSquared(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2);
float CalculateXYDistanceSquared(const Line &arLine, const NiPoint3 &arPoint);
float CalculateXYDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
float CalculateAverageDistance(const LineSegment &arSegment, const NiPoint3 &arPoint);

// The intersections are positions on the line: 0 is its start and 1 its end.
bool CalculateIntersection(const Line &arLine, const Plane &arPlane, float &arfIntersection);
bool CalculateIntersection(const LineSegment &arSegment, const Plane &arPlane, float &arfIntersection);
bool CalculateIntersection(const Line &arLine, const Sphere &arSphere, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const LineSegment &arSegment, const Sphere &arSphere, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const Line &arLine, const AABB &arAABB, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const LineSegment &arSegment, const AABB &arAABB, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const Line &arLine, const Box &arBox, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const LineSegment &arSegment, const Box &arBox, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const Line &arLine, const HalfSpace &arHalfSpace, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const LineSegment &arSegment, const HalfSpace &arHalfSpace, float &arfIntersection1, float &arfIntersection2);
bool CalculateIntersection(const SweptShape<Sphere> &arSweptSphere1, const SweptShape<Sphere> &arSweptSphere2, float &arfIntersection);
inline bool CalculateIntersection(const Line &arLine, const Shape &arShape, float &arfIntersection1, float &arfIntersection2) {
    return pShapeDataArray[arShape.QType()].pCalculateLineIntersectionFunction(arLine, arShape, arfIntersection1, arfIntersection2);
}

inline bool CalculateIntersection(const LineSegment &arSegment, const Shape &arShape, float &arfIntersection1, float &arfIntersection2) {
    return pShapeDataArray[arShape.QType()].pCalculateSegmentIntersectionFunction(arSegment, arShape, arfIntersection1, arfIntersection2);
}

bool Calculate2DIntersection(const Line &arLine, const Sphere &arSphere, float &arfIntersection1, float &arfIntersection2);
bool Calculate2DIntersection(const LineSegment &arSegment, const Sphere &arSphere, float &arfIntersection1, float &arfIntersection2);
bool Calculate2DIntersection(const LineSegment &arSegment1, const LineSegment &arSegment2, float &arfIntersection);

void CalculateClosestPoint(const LineSegment &arSegment, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint);
void CalculateClosestPoint(const Triangle &arTriangle, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint);
float CalculateClosestPosition2D(const LineSegment &arSegment, const NiPoint3 &arPoint);
void CalculateClosestPoint2D(const LineSegment &arSegment, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint);

template <class T>
SweptShape<T> CreateSweptShape(const T &arShape, const NiPoint3 &arTranslation) {
    return SweptShape<T>(arShape, arTranslation, false);
}

template <class T>
SweptShape<T> CreateMovingShape(const T &arShape, const NiPoint3 &arTranslation) {
    return SweptShape<T>(arShape, arTranslation, true);
}

template <class T>
GenericShape CreateGenericMovingShape(const T &arShape, const NiPoint3 &arTranslation) {
    return arTranslation.SqrLength() > 0.0001f ? GenericShape(SweptShape<T>(arShape, arTranslation, true)) : GenericShape(arShape);
}

void CreateCapsule(Actor *apActor, Capsule &arCapsule, float afRadiusOffset);
void CreateCapsule(Actor *apActor, const NiPoint3 &arLocation, Capsule &arCapsule, float afRadiusOffset);
void CreateMovingCapsule(Actor *apActor, const NiPoint3 &arVector, SweptShape<Capsule> &arMovingCapsule);
void CreateBoundingBox(const BSScrapArray<NiPoint3> &arLocationArray, Box &arBox);
void CreateBoundingBox(const BSScrapArray<NiPoint3> &arLocationArray, float afDirection, const NiPoint3 &arOffset, Box &arBox);

void Save(BGSSaveGameBuffer *apSaveGameBuffer, const Shape &arShape);
void Load(BGSLoadGameBuffer *apLoadGameBuffer, Shape &arShape);
void Save(BGSSaveGameBuffer *apSaveGameBuffer, const ShapeCollection &arShapeCollection);
void Load(BGSLoadGameBuffer *apLoadGameBuffer, ShapeCollection &arShapeCollection);

void UnitTest();

}  // namespace CombatMathUtilities
