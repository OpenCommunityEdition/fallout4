// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/packagetarget.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"

template bool TESFile::GetChunkDataStruct<PACK_TARG_FILE>(PACK_TARG_FILE &);
template bool TESFile::GetChunkDataStruct<PACK_TARG_FILE_ALT>(PACK_TARG_FILE_ALT &);
template BGSNamedPackageData<IAITarget>::BGSNamedPackageData();
template BGSNamedPackageData<IPackageData>::BGSNamedPackageData();
template BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::BGSNamedPackageData();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>(BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template BGSNamedPackageData<IAITarget>::~BGSNamedPackageData();
template BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
template BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::~BGSNamedPackageData();
template IBSTCreator<IPackageData>::~IBSTCreator();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>, 256>::Allocate(unsigned int) const;
template bool BGSNamedPackageData<IAITarget>::Compare(IPackageData const *) const;
template bool BGSNamedPackageData<IPackageData>::Compare(IPackageData const *) const;
template bool BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Compare(IPackageData const *) const;
template void BGSNamedPackageData<IAITarget>::Copy(IPackageData const *);
template void BGSNamedPackageData<IPackageData>::Copy(IPackageData const *);
template void BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Copy(IPackageData const *);
template void BSTCreateFactoryManager<BSFixedString, IAIWorldLocation, 16>::Destroy(BSFixedString const &, IAIWorldLocation const *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BGSNamedPackageData<IAITarget>::InitItem(TESForm *);
template void BGSNamedPackageData<IPackageData>::InitItem(TESForm *);
template void BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::InitItem(TESForm *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> *);
template void BGSNamedPackageData<IAITarget>::Load(TESFile *);
template void BGSNamedPackageData<IPackageData>::Load(TESFile *);
template void BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Load(TESFile *);
template bool BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<IPackageData> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::SetAtImpl(BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>>, 256>>::SetTableCounters(unsigned int);
template void BGSNamedPackageData<IPackageData>::SetUserFlag(bool);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::SetValue(IBSTCreator<IPackageData> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<IPackageData> const *const &);
