#include <string.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/newoverloads.h"
#include "bsmain/bsnilinesconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void BSNiLinesConstructor::AddLine(const NiPoint3 &arStart, const NiPoint3 &arEnd, const NiColorA &arStartColor,
    const NiColorA &arEndColor) {
    if (uiVertexCount + 2 > 65535)
        Flush();
    NiPoint3 *vertexArray = pVertexArray;
    unsigned int vertexCount = uiVertexCount;
    vertexArray[vertexCount] = arStart;
    NiPoint3 *endVertexArray = pVertexArray;
    unsigned int endVertexIndex = uiVertexCount + 1;
    endVertexArray[endVertexIndex] = arEnd;
    __int64 colorIndex = uiVertexCount;
    NiColorA *colorArray = pColorArray;
    colorArray[colorIndex] = arStartColor;
    pColorArray[uiVertexCount + 1] = arEndColor;
    pBoolArray[uiVertexCount] = 1;
    pBoolArray[uiVertexCount + 1] = 0;
    uiVertexCount += 2;
}

void BSNiLinesConstructor::AddLines(unsigned int auiVertexCount, const NiPoint3 *apVertexArray, const NiColorA *apColorArray,
    const unsigned char *apBoolArray) {
    if (uiVertexCount + auiVertexCount > 65535)
        Flush();
    ourMemcpy(&pVertexArray[uiVertexCount], apVertexArray, static_cast<unsigned __int64>(auiVertexCount) * 12);
    ourMemcpy(&pColorArray[uiVertexCount], apColorArray, static_cast<unsigned __int64>(auiVertexCount) * 16);
    ourMemcpy(&pBoolArray[uiVertexCount], apBoolArray, static_cast<unsigned __int64>(auiVertexCount) * 1);
    uiVertexCount += auiVertexCount;
}

void BSNiLinesConstructor::AddLines(const BSScrapArray<NiPoint3> &arVertexArray, const BSScrapArray<NiColorA> &arColorArray,
    const BSScrapArray<unsigned char> &arBoolArray) {
    unsigned int i = uiVertexCount + arVertexArray.QSize();
    if (i > 65535)
        Flush();
    unsigned int index = 0;
    while (index < arVertexArray.QSize()) {
        pVertexArray[uiVertexCount] = arVertexArray[index];
        NiColorA *dstColor = pColorArray;
        unsigned __int64 colorIndex = index;
        unsigned __int64 dstColorIndex = uiVertexCount;
        dstColor[dstColorIndex] = arColorArray[colorIndex];
        unsigned char flag = arBoolArray[index];
        pBoolArray[uiVertexCount] = flag;
        ++index;
        ++uiVertexCount;
    }
}
