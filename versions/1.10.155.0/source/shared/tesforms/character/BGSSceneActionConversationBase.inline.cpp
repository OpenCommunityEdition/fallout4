// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionConversationBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSceneAction;
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) BGSSceneActionConversationBase;
class __declspec(dllexport) Actor;
class __declspec(dllexport) TESTopic;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESTopic const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool TESForm::InitItemT<BGSSoundOutput>(BGSSoundOutput *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESTopic>(TESTopic *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSSoundOutput, TESForm::DefaultFormIDResolver<BGSSoundOutput>>(BGSSoundOutput *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESTopic, TESForm::DefaultFormIDResolver<TESTopic>>(TESTopic *&, unsigned int &, TESForm *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESTopic const *const &, BGSScene *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESTopic const *const &, BGSScene *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTScatterTableDefaultKVStorage<TESTopic const *, BGSScene *>::BSTScatterTableDefaultKVStorage(TESTopic const *const &, BGSScene *const &);
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, TESTopic const *const &, BGSScene *const &);
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSScene *const &);
template BGSSoundOutput * TESForm::DefaultFormIDResolver<BGSSoundOutput>::operator()(unsigned int &);
template TESTopic * TESForm::DefaultFormIDResolver<TESTopic>::operator()(unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESTopic const *const &, BGSScene *const &) const;
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, TESTopic const *const &, BGSScene *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<unsigned int (BSTScatterTableDefaultHashPolicy<const TESTopic *>::*)(const TESTopic *) const, &BSTScatterTableDefaultHashPolicy<const TESTopic *>::Hash>;
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *);
template TESTopic const *const & BSTScatterTableDefaultKVStorage<TESTopic const *, BGSScene *>::QKey() const;
template TESTopic const *const & BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSScene *const & BSTScatterTableDefaultKVStorage<TESTopic const *, BGSScene *>::QValue() const;
template BGSScene *const & BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic const *, BGSScene *, BSTDefaultScatterTable<TESTopic const *, BGSScene *>>>::Remove(TESTopic const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESTopic const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESTopic const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic const *, BGSScene *, BSTDefaultScatterTable<TESTopic const *, BGSScene *>>>::SetAt(TESTopic const *const &, BGSScene *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESTopic const *const &, BGSScene *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESTopic const *, BGSScene *>::SetValue(BGSScene *const &);
template void BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>::SetValue(BGSScene *const &);
