#pragma once
#include <intrin.h>
#include "bscore/bstarray.h"

// An array that several owners share: the last DecRefCount deletes it.
template <class T, class U>
class BSTArrayRefCounted : public BSTArray<T, U> {
public:
    BSTArrayRefCounted() : m_uiRefCount(0) {}
    BSTArrayRefCounted(unsigned int auiReserveSize, unsigned int auiInitialSize)
        : BSTArray<T, U>(auiReserveSize, auiInitialSize), m_uiRefCount(0) {}

    ~BSTArrayRefCounted() {
        this->Clear(true);
        m_uiRefCount = 0;
    }

    template <class TargetType, class TargetAllocator>
    void CopyTo(BSTArrayRefCounted<TargetType, TargetAllocator> &arTarget) const {
        BSTArray<T, U>::CopyTo(static_cast<BSTArray<TargetType, TargetAllocator> &>(arTarget));
    }

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<volatile long *>(&m_uiRefCount)); }

    void DecRefCount() {
        if (_InterlockedDecrement(reinterpret_cast<volatile long *>(&m_uiRefCount)) == 0)
            delete this;
    }

protected:
    BSTArrayRefCounted(const BSTArrayRefCounted<T, U> &);

private:
    volatile unsigned int m_uiRefCount;
};
