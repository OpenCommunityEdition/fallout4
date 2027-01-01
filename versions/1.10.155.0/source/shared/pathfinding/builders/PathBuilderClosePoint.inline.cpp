// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderClosePoint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingStart;

#include "bscore/bstarray.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingstart.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add<BSPathingLocation, NiPoint3>(BSPathingLocation, NiPoint3);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation, NiPoint3>(unsigned int, unsigned int, BSPathingLocation, NiPoint3);
template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::AddUninitialized();
