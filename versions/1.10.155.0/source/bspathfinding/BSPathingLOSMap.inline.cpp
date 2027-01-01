// The inline functions and templates of headers that the original's compiler wrote out for BSPathingLOSMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<char (*)(char, char), &BSMAX>;
template struct Emit<char (*)(char, char), &BSMIN>;
