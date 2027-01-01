#pragma once
#include "bscore/bstarray.h"

class BSTArrayHeapAllocator;
template <class T, class U> class BSTArrayRefCounted;

template <class T, class U>
class BSTArrayRefCounted : public BSTArray<T, BSTArrayHeapAllocator> {
protected:
    BSTArrayRefCounted(const BSTArrayRefCounted<T, BSTArrayHeapAllocator> &);
public:
    BSTArrayRefCounted(unsigned int, unsigned int);
    BSTArrayRefCounted();
    ~BSTArrayRefCounted();
    void IncRefCount();
    void DecRefCount();
private:
    unsigned int m_uiRefCount;
};
