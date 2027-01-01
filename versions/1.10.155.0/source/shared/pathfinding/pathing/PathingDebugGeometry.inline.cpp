// The inline functions and templates of headers that the original's compiler wrote out for PathingDebugGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
struct __declspec(dllexport) AngleSinCos;
struct __declspec(dllexport) AngleSinCosArc;
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) BSVirtualPathingNode;
class __declspec(dllexport) BSPathingAvoidNode;
class __declspec(dllexport) BSPathingRequest;
#endif

#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#endif

#ifdef BETAVERSION
template BSNavmeshSearchDebugData & BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathSmootherPOVDebugArcTest & BSTArray<BSPathSmootherPOVDebugArcTest, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathSmootherPOVDebugPOV & BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathSmootherPOVDebugRayTest & BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSVirtualPathingNode & BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::operator[](unsigned int);
#endif
