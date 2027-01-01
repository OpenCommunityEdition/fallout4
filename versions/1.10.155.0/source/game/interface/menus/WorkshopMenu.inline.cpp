// The inline functions and templates of headers that the original's compiler wrote out for WorkshopMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsInventory3DManager { class __declspec(dllexport) NewInventoryMenuItemLoadTask; }
namespace nsInventory3DManager { class __declspec(dllexport) WorkshopMenuItemLoadTask; }
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) IMenu;
class __declspec(dllexport) BGSPerk;
class __declspec(dllexport) Inventory3DManager;

#include <memory>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/tesobject.h"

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
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::Add<nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3>(nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3);
template TESBoundObject * BSBetaDyncast<TESBoundObject *, TESForm *>(TESForm *);
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::ConstructItems<BGSPerk *const &>(unsigned int, unsigned int, BGSPerk *const &);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &>(unsigned int, unsigned int, BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<float, float, float>(unsigned int, unsigned int, float, float, float);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3>(unsigned int, unsigned int, nsInventory3DManager::WorkshopMenuItemLoadTask *, NiPoint3);
template BSScrapArray<BGSPerk *>::BSScrapArray<BGSPerk *>();
template BSTArray<BGSPerk *, BSScrapArrayAllocator>::BSTArray<BGSPerk *, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSPerk *>::BSTArrayConstIterator(BGSPerk *const *);
template BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayConstIterator(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const *);
template BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &);
template BSTArrayIterator<BGSPerk *>::BSTArrayIterator(BGSPerk **);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayIterator(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> *);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &);
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>::BSTTuple(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &);
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>::BSTTuple(NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> const &, NiPoint3 const &);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::NiPointer(NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> const &);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::NiPointer(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>();
template BSTArray<BGSPerk *, BSScrapArrayAllocator>::~BSTArray<BGSPerk *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BGSPerk *>::~BSTArrayConstIterator<BGSPerk *>();
template BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::~BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>();
template BSTArrayIterator<BGSPerk *>::~BSTArrayIterator<BGSPerk *>();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::~BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>();
template BSTEventSink<UserEventEnabledEvent>::~BSTEventSink<UserEventEnabledEvent>();
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>::~BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::~NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::~NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::~NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const & BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator=(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> & NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::operator=(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template bool BSTArrayConstIterator<BGSPerk *>::operator!=(BSTArrayConstIterator<BGSPerk *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator!=(BSTArrayConstIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> const &) const;
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> & BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const & BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESForm * BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::operator->() const;
template nsInventory3DManager::NewInventoryMenuItemLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::operator->() const;
template BGSPerk *& BSTArrayIterator<BGSPerk *>::operator*() const;
template BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> & BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator*() const;
template BSTArrayIterator<BGSPerk *> & BSTArrayIterator<BGSPerk *>::operator++();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> & BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>::operator++();
template nsInventory3DManager::NewInventoryMenuItemLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::Acquire(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template unsigned int BSTArray<BGSPerk *, BSScrapArrayAllocator>::Add(BGSPerk *const &);
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::Add(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> const &);
template unsigned int BSTArray<BGSPerk *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>);
template void BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::Release(nsInventory3DManager::NewInventoryMenuItemLoadTask *);
template void NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::Release(nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask *);
template void NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::Release(nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask *);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>);
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>>);
template BSTArrayIterator<BGSPerk *> BSTArray<BGSPerk *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSPerk *> BSTArray<BGSPerk *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator>::end();
