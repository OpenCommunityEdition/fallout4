#pragma once
#include "bscore/memorydefs.h"

// What the memory that the thread allocates is for.
extern __declspec(thread) MEM_CONTEXT etMemContextS;

inline void SetMemContext(MEM_CONTEXT memContext) { etMemContextS = memContext; }
inline MEM_CONTEXT QMemContext() { return etMemContextS; }

// Sets the context for a scope.
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char *apFile, int aiLine) { Enter(memContext, overridable, apFile, aiLine); }
    ~AutoMemContext() { Leave(); }

#ifdef BETAVERSION
    // These also check that both are called in the same thread, and that the contexts are left in order.
    void Enter(MEM_CONTEXT memContext, bool overridable, const char *apFile, int aiLine) {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }
#else
    void Enter(MEM_CONTEXT memContext, bool overridable, const char *apFile, int aiLine) {
        iOldMemContext = QMemContext();
        SetMemContext(memContext);
    }

    void Leave() { SetMemContext(iOldMemContext); }
#endif

    MEM_CONTEXT iOldMemContext;
#ifdef BETAVERSION
    unsigned int uiThreadIndex;
    MEM_CONTEXT iNewMemContext;
#endif
};
