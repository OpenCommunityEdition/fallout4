// The inline functions and templates of headers that the original's compiler wrote out for PipboyArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyValue;
class __declspec(dllexport) PipboyArray;

#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bstarray.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyvalue.h"

template void BSTArray<PipboyValue *, BSTArrayHeapAllocator>::ConstructItems<PipboyValue *const &>(unsigned int, unsigned int, PipboyValue *const &);
template unsigned __int64 BSBinarySerializer::Serialize<unsigned short>(unsigned short const &);
template unsigned __int64 BSBinarySerializer::Serialize<unsigned int>(unsigned int const &);
template BSTArray<PipboyValue *, BSTArrayHeapAllocator>::BSTArray<PipboyValue *, BSTArrayHeapAllocator>();
template BSTArray<PipboyValue *, BSTArrayHeapAllocator>::~BSTArray<PipboyValue *, BSTArrayHeapAllocator>();
template unsigned int BSTArray<PipboyValue *, BSTArrayHeapAllocator>::Add(PipboyValue *const &);
template unsigned int BSTArray<PipboyValue *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<PipboyValue *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PipboyValue *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<PipboyValue *, BSTArrayHeapAllocator>::Insert(unsigned int, PipboyValue *const &);
template bool BSTArray<PipboyValue *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<PipboyValue *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PipboyValue *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
