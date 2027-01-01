// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderClosePoint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingRequest;
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingStart;

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/builders/pathbuilderclosepoint.local.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add<BSPathingLocation, NiPoint3>(BSPathingLocation, NiPoint3);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation, NiPoint3>(unsigned int, unsigned int, BSPathingLocation, NiPoint3);
template AutoRegisterPathBuilderFactory<PathingRequestClosePoint, PathBuilderClosePointPath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestClosePoint, PathBuilderClosePointPath>::~AutoRegisterPathBuilderFactory();
template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::AddUninitialized();
template bool AutoRegisterPathBuilderFactory<PathingRequestClosePoint, PathBuilderClosePointPath>::BuildPath(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>) const;
