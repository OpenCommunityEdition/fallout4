// The inline functions and templates of headers that the original's compiler wrote out for CameraCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsspring.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSSpring::SpringState<NiPoint2>::SpringState();
template struct Emit<void (BSSpring::SpringState<NiPoint2>::*)(), &BSSpring::SpringState<NiPoint2>::Reset>;
