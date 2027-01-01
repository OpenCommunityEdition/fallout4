// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureTreeProcedure;
class __declspec(dllexport) BGSProcedureTreeRandomExecState;
class __declspec(dllexport) BGSProcedureTreeOneChildExecState;
class __declspec(dllexport) BGSProcedureTreeBranch;
class __declspec(dllexport) BGSProcedureTreeConditionalItem;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BGSProcedureTreeSequenceExecState;
class __declspec(dllexport) BGSProcedureTreeStackedExecState;

#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/bgsproceduretree.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/fileio/tesfile.h"

template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::ConstructItems<BGSProcedureTreeSimultaneousExecState::ChildInfo const &>(unsigned int, unsigned int, BGSProcedureTreeSimultaneousExecState::ChildInfo const &);
template unsigned int Find<BGSProcedureTreeSimultaneousExecState::ChildInfo, BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor, BSTArrayHeapAllocator, unsigned int>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor const &);
template bool TESFile::GetChunkDataStruct<BGSProcedureTreeBranch::PROCEDURE_TREE_BRANCH_DATA>(BGSProcedureTreeBranch::PROCEDURE_TREE_BRANCH_DATA &);
template unsigned int SortedInsert<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> &, BGSProcedureTreeSimultaneousExecState::ChildInfo const &);
template BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::BGSTypedItem();
template BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::~BGSTypedItem();
template BGSProcedureTreeSimultaneousExecState::ChildInfo & BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSProcedureTreeSimultaneousExecState::ChildInfo const & BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::Insert(unsigned int, BGSProcedureTreeSimultaneousExecState::ChildInfo const &);
template bool BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSFixedString const & BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::QType() const;
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
