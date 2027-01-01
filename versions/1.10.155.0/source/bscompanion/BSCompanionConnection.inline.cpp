// The inline functions and templates of headers that the original's compiler wrote out for BSCompanionConnection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bscompanion/bscompanionconnection.h"
#include "bscore/bstlist.h"
#include "sdk/jsoncpp/include/json/json.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::BSTList();
template BSTList<Json::Value, ::BSTListHeapAllocator>::BSTList();
template BSTListConstIterator<BSCompanionConnection::BSCompanionMessage>::BSTListConstIterator(BSTListNode<BSCompanionConnection::BSCompanionMessage> *);
template BSTListHeapAllocator<BSCompanionConnection::BSCompanionMessage>::BSTListHeapAllocator();
template BSTListHeapAllocator<Json::Value>::BSTListHeapAllocator();
template BSTListIterator<BSCompanionConnection::BSCompanionMessage>::BSTListIterator(BSTListNode<BSCompanionConnection::BSCompanionMessage> *);
template std::allocator<std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::function<void (unsigned char *, unsigned __int64, unsigned __int64 &)>::function(std::function<void (unsigned char *, unsigned __int64, unsigned __int64 &)> &);
template std::function<void (unsigned char *, unsigned __int64, unsigned __int64 &)>::function();
template BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::~BSTList();
template BSTList<Json::Value, ::BSTListHeapAllocator>::~BSTList();
template BSTListConstIterator<BSCompanionConnection::BSCompanionMessage>::~BSTListConstIterator();
template BSTListIterator<BSCompanionConnection::BSCompanionMessage>::~BSTListIterator();
template std::_Func_base<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template bool BSTListConstIterator<BSCompanionConnection::BSCompanionMessage>::operator!=(BSTListConstIterator<BSCompanionConnection::BSCompanionMessage> const &) const;
template BSCompanionConnection::BSCompanionMessage * BSTListIterator<BSCompanionConnection::BSCompanionMessage>::operator->() const;
template BSTListIterator<BSCompanionConnection::BSCompanionMessage> & BSTListIterator<BSCompanionConnection::BSCompanionMessage>::operator++();
template void BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::AddBack(BSTListNode<BSCompanionConnection::BSCompanionMessage> *);
template void BSTList<Json::Value, ::BSTListHeapAllocator>::AddBack(BSTListNode<Json::Value> *);
template BSTListNode<BSCompanionConnection::BSCompanionMessage> * BSTListHeapAllocator<BSCompanionConnection::BSCompanionMessage>::Allocate();
template BSTListNode<Json::Value> * BSTListHeapAllocator<Json::Value>::Allocate();
template BSTListIterator<BSCompanionConnection::BSCompanionMessage> BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::Begin();
template void BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::Clear();
template void BSTList<Json::Value, ::BSTListHeapAllocator>::Clear();
template void BSTListNode<BSCompanionConnection::BSCompanionMessage>::ConstructT(BSCompanionConnection::BSCompanionMessage const &);
template void BSTListNode<Json::Value>::ConstructT(Json::Value const &);
template bool BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::CreateList();
template bool BSTList<Json::Value, ::BSTListHeapAllocator>::CreateList();
template BSTListNode<BSCompanionConnection::BSCompanionMessage> * BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::CreateNode(BSCompanionConnection::BSCompanionMessage const &);
template BSTListNode<Json::Value> * BSTList<Json::Value, ::BSTListHeapAllocator>::CreateNode(Json::Value const &);
template void BSTListHeapAllocator<BSCompanionConnection::BSCompanionMessage>::Deallocate(BSTListNode<BSCompanionConnection::BSCompanionMessage> *);
template void BSTListHeapAllocator<Json::Value>::Deallocate(BSTListNode<Json::Value> *);
template void BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::DestroyList();
template void BSTList<Json::Value, ::BSTListHeapAllocator>::DestroyList();
template void BSTListNode<BSCompanionConnection::BSCompanionMessage>::DestroyT();
template void BSTListNode<Json::Value>::DestroyT();
template BSTListIterator<BSCompanionConnection::BSCompanionMessage> BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::End();
template BSCompanionConnection::BSCompanionMessage const & BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::GetFirst() const;
template Json::Value const & BSTList<Json::Value, ::BSTListHeapAllocator>::GetFirst() const;
template struct Emit<const unsigned char * (BSCompanionConnection::BSCompanionMessage::*)() const, &BSCompanionConnection::BSCompanionMessage::QData>;
template struct Emit<bool (BSCompanionConnection::BSCompanionMessage::*)() const, &BSCompanionConnection::BSCompanionMessage::QDeleteOnConsume>;
template bool BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::QEmpty() const;
template bool BSTList<Json::Value, ::BSTListHeapAllocator>::QEmpty() const;
template struct Emit<unsigned __int64 (BSCompanionConnection::BSCompanionMessage::*)() const, &BSCompanionConnection::BSCompanionMessage::QLength>;
template struct Emit<BSCompanionConnection::MESSAGE_TYPE (BSCompanionConnection::BSCompanionMessage::*)() const, &BSCompanionConnection::BSCompanionMessage::QType>;
template void BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::Remove(BSTListNode<BSCompanionConnection::BSCompanionMessage> *);
template void BSTList<Json::Value, ::BSTListHeapAllocator>::Remove(BSTListNode<Json::Value> *);
template void BSTList<BSCompanionConnection::BSCompanionMessage, ::BSTListHeapAllocator>::RemoveFirst();
template void BSTList<Json::Value, ::BSTListHeapAllocator>::RemoveFirst();
template void std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset(std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil> const &);
template void std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
