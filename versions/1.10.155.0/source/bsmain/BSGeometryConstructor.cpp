#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsgeometryconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"

BSGeometryConstructor::BSGeometryConstructor(NiNode *apParent) : TriShapeConstructor(apParent), LinesConstructor(apParent),
                                             spParentNode(apParent) {}

BSGeometryConstructor::~BSGeometryConstructor() {}

void BSGeometryConstructor::Flush() {
    TriShapeConstructor.Flush();
    LinesConstructor.Flush();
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
