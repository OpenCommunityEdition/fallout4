// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshEdgeHandle;
struct __declspec(dllexport) BSNavmeshEdgeLocation;
struct __declspec(dllexport) BSNavmeshTriHandle;
class __declspec(dllexport) BSPathingNode;

#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/pathfinding/builders/pathbuilderflee.local.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<NiPoint3, BSNavmeshInfo const *>(NiPoint3, BSNavmeshInfo const *);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<NiPoint3, BSNavmeshInfo const *>(unsigned int, unsigned int, NiPoint3, BSNavmeshInfo const *);
template AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>::~AutoRegisterPathBuilderFactory();
template PathingRequestFlee & BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template struct Emit<float (*)(), &RandomFloatNegPiToPi>;

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
