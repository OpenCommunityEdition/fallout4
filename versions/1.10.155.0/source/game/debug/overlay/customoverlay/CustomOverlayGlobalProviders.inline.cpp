// The inline functions and templates of headers that the original's compiler wrote out for CustomOverlayGlobalProviders.cpp, because its code used them.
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
template double BSAbs<double>(double);
template struct Emit<double (*)(double), &abs>;
#endif
