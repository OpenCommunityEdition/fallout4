// The inline functions and templates of headers that the original's compiler wrote out for ContainerMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMenu;

#include "bscore/bstarray.h"
#include "bsmenu/imenu.h"
#include "shared/tesforms/objects/tesobject.h"

template int BSCompare<float>(float, float);
template BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>();
template BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::~BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>();
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
