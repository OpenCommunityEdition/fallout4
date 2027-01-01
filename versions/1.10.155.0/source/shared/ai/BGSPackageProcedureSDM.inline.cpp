// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageProcedureSDM.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureTreeBranch;
class __declspec(dllexport) BGSProcedureTreeConditionalItem;
class __declspec(dllexport) BGSProcedureTreeOneChildExecState;
class __declspec(dllexport) BGSProcedureTreeRandom;
class __declspec(dllexport) BGSProcedureTreeSequenceExecState;
class __declspec(dllexport) BGSProcedureTreeSimultaneous;
class __declspec(dllexport) BGSProcedureTreeSimultaneousExecState;
class __declspec(dllexport) BGSProcedureTreeStackedExecState;
class __declspec(dllexport) BGSProcedureTreeRandomExecState;
class __declspec(dllexport) BGSAIWorldLocationInteriorCell;
class __declspec(dllexport) BGSAIWorldLocationPointRadius;
class __declspec(dllexport) BGSAIWorldLocationPrimitive;
class __declspec(dllexport) BGSAIWorldLocationRefRadius;

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationcell.h"
#include "shared/ai/bgsaiworldlocationpointradius.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/ai/bgsproceduretree.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaiworldlocation.h"

template AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>::AutoRegisterFactory(BSFixedString const &);
template BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>();
template BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>();
template BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>();
template BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>();
template BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>();
template BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::BSTArrayConstIterator(BGSProcedureTreeSimultaneousExecState::ChildInfo const *);
template BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::BSTArrayIterator(BGSProcedureTreeSimultaneousExecState::ChildInfo *);
template BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>();
template BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>();
template BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>();
template BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAIWorldLocation> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<IAIWorldLocation> const *const &);
template IBSTCreator<IAIWorldLocation>::IBSTCreator<IAIWorldLocation>();
template AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>::~AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>();
template AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>::~AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>();
template AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>::~AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>();
template AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>::~AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>();
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>::~AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>();
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>::~AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>();
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>::~AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>();
template AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>::~AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>();
template BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::~BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>();
template BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::~BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>();
template BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::~BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>();
template BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::~BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>();
template BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::~BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>();
template BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::~BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::~BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>();
template BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::~BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>();
template BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::~BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>();
template BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::~BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>();
template BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::~BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>();
template BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::~BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>();
template IBSTCreator<IAIWorldLocation>::~IBSTCreator<IAIWorldLocation>();
template bool BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::operator!=(BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> const &) const;
template BGSProcedureTreeSimultaneousExecState::ChildInfo const & BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::operator*() const;
template BGSProcedureTreeSimultaneousExecState::ChildInfo & BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::operator*() const;
template BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> & BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::operator++();
template BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> & BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo>::operator++();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>, 16>::Allocate(unsigned int) const;
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<IAIWorldLocation> const *const &);
template IAIWorldLocation * BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::Create() const;
template IAIWorldLocation * BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::Create() const;
template IAIWorldLocation * BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::Create() const;
template IAIWorldLocation * BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::Create() const;
template void BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::Destroy(IAIWorldLocation const *) const;
template void BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::Destroy(IAIWorldLocation const *) const;
template void BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::Destroy(IAIWorldLocation const *) const;
template void BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::Destroy(IAIWorldLocation const *) const;
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::InitSDM(BSFixedString const &);
template void BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::InitSDM(BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *);
template BSFixedString const & BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::QType() const;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::QTypeS();
template BSFixedString const & BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::QTypeS();
template bool BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<IAIWorldLocation> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAIWorldLocation> const *>>>::SetAt(BSFixedString const &, IBSTCreator<IAIWorldLocation> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::SetAtImpl(BSFixedString const &, IBSTCreator<IAIWorldLocation> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAIWorldLocation> const *, 16, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>>, 16>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAIWorldLocation> const *>::SetValue(IBSTCreator<IAIWorldLocation> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<IAIWorldLocation> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<IAIWorldLocation> const *const &);
template BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSProcedureTreeSimultaneousExecState::ChildInfo> BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::end() const;
