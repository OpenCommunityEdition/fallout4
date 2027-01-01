#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/vats.h"

class IDebugText;

namespace {

struct DebugCommands {
    DebugCommands(IDebugText *apDebugText);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<VATSCommand> &) const;
    IDebugText *pDebugText;
};

}  // namespace
