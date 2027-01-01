// The inline functions and templates of headers that the original's compiler wrote out for MessageBoxMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MessageMenuManager;

#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "game/interface/menus/messageboxmenu.h"

template BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>();
template BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::BSTSingletonSDMOpStaticBuffer<MessageMenuManager>();
template BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>();
template BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::~BSTSingletonSDMOpStaticBuffer<MessageMenuManager>();
template BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end() const;
