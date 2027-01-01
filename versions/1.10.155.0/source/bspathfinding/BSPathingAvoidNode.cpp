#include "bscore/bstarray.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

float BSPathingAvoidNodeArray::GetCostForPoint(const NiPoint3 &arPoint) const {
    float fcost = 0.0f;
    unsigned int isize = QSize();
    if (!isize)
        return fcost;
    BSPathingAvoidNode *pNodes = static_cast<BSPathingAvoidNode *>(pBuffer);
    for (unsigned int i = 0; i < isize; ++i)
        fcost += pNodes[i].GetCostForPoint(arPoint);
    return fcost;
}
