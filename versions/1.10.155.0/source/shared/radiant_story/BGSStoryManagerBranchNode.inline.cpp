// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryManagerBranchNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSStoryManagerNodeBase;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/radiant_story/bgsstorymanagerbranchnode.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"

template void BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::ConstructItems<BGSStoryManagerNodeBase *const &>(unsigned int, unsigned int, BGSStoryManagerNodeBase *const &);
template unsigned int Find<BGSStoryManagerNodeBase *, ArrayEqualFunctor<BGSStoryManagerNodeBase *, BGSStoryManagerNodeBase *>, BSTArrayHeapAllocator, BGSStoryManagerNodeBase *>(BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator> const &, BGSStoryManagerNodeBase *const &, unsigned int, ArrayEqualFunctor<BGSStoryManagerNodeBase *, BGSStoryManagerNodeBase *> const &);
template unsigned int Find<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator, BGSStoryManagerNodeBase *>(BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator> const &, BGSStoryManagerNodeBase *const &);
template ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::ConcreteFormFactory(char const *);
template ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::~ConcreteFormFactory<BGSStoryManagerBranchNode, 116>();
template BGSStoryManagerNodeBase *& BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSStoryManagerNodeBase *const & BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BGSStoryManagerNodeBase *, BGSStoryManagerNodeBase *>::operator()(BGSStoryManagerNodeBase *const &, BGSStoryManagerNodeBase *const &) const;
template unsigned int BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::Add(BGSStoryManagerNodeBase *const &);
template unsigned int BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::AddUninitialized();
template TESForm * ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::GetFormID() const;
template char const * ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::GetFormName() const;
template bool BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSStoryManagerNodeBase *const &);
template bool BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
