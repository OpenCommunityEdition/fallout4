// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_ExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ExtraRadioReceiver;
namespace TESObjectACTIDefs { struct __declspec(dllexport) RadioReceiverData; }
class __declspec(dllexport) ExtraActorCause;
class __declspec(dllexport) MultiBoundMarkerData;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) NiIntegerExtraData;
class __declspec(dllexport) ExtraLock;
class __declspec(dllexport) BGSForcedLocRefType;
class __declspec(dllexport) TESWorldSpace;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) BGSEncounterZone;
class __declspec(dllexport) BSAttachRefController;
class __declspec(dllexport) BSShadowLight;
#ifdef BETAVERSION
namespace BSCurrent { class __declspec(dllexport) Action; }
#endif

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsxflags.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bsattachrefcontroller.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_extradata.local.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bsmain/bscurrent.h"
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

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, bool &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR *const &, bool &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, bool const &)>(void (&)(unsigned int const &, bool const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESObjectREFR *const &, bool const &)>(void (&)(TESObjectREFR *const &, bool const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESObjectREFR *const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScrapScatterTable<unsigned int, bool>::BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<TESObjectREFR *, bool>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScrapScatterTable<unsigned int, bool>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, bool, BSTDefaultScrapScatterTable<TESObjectREFR *, bool>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<TESObjectREFR *, bool>::BSTScatterTableDefaultKVStorage(TESObjectREFR *const &, bool const &);
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR *const &, bool const &);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, bool>::BSTScrapHashMap();
template BSTScrapHashMap<TESObjectREFR *, bool>::BSTScrapHashMap();
template BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ExtraAnimSounds::SoundData *);
template NiPointer<BSXFlags>::NiPointer(NiPointer<BSXFlags> const &);
template NiPointer<BSXFlags>::NiPointer(BSXFlags *);
template BSTDefaultScrapScatterTable<unsigned int, bool>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<TESObjectREFR *, bool>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScrapScatterTable<unsigned int, bool>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, bool, BSTDefaultScrapScatterTable<TESObjectREFR *, bool>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, bool>::~BSTScrapHashMap();
template BSTScrapHashMap<TESObjectREFR *, bool>::~BSTScrapHashMap();
template NiPointer<BSXFlags>::~NiPointer();
template NiPointer<BSXFlags> & NiPointer<BSXFlags>::operator=(BSXFlags *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template struct EmitConversion<NiPointer<BSXFlags>, BSXFlags *>;
template BSXFlags * NiPointer<BSXFlags>::operator->() const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSXFlags * NiPointer<BSXFlags>::Acquire(BSXFlags *);
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScrapScatterTable<unsigned int, bool>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR *const &, bool const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *);
template BGSLocationRefType *const & BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScrapScatterTable<unsigned int, bool>>>::GetAt(unsigned int const &, bool &) const;
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, bool, BSTDefaultScrapScatterTable<TESObjectREFR *, bool>>>::GetAt(TESObjectREFR *const &, bool &) const;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESObjectREFR *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, bool &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESObjectREFR *const &, bool &) const;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::IsSkyMarker>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESObjectREFR *const &, bool const &);
template TESObjectREFR *const & BSTScatterTableDefaultKVStorage<TESObjectREFR *, bool>::QKey() const;
template TESObjectREFR *const & BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<TESObjectREFR *, bool>::QValue() const;
template bool const & BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSXFlags>::Release(BSXFlags *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>>>::Remove(BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScrapScatterTable<unsigned int, bool>>>::SetAt(unsigned int const &, bool const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, bool, BSTDefaultScrapScatterTable<TESObjectREFR *, bool>>>::SetAt(TESObjectREFR *const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, bool const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESObjectREFR *const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESObjectREFR *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<TESObjectREFR *, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);

#ifdef BETAVERSION
template TESObjectREFR & mustDerefHelper::mustDerefT<TESObjectREFR>(TESObjectREFR *, char const *);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const BSFixedString & a0, unsigned int a1) { ::new (p) ExtraAnimSounds::SoundData(a0, a1); }
#pragma inline_depth()
