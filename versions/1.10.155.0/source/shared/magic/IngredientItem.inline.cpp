// The inline functions and templates of headers that the original's compiler wrote out for IngredientItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSChangeFlags;
class __declspec(dllexport) IngredientItem;
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) BGSSaveFormBuffer;
class __declspec(dllexport) Setting;

#include <new>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/ingredientitem.h"
#include "shared/magic/ingredientitem.local.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<unsigned __int64>(unsigned __int64 const &, unsigned int);
template unsigned int BSCRC32::CRC<unsigned __int64>(unsigned __int64 const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<unsigned __int64>(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const *, unsigned int, unsigned __int64 const &, unsigned __int64 &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (unsigned __int64 const &, unsigned __int64 const &)>(void (&)(unsigned __int64 const &, unsigned __int64 const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, unsigned int, unsigned __int64 const &, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template BSTScatterTable<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned __int64>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, unsigned __int64 const &, unsigned __int64 const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<unsigned __int64, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<unsigned __int64, unsigned __int64>::BSTSetKeyValuePolicy(unsigned __int64 const &, unsigned __int64 const &);
template ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::ConcreteObjectFormFactory(char const *);
template BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachShimFunctor<ItemPairSaver>::SetForEachShimFunctor(ItemPairSaver &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTScatterTable<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned __int64>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<unsigned __int64, unsigned __int64>::~BSTSetKeyValuePolicy();
template ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::~ConcreteObjectFormFactory();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned __int64 const &);
template struct Emit<bool (MagicItem::Data::*)(const MagicItem::Data &) const, &MagicItem::Data::operator==>;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template bool BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(unsigned __int64 const &);
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, unsigned __int64 const &, unsigned __int64 const &);
template TESForm * ConcreteFormFactory<IngredientItem, 33>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(unsigned __int64 const &, unsigned __int64 &) const;
template ENUM_FORM_ID ConcreteFormFactory<IngredientItem, 33>::GetFormID() const;
template char const * ConcreteFormFactory<IngredientItem, 33>::GetFormName() const;
template bool BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(unsigned __int64 const &) const;
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::GetObjectType() const;
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<unsigned __int64>::Hash(unsigned __int64 const &) const;
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(unsigned __int64 const &, unsigned __int64 const &);
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>::QKey() const;
template unsigned __int64 const & BSTSetKeyValuePolicy<unsigned __int64, unsigned __int64>::QKey() const;
template unsigned int BSTSetBase<BSTSetTraits<unsigned __int64, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>::QValue() const;
template unsigned __int64 const & BSTSetKeyValuePolicy<unsigned __int64, unsigned __int64>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(unsigned __int64 const &, unsigned __int64 const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>::SetValue(unsigned __int64 const &);
template void BSTSetKeyValuePolicy<unsigned __int64, unsigned __int64>::SetValue(unsigned __int64 const &);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<unsigned __int64, unsigned __int64, ::BSTSetKeyValuePolicy> const *, unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) IngredientItem::GameData(); }
#pragma inline_depth()
