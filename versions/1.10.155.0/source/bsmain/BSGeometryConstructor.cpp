#include "bsmain/bsgeometryconstructor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

void BSGeometryConstructor::Flush() {
    TriShapeConstructor.Flush();
    LinesConstructor.Flush();
}

void BSGeometryConstructor::FillColorArray(NiColorA *apColorArray, unsigned int auiColorCount, const NiColorA &arColor) {
    for (unsigned int i = 0; i < auiColorCount; ++i)
        apColorArray[i] = arColor;
}
