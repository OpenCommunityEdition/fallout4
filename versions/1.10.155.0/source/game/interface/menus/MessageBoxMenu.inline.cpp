// The inline functions and templates of headers that the original's compiler wrote out for MessageBoxMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MessageBoxData;
class __declspec(dllexport) MessageMenuManager;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/menus/messageboxmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

template BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator> const &);
template void ClearArray<MessageBoxData, BSTArrayHeapAllocator>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::ConstructItems<MessageBoxData *const &>(unsigned int, unsigned int, MessageBoxData *const &);
template unsigned int FindFirstGreaterEqualSorted<MessageBoxData *, int (MessageBoxData const *, MessageBoxData const *), BSTArrayHeapAllocator, MessageBoxData *>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> const &, MessageBoxData *const &, int (&)(MessageBoxData const *, MessageBoxData const *));
template unsigned int FindFirstGreaterEqualSorted<MessageBoxData *, int (MessageBoxData const *, MessageBoxData const *), BSTArrayHeapAllocator, MessageBoxData *>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> const &, MessageBoxData *const &, int (&)(MessageBoxData const *, MessageBoxData const *), bool &);
template BSContainer::ForEachResult BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<MessageBoxData>>(BSContainer::ArrayElementDeleter<MessageBoxData> &);
template unsigned int SortedInsert<MessageBoxData *, int (MessageBoxData const *, MessageBoxData const *), BSTArrayHeapAllocator>(BSTArray<MessageBoxData *, BSTArrayHeapAllocator> &, MessageBoxData *const &, int (&)(MessageBoxData const *, MessageBoxData const *));
template void BSGFxObject::make_unique_ptr<MessageBoxMenu::FXMessageBoxMenu, BSGFxShaderFXTarget, Scaleform::GFx::Value>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &);
template BSContainer::ArrayElementDeleter<MessageBoxData>::ArrayElementDeleter();
template BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<MessageBoxData *>::BSTArrayConstIterator(MessageBoxData *const *);
template BSTArrayIterator<MessageBoxData *>::BSTArrayIterator(MessageBoxData **);
template BSTSingletonSDM<MessageMenuManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IMessageBoxCallback *);
template BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template TMenuFactory<MessageBoxMenu, g_pMessageBoxMenuNameA>::TMenuFactory(void (*)());
template BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<MessageBoxData *>::~BSTArrayConstIterator();
template BSTArrayIterator<MessageBoxData *>::~BSTArrayIterator();
template BSTSingletonSDM<MessageMenuManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<MessageBoxData *>::operator!=(BSTArrayConstIterator<MessageBoxData *> const &) const;
template MessageBoxData *const & BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template MessageBoxData *& BSTArrayIterator<MessageBoxData *>::operator*() const;
template IMessageBoxCallback & BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<MessageBoxData *> & BSTArrayIterator<MessageBoxData *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<MessageBoxData>::operator()(MessageBoxData *);
template IMessageBoxCallback * BSTSmartPointerIntrusiveRefCount<IMessageBoxCallback>::Acquire(IMessageBoxCallback *);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<MessageBoxMenu, g_pMessageBoxMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template MessageBoxData *& BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::Insert(unsigned int, MessageBoxData *const &);
template bool BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::RemoveLast();
template BSTArrayIterator<MessageBoxData *> BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<MessageBoxData *> BSTArray<MessageBoxData *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end() const;
