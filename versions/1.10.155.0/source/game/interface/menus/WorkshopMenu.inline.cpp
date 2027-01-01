// The inline functions and templates of headers that the original's compiler wrote out for WorkshopMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EaseOutInterpolator;
namespace nsInventory3DManager { class __declspec(dllexport) NewInventoryMenuItemLoadTask; }
namespace nsInventory3DManager { class __declspec(dllexport) WorkshopMenuItemLoadTask; }
class __declspec(dllexport) WorkshopMenuGeometry;
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) IMenu;
class __declspec(dllexport) UserEventEnabledEvent;
class __declspec(dllexport) BGSPerk;
class __declspec(dllexport) BSEffectShaderProperty;
class __declspec(dllexport) Inventory3DManager;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/workshopmenu.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void GetCurrentPositionFunctor<float>::operator()<float>(float &, float, float, float) const;
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[16]>(char const (&)[16]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[17]>(char const (&)[17]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[18]>(char const (&)[18]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[19]>(char const (&)[19]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[20]>(char const (&)[20]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[21]>(char const (&)[21]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[22]>(char const (&)[22]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[23]>(char const (&)[23]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[24]>(char const (&)[24]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[33]>(char const (&)[33]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[34]>(char const (&)[34]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[35]>(char const (&)[35]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[36]>(char const (&)[36]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[38]>(char const (&)[38]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[50]>(char const (&)[50]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[53]>(char const (&)[53]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[14]>(char const (&)[14]);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireMember<BSGFxShaderFXTarget, char const[15]>(char const (&)[15]);
template unsigned int BSTArray<NiPoint3, BSTArrayHeapAllocator>::Add<float, float, float>(float, float, float);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<WorkshopMenu::FXWorkshopMenu *>(WorkshopMenu::FXWorkshopMenu *);
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::Add<nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3>(nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3);
template TESBoundObject * BSBetaDyncast<TESBoundObject *, TESForm *>(TESForm *);
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::ConstructItems<BGSPerk *const &>(unsigned int, unsigned int, BGSPerk *const &);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &>(unsigned int, unsigned int, BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<float, float, float>(unsigned int, unsigned int, float, float, float);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<WorkshopMenu::FXWorkshopMenu *>(unsigned int, unsigned int, WorkshopMenu::FXWorkshopMenu *);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3>(unsigned int, unsigned int, nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3);
template WorkshopMenu::FXWorkshopMenu * std::addressof<WorkshopMenu::FXWorkshopMenu>(WorkshopMenu::FXWorkshopMenu &);
template std::default_delete<WorkshopMenu::FXWorkshopMenu> && std::forward<std::default_delete<WorkshopMenu::FXWorkshopMenu>>(std::default_delete<WorkshopMenu::FXWorkshopMenu> &);
template void BSGFxObject::make_unique_ptr<WorkshopMenu::FXWorkshopMenu, Scaleform::GFx::Value>(std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>> &, Scaleform::GFx::Value &);
template BSScrapArray<BGSPerk *>::BSScrapArray();
template BSTArray<BGSPerk *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSPerk *>::BSTArrayConstIterator(BGSPerk *const *);
template BSTArrayConstIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::BSTArrayConstIterator(BSTTuple<DisplayItemModel, TESObjectREFR *> const *);
template BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayConstIterator(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const *);
template BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &);
template BSTArrayIterator<BGSPerk *>::BSTArrayIterator(BGSPerk **);
template BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::BSTArrayIterator(BSTTuple<DisplayItemModel, TESObjectREFR *> *);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayIterator(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> *);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &);
template BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::BSTInterpolator();
template BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::BSTSmartPointer(BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> const &);
template BSTSmartPointer<WorkshopMenuGeometry, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<DisplayItemModel, TESObjectREFR *>::BSTTuple(BSTTuple<DisplayItemModel, TESObjectREFR *> const &);
template BSTTuple<DisplayItemModel, TESObjectREFR *>::BSTTuple(DisplayItemModel const &, TESObjectREFR *const &);
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>::BSTTuple(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &);
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>::BSTTuple(NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> const &, NiPoint3 const &);
template GetCurrentPositionFunctor<float>::GetCurrentPositionFunctor();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::NiPointer(NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> const &);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::NiPointer(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::NiPointer();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::NiPointer();
template TMenuFactory<WorkshopMenu, g_pWorkshopMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>, 1>::_Unique_ptr_base(WorkshopMenu::FXWorkshopMenu *);
template std::default_delete<WorkshopMenu::FXWorkshopMenu>::default_delete();
template std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::unique_ptr(WorkshopMenu::FXWorkshopMenu *);
template std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::unique_ptr();
template BSTArray<BGSPerk *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSPerk *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSPerk *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::~BSTArrayIterator();
template BSTEventSink<Workshop::BuildableAreaEvent>::~BSTEventSink();
template BSTEventSink<Workshop::PlacementStatusEvent>::~BSTEventSink();
template BSTEventSink<UserEventEnabledEvent>::~BSTEventSink();
template BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::~BSTSmartPointer();
template BSTSmartPointer<WorkshopMenuGeometry, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<DisplayItemModel, TESObjectREFR *>::~BSTTuple();
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>::~BSTTuple();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::~NiPointer();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::~NiPointer();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::~NiPointer();
template std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::~unique_ptr();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const & BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator=(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &);
template BSTSmartPointer<WorkshopMenuGeometry, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<WorkshopMenuGeometry, ::BSTSmartPointerIntrusiveRefCount>::operator=(WorkshopMenuGeometry *);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> & NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::operator=(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>> & std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::operator=(std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>> &&);
template bool BSTArrayConstIterator<BGSPerk *>::operator!=(BSTArrayConstIterator<BGSPerk *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::operator!=(BSTArrayConstIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator!=(BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &) const;
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> & BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const & BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, nsInventory3DManager::NewInventoryMenuItemLoadTask *>;
template TESForm * BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::operator->() const;
template WorkshopMenuGeometry * BSTSmartPointer<WorkshopMenuGeometry, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template nsInventory3DManager::NewInventoryMenuItemLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::operator->() const;
template WorkshopMenu::FXWorkshopMenu * std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::operator->() const;
template Workshop::WorkshopMenuNode *const & BSTArrayConstIterator<Workshop::WorkshopMenuNode *>::operator*() const;
template BGSPerk *& BSTArrayIterator<BGSPerk *>::operator*() const;
template BSTTuple<DisplayItemModel, TESObjectREFR *> & BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::operator*() const;
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> & BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator*() const;
template WorkshopMenu::FXWorkshopMenu & std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::operator*() const;
template BSTArrayConstIterator<Workshop::WorkshopMenuNode *> & BSTArrayConstIterator<Workshop::WorkshopMenuNode *>::operator++();
template BSTArrayIterator<BGSPerk *> & BSTArrayIterator<BGSPerk *>::operator++();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> & BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator++();
template void std::default_delete<WorkshopMenu::FXWorkshopMenu>::operator()(WorkshopMenu::FXWorkshopMenu *) const;
template TESForm * BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy<TESForm>::Acquire(TESForm *);
template WorkshopMenuGeometry * BSTSmartPointerIntrusiveRefCount<WorkshopMenuGeometry>::Acquire(WorkshopMenuGeometry *);
template nsInventory3DManager::NewInventoryMenuItemLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::Acquire(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template unsigned int BSTArray<BGSPerk *, BSScrapArrayAllocator>::Add(BGSPerk *const &);
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::Add(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &);
template unsigned int BSTArray<BGSPerk *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<WorkshopMenu, g_pWorkshopMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::GetCurrent(float &);
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>);
template bool BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::GetInitialized() const;
template float BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::GetInterpolationValue();
template float BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::GetPercent();
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template float BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::QFinishValue() const;
template bool BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::QFinished() const;
template void BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy<TESForm>::Release(TESForm *);
template void BSTSmartPointerIntrusiveRefCount<WorkshopMenuGeometry>::Release(WorkshopMenuGeometry *);
template void NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::Release(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template void NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::Release(nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask *);
template void NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::Release(nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask *);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::StartInterpolation(EaseOutInterpolator &, GetCurrentPositionFunctor<float> &, float, float, float, float);
template void BSTInterpolator<float, EaseOutInterpolator, ::GetCurrentPositionFunctor>::StartInterpolation(float, float, float, float);
template void std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::_Delete();
template BSTArrayIterator<BGSPerk *> BSTArray<BGSPerk *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<Workshop::WorkshopMenuNode *> BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>> BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSPerk *> BSTArray<BGSPerk *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<Workshop::WorkshopMenuNode *> BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::end();
template WorkshopMenu::FXWorkshopMenu * std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::get() const;
template std::default_delete<WorkshopMenu::FXWorkshopMenu> & std::_Unique_ptr_base<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>, 1>::get_deleter();
template WorkshopMenu::FXWorkshopMenu * std::pointer_traits<WorkshopMenu::FXWorkshopMenu *>::pointer_to(WorkshopMenu::FXWorkshopMenu &);
template WorkshopMenu::FXWorkshopMenu * std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::release();
template void std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>::reset(WorkshopMenu::FXWorkshopMenu *);

#ifdef BETAVERSION
template WorkshopMenu::FXWorkshopMenu & mustDerefHelper::mustDerefT<std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>>>(std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu>> const &, char const *);
template WorkshopMenu::FXWorkshopMenu & mustDerefHelper::mustDerefT<WorkshopMenu::FXWorkshopMenu>(WorkshopMenu::FXWorkshopMenu *, char const *);
template BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::~BSTArray();
template BSTTuple<DisplayItemModel, TESObjectREFR *> & BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<DisplayItemModel, TESObjectREFR *> const & BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>> & BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>>::operator++();
template unsigned int BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::Add(BSTTuple<DisplayItemModel, TESObjectREFR *> const &);
template unsigned int BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<DisplayItemModel, TESObjectREFR *>> BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator>::end();
#endif
