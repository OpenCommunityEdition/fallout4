// The inline functions and templates of headers that the original's compiler wrote out for RobotHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace RobotMemoryPath { class __declspec(dllexport) WaitForMainMenu; }
namespace BSPerfBudget { class __declspec(dllexport) FrameCaptured; }
namespace TACEvents { class __declspec(dllexport) TACEvent; }
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/misc/robothelper.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSPathEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSPathEvent> *const &);
template unsigned int Find<BSTEventSink<BSPathEvent> *, ArrayEqualFunctor<BSTEventSink<BSPathEvent> *, BSTEventSink<BSPathEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSPathEvent> *>(BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPathEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSPathEvent> *, BSTEventSink<BSPathEvent> *> const &);
template unsigned int Find<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSPathEvent> *>(BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPathEvent> *const &);
template bool IsInArray<BSTEventSink<BSPathEvent> *, ArrayEqualFunctor<BSTEventSink<BSPathEvent> *, BSTEventSink<BSPathEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSPathEvent> *>(BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPathEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSPathEvent> *, BSTEventSink<BSPathEvent> *> const &);
template bool IsInArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSPathEvent> *>(BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPathEvent> *const &);
template BSTSingletonImplicit<FrameDataCapture>::BSTSingletonImplicit();
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTEventSink<BSPathEvent>::~BSTEventSink();
template BSTEventSink<TACEvents::TACEvent>::~BSTEventSink();
template BSTSingletonImplicit<FrameDataCapture>::~BSTSingletonImplicit();
template BSTEventSink<BSPathEvent> *const & BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BSPathEvent> *, BSTEventSink<BSPathEvent> *>::operator()(BSTEventSink<BSPathEvent> *const &, BSTEventSink<BSPathEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSPathEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSPathEventManager & BSTSingletonSDM<BSPathEventManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSPathEventManager & BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager, BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>::QInstance();
template void BSTEventSource<BSPathEvent>::RegisterSink(BSTEventSink<BSPathEvent> *);
template void BSTArray<BSTEventSink<BSPathEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSPathEvent>::UnregisterSink(BSTEventSink<BSPathEvent> *);
#endif
