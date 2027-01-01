// The inline functions and templates of headers that the original's compiler wrote out for BSLoadedBehavior.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"

template BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::BSTSmartPointer(hkbBehaviorGraph *);

#ifdef BETAVERSION
template BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::BSTSmartPointer(BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &);
template BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::BSTSmartPointer();
#endif
