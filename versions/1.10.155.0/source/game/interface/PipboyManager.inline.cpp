// The inline functions and templates of headers that the original's compiler wrote out for PipboyManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IsPipboyActiveEvent;
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) MagicTarget;
class __declspec(dllexport) ImageSpaceEffectFullScreenBlur;
class __declspec(dllexport) ImageSpaceEffectGetHit;
class __declspec(dllexport) ImageSpaceEffectRadialBlur;
class __declspec(dllexport) OldScreenEffectControl;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/imagespaceeffectblur.h"
#include "bsshader/imagespaceeffectgethit.h"
#include "bsshader/imagespaceeffectradialblur.h"
#include "game/ai/aiprocess.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/hudmenu.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboymanager.local.h"
#include "game/magic/magictarget.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/oldscreeneffectcontrol.h"

template void BSTGlobalEvent::Notify<IsPipboyActiveEvent>(IsPipboyActiveEvent const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<IsPipboyActiveEvent>>(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<IsPipboyActiveEvent>>(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> *);
template BSTArrayConstIterator<BSTEventSink<IsPipboyActiveEvent> *>::BSTArrayConstIterator(BSTEventSink<IsPipboyActiveEvent> *const *);
template BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *>::BSTArrayIterator(BSTEventSink<IsPipboyActiveEvent> **);
template BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>::BSTEventSink();
template BSTPoint2<float, BSTPointDefaultOps<float>>::BSTPoint2(float, float);
template BSTPoint2<float, BSTPointDefaultOps<float>>::BSTPoint2();
template BSTPoint2Base<float>::BSTPoint2Base(float, float);
template BSTPoint2Base<float>::BSTPoint2Base();
template BSTSingletonSDM<PipboyManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PipboyManager, BSTSingletonSDMOpStaticBuffer<PipboyManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PipboyManager>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource(bool const &);
template BSTArrayConstIterator<BSTEventSink<IsPipboyActiveEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>::~BSTEventSink();
template BSTSingletonSDM<PipboyManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PipboyManager, BSTSingletonSDMOpStaticBuffer<PipboyManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PipboyManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSource<IsPipboyActiveEvent>::~BSTValueEventSource();
template bool BSTArrayConstIterator<BSTEventSink<IsPipboyActiveEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<IsPipboyActiveEvent> *> const &) const;
template BSTEventSink<IsPipboyActiveEvent> *& BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *>::operator*() const;
template BSTPoint2<float, BSTPointDefaultOps<float>> BSTPoint2<float, BSTPointDefaultOps<float>>::operator*(float) const;
template BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *> & BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *>::operator++();
template BSTPoint2<float, BSTPointDefaultOps<float>> BSTPoint2<float, BSTPointDefaultOps<float>>::operator+(BSTPoint2<float, BSTPointDefaultOps<float>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> BSTPoint2<float, BSTPointDefaultOps<float>>::operator/(float) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTPoint2<float, BSTPointDefaultOps<float>>::operator*=(float);
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTPoint2<float, BSTPointDefaultOps<float>>::operator+=(BSTPoint2<float, BSTPointDefaultOps<float>> const &);
template void BSTValueEventSource<IsPipboyActiveEvent>::BroadcastEvent();
template void BSTValueEventSource<IsPipboyActiveEvent>::ClearValue();
template void BSTPointDefaultOps<float>::ComponentAdd(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, BSTPoint2Base<float> const &);
template void BSTPointDefaultOps<float>::ComponentDiv(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, float);
template void BSTPointDefaultOps<float>::ComponentMultiply(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, float);
template float BSTPoint2<float, BSTPointDefaultOps<float>>::Length() const;
template void BSTEventSource<IsPipboyActiveEvent>::Notify(IsPipboyActiveEvent const &);
template BSEventNotifyControl BSTValueEventSource<IsPipboyActiveEvent>::ProcessEvent(BSTValueRequestEvent<IsPipboyActiveEvent> const &, BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent>> *);
template BSSpinLock & BSTValueEventSource<IsPipboyActiveEvent>::QDataLock() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::QInitialized();
template bool const & BSTValueEventSource<IsPipboyActiveEvent>::QValue() const;
template float BSTPointDefaultOps<float>::ReciprocalSquareRoot(float);
template void BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> *);
template bool BSTValueEventSource<IsPipboyActiveEvent>::SetValueIfDifferent(bool const &);
template float BSTPoint2<float, BSTPointDefaultOps<float>>::SqrLength() const;
template float BSTPointDefaultOps<float>::SquareRoot(float);
template void BSTPoint2<float, BSTPointDefaultOps<float>>::Unitize();
template void BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> *);
template BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *> BSTArray<BSTEventSink<IsPipboyActiveEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<IsPipboyActiveEvent> *> BSTArray<BSTEventSink<IsPipboyActiveEvent> *, BSTArrayHeapAllocator>::end();
