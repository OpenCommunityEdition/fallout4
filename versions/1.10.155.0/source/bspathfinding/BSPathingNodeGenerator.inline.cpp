// The inline functions and templates of headers that the original's compiler wrote out for BSPathingNodeGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) ISmoothingRayValidator;
class __declspec(dllexport) BSPathingNode;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/bspathingnodegenerator.local.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<BSPathingNode, BSScrapArrayAllocator>::Add<BSPathingLocation, NiPoint3>(BSPathingLocation, NiPoint3);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeLocation const &>(unsigned int, unsigned int, BSFastNavmeshEdgeLocation const &);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::ConstructItems<BSPathingLocation, NiPoint3>(unsigned int, unsigned int, BSPathingLocation, NiPoint3);
template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add(BSFastNavmeshEdgeLocation const &);
template bool BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Insert(unsigned int, BSFastNavmeshEdgeLocation const &);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::RemoveLast();
