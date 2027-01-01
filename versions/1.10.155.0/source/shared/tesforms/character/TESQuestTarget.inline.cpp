// The inline functions and templates of headers that the original's compiler wrote out for TESQuestTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingActorAttributes;

#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathmanager.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>();
template bool BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>::operator==(BSActorPathingMessageQueue const *) const;
template bool BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>::operator!=(BSActorPathingMessageQueue const *) const;
template void BSTSmartPointerIntrusiveRefCount<BSPathingLockData>::Release(BSPathingLockData *);
