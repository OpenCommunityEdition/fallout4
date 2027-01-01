#pragma once
#include "bscore/memorydefs.h"

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char * apFile, int aiLine);
    ~AutoMemContext();
    void Enter(MEM_CONTEXT memContext, bool overridable, const char * apFile, int aiLine);
    void Leave();
    MEM_CONTEXT iOldMemContext;  // 0x0
};
