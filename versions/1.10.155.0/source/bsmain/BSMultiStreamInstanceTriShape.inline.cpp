// The inline functions and templates of headers that the original's compiler wrote out for BSMultiStreamInstanceTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInstanceTriShape;
class __declspec(dllexport) BSMultiStreamInstanceTriShape;

#include <new>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsinstancetrishape.h"
#include "bsmain/bsmultistreaminstancetrishape.h"

template unsigned int BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::Add<BSMultiStreamInstanceTriShape *, BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArray<unsigned int, BSTArrayHeapAllocator> *>(BSMultiStreamInstanceTriShape *, BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArray<unsigned int, BSTArrayHeapAllocator> *);
template void BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::ConstructItems<BSMultiStreamInstanceTriShape::InstanceGroup *const &>(unsigned int, unsigned int, BSMultiStreamInstanceTriShape::InstanceGroup *const &);
template void BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::ConstructItems<BSMultiStreamInstanceTriShape *, BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArray<unsigned int, BSTArrayHeapAllocator> *>(unsigned int, unsigned int, BSMultiStreamInstanceTriShape *, BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArray<unsigned int, BSTArrayHeapAllocator> *);
template unsigned int Find<BSMultiStreamInstanceTriShape::InstanceGroup *, ArrayEqualFunctor<BSMultiStreamInstanceTriShape::InstanceGroup *, BSMultiStreamInstanceTriShape::InstanceGroup *>, BSTArrayHeapAllocator, BSMultiStreamInstanceTriShape::InstanceGroup *>(BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator> const &, BSMultiStreamInstanceTriShape::InstanceGroup *const &, unsigned int, ArrayEqualFunctor<BSMultiStreamInstanceTriShape::InstanceGroup *, BSMultiStreamInstanceTriShape::InstanceGroup *> const &);
template unsigned int Find<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator, BSMultiStreamInstanceTriShape::InstanceGroup *>(BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator> const &, BSMultiStreamInstanceTriShape::InstanceGroup *const &);
template BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::~BSTArray();
template BSMultiStreamInstanceTriShape::InstanceGroup *& BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMultiStreamInstanceTriShape::GroupAttachTask & BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<BSMultiStreamInstanceTriShape::InstanceGroup *, BSMultiStreamInstanceTriShape::InstanceGroup *>::operator()(BSMultiStreamInstanceTriShape::InstanceGroup *const &, BSMultiStreamInstanceTriShape::InstanceGroup *const &) const;
template unsigned int BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::Add(BSMultiStreamInstanceTriShape::InstanceGroup *const &);
template unsigned int BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, BSMultiStreamInstanceTriShape * a0, BSMultiStreamInstanceTriShape::InstanceGroup * a1, BSTArray<unsigned int, BSTArrayHeapAllocator> * a2) { ::new (p) BSMultiStreamInstanceTriShape::GroupAttachTask(a0, a1, a2); }
#pragma inline_depth()
