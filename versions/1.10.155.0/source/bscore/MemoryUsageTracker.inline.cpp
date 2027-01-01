// The inline functions and templates of headers that the original's compiler wrote out for MemoryUsageTracker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<__int64 (*)(__int64, __int64), &BSMAX>;
#endif
