// The inline functions and templates of headers that the original's compiler wrote out for BGSAttachTechniques.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSAttachTechniques { class __declspec(dllexport) BSAttachTechnique; }
class __declspec(dllexport) NiStringsExtraData;
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) NiPointLight;
class __declspec(dllexport) BSFlattenedBoneRef;
struct __declspec(dllexport) RefAttachTechniqueInput;
class __declspec(dllexport) BSXFlags;
namespace BSAttachTechniques { struct __declspec(dllexport) AttachTechniqueInput; }
namespace BSSkin { class __declspec(dllexport) Instance; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bsstringutilities.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspsysarrayemitter.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsxflags.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistringsextradata.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/misc/bgsattachtechniques.local.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nirtti.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int AddUnique<NiPointer<NiAVObject>, BSTArrayHeapAllocator>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> &, NiPointer<NiAVObject> const &);
template NiStringsExtraData * BSBetaDyncast<NiStringsExtraData *, NiExtraData *>(NiExtraData *);
template unsigned int BSCRC32::CRC<NiPointer<NiAVObject>>(NiPointer<NiAVObject> const &, unsigned int);
template unsigned int BSCRC32::CRC<NiPointer<NiAVObject>>(NiPointer<NiAVObject> const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiPointer<NiAVObject> const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::ConstructItems<BSPSysArrayEmitter *const &>(unsigned int, unsigned int, BSPSysArrayEmitter *const &);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<NiAVObject> const &>(unsigned int, unsigned int, NiPointer<NiAVObject> const &);
template unsigned int Find<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>>, BSTArrayHeapAllocator, NiPointer<NiAVObject>>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> const &, NiPointer<NiAVObject> const &, unsigned int, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>> const &);
template unsigned int Find<NiPointer<NiAVObject>, BSTArrayHeapAllocator, NiPointer<NiAVObject>>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> const &, NiPointer<NiAVObject> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &)>(void (&)(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSAttachTechniques::BSAttachTechnique *const &)>(void (&)(BSFixedString const &, BSAttachTechniques::BSAttachTechnique *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<BGSParticleArrayAttach::AttachNodeVisitor>(NiAVObject *, BGSParticleArrayAttach::AttachNodeVisitor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<BGSParticleArrayAttach::EmitterVisitor>(NiAVObject *, BGSParticleArrayAttach::EmitterVisitor &);
template BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<NiAVObject>>::BSTArrayConstIterator(NiPointer<NiAVObject> const *);
template BSTArrayIterator<NiPointer<NiAVObject>>::BSTArrayIterator(NiPointer<NiAVObject> *);
template BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique *>::BSTDefaultScatterTable();
template BSTHashMap<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique *>>>::BSTHashMapBase();
template BSTScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template NiPointer<NiStringsExtraData>::NiPointer(NiStringsExtraData *);
template BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<NiAVObject>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<NiAVObject>>::~BSTArrayIterator();
template BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique *>::~BSTDefaultScatterTable();
template BSTHashMap<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique *>>>::~BSTHashMapBase();
template BSTScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSAttachTechniques::BSAttachTechnique *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template NiPointer<NiStringsExtraData>::~NiPointer();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template bool BSTArrayConstIterator<NiPointer<NiAVObject>>::operator!=(BSTArrayConstIterator<NiPointer<NiAVObject>> const &) const;
template BSPSysArrayEmitter *& BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPSysArrayEmitter *const & BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiAVObject const *& BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiTransform const *& BSTArray<NiTransform const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<NiAVObject> const & BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<NiPSysModifier>, NiPSysModifier *>;
template struct EmitConversion<NiPointer<NiStringsExtraData>, NiStringsExtraData *>;
template NiStringsExtraData * NiPointer<NiStringsExtraData>::operator->() const;
template NiPointer<NiAVObject> & BSTArrayIterator<NiPointer<NiAVObject>>::operator*() const;
template BSTArrayIterator<NiPointer<NiAVObject>> & BSTArrayIterator<NiPointer<NiAVObject>>::operator++();
template bool ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>>::operator()(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &) const;
template NiStringsExtraData * NiPointer<NiStringsExtraData>::Acquire(NiStringsExtraData *);
template unsigned int BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::Add(BSPSysArrayEmitter *const &);
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject> const &);
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::Add(BSFixedString &&);
template unsigned int BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>>>::GetAt(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *&) const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiPointer<NiAVObject> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *&) const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetHeadPos() const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template NiPointer<NiPSysModifier> const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetNext(void *&) const;
template unsigned int BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>::Hash(NiPointer<NiAVObject> const &) const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSAttachTechniques::BSAttachTechnique *const &);
template struct Emit<const NiPointer<NiAVObject> & (BSAttachTechniques::AttachTechniqueInput::*)() const, &BSAttachTechniques::AttachTechniqueInput::QAttaching>;
template NiPointer<NiAVObject> const & BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSAttachTechniques::BSAttachTechnique *>::QKey() const;
template NiPointer<NiAVObject> const & BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<const NiPointer<NiNode> & (BSAttachTechniques::AttachTechniqueInput::*)() const, &BSAttachTechniques::AttachTechniqueInput::QRoot>;
template BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::QValue() const;
template BSAttachTechniques::BSAttachTechnique *const & BSTScatterTableDefaultKVStorage<BSFixedString, BSAttachTechniques::BSAttachTechnique *>::QValue() const;
template BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSAttachTechniques::BSAttachTechnique *const & BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<NiStringsExtraData>::Release(NiStringsExtraData *);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>>>::Remove(NiPointer<NiAVObject> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiPointer<NiAVObject> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(NiPointer<NiAVObject> const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>>>::SetAt(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiPointer<NiAVObject> const &, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *>::SetValue(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *const &);
template BSTArrayIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::end();
template NiAVObject * NiPointer<NiAVObject>::getPtr() const;

#ifdef BETAVERSION
template BSFlattenedBoneTree * NiAssertCastHelper<BSFlattenedBoneTree, NiAVObject>(NiAVObject *);
template void BSStringUtilities::Split<BSFixedString, BSTArrayHeapAllocator>(char const *, char const *, BSTArray<BSFixedString, BSTArrayHeapAllocator> &, bool);
template bool NiPointer<NiAVObject>::operator!=(NiAVObject *) const;
#endif
