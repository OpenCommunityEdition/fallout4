#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiColorA;
class NiNode;
class NiPoint3;
template <class T> class BSScrapArray;

class BSNiTriShapeConstructor {
public:
    typedef BSScrapArray<NiPoint3> VertexArray;
    typedef BSScrapArray<NiColorA> ColorArray;
    typedef BSScrapArray<unsigned short> IndicesArray;
    BSNiTriShapeConstructor(NiNode * apParent);
    ~BSNiTriShapeConstructor();
    void AddTriangles(const BSScrapArray<NiPoint3> & auiVertexCount, const BSScrapArray<NiColorA> & apVertexArray, const BSScrapArray<unsigned short> & arColor);
    void AddTriangles(unsigned int auiVertexCount, unsigned int auiIndicesCount, const NiPoint3 * apVertexArray, const NiColorA * apColorArray, const unsigned short * apIndicesArray);
    void AddTriangles(unsigned int auiVertexCount, const NiPoint3 * apVertexArray, const NiColorA & arColor);
    void Flush();
    NiNode * QParentNode();
    void SetParentNode(NiNode * apParent);
protected:
    NiPointer<NiNode> spParentNode;  // 0x0
    NiPoint3 * pVertexArray;  // 0x8
    NiColorA * pColorArray;  // 0x10
    unsigned short * pIndicesArray;  // 0x18
    unsigned int uiVertexCount;  // 0x20
    unsigned int uiIndicesCount;  // 0x24
};
