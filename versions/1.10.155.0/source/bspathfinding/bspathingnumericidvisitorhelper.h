#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bssystem/bstsmartpointer.h"

// Lets the visitor change the numeric IDs of all elements of an array.
namespace BSPathingNumericIDVisitorHelper {

template <class T>
struct ArrayTrait {
    static void FixupNumericID(BSPathingNumericIDVisitor &arVisitor, T &arVal) { arVal.FixupNumericID(arVisitor); }
};

template <>
struct ArrayTrait<unsigned int> {
    static void FixupNumericID(BSPathingNumericIDVisitor &arVisitor, unsigned int &arVal) { arVisitor.FixupNumericID(arVal); }
};

template <class T>
struct ArrayTrait<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> > {
    static void FixupNumericID(BSPathingNumericIDVisitor &arVisitor, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> &arVal) {
        arVal->FixupNumericID(arVisitor);
    }
};

template <class T, class Allocator>
static void ArrayFixupNumericID(BSPathingNumericIDVisitor &arVisitor, BSTArray<T, Allocator> &arArray) {
    for (unsigned int i = 0; i < arArray.QSize(); ++i)
        ArrayTrait<T>::FixupNumericID(arVisitor, arArray[i]);
}

}  // namespace BSPathingNumericIDVisitorHelper
