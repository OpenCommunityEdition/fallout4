#pragma once
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatdefs.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class NiColorA;
class NiPoint3;
template <class T> class CombatFlagsT;
namespace CombatMathUtilities { class AABB; class Box; class Capsule; class Cone; class GenericShape; class HalfSpace; class Line; class LineSegment; class Point; class Shape; class ShapeCollection; class Sphere; template <class T> class SweptShape; }

namespace CombatMathUtilities {

enum AXIS {
    AXIS_X,
    AXIS_Y,
    AXIS_Z,
    AXIS_COUNT,
};

class LineSegment {
public:
    LineSegment(const NiPoint3 & arStart, const NiPoint3 & arVector, float afSquaredLength);
    LineSegment(const NiPoint3 & arStart, const NiPoint3 & arEnd);
    LineSegment();
    const NiPoint3 & QStart() const;
    const NiPoint3 & QVector() const;
    NiPoint3 QEnd() const;
    float QSquaredLength() const;
    NiPoint3 GetLocation(float afPosition) const;
    float GetPosition(const NiPoint3 & arLocation) const;
    void SetStart(const NiPoint3 & arStart);
protected:
    NiPoint3 Start;  // 0x0
    NiPoint3 Vector;  // 0xc
    float fSquaredLength;  // 0x18
};

class Line : public CombatMathUtilities::LineSegment {
public:
    Line(const CombatMathUtilities::LineSegment & arSegment);
    Line(const NiPoint3 & arStart, const NiPoint3 & arVector, float afSquaredLength);
    Line(const NiPoint3 & arStart, const NiPoint3 & arEnd);
    Line();
};

class Parallelogram {
public:
    Parallelogram(const CombatMathUtilities::LineSegment & arSegment, const NiPoint3 & arVector);
    Parallelogram();
    const CombatMathUtilities::LineSegment & QSegment() const;
    const NiPoint3 & QVector() const;
protected:
    CombatMathUtilities::LineSegment Segment;  // 0x0
    NiPoint3 Vector;  // 0x1c
};

class Plane {
public:
    Plane(const NiPoint3 & arPoint, float afAngle);
    Plane(const NiPoint3 & arPoint, const NiPoint3 & afAngle);
    Plane();
    const NiPoint3 & QNormal() const;
    float QPosition() const;
    bool CheckSide(const NiPoint3 & arPoint) const;
    void SetPosition(float afPosition);
protected:
    NiPoint3 Normal;  // 0x0
    float fPosition;  // 0xc
};

class Triangle {
public:
    Triangle(const NiPoint3 & arVertex1, const NiPoint3 & arVertex2, const NiPoint3 & arVertex3);
    const NiPoint3 & QVertex(unsigned int auiIndex) const;
protected:
    NiPoint3 VertexArray[3];  // 0x0
};

class Shape {
public:
    enum FLAGS {
        NEGATIVE = 1,
        MOVING,
    };
    Shape(unsigned int auiType);
    bool QFlag(char aFlags) const;
    CombatFlagsT<char> & QFlags();
    const CombatFlagsT<char> & QFlags() const;
    bool QFlags(char) const;
    void SetFlag(char aFlags, bool abValue);
    unsigned char QType() const;
    void SetType(unsigned int auiType);
    unsigned short QID() const;
    void SetID(unsigned short ausID);
    void SetInvalid();
    bool QValid() const;
protected:
    unsigned short usID;  // 0x0
    unsigned char ucType;  // 0x2
    CombatFlagsT<char> Flags;  // 0x3
};

template <class T>
class ShapeT : public CombatMathUtilities::Shape {
public:
    ShapeT();
    static unsigned int QShapeType();
    float * QShapeData() const;
    unsigned int QShapeDataSize() const;
protected:
    static unsigned int uiShapeType;
};

template <class T>
class SweptShape : public CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<T> > {
public:
    SweptShape(const T & arShape, const NiPoint3 & arTranslation, bool abMoving);
    SweptShape();
    const T & QShape() const;
    const NiPoint3 & QTranslation() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    T mShape;
    NiPoint3 Translation;
};

class Point : public CombatMathUtilities::ShapeT<CombatMathUtilities::Point> {
public:
    Point(const NiPoint3 & arPoint);
    Point();
    const NiPoint3 & QPoint() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    NiPoint3 m_Point;  // 0x4
};

class Sphere : public CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere> {
public:
    Sphere(const NiPoint3 & arCenter, float afRadius);
    Sphere();
    const NiPoint3 & QCenter() const;
    float QRadius() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    NiPoint3 Center;  // 0x4
    float fRadius;  // 0x10
};

class Capsule : public CombatMathUtilities::ShapeT<CombatMathUtilities::Capsule> {
public:
    Capsule(const CombatMathUtilities::LineSegment & arSphere, float arVector);
    Capsule(const CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> &);
    Capsule(const CombatMathUtilities::Sphere & arSphere, const NiPoint3 & arVector);
    Capsule(const NiPoint3 & arStart, const NiPoint3 & arEnd, float afRadius);
    Capsule();
    const CombatMathUtilities::LineSegment & QSegment() const;
    const NiPoint3 & QBase() const;
    const NiPoint3 & QVector() const;
    float QRadius() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    CombatMathUtilities::LineSegment Segment;  // 0x4
    float fRadius;  // 0x20
};

class Cone : public CombatMathUtilities::ShapeT<CombatMathUtilities::Cone> {
public:
    Cone(const NiPoint3 & arStart, const NiPoint3 & arEnd, float afRadius1, float afRadius2);
    Cone(const NiPoint3 &, const NiPoint3 &, float);
    Cone();
    const CombatMathUtilities::LineSegment & QSegment() const;
    const NiPoint3 & QBase() const;
    float QRadius1() const;
    float QRadius2() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    CombatMathUtilities::LineSegment Segment;  // 0x4
    float fRadius1;  // 0x20
    float fRadius2;  // 0x24
};

class Cylinder : public CombatMathUtilities::Cone {
public:
    Cylinder(const NiPoint3 & arStart, const NiPoint3 & arEnd, float afRadius);
    Cylinder();
};

class AABB : public CombatMathUtilities::ShapeT<CombatMathUtilities::AABB> {
public:
    AABB(const NiPoint3 & arMin, const NiPoint3 & arMax);
    AABB();
    const NiPoint3 & QMin() const;
    const NiPoint3 & QMax() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    NiPoint3 Min;  // 0x4
    NiPoint3 Max;  // 0x10
};

class Box : public CombatMathUtilities::ShapeT<CombatMathUtilities::Box> {
public:
    Box(const NiPoint3 & arPoint, const NiPoint3 & arMinOffset, float arMaxOffset, float afRotation);
    Box(const NiPoint3 & arPoint, const NiPoint3 & arMinOffset, const NiPoint3 & arMaxOffset, float afRotation);
    Box(const NiPoint3 & arCenter, const NiPoint3 & arHalfExtents, const NiMatrix3 & arOrientation);
    Box(const CombatMathUtilities::AABB & arAABB, const NiMatrix3 & arOrientation);
    Box();
    const NiPoint3 & QCenter() const;
    const NiMatrix3 & QOrientation() const;
    const NiPoint3 & QHalfExtents() const;
    void SetHalfExtents(const NiPoint3 & arHalfExtents);
    void AddPoint(const NiPoint3 & arPoint, float afOffset);
    NiPoint3 TransformPoint(const NiPoint3 & arPoint) const;
    NiPoint3 TransformVector(const NiPoint3 & arVector) const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    NiMatrix3 Orientation;  // 0x10
    NiPoint3 Center;  // 0x40
    NiPoint3 HalfExtents;  // 0x4c
};

class HalfSpace : public CombatMathUtilities::ShapeT<CombatMathUtilities::HalfSpace> {
public:
    HalfSpace(const NiPoint3 & arPoint, float afAngle);
    HalfSpace(const NiPoint3 & arPoint, const NiPoint3 & afAngle);
    HalfSpace();
    const NiPoint3 & QNormal() const;
    float QPosition() const;
    const NiPoint3 QPoint() const;
    void GetLocation(NiPoint3 & arLocation) const;
    void SetLocation(const NiPoint3 & arLocation);
protected:
    CombatMathUtilities::Plane m_Plane;  // 0x4
    NiPoint3 Point;  // 0x14
};

class GenericShape {
public:
    GenericShape();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    CombatMathUtilities::Shape & GetShape();
    const CombatMathUtilities::Shape & QShape() const;
    bool QInitialized() const;
    unsigned char QType() const;
    bool QFlag(CombatFlagsT<char> aFlag) const;
    static const unsigned int uiMaxShapeSize;
protected:
    unsigned char pBuffer[160];  // 0x0
};

class ShapeCollection {
public:
    const CombatMathUtilities::GenericShape & QShape(unsigned int auiIndex) const;
    unsigned int QShapeCount() const;
    unsigned int GetShapeIndex(unsigned short ausID) const;
    void Clear();
    void CopyTo(CombatMathUtilities::ShapeCollection & arShapeCollection) const;
    void AppendTo(CombatMathUtilities::ShapeCollection & arShapeCollection) const;
    void RemoveShapes(unsigned short ausShapeID);
    bool CheckIntersection(const CombatMathUtilities::Shape & arShape) const;
    bool CheckIntersectionAny(const CombatMathUtilities::Shape & arShape) const;
protected:
    BSTSmallArray<CombatMathUtilities::GenericShape, 2> ShapeArray;  // 0x0
};

struct ShapeData {
    unsigned int uiShapeTypeID;  // 0x0
    void (*pGetLocationFunction)(const CombatMathUtilities::Shape &, NiPoint3 &);  // 0x8
    void (*pSetLocationFunction)(CombatMathUtilities::Shape &, const NiPoint3 &);  // 0x10
    bool (*pCalculateLineIntersectionFunction)(const CombatMathUtilities::Line &, const CombatMathUtilities::Shape &, float &, float &);  // 0x18
    bool (*pCalculateSegmentIntersectionFunction)(const CombatMathUtilities::LineSegment &, const CombatMathUtilities::Shape &, float &, float &);  // 0x20
    void (*pSaveFunction)(BGSSaveGameBuffer *, const CombatMathUtilities::Shape &);  // 0x28
    void (*pLoadFunction)(BGSLoadGameBuffer *, CombatMathUtilities::Shape &);  // 0x30
    void (*pCreateDebugGeometryFunction)(BSGeometryConstructor &, const CombatMathUtilities::Shape &, const NiColorA &, bool);  // 0x38
};

}  // namespace CombatMathUtilities
