// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshCoverEdge.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSNavmeshCoverEdge;

#include "bscore/bscoremath.h"
#include "bspathfinding/bsnavmeshcoveredge.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<unsigned int (*)(unsigned int, unsigned char), &BSMIN>;
