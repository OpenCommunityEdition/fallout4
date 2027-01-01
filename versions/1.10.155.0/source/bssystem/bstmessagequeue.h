#pragma once

class ScrapHeap;
template <class T, int U> class BSTCommonStaticMessageQueue;
template <class T> class BSTCommonLLMessageQueue;
template <class T> class BSTCommonMessageQueue;
template <class T> class BSTCommonScrapHeapMessageQueue;
template <class T> class BSTFreeList;
template <class T> class BSTMessageQueue;
template <class T> struct BSScrapHeapQueueElem;
template <class T> struct BSTFreeListElem;
namespace BSTLocklessQueue { template <class T, int U, int V> class ObjMultiProdCons; }

template <class T>
class BSTMessageQueue {
public:
    typedef T MessageType;
    virtual ~BSTMessageQueue();
    virtual bool Push(const T &) = 0;
    virtual bool TryPush(const T &) = 0;
    virtual bool Pop(T &) = 0;
    virtual bool TryPop(T &) = 0;
private:
    BSTMessageQueue(const BSTMessageQueue<T> &);
public:
    BSTMessageQueue();
private:
    const BSTMessageQueue<T> & operator=(const BSTMessageQueue<T> &);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    typedef T MessageType;
private:
    virtual bool DoTryPush(const T &);
    virtual bool DoTryPop(T &);
    BSTCommonMessageQueue(const BSTCommonMessageQueue<T> &);
public:
    BSTCommonMessageQueue();
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T & aMessage);
    virtual bool TryPush(const T & aMessage);
    virtual bool Pop(T & aMessage);
    virtual bool TryPop(T & aMessage);
protected:
    bool TryLock() const;
    void Unlock() const;
private:
    const BSTCommonMessageQueue<T> & operator=(const BSTCommonMessageQueue<T> &);
    unsigned int uiLock;
};

template <class T, int U>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T> {
public:
    typedef T MessageType;
    typedef BSTLocklessQueue::ObjMultiProdCons<T, U, 0> LLQueueType;
private:
    BSTCommonStaticMessageQueue(const BSTCommonStaticMessageQueue<T, U> &);
public:
    BSTCommonStaticMessageQueue();
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T & aMessage);
    virtual bool TryPush(const T & aMessage);
    virtual bool Pop(T & aMessage);
    virtual bool TryPop(T & aMessage);
    unsigned int QCount() const;
private:
    BSTCommonStaticMessageQueue<T, U> & operator=(const BSTCommonStaticMessageQueue<T, U> &);
    // TODO QueueBuffer: its type differs between instantiations, such as char[7168]
    BSTLocklessQueue::ObjMultiProdCons<T, U, 0> * pLLQueue;
};

template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    typedef T MessageType;
    typedef BSTFreeListElem<T> ElemType;
private:
    BSTCommonLLMessageQueue(const BSTCommonLLMessageQueue<T> & apFreeList);
public:
    BSTCommonLLMessageQueue(BSTFreeList<T> * apFreeList);
    BSTCommonLLMessageQueue();
    virtual ~BSTCommonLLMessageQueue();
    void SetFreeList(BSTFreeList<T> *);
private:
    const BSTCommonLLMessageQueue<T> & operator=(const BSTCommonLLMessageQueue<T> &);
    virtual bool DoTryPush(const T & aMessage);
    virtual bool DoTryPop(T & aMessage);
    BSTFreeList<T> * pFreeList;
    BSTFreeListElem<T> * pHead;
    BSTFreeListElem<T> ** ppTail;
};

template <class T>
struct BSScrapHeapQueueElem {
    typedef BSScrapHeapQueueElem<T> ElemType;
    // TODO BSScrapHeapQueueElem: DEPENDENT BSScrapHeapQueueElem(const BSScrapHeapQueueElem<T> &)
    // TODO BSScrapHeapQueueElem: DEPENDENT BSScrapHeapQueueElem()
    // TODO ~BSScrapHeapQueueElem: DEPENDENT ~BSScrapHeapQueueElem()
private:
    const BSScrapHeapQueueElem<T> & operator=(const BSScrapHeapQueueElem<T> &);
public:
    BSScrapHeapQueueElem<T> * pNext;
    T Elem;
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T> {
public:
    typedef T MessageType;
    typedef BSScrapHeapQueueElem<T> ElemType;
    // TODO BSTCommonScrapHeapMessageQueue: DEPENDENT BSTCommonScrapHeapMessageQueue(const BSTCommonScrapHeapMessageQueue<T> &)
    // TODO BSTCommonScrapHeapMessageQueue: DEPENDENT BSTCommonScrapHeapMessageQueue(ScrapHeap *)
    // TODO BSTCommonScrapHeapMessageQueue: DEPENDENT BSTCommonScrapHeapMessageQueue()
    // TODO ~BSTCommonScrapHeapMessageQueue: DEPENDENT ~BSTCommonScrapHeapMessageQueue()
    // TODO SetScrapHeap: DEPENDENT SetScrapHeap(ScrapHeap *)
    // TODO QEmpty: DEPENDENT QEmpty()
private:
    const BSTCommonScrapHeapMessageQueue<T> & operator=(const BSTCommonScrapHeapMessageQueue<T> &);
    // TODO DoTryPush: DEPENDENT DoTryPush(const T &)
    // TODO DoTryPop: DEPENDENT DoTryPop(T &)
    ScrapHeap * pScrapHeap;
    BSScrapHeapQueueElem<T> * pHead;
    BSScrapHeapQueueElem<T> ** ppTail;
};
