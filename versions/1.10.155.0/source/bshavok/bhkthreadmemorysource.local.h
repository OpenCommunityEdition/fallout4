#pragma once
#include "bscore/memorydefs.h"

namespace {

struct BlockInfo {
    BlockInfo(unsigned int, MEM_CONTEXT, bool);
    BlockInfo();
    unsigned int StackTrace;
    MEM_CONTEXT eContext;
    bool Allocated;
};

}  // namespace
