// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshInfoMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

template BSTSingletonExplicit<BSNavmeshInfoMap>::BSTSingletonExplicit<BSNavmeshInfoMap>();
template BSTSingletonExplicit<BSNavmeshInfoMap>::~BSTSingletonExplicit<BSNavmeshInfoMap>();
template BSPathingDoor & BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator*() const;
