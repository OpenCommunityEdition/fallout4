#pragma once
#include "bscore/bsnonreentrantspinlock.h"

namespace BSResource { template <class T, int U> struct EntryBucketQueue; template <class T> struct EntryQueue; }

namespace BSResource {

template <class T>
struct EntryQueue {
private:
    EntryQueue(const BSResource::EntryQueue<T> &);
public:
    EntryQueue();
    ~EntryQueue();
    void Push(T * apEntry);
    void Join(T * apHead, T ** appTail);
    bool Pop(T *& arpEntry);
    bool LoosePeek() const;
    bool PopAll(T *& arpHead, T **& arppTail);
private:
    const BSResource::EntryQueue<T> & operator=(const BSResource::EntryQueue<T> &);
    BSNonReentrantSpinLock Lock;
    T * pHead;
    T ** ppTail;
};

template <class T, int U>
struct EntryBucketQueue {
    typedef BSResource::EntryQueue<T> QueueType;
private:
    unsigned int UpdateStep();
    EntryBucketQueue(const BSResource::EntryBucketQueue<T, U> &);
public:
    EntryBucketQueue();
    ~EntryBucketQueue();
    void PushAbsolute(T * apEntry, unsigned int auiBucket);
    void JoinAbsolute(T * apHead, T ** appTail, unsigned int auiBucket);
    void Push(T * apEntry, unsigned int auiStepDelay);
    void Join(T *, T **, unsigned int);
    void MergeBucketsFromTo(unsigned int, unsigned int);
    void MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);
private:
    const BSResource::EntryBucketQueue<T, U> & operator=(const BSResource::EntryBucketQueue<T, U> &);
    BSResource::EntryQueue<T> Buckets[U];
    volatile unsigned int uiStep;
};

}  // namespace BSResource
