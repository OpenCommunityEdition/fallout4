#pragma once
#include "bscore/bscoretypes.h"

class BSNavmeshReferenceObstacleArray;
class IDebugText;
class ObstacleTaskData;
template <class T> class NiPointer;

namespace `anonymous-namespace' {

struct ClearObstaclesFtor {
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<BSNavmeshReferenceObstacleArray> &);
};

struct DebugTextPrinterFunctor {
    DebugTextPrinterFunctor(IDebugText *);
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<BSNavmeshReferenceObstacleArray>);
    BSContainer::ForEachResult operator()(unsigned int, ObstacleTaskData *);
    IDebugText * pText;  // 0x0
};

}  // namespace `anonymous-namespace'
