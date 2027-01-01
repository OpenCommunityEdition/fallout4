#include <intrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bsmain/bsnilinesconstructor.h"
#include "bsmain/bsnitrishapeconstructor.h"
#include "bsmain/bsshapeconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSGeometryConstructor::BSGeometryConstructor(NiNode *apParent) : TriShapeConstructor(apParent), LinesConstructor(apParent),
                                             spParentNode(apParent) {}

BSGeometryConstructor::~BSGeometryConstructor() {}

void BSGeometryConstructor::AddWireCapsule(float afRadius, float afHeight, const NiPoint3 &arCenter, const NiColorA &arColor,
    const NiMatrix3 &arOrientation) {
    BSCapsuleConstructor capsuleConstructor(afRadius, afHeight, 20);
    AddWireShape(capsuleConstructor, arCenter, arColor, arOrientation);
}

void BSGeometryConstructor::AddOrientedWireBox(const NiPoint3 &arLeftVertex, const NiPoint3 &arRightVertex, float afDepth,
    float afHeight, const NiColorA &arColor, const NiMatrix3 &arOrientation) {
    BSOrientedBoxConstructor orientedBoxConstructor(arLeftVertex, arRightVertex, afDepth, afHeight);
    AddWireShape(orientedBoxConstructor, NiPoint3::ZERO, arColor, arOrientation);
}

void BSGeometryConstructor::AddWireArrow(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afSize, const NiColorA &arColor,
    const NiMatrix3 &arOrientation) {
    BSArrowConstructor arrowConstructor(afSize, arEnd - arStart);
    AddWireShape(arrowConstructor, arStart, arColor, arOrientation);
}

void BSGeometryConstructor::AddLine(const NiPoint3 &arStart, const NiPoint3 &arEnd, const NiColorA &arColor) {
    NiPoint3 lineVertices[2];
    lineVertices[0] = arStart;
    lineVertices[1] = arEnd;
    TransformVertices(lineVertices, 2, NiPoint3::ZERO, NiMatrix3::IDENTITY);
    LinesConstructor.AddLine(lineVertices[0], lineVertices[1], arColor, arColor);
}

void BSGeometryConstructor::AddShape(BSShapeConstructor &arShapeConstructor, const NiPoint3 &arCenter, const NiColorA &arColor,
    const NiMatrix3 &arOrientation) {
    BSScrapArray<NiPoint3> vertexArray;
    BSScrapArray<NiColorA> colorArray;
    BSScrapArray<unsigned short> indicesArray;
    arShapeConstructor.CreateTriangleData(vertexArray, colorArray, indicesArray);
    if (vertexArray.QSize()) {
        TransformVertices(vertexArray, arCenter, arOrientation);
        unsigned int vertexCount = vertexArray.QSize();
        if (colorArray.QSize() != vertexCount) {
            colorArray.SetSize(vertexCount);
            for (unsigned int index = 0; index < vertexCount; ++index)
                colorArray[index] = arColor;
        }
        TriShapeConstructor.AddTriangles(vertexArray, colorArray, indicesArray);
    }
}

void BSGeometryConstructor::AddWireShape(BSShapeConstructor &arShapeConstructor, const NiPoint3 &arCenter, const NiColorA &arColor,
    const NiMatrix3 &arOrientation) {
    BSScrapArray<NiPoint3> vertexArray;
    BSScrapArray<NiColorA> colorArray;
    BSScrapArray<unsigned char> boolArray;
    arShapeConstructor.CreateWireData(vertexArray, colorArray, boolArray);
    if (vertexArray.QSize()) {
        TransformVertices(vertexArray, arCenter, arOrientation);
        unsigned int count = vertexArray.QSize();
        if (colorArray.QSize() != count) {
            colorArray.SetSize(count);
            for (unsigned int i = 0; i < count; ++i)
                colorArray[i] = arColor;
        }
        LinesConstructor.AddLines(vertexArray, colorArray, boolArray);
    }
}

void BSGeometryConstructor::AddTriangle(const NiPoint3 *apVerts, const NiColorA &arColor) {
    NiPoint3 triangle[3];
    triangle[0] = *apVerts;
    triangle[1] = apVerts[1];
    triangle[2] = apVerts[2];
    TransformVertices(triangle, 3, NiPoint3::ZERO, NiMatrix3::IDENTITY);
    TriShapeConstructor.AddTriangles(3, triangle, arColor);
}

void BSGeometryConstructor::AddWireTriangle(const NiPoint3 *apVerts, const NiColorA &arColor) {
    NiPoint3 vertexArray[4];
    NiColorA colorArray[4];
    unsigned int boolArray = 0x10101;
    vertexArray[0] = *apVerts;
    vertexArray[1] = apVerts[1];
    vertexArray[2] = apVerts[2];
    vertexArray[3] = *apVerts;
    colorArray[0] = arColor;
    colorArray[1] = arColor;
    colorArray[2] = arColor;
    colorArray[3] = arColor;
    TransformVertices(vertexArray, 4, NiPoint3::ZERO, NiMatrix3::IDENTITY);
    LinesConstructor.AddLines(4, vertexArray, colorArray, reinterpret_cast<const unsigned char *>(&boolArray));
}

void BSGeometryConstructor::Flush() {
    TriShapeConstructor.Flush();
    LinesConstructor.Flush();
}

bool BSGeometryConstructor::IsEmpty() const { return spParentNode->GetArrayCount() == 0; }

void BSGeometryConstructor::SetParentNode(NiNode *apParent) {
    TriShapeConstructor.SetParentNode(apParent);
    LinesConstructor.SetParentNode(apParent);
    spParentNode = apParent;
}

void BSGeometryConstructor::FillColorArray(NiColorA *apColorArray, unsigned int auiColorCount, const NiColorA &arColor) {
    for (unsigned int i = 0; i < auiColorCount; ++i)
        apColorArray[i] = arColor;
}

void BSGeometryConstructor::FillColorArray(BSScrapArray<NiColorA> &apColorArray, unsigned int auiColorCount, const NiColorA &arColor) {
    apColorArray.SetSize(auiColorCount);
    for (unsigned int i = 0; i < auiColorCount; ++i) {
        NiColorA *pColorA = &apColorArray[0];
        pColorA[i] = arColor;
    }
}
