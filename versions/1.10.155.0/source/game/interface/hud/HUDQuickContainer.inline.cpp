// The inline functions and templates of headers that the original's compiler wrote out for HUDQuickContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
struct __declspec(dllexport) QuickContainerStateData;
class __declspec(dllexport) BSGFxObject;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<ButtonHintBar *>(ButtonHintBar *);
template unsigned int BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::Add<Scaleform::GFx::Value>(Scaleform::GFx::Value);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ControlsRemappedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ControlsRemappedEvent> *const &);
template void BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<QuickContainerStateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<QuickContainerStateEvent> *const &);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<ButtonHintBar *>(unsigned int, unsigned int, ButtonHintBar *);
template void BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::ConstructItems<Scaleform::GFx::Value>(unsigned int, unsigned int, Scaleform::GFx::Value);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<QuickContainerStateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &);
template unsigned int Find<BSTEventSink<ControlsRemappedEvent> *, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *> const &);
template unsigned int Find<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &);
template unsigned int Find<BSTEventSink<QuickContainerStateEvent> *, ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent> *, BSTEventSink<QuickContainerStateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<QuickContainerStateEvent> *>(BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuickContainerStateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent> *, BSTEventSink<QuickContainerStateEvent> *> const &);
template unsigned int Find<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator, BSTEventSink<QuickContainerStateEvent> *>(BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuickContainerStateEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSGFxObject::InvokeT<int>(char const *, int);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &);
template bool IsInArray<BSTEventSink<ControlsRemappedEvent> *, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *> const &);
template bool IsInArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &);
template bool IsInArray<BSTEventSink<QuickContainerStateEvent> *, ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent> *, BSTEventSink<QuickContainerStateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<QuickContainerStateEvent> *>(BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuickContainerStateEvent> *const &, ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent> *, BSTEventSink<QuickContainerStateEvent> *> const &);
template bool IsInArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator, BSTEventSink<QuickContainerStateEvent> *>(BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuickContainerStateEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ControlsRemappedEvent>>(BSTValueRequestEvent<ControlsRemappedEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<QuickContainerStateEvent>>(BSTValueRequestEvent<QuickContainerStateEvent> const &);
template void BSTGlobalEvent::RegisterSink<ControlsRemappedEvent>(BSTEventSink<ControlsRemappedEvent> *);
template void BSTGlobalEvent::RegisterSink<QuickContainerStateEvent>(BSTEventSink<QuickContainerStateEvent> *);
template void BSTGlobalEvent::UnregisterSink<ControlsRemappedEvent>(BSTEventSink<ControlsRemappedEvent> *);
template void BSTGlobalEvent::UnregisterSink<QuickContainerStateEvent>(BSTEventSink<QuickContainerStateEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<280> *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> **);
template BSTEventSink<ControlsRemappedEvent>::BSTEventSink();
template BSTEventSink<QuickContainerStateEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent>>::BSTEventSource();
template BSTEventSource<ControlsRemappedEvent>::BSTEventSource();
template BSTEventSource<QuickContainerStateEvent>::BSTEventSource();
template BSTOptional<QuickContainerStateData>::BSTOptional(BSTOptional<QuickContainerStateData> const &);
template BSTOptional<QuickContainerStateData>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BSGFxObject, 5>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<280>::BSTSmallArrayHeapAllocator();
template BSTValueEventSink<ControlsRemappedEvent>::BSTValueEventSink();
template BSTValueEventSink<QuickContainerStateEvent>::BSTValueEventSink();
template BSTValueRequestEvent<ControlsRemappedEvent>::BSTValueRequestEvent(BSTValueEventSink<ControlsRemappedEvent> &);
template BSTValueRequestEvent<QuickContainerStateEvent>::BSTValueRequestEvent(BSTValueEventSink<QuickContainerStateEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ControlsRemappedEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<QuickContainerStateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData const &);
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData const &);
template BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::~BSTArray();
template BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::~BSTArrayIterator();
template BSTEventSink<ControlsRemappedEvent>::~BSTEventSink();
template BSTEventSink<QuickContainerStateEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent>>::~BSTEventSource();
template BSTEventSource<ControlsRemappedEvent>::~BSTEventSource();
template BSTEventSource<QuickContainerStateEvent>::~BSTEventSource();
template BSTOptional<QuickContainerStateData>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<InventoryItemDisplayData, 5>::~BSTSmallArray();
template BSTValueEventSink<ControlsRemappedEvent>::~BSTValueEventSink();
template BSTValueEventSink<QuickContainerStateEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent>::~EventSource();
template BSTGlobalEvent::EventSource<QuickContainerStateEvent>::~EventSource();
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<QuickContainerStateData> & BSTOptional<QuickContainerStateData>::operator=(BSTOptional<QuickContainerStateData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ControlsRemappedEvent> *const & BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<QuickContainerStateEvent> *const & BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSGFxObject & BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::operator[](unsigned int);
template InventoryItemDisplayData const & BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *>::operator()(BSTEventSink<ControlsRemappedEvent> *const &, BSTEventSink<ControlsRemappedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent> *, BSTEventSink<QuickContainerStateEvent> *>::operator()(BSTEventSink<QuickContainerStateEvent> *const &, BSTEventSink<QuickContainerStateEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ControlsRemappedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<QuickContainerStateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<280>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::Clear(bool);
template void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::Clear(bool);
template void BSTOptional<QuickContainerStateData>::ClearValue();
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData BSTValueEventSink<ControlsRemappedEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData BSTValueEventSink<QuickContainerStateEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData BSTValueEventSink<QuickContainerStateEvent>::CopyEventData() const;
template void BSTOptional<QuickContainerStateData>::Create(QuickContainerStateData const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<280>::Deallocate();
template void BSTSmallArrayHeapAllocator<120>::Deallocate();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::Destroy(BSTGlobalEvent::EventSource<ControlsRemappedEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>::Destroy(BSTGlobalEvent::EventSource<QuickContainerStateEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<QuickContainerStateData>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::Notify(BSTValueRequestEvent<ControlsRemappedEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent>>::Notify(BSTValueRequestEvent<QuickContainerStateEvent> const &);
template void BSTOptional<QuickContainerStateData>::OnCreated();
template void BSTOptional<QuickContainerStateData>::OnDestructed();
template void BSTValueEventSink<ControlsRemappedEvent>::OnEventReceived(BSTOptional<bool> const &);
template void BSTValueEventSink<QuickContainerStateEvent>::OnEventReceived(BSTOptional<QuickContainerStateData> const &);
template BSEventNotifyControl BSTValueEventSink<ControlsRemappedEvent>::ProcessEvent(ControlsRemappedEvent const &, BSTEventSource<ControlsRemappedEvent> *);
template BSEventNotifyControl BSTValueEventSink<QuickContainerStateEvent>::ProcessEvent(QuickContainerStateEvent const &, BSTEventSource<QuickContainerStateEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ControlsRemappedEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<QuickContainerStateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template unsigned int BSTSmallArrayHeapAllocator<280>::QAllocSize() const;
template void * BSTOptional<QuickContainerStateData>::QBuffer();
template void const * BSTOptional<QuickContainerStateData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>::QBuffer();
template void * BSTSmallArrayHeapAllocator<280>::QBuffer();
template void * BSTSmallArrayHeapAllocator<120>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<120>::QBuffer() const;
template bool BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<QuickContainerStateData> const & BSTValueEvent<QuickContainerStateData>::QEventValue() const;
template bool BSTOptional<QuickContainerStateData>::QHasValue() const;
template bool BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<QuickContainerStateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<QuickContainerStateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<QuickContainerStateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>::QInstancePtr();
template QuickContainerStateData & BSTOptional<QuickContainerStateData>::QValue();
template QuickContainerStateData const & BSTOptional<QuickContainerStateData>::QValue() const;
template QuickContainerStateData const & BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<280>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ControlsRemappedEvent>::RegisterSink(BSTEventSink<ControlsRemappedEvent> *);
template void BSTEventSource<QuickContainerStateEvent>::RegisterSink(BSTEventSink<QuickContainerStateEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<QuickContainerStateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<QuickContainerStateData>::SetValue(QuickContainerStateData const &);
template void BSTEventSource<ControlsRemappedEvent>::UnregisterSink(BSTEventSink<ControlsRemappedEvent> *);
template void BSTEventSource<QuickContainerStateEvent>::UnregisterSink(BSTEventSink<QuickContainerStateEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template unsigned int BSTSmallArrayHeapAllocator<120>::QAllocSize() const;
#endif
