#pragma once
#include "bsmain/bsnilinesconstructor.h"
#include "bsmain/bsnitrishapeconstructor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSShapeConstructor;
class NiColorA;
class NiMatrix3;
class NiNode;
class NiPoint3;
template <class T> class BSScrapArray;

class BSGeometryConstructor {
public:
    typedef BSScrapArray<NiPoint3> VertexArray;
    typedef BSScrapArray<NiColorA> ColorArray;
    typedef BSScrapArray<unsigned short> IndicesArray;
    typedef BSScrapArray<unsigned char> BoolArray;
    BSGeometryConstructor(NiNode * apParent);
    ~BSGeometryConstructor();
    void AddSphere(float afRadius, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation, const unsigned int auiIterations);
    void AddWireSphere(float afRadius, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation, const unsigned int auiIterations);
    void AddCylinder(float afRadius, float afHeight, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddTube(float afRadius, float afHeight, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddCone(float afRadius1, float afRadius2, const NiPoint3 & arPoint1, const NiPoint3 & arPoint2, const NiColorA & arColor);
    void AddCone(float afTopRadius, float afBottomRadius, float afHeight, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddWireCone(float afRadius1, float afRadius2, const NiPoint3 & arPoint1, const NiPoint3 & arPoint2, const NiColorA & arColor);
    void AddRoundedCone(float afAngle, float afHeight, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddCapsule(float afRadius, const NiPoint3 & arPoint1, const NiPoint3 & arPoint2, const NiColorA & arColor);
    void AddCapsule(float afRadius, float afHeight, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddWireCapsule(float afRadius, const NiPoint3 & arPoint1, const NiPoint3 & arPoint2, const NiColorA & arColor);
    void AddWireCapsule(float afRadius, float afHeight, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddBox(const NiPoint3 & arExtents, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddWireBox(const NiPoint3 & arExtents, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddOrientedBox(const NiPoint3 & arLeftVertex, const NiPoint3 & arRightVertex, float afDepth, float afHeight, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddOrientedWireBox(const NiPoint3 & arLeftVertex, const NiPoint3 & arRightVertex, float afDepth, float afHeight, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddArrow(float arStart, const NiPoint3 & arEnd, const NiPoint3 & afSize, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddArrow(const NiPoint3 & arStart, const NiPoint3 & arEnd, float afSize, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddWireArrow(float arStart, const NiPoint3 & arEnd, const NiPoint3 & afSize, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddWireArrow(const NiPoint3 & arStart, const NiPoint3 & arEnd, float afSize, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddCircle(float afRadius, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddRing(float afInnerRadius, float afOuterRadius, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddQuad(const NiPoint3 * apVerts, const NiColorA & arColor);
    void AddQuad(float afLength, float afWidth, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddDisk(float afRadius, float afStartAngle, float afEndAngle, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddDisk(float afRadius, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddShape(BSShapeConstructor & arShapeConstructor, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddWireShape(BSShapeConstructor & arShapeConstructor, const NiPoint3 & arCenter, const NiColorA & arColor, const NiMatrix3 & arOrientation);
    void AddTriangle(const NiPoint3 * apVerts, const NiColorA & arColor);
    void AddWireTriangle(const NiPoint3 * apVerts, const NiColorA & arColor);
    void AddWireQuad(const NiPoint3 * apVerts, const NiColorA & arColor);
    void AddLine(const NiPoint3 & arStart, const NiPoint3 & arEnd, const NiColorA & arStartColor, const NiColorA & arEndColor);
    void AddLine(const NiPoint3 & arStart, const NiPoint3 & arEnd, const NiColorA & arColor);
    void AddAxisArrows(const NiPoint3 & arStart, float afScale);
    void Flush();
    NiNode * QParentNode();
    bool IsEmpty() const;
    void SetParentNode(NiNode * apParent);
protected:
    void CreateSphereData(float, NiPoint3 *, unsigned short *);
    void CreateBoxData(const NiPoint3 &, NiPoint3 *, unsigned short *);
    void CreateWireBoxData(const NiPoint3 &, NiPoint3 *, unsigned char *);
    void TransformVertices(BSScrapArray<NiPoint3> & arVertexArray, const NiPoint3 & arCenter, const NiMatrix3 & arOrientation);
    void TransformVertices(NiPoint3 * apVertexArray, unsigned int auiVertexCount, const NiPoint3 & arCenter, const NiMatrix3 & arOrientation);
    void FillColorArray(BSScrapArray<NiColorA> & apColorArray, unsigned int auiColorCount, const NiColorA & arColor);
    void FillColorArray(NiColorA * apColorArray, unsigned int auiColorCount, const NiColorA & arColor);
    BSNiTriShapeConstructor TriShapeConstructor;  // 0x0
    BSNiLinesConstructor LinesConstructor;  // 0x28
    NiPointer<NiNode> spParentNode;  // 0x50
};
