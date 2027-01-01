// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshEdgeHandle;
struct __declspec(dllexport) BSNavmeshEdgeLocation;
struct __declspec(dllexport) BSNavmeshTriHandle;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementmessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<NiPoint3, BSNavmeshInfo const *>(NiPoint3, BSNavmeshInfo const *);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<NiPoint3, BSNavmeshInfo const *>(unsigned int, unsigned int, NiPoint3, BSNavmeshInfo const *);
template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
