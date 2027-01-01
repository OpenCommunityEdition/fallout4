// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshSearchFilters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) INavmeshSearchFilterSet;
struct __declspec(dllexport) NavmeshSearchAvoidNodeFilter;
struct __declspec(dllexport) NavmeshSearchBadNodeFilter;
struct __declspec(dllexport) NavmeshSearchDistFromCenterFilter;
struct __declspec(dllexport) NavmeshSearchEdgeLengthFilter;
class __declspec(dllexport) BSPathingRequest;
struct __declspec(dllexport) BSPathingSearchAreaRestrictions;

#include "bspathfinding/bsnavmeshsearchfilters.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearcharearestrictions.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const NiPointer<BSPathingAvoidNodeArray> & (BSPathingRequest::*)() const, &BSPathingRequest::GetAvoidNodeArray>;
