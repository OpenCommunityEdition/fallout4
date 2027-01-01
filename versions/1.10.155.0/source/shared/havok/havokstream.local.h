#pragma once
#include "bscore/bscoretypes.h"

class TESForm;

namespace HavokSystem {

namespace {

struct ApplyEditorDataFunctor {
    ApplyEditorDataFunctor();
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned __int64 ulTriggerLayer;
    unsigned __int64 ulSensorLayer;
};

}  // namespace

}  // namespace HavokSystem
