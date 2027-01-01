// The inline functions and templates of headers that the original's compiler wrote out for HUDFlashObjects.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsStatsMenuUtils { class __declspec(dllexport) ConditionBoyFunctor; }

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudflashobjects.h"
#include "game/interface/menus/statsmenuutils.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<FlashHitIndicator> *>(BSTFunction<FlashHitIndicator> *);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *>(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *);
template unsigned int BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::Add<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *>(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<FlashExplosiveIndicators::SingleExplosiveIndicator *>(FlashExplosiveIndicators::SingleExplosiveIndicator *);
template unsigned int BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::Add<FlashExplosiveIndicators::SingleExplosiveIndicator *>(FlashExplosiveIndicators::SingleExplosiveIndicator *);
template FlashDirectionalHitIndicators::SingleDirectionalHitIndicator & BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>, BSGFxDisplayObject::DisplayObjectInit>(BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator> &, BSGFxDisplayObject::DisplayObjectInit const &);
template FlashExplosiveIndicators::SingleExplosiveIndicator & BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>, BSGFxDisplayObject::DisplayObjectInit>(BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator> &, BSGFxDisplayObject::DisplayObjectInit const &);
template void UsesBSGFXFunctionHandler::AddFunction<FlashHitIndicator>(FlashHitIndicator &, void (FlashHitIndicator::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<FlashHitIndicator> *>(unsigned int, unsigned int, BSTFunction<FlashHitIndicator> *);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *>(unsigned int, unsigned int, FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *);
template void BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::ConstructItems<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *>(unsigned int, unsigned int, FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<FlashExplosiveIndicators::SingleExplosiveIndicator *>(unsigned int, unsigned int, FlashExplosiveIndicators::SingleExplosiveIndicator *);
template void BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::ConstructItems<FlashExplosiveIndicators::SingleExplosiveIndicator *>(unsigned int, unsigned int, FlashExplosiveIndicators::SingleExplosiveIndicator *);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ConditionBoyEvent>>(BSTValueRequestEvent<ConditionBoyEvent> const &);
template void BSTGlobalEvent::RegisterSink<ConditionBoyEvent>(BSTEventSink<ConditionBoyEvent> *);
template void BSTGlobalEvent::UnregisterSink<ConditionBoyEvent>(BSTEventSink<ConditionBoyEvent> *);
template BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> **);
template BSTEventSink<ConditionBoyEvent>::BSTEventSink();
template BSTFunction<FlashHitIndicator>::BSTFunction(FlashHitIndicator &, void (FlashHitIndicator::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::BSTOptional(BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> const &);
template BSTValueEventSink<ConditionBoyEvent>::BSTValueEventSink();
template BSTValueRequestEvent<ConditionBoyEvent>::BSTValueRequestEvent(BSTValueEventSink<ConditionBoyEvent> &);
template std::_Unique_ptr_base<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>, 1>::_Unique_ptr_base(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *);
template std::_Unique_ptr_base<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>, 1>::_Unique_ptr_base(FlashExplosiveIndicators::SingleExplosiveIndicator *);
template std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>::default_delete();
template std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>::default_delete();
template std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>::unique_ptr(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *);
template std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>::unique_ptr(FlashExplosiveIndicators::SingleExplosiveIndicator *);
template BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData const &);
template BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::~BSTArrayIterator();
template BSTEventSink<ConditionBoyEvent>::~BSTEventSink();
template BSTFunction<FlashHitIndicator>::~BSTFunction();
template BSTValueEventSink<ConditionBoyEvent>::~BSTValueEventSink();
template std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>::~unique_ptr();
template std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>::~unique_ptr();
template BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> & BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::operator=(BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *> const &) const;
template std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>> & BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>> & BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::operator*() const;
template FlashDirectionalHitIndicators::SingleDirectionalHitIndicator & std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>::operator*() const;
template FlashExplosiveIndicators::SingleExplosiveIndicator & std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *>::operator++();
template void std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>::operator()(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *) const;
template void std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>::operator()(FlashExplosiveIndicators::SingleExplosiveIndicator *) const;
template unsigned int BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTFunction<FlashHitIndicator>::CallFlashFunction(Scaleform::GFx::FunctionHandler::Params const &);
template void BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::Clear(bool);
template BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData BSTValueEventSink<ConditionBoyEvent>::CopyEventData(CopyEventDataAction);
template void BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>> & BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::GetLast();
template std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>> & BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ConditionBoyEvent>>::Notify(BSTValueRequestEvent<ConditionBoyEvent> const &);
template void BSTValueEventSink<ConditionBoyEvent>::OnEventReceived(BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> const &);
template BSEventNotifyControl BSTValueEventSink<ConditionBoyEvent>::ProcessEvent(ConditionBoyEvent const &, BSTEventSource<ConditionBoyEvent> *);
template bool BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> const & BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor>::QEventValue() const;
template bool BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData::QHasValue() const;
template nsStatsMenuUtils::ConditionBoyFunctor const & BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<ConditionBoyEvent>::RegisterSink(BSTEventSink<ConditionBoyEvent> *);
template struct Emit<void (Scaleform::GFx::Value::DisplayInfo::*)(double), &Scaleform::GFx::Value::DisplayInfo::SetRotation>;
template void BSTEventSource<ConditionBoyEvent>::UnregisterSink(BSTEventSink<ConditionBoyEvent> *);
template void std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>::_Delete();
template void std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>::_Delete();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>> *, BSTArrayHeapAllocator>::end();
template FlashDirectionalHitIndicators::SingleDirectionalHitIndicator * std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>::get() const;
template FlashExplosiveIndicators::SingleExplosiveIndicator * std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>::get() const;
template std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> & std::_Unique_ptr_base<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>, 1>::get_deleter();
template std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> & std::_Unique_ptr_base<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>, 1>::get_deleter();

#ifdef BETAVERSION
template FlashDirectionalHitIndicators::SingleDirectionalHitIndicator & mustDerefHelper::mustDerefT<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>>>(std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>> const &, char const *);
template FlashExplosiveIndicators::SingleExplosiveIndicator & mustDerefHelper::mustDerefT<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>>>(std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator>> const &, char const *);
template FlashHitIndicator & mustDerefHelper::mustDerefT<FlashHitIndicator>(FlashHitIndicator *, char const *);
template FlashDirectionalHitIndicators::SingleDirectionalHitIndicator & mustDerefHelper::mustDerefT<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *, char const *);
template FlashExplosiveIndicators::SingleExplosiveIndicator & mustDerefHelper::mustDerefT<FlashExplosiveIndicators::SingleExplosiveIndicator>(FlashExplosiveIndicators::SingleExplosiveIndicator *, char const *);
#endif
