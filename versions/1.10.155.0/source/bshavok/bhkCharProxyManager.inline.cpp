// The inline functions and templates of headers that the original's compiler wrote out for bhkCharProxyManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> & BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::operator[](unsigned int);
