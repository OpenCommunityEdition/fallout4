#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiColorA;
class NiPoint3;
template <class T> class BSScrapArray;

class BSNiLinesConstructor {
public:
    typedef BSScrapArray<NiPoint3> VertexArray;
    typedef BSScrapArray<NiColorA> ColorArray;
    typedef BSScrapArray<unsigned char> BoolArray;
    BSNiLinesConstructor(NiNode *apParent);
    ~BSNiLinesConstructor();
    void AddLine(const NiPoint3 &arStart, const NiPoint3 &arEnd, const NiColorA &arStartColor, const NiColorA &arEndColor);
    void AddLine(const NiPoint3 &arStart, const NiPoint3 &arEnd, const NiColorA &arColor);
    void AddLines(const BSScrapArray<NiPoint3> &arVertexArray, const BSScrapArray<NiColorA> &arColorArray, const BSScrapArray<unsigned char> &arBoolArray);
    void AddLines(const unsigned int auiVertexCount, const NiPoint3 *apVertexArray, const NiColorA *apColorArray, const unsigned char *apBoolArray);
    void Flush();
    NiNode *QParentNode();
    void SetParentNode(NiNode *apParent) { spParentNode = apParent; }
protected:
    unsigned int uiVertexCount;
    NiPoint3 *pVertexArray;
    NiColorA *pColorArray;
    unsigned char *pBoolArray;
    NiPointer<NiNode> spParentNode;
};
