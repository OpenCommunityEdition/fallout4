// The inline functions and templates of headers that the original's compiler wrote out for VATSMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDActionPointData;
namespace Scaleform { class __declspec(dllexport) RefCountImplCore; }
class __declspec(dllexport) ShowingVATSCritAnim;
class __declspec(dllexport) VATSCommandTargetEvent;
class __declspec(dllexport) VATSForcedEnemyHealthPercentEvent;
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) ScreenSplatter;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) ActorValue;
namespace VATSCamera { class __declspec(dllexport) BaseCamera; }
class __declspec(dllexport) VatsEffectTarget;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) PlayerCamera;

#include <memory>
#include <xmemory0>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bscore/bsweightedrandom.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template void UIMessageQueue::AddMessage<HUDActionPointData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &);
template BSUIScaleformData * BSBetaDyncast<BSUIScaleformData *, IUIMessageData *>(IUIMessageData *);
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTGlobalEvent::Notify<ShowingVATSCritAnim>(ShowingVATSCritAnim const &);
template void BSTGlobalEvent::Notify<VATSCommandTargetEvent>(VATSCommandTargetEvent const &);
template void BSTGlobalEvent::Notify<VATSForcedEnemyHealthPercentEvent>(VATSForcedEnemyHealthPercentEvent const &);
template BGSMaterialType * BGSDefaultObject::QFormT<BGSMaterialType>() const;
template BGSPerk * BGSDefaultObject::QFormT<BGSPerk>() const;
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingVATSCritAnim>>(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingVATSCritAnim>>(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template HUDActionPointData * std::addressof<HUDActionPointData>(HUDActionPointData &);
template std::default_delete<HUDActionPointData> && std::forward<std::default_delete<HUDActionPointData>>(std::default_delete<HUDActionPointData> &);
template std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> && std::move<std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &>(std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &);
template BSScrapArray<BSTTuple<float, bool>>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<float, BSTSmallArrayHeapAllocator<64>>::BSTArray<float, BSTSmallArrayHeapAllocator<64>>();
template BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<26> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<896> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<168> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<2944> *);
template BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>::BSTArrayConstIterator(BSTEventSink<ShowingVATSCritAnim> *const *);
template BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>::BSTArrayConstIterator(BSTEventSink<VATSCommandTargetEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::BSTArrayConstIterator(BSTEventSink<VATSForcedEnemyHealthPercentEvent> *const *);
template BSTArrayConstIterator<BSTTuple<float, bool>>::BSTArrayConstIterator(BSTTuple<float, bool> const *);
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::BSTArrayIterator(BSTEventSink<ShowingVATSCritAnim> **);
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::BSTArrayIterator(BSTEventSink<VATSCommandTargetEvent> **);
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::BSTArrayIterator(BSTEventSink<VATSForcedEnemyHealthPercentEvent> **);
template BSTArrayIterator<BSTTuple<float, bool>>::BSTArrayIterator(BSTTuple<float, bool> *);
template BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>();
template BSTSmallArray<float, 16>::BSTSmallArray<float, 16>();
template BSTSmallArray<bool, 26>::BSTSmallArray(unsigned int);
template BSTSmallArrayHeapAllocator<26>::BSTSmallArrayHeapAllocator<26>();
template BSTSmallArrayHeapAllocator<896>::BSTSmallArrayHeapAllocator<896>();
template BSTSmallArrayHeapAllocator<168>::BSTSmallArrayHeapAllocator<168>();
template BSTSmallArrayHeapAllocator<2944>::BSTSmallArrayHeapAllocator<2944>();
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>();
template BSTTuple<float, bool>::BSTTuple<float, bool>();
template BSTValueEventSource<ShowingVATSCritAnim>::BSTValueEventSource(bool const &);
template BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>::BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>();
template Scaleform::RefCountBase<Scaleform::GFx::FunctionHandler, 2>::RefCountBase<Scaleform::GFx::FunctionHandler, 2>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>();
template std::_Unique_ptr_base<HUDActionPointData, std::default_delete<HUDActionPointData>, 1>::_Unique_ptr_base(HUDActionPointData *);
template std::default_delete<HUDActionPointData>::default_delete<HUDActionPointData>();
template std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::unique_ptr(HUDActionPointData *);
template BSTArray<float, BSTSmallArrayHeapAllocator<64>>::~BSTArray<float, BSTSmallArrayHeapAllocator<64>>();
template BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>();
template BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::~BSTArray<bool, BSTSmallArrayHeapAllocator<26>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>();
template BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>::~BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>();
template BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>::~BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>();
template BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::~BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>();
template BSTArrayConstIterator<BSTTuple<float, bool>>::~BSTArrayConstIterator<BSTTuple<float, bool>>();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::~BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::~BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::~BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>();
template BSTArrayIterator<BSTTuple<float, bool>>::~BSTArrayIterator<BSTTuple<float, bool>>();
template BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::~BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>();
template BSTSmallArray<float, 16>::~BSTSmallArray<float, 16>();
template BSTValueEventSource<ShowingVATSCritAnim>::~BSTValueEventSource<ShowingVATSCritAnim>();
template BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>::~BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>();
template Scaleform::RefCountBase<Scaleform::GFx::FunctionHandler, 2>::~RefCountBase<Scaleform::GFx::FunctionHandler, 2>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::~RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>();
template std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::~unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>();
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator==(VatsEffectTarget const *) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<float, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<float, bool>> const &) const;
template bool BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::operator!=(VatsEffectTarget const *) const;
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template BSTTuple<float, bool> & BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::operator[](unsigned int);
template bool & BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::operator[](unsigned int);
template HUDActionPointData * std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::operator->() const;
template BSTEventSink<ShowingVATSCritAnim> *& BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::operator*() const;
template BSTEventSink<VATSCommandTargetEvent> *& BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::operator*() const;
template BSTEventSink<VATSForcedEnemyHealthPercentEvent> *& BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::operator*() const;
template BSTTuple<float, bool> & BSTArrayIterator<BSTTuple<float, bool>>::operator*() const;
template HUDActionPointData & std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::operator*() const;
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *> & BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::operator++();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *> & BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> & BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::operator++();
template BSTArrayIterator<BSTTuple<float, bool>> & BSTArrayIterator<BSTTuple<float, bool>>::operator++();
template void std::default_delete<HUDActionPointData>::operator()(HUDActionPointData *) const;
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<64>>::Add(float const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template bool BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>::AddWeightedResult(BGSBodyPartDefs::LIMB_ENUM, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<26>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<896>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<168>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<2944>::Allocate(unsigned int, unsigned int);
template void BSTValueEventSource<ShowingVATSCritAnim>::BroadcastEvent();
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::Clear(bool);
template void BSTValueEventSource<ShowingVATSCritAnim>::ClearValue();
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<26>::Deallocate();
template void BSTSmallArrayHeapAllocator<896>::Deallocate();
template void BSTSmallArrayHeapAllocator<168>::Deallocate();
template void BSTSmallArrayHeapAllocator<2944>::Deallocate();
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTEventSource<ShowingVATSCritAnim>::Notify(ShowingVATSCritAnim const &);
template void BSTEventSource<VATSCommandTargetEvent>::Notify(VATSCommandTargetEvent const &);
template void BSTEventSource<VATSForcedEnemyHealthPercentEvent>::Notify(VATSForcedEnemyHealthPercentEvent const &);
template unsigned int BSTSmallArrayHeapAllocator<26>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<896>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<168>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<2944>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<26>::QBuffer();
template void * BSTSmallArrayHeapAllocator<896>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<896>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<168>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<168>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<2944>::QBuffer();
template void BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template bool BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::SetSize(unsigned int);
template void BSTValueEventSource<ShowingVATSCritAnim>::SetValue(bool const &);
template bool BSTValueEventSource<ShowingVATSCritAnim>::SetValueIfDifferent(bool const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template void std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::_Delete();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *> BSTArray<BSTEventSink<ShowingVATSCritAnim> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *> BSTArray<BSTEventSink<VATSCommandTargetEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<float, bool>> BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *> BSTArray<BSTEventSink<ShowingVATSCritAnim> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *> BSTArray<BSTEventSink<VATSCommandTargetEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<float, bool>> BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::end();
template std::default_delete<HUDActionPointData> & std::_Unique_ptr_base<HUDActionPointData, std::default_delete<HUDActionPointData>, 1>::get_deleter();
template HUDActionPointData * std::pointer_traits<HUDActionPointData *>::pointer_to(HUDActionPointData &);
template HUDActionPointData * std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::release();

#ifdef BETAVERSION
template BSTArray<int, BSTSmallArrayHeapAllocator<64>>::BSTArray<int, BSTSmallArrayHeapAllocator<64>>();
template BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>();
template BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>::BSTArrayConstIterator(BSTSmallArray<unsigned int, 2> const *);
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::BSTArrayIterator(BSTSmallArray<unsigned int, 2> *);
template BSTSmallArray<int, 16>::BSTSmallArray<int, 16>();
template BSTSmallArray<BSTSmallArray<unsigned int, 2>, 16>::BSTSmallArray<BSTSmallArray<unsigned int, 2>, 16>();
template BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>::~BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::~BSTArrayIterator<BSTSmallArray<unsigned int, 2>>();
template bool BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>::operator!=(BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>> const &) const;
template BSTSmallArray<unsigned int, 2> & BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::operator*() const;
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>> & BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::operator++();
template unsigned int BSTArray<int, BSTSmallArrayHeapAllocator<64>>::Add(int &&);
template unsigned int BSTArray<int, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template void BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<int, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>> BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::begin();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>> BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::end();
template HUDActionPointData * std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::get() const;
#endif
