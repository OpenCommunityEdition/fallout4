// The inline functions and templates of headers that the original's compiler wrote out for WorkshopMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) IMenu;
class __declspec(dllexport) BGSPerk;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmenu/imenu.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/interface3drenderer.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/tesobject.h"

template unsigned int BSTArray<NiPoint3, BSTArrayHeapAllocator>::Add<float, float, float>(float, float, float);
template TESBoundObject * BSBetaDyncast<TESBoundObject *, TESForm *>(TESForm *);
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::ConstructItems<BGSPerk *const &>(unsigned int, unsigned int, BGSPerk *const &);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<float, float, float>(unsigned int, unsigned int, float, float, float);
template BSScrapArray<BGSPerk *>::BSScrapArray<BGSPerk *>();
template BSTArray<BGSPerk *, BSScrapArrayAllocator>::BSTArray<BGSPerk *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BGSPerk *>::BSTArrayConstIterator(BGSPerk *const *);
template BSTArrayIterator<BGSPerk *>::BSTArrayIterator(BGSPerk **);
template BSTArray<BGSPerk *, BSScrapArrayAllocator>::~BSTArray<BGSPerk *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BGSPerk *>::~BSTArrayConstIterator<BGSPerk *>();
template BSTArrayIterator<BGSPerk *>::~BSTArrayIterator<BGSPerk *>();
template BSTEventSink<UserEventEnabledEvent>::~BSTEventSink<UserEventEnabledEvent>();
template bool BSTArrayConstIterator<BGSPerk *>::operator!=(BSTArrayConstIterator<BGSPerk *> const &) const;
template TESForm * BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::operator->() const;
template BGSPerk *& BSTArrayIterator<BGSPerk *>::operator*() const;
template BSTArrayIterator<BGSPerk *> & BSTArrayIterator<BGSPerk *>::operator++();
template unsigned int BSTArray<BGSPerk *, BSScrapArrayAllocator>::Add(BGSPerk *const &);
template unsigned int BSTArray<BGSPerk *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSPerk *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTArrayIterator<BGSPerk *> BSTArray<BGSPerk *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSPerk *> BSTArray<BGSPerk *, BSScrapArrayAllocator>::end();
