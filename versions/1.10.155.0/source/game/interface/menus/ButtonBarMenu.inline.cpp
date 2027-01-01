// The inline functions and templates of headers that the original's compiler wrote out for ButtonBarMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ButtonBarMenuUpdateEvent;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) BSGFxObject;
class __declspec(dllexport) IMenu;
class __declspec(dllexport) ButtonHintDataWithClone;
class __declspec(dllexport) BSGFxShaderFXTarget;
class __declspec(dllexport) ButtonHintBar;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/buttonbarmenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<ButtonHintDataWithClone> *>(BSTFunction<ButtonHintDataWithClone> *);
template unsigned int BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::Add<ButtonHintDataWithClone *>(ButtonHintDataWithClone *);
template void UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>(ButtonHintDataWithClone &, void (ButtonHintDataWithClone::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &);
template void UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>(ButtonHintDataWithClone &, void (ButtonHintDataWithClone::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template void BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ButtonBarMenuUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ButtonBarMenuUpdateEvent> *const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<ButtonHintDataWithClone> *>(unsigned int, unsigned int, BSTFunction<ButtonHintDataWithClone> *);
template void BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::ConstructItems<ButtonHintDataWithClone *>(unsigned int, unsigned int, ButtonHintDataWithClone *);
template BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<ButtonBarMenuUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTEventSink<ButtonBarMenuUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ButtonBarMenuUpdateEvent> *>(BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ButtonBarMenuUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTEventSink<ButtonBarMenuUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ButtonBarMenuUpdateEvent> *>(BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ButtonBarMenuUpdateEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTEventSink<ButtonBarMenuUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ButtonBarMenuUpdateEvent> *>(BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ButtonBarMenuUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTEventSink<ButtonBarMenuUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ButtonBarMenuUpdateEvent> *>(BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ButtonBarMenuUpdateEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<SaveLoadMessageStringEvent>>(BSTValueRequestEvent<SaveLoadMessageStringEvent> const &);
template void BSTGlobalEvent::Notify<ButtonBarMenuUpdateEvent>(ButtonBarMenuUpdateEvent const &);
template void BSTGlobalEvent::RegisterSink<ButtonBarMenuUpdateEvent>(BSTEventSink<ButtonBarMenuUpdateEvent> *);
template void BSTGlobalEvent::RegisterSink<SaveLoadMessageStringEvent>(BSTEventSink<SaveLoadMessageStringEvent> *);
template void BSTGlobalEvent::UnregisterSink<ButtonBarMenuUpdateEvent>(BSTEventSink<ButtonBarMenuUpdateEvent> *);
template void BSTGlobalEvent::UnregisterSink<SaveLoadMessageStringEvent>(BSTEventSink<SaveLoadMessageStringEvent> *);
template std::default_delete<ButtonHintDataVector> && std::forward<std::default_delete<ButtonHintDataVector>>(std::default_delete<ButtonHintDataVector> &);
template void BSGFxObject::make_unique_ptr<BSGFxDisplayObject, BSGFxShaderFXTarget, char const[10]>(std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>> &, BSGFxShaderFXTarget &, char const (&)[10]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[36]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[36]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &);
template void BSGFxObject::make_unique_ptr<ButtonHintDataVector, Scaleform::GFx::Movie>(std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>> &, Scaleform::GFx::Movie &);
template BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<ButtonBarMenuUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> **);
template BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::BSTArrayIterator(BSTEventSink<ButtonBarMenuUpdateEvent> **);
template BSTEventSink<SaveLoadMessageStringEvent>::BSTEventSink();
template BSTEventSource<ButtonBarMenuUpdateEvent>::BSTEventSource();
template BSTFunction<ButtonHintDataWithClone>::BSTFunction(ButtonHintDataWithClone &, void (ButtonHintDataWithClone::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template BSTOptional<SaveLoadMessageStringData>::BSTOptional(BSTOptional<SaveLoadMessageStringData> const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTValueEventSink();
template BSTValueRequestEvent<SaveLoadMessageStringEvent>::BSTValueRequestEvent(BSTValueEventSink<SaveLoadMessageStringEvent> &);
template BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template TMenuFactory<ButtonBarMenu, g_pButtonBarMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>, 1>::_Unique_ptr_base(ButtonHintDataVector *);
template std::_Unique_ptr_base<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>, 1>::_Unique_ptr_base(ButtonHintDataWithClone *);
template std::default_delete<ButtonHintDataVector>::default_delete();
template std::default_delete<ButtonHintDataWithClone>::default_delete();
template std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::unique_ptr(ButtonHintDataVector *);
template std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::unique_ptr();
template std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>::unique_ptr(ButtonHintDataWithClone *);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData const &);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::~BSTArrayIterator();
template BSTEventSink<ButtonBarMenuUpdateEvent>::~BSTEventSink();
template BSTEventSink<SaveLoadMessageStringEvent>::~BSTEventSink();
template BSTEventSource<ButtonBarMenuUpdateEvent>::~BSTEventSource();
template BSTFunction<ButtonHintDataWithClone>::~BSTFunction();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<SaveLoadMessageStringEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::~EventSource();
template std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::~unique_ptr();
template std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>::~unique_ptr();
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<SaveLoadMessageStringData> & BSTOptional<SaveLoadMessageStringData>::operator=(BSTOptional<SaveLoadMessageStringData> const &);
template std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>> & std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::operator=(std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>> &&);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *> const &) const;
template BSTEventSink<ButtonBarMenuUpdateEvent> *const & BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>> & BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::operator*() const;
template BSTEventSink<ButtonBarMenuUpdateEvent> *& BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::operator*() const;
template ButtonHintBar & std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::operator*() const;
template ButtonHintDataVector & std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::operator*() const;
template ButtonHintDataWithClone & std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *> & BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTEventSink<ButtonBarMenuUpdateEvent> *>::operator()(BSTEventSink<ButtonBarMenuUpdateEvent> *const &, BSTEventSink<ButtonBarMenuUpdateEvent> *const &) const;
template void std::default_delete<ButtonHintDataVector>::operator()(ButtonHintDataVector *) const;
template void std::default_delete<ButtonHintDataWithClone>::operator()(ButtonHintDataWithClone *) const;
template unsigned int BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ButtonBarMenuUpdateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTFunction<ButtonHintDataWithClone>::CallFlashFunction(Scaleform::GFx::FunctionHandler::Params const &);
template void BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::Clear(bool);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData BSTValueEventSink<SaveLoadMessageStringEvent>::CopyEventData(CopyEventDataAction);
template IMenu * TMenuFactory<ButtonBarMenu, g_pButtonBarMenuNameA>::CreateMenu(UIMessage const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>::Destroy(BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> *);
template void BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template Scaleform::GFx::Movie * Scaleform::Ptr<Scaleform::GFx::Movie>::GetPtr() const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>::Notify(BSTValueRequestEvent<SaveLoadMessageStringEvent> const &);
template void BSTEventSource<ButtonBarMenuUpdateEvent>::Notify(ButtonBarMenuUpdateEvent const &);
template void BSTValueEventSink<SaveLoadMessageStringEvent>::OnEventReceived(BSTOptional<SaveLoadMessageStringData> const &);
template BSEventNotifyControl BSTValueEventSink<SaveLoadMessageStringEvent>::ProcessEvent(SaveLoadMessageStringEvent const &, BSTEventSource<SaveLoadMessageStringEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void const * BSTOptional<SaveLoadMessageStringData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>::QBuffer();
template bool BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<SaveLoadMessageStringData> const & BSTValueEvent<SaveLoadMessageStringData>::QEventValue() const;
template bool BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>::QInstancePtr();
template SaveLoadMessageStringData const & BSTOptional<SaveLoadMessageStringData>::QValue() const;
template SaveLoadMessageStringData const & BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<ButtonBarMenuUpdateEvent>::RegisterSink(BSTEventSink<ButtonBarMenuUpdateEvent> *);
template void BSTEventSource<SaveLoadMessageStringEvent>::RegisterSink(BSTEventSink<SaveLoadMessageStringEvent> *);
template void BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<ButtonBarMenuUpdateEvent>::UnregisterSink(BSTEventSink<ButtonBarMenuUpdateEvent> *);
template void BSTEventSource<SaveLoadMessageStringEvent>::UnregisterSink(BSTEventSink<SaveLoadMessageStringEvent> *);
template void std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::_Delete();
template void std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>::_Delete();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *> BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ButtonBarMenuUpdateEvent> *> BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *, BSTArrayHeapAllocator>::end();
template std::default_delete<ButtonHintDataVector> & std::_Unique_ptr_base<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>, 1>::get_deleter();
template std::default_delete<ButtonHintDataWithClone> & std::_Unique_ptr_base<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>, 1>::get_deleter();
template ButtonHintDataVector * std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::release();
template void std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::reset(ButtonHintDataVector *);

#ifdef BETAVERSION
template ButtonHintBar & mustDerefHelper::mustDerefT<std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>>(std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>> const &, char const *);
template ButtonHintDataVector & mustDerefHelper::mustDerefT<std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>>(std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>> const &, char const *);
template ButtonHintDataWithClone & mustDerefHelper::mustDerefT<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>>(std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>> const &, char const *);
template ButtonHintBar const & mustDerefHelper::mustDerefT<ButtonHintBar>(ButtonHintBar const *, char const *);
template ButtonHintDataVector & mustDerefHelper::mustDerefT<ButtonHintDataVector>(ButtonHintDataVector *, char const *);
template ButtonHintDataWithClone & mustDerefHelper::mustDerefT<ButtonHintDataWithClone>(ButtonHintDataWithClone *, char const *);
template Scaleform::GFx::Movie & mustDerefHelper::mustDerefT<Scaleform::GFx::Movie>(Scaleform::GFx::Movie *, char const *);
template ButtonHintBar * std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::get() const;
template ButtonHintDataVector * std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector>>::get() const;
template ButtonHintDataWithClone * std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone>>::get() const;
#endif
