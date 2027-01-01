// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IPackageData;
class __declspec(dllexport) IAITarget;
class __declspec(dllexport) IAIWorldLocationHandle;
class __declspec(dllexport) BGSPackageDataRefOLD;
class __declspec(dllexport) BGSPackageDataBool;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BGSPackageDataLocationWrapper const * BSBetaDyncast<BGSPackageDataLocationWrapper const *, IPackageData const *>(IPackageData const *);
template bool TESFile::GetChunkDataStruct<PACK_TARG_FILE>(PACK_TARG_FILE &);
template bool TESFile::GetChunkDataStruct<PACK_TARG_FILE_ALT>(PACK_TARG_FILE_ALT &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, IBSTCreator<IPackageData> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor>(BSFixedString const &, IBSTCreator<IPackageData> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor &);
template AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSPackageDataLocation, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSNamedPackageData<IAITarget>::BGSNamedPackageData();
template BGSNamedPackageData<IPackageData>::BGSNamedPackageData();
template BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::BGSNamedPackageData();
template BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::BGSPackageDataBasicTemplate();
template BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::BGSPackageDataPointerTemplate();
template BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::BGSPackageDataPointerTemplate();
template BSTDerivedCreator<BGSPackageDataBool, IPackageData>::BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataInt, IPackageData>::BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataLocation, IPackageData>::BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template IBSTCreator<IPackageData>::IBSTCreator();
template AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSPackageDataLocation, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template BGSNamedPackageData<IAITarget>::~BGSNamedPackageData();
template BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
template BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::~BGSNamedPackageData();
template BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::~BGSPackageDataBasicTemplate();
template BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::~BGSPackageDataBasicTemplate();
template BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::~BGSPackageDataBasicTemplate();
template BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::~BGSPackageDataPointerTemplate();
template BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::~BGSPackageDataPointerTemplate();
template BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::~BGSPackageDataSaveableTemplate();
template BGSPackageDataSaveableTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::~BGSPackageDataSaveableTemplate();
template BSTDerivedCreator<BGSPackageDataBool, IPackageData>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataInt, IPackageData>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataLocation, IPackageData>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>::~BSTDerivedCreator();
template IBSTCreator<IPackageData>::~IBSTCreator();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<IPackageData> const *const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>, 256>::Allocate(unsigned int) const;
template bool BGSNamedPackageData<IAITarget>::Compare(IPackageData const *) const;
template bool BGSNamedPackageData<IPackageData>::Compare(IPackageData const *) const;
template bool BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Compare(IPackageData const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template void BGSNamedPackageData<IAITarget>::Copy(IPackageData const *);
template void BGSNamedPackageData<IPackageData>::Copy(IPackageData const *);
template void BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Copy(IPackageData const *);
template void BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::Copy(IPackageData const *);
template void BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::Copy(IPackageData const *);
template void BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::Copy(IPackageData const *);
template void BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::Copy(IPackageData const *);
template void BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Copy(IPackageData const *);
template IPackageData * BSTDerivedCreator<BGSPackageDataBool, IPackageData>::Create() const;
template IPackageData * BSTDerivedCreator<BGSPackageDataLocation, IPackageData>::Create() const;
template IPackageData * BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::Create() const;
template IPackageData * BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>::Create() const;
template void BSTCreateFactoryManager<BSFixedString, IAIWorldLocation, 16>::Destroy(BSFixedString const &, IAIWorldLocation const *);
template void BSTDerivedCreator<BGSPackageDataBool, IPackageData>::Destroy(IPackageData const *) const;
template void BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::Destroy(IPackageData const *) const;
template void BSTDerivedCreator<BGSPackageDataInt, IPackageData>::Destroy(IPackageData const *) const;
template void BSTDerivedCreator<BGSPackageDataLocation, IPackageData>::Destroy(IPackageData const *) const;
template void BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::Destroy(IPackageData const *) const;
template void BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::Destroy(IPackageData const *) const;
template void BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>::Destroy(IPackageData const *) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BGSNamedPackageData<IAITarget>::InitItem(TESForm *);
template void BGSNamedPackageData<IPackageData>::InitItem(TESForm *);
template void BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::InitItem(TESForm *);
template void BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::InitItem(TESForm *);
template void BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::InitItem(TESForm *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::InternalLoad(TESFile *);
template void BGSPackageDataSaveableTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::InternalLoad(TESFile *);
template void BGSNamedPackageData<IAITarget>::Load(TESFile *);
template void BGSNamedPackageData<IPackageData>::Load(TESFile *);
template void BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::Load(TESFile *);
template void BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::Load(TESFile *);
template void BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::Load(TESFile *);
template void BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::Load(TESFile *);
template void BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::Load(TESFile *);
template void BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Load(TESFile *);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::QData() const;
template PackageLocation * BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::QData() const;
template BSFixedString const & BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::QType() const;
template BSFixedString const & BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::QType() const;
template BSFixedString const & BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::QType() const;
template BSFixedString const & BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::QType() const;
template BSFixedString const & BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::QType() const;
template BSFixedString const & BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::QTypeS();
template BSFixedString const & BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::QTypeS();
template bool BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<IPackageData> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IPackageData> const *>>>::SetAt(BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAtImpl(BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetTableCounters(unsigned int);
template void BGSNamedPackageData<IPackageData>::SetUserFlag(bool);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::SetValue(IBSTCreator<IPackageData> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<IPackageData> const *const &);
template bool BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, kPackageDataRefTypeName, 0>::Validate(BGSPackageDataValidationContext &) const;
template bool BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::Validate(BGSPackageDataValidationContext &) const;
template bool BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::Validate(BGSPackageDataValidationContext &) const;
template bool BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::Validate(BGSPackageDataValidationContext &) const;
template bool BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Validate(BGSPackageDataValidationContext &) const;
