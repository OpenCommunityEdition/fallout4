// The inline functions and templates of headers that the original's compiler wrote out for BSPathingDebugManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSPathConstructor;
struct __declspec(dllexport) IMovementControllerFunctor;
#endif

#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/bspathingdebugmanager.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

#ifdef BETAVERSION
template unsigned int Find<NiPointer<NiNode>, ArrayEqualFunctor<NiPointer<NiNode>, NiPointer<NiNode>>, BSTArrayHeapAllocator, NiPointer<NiNode>>(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> const &, NiPointer<NiNode> const &, unsigned int, ArrayEqualFunctor<NiPointer<NiNode>, NiPointer<NiNode>> const &);
template unsigned int Find<NiPointer<NiNode>, BSTArrayHeapAllocator, NiPointer<NiNode>>(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> const &, NiPointer<NiNode> const &);
template BSScrapArray<BSPathingLocation>::BSScrapArray();
template BSTArray<BSPathingLocation, BSScrapArrayAllocator>::BSTArray();
template BSTSingletonSDM<BSPathingDebugManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSPathingDebugManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<NiNode> & BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<NiPointer<NiNode>, NiPointer<NiNode>>::operator()(NiPointer<NiNode> const &, NiPointer<NiNode> const &) const;
template bool BSTSingletonExplicit<IMovementFormIDManager>::QInitialized();
template IMovementFormIDManager & BSTSingletonExplicit<IMovementFormIDManager>::QInstance();
template bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
#endif
