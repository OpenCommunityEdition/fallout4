// The inline functions and templates of headers that the original's compiler wrote out for MessageBoxMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MessageBoxData;
class __declspec(dllexport) MessageMenuManager;

#include <memory>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

template void ClearArray<MessageBoxData, BSTArrayHeapAllocator>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::ConstructItems<MessageBoxData *const &>(unsigned int, unsigned int, MessageBoxData *const &);
template unsigned int FindFirstGreaterEqualSorted<MessageBoxData *, int (MessageBoxData const *, MessageBoxData const *), BSTArrayHeapAllocator, MessageBoxData *>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> const &, MessageBoxData *const &, int (&)(MessageBoxData const *, MessageBoxData const *));
template unsigned int FindFirstGreaterEqualSorted<MessageBoxData *, int (MessageBoxData const *, MessageBoxData const *), BSTArrayHeapAllocator, MessageBoxData *>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> const &, MessageBoxData *const &, int (&)(MessageBoxData const *, MessageBoxData const *), bool &);
template BSContainer::ForEachResult BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<MessageBoxData>>(BSContainer::ArrayElementDeleter<MessageBoxData> &);
template unsigned int SortedInsert<MessageBoxData *, int (MessageBoxData const *, MessageBoxData const *), BSTArrayHeapAllocator>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> &, MessageBoxData *const &, int (&)(MessageBoxData const *, MessageBoxData const *));
template void BSGFxObject::make_unique_ptr<MessageBoxMenu::FXMessageBoxMenu, BSGFxShaderFXTarget, Scaleform::GFx::Value>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &);
template BSContainer::ArrayElementDeleter<MessageBoxData>::ArrayElementDeleter<MessageBoxData>();
template BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::BSTArray<MessageBoxData *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<MessageBoxData *>::BSTArrayConstIterator(MessageBoxData *const *);
template BSTArrayIterator<MessageBoxData *>::BSTArrayIterator(MessageBoxData **);
template BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>();
template BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::BSTSingletonSDMOpStaticBuffer<MessageMenuManager>();
template BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IMessageBoxCallback *);
template BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>();
template BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::~BSTArray<MessageBoxData *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<MessageBoxData *>::~BSTArrayConstIterator<MessageBoxData *>();
template BSTArrayIterator<MessageBoxData *>::~BSTArrayIterator<MessageBoxData *>();
template BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>();
template BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::~BSTSingletonSDMOpStaticBuffer<MessageMenuManager>();
template BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<MessageBoxData *>::operator!=(BSTArrayConstIterator<MessageBoxData *> const &) const;
template MessageBoxData *const & BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template MessageBoxData *& BSTArrayIterator<MessageBoxData *>::operator*() const;
template IMessageBoxCallback & BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<MessageBoxData *> & BSTArrayIterator<MessageBoxData *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<MessageBoxData>::operator()(MessageBoxData *);
template IMessageBoxCallback * BSTSmartPointerIntrusiveRefCount<IMessageBoxCallback>::Acquire(IMessageBoxCallback *);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template MessageBoxData *& BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::RemoveLast();
template BSTArrayIterator<MessageBoxData *> BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<MessageBoxData *> BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end() const;
