// The inline functions and templates of headers that the original's compiler wrote out for UIMessageQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include <xmemory0>
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"

template unsigned int BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::Add<UIMessage *>(UIMessage *);
template void BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::ConstructItems<UIMessage *>(unsigned int, unsigned int, UIMessage *);
template UIMessage * std::addressof<UIMessage>(UIMessage &);
template BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>();
template BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::BSTSingletonSDMOpStaticBuffer<UIMessageQueue>();
template BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::~BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>();
template BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::~BSTSingletonSDMOpStaticBuffer<UIMessageQueue>();
template UIMessage * std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::operator->() const;
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>> const & BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator*() const;
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> & BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator++();
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::begin() const;
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::end() const;
template UIMessage * std::pointer_traits<UIMessage *>::pointer_to(UIMessage &);

#ifdef BETAVERSION
template UIMessage & std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::operator*() const;
#endif
