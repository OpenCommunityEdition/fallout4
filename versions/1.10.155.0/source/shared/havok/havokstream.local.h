#pragma once
#include "bscore/bscoretypes.h"

class TESForm;

namespace HavokSystem {

namespace `anonymous-namespace' {

struct ApplyEditorDataFunctor {
    ApplyEditorDataFunctor();
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned __int64 ulTriggerLayer;  // 0x0
    unsigned __int64 ulSensorLayer;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace HavokSystem
