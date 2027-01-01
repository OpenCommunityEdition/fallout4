// The inline functions and templates of headers that the original's compiler wrote out for BSPrecomputedNavmeshInfoPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bsprecomputednavmeshinfopath.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &);
template BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>::BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>();
template BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &&);
template BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>::~BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>();
template unsigned int BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &&);
