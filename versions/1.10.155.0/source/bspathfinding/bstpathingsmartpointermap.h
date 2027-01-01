#pragma once
#include "bscore/bstarray.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSScrapArrayAllocator;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, class U, class V>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead & arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> & aspRetObject);
    bool Write(BSPathingStreamWrite & arStream, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> & aspObject);
private:
    bool GetAt(T * const & arpPtr1, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> & aspPtr2) const;
    void SetAt(T * const & arpPtr1, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> & aspPtr2);
    BSTArray<BSTTuple<T *, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> PointerTupleArray;
};
