// The inline functions and templates of headers that the original's compiler wrote out for UIMessageQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace nsUIDebug { class __declspec(dllexport) UIMessageQueueEvent; }
#endif

#include <memory>
#include <xmemory0>
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmenu/uimessagequeue.local.h"
#ifdef BETAVERSION
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#endif

template unsigned int BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::Add<UIMessage *>(UIMessage *);
template void BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::ConstructItems<UIMessage *>(unsigned int, unsigned int, UIMessage *);
template UIMessage * std::addressof<UIMessage>(UIMessage &);
template BSTSingletonSDM<UIMessageQueue, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<UIMessageQueue, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::~BSTSingletonSDMOpStaticBuffer();
template UIMessage * std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::operator->() const;
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>> const & BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator*() const;
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> & BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>>::operator++();
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::begin() const;
template BSTArrayConstIterator<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>> BSTArray<std::unique_ptr<UIMessage, std::default_delete<UIMessage>>, BSTSmallArrayHeapAllocator<512>>::end() const;
template UIMessage * std::pointer_traits<UIMessage *>::pointer_to(UIMessage &);

#ifdef BETAVERSION
template void BSTGlobalEvent::Notify<nsUIDebug::UIMessageQueueEvent>(nsUIDebug::UIMessageQueueEvent const &);
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::BSTArrayConstIterator(BSTEventSink<nsUIDebug::UIMessageQueueEvent> *const *);
template BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::BSTArrayIterator(BSTEventSink<nsUIDebug::UIMessageQueueEvent> **);
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *> const &) const;
template BSTEventSink<nsUIDebug::UIMessageQueueEvent> *& BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::operator*() const;
template UIMessage & std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::operator*() const;
template BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *> & BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *>::operator++();
template void BSTEventSource<nsUIDebug::UIMessageQueueEvent>::Notify(nsUIDebug::UIMessageQueueEvent const &);
template BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *> BSTArray<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *> BSTArray<BSTEventSink<nsUIDebug::UIMessageQueueEvent> *, BSTArrayHeapAllocator>::end();
#endif
