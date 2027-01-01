// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshSearchFilters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const NiPointer<BSPathingAvoidNodeArray> & (BSPathingRequest::*)() const, &BSPathingRequest::GetAvoidNodeArray>;
