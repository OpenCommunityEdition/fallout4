// The inline functions and templates of headers that the original's compiler wrote out for NiStandardAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/newoverloads.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void * (*)(void *, unsigned int, unsigned __int64), &ourMemalignRealloc>;
