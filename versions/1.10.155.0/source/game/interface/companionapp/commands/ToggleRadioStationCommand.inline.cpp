// The inline functions and templates of headers that the original's compiler wrote out for ToggleRadioStationCommand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataManager;
class __declspec(dllexport) PipboyRadioController;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyradiocontroller.h"
#include "game/interface/pipboyvalue.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template PipboyPrimitiveValue<float> * BSBetaDyncast<PipboyPrimitiveValue<float> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<bool> * BSBetaDyncast<PipboyPrimitiveValue<bool> *, PipboyValue *>(PipboyValue *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<PipboyValue *>(BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, PipboyValue *&) const;
template PipboyPrimitiveValue<float> const * PipboyObject::GetPrimitiveMember<float>(BSFixedString const &) const;
template PipboyPrimitiveValue<bool> const * PipboyObject::GetPrimitiveMember<bool>(BSFixedString const &) const;
template struct EmitConversion<PipboyPrimitiveValue<float>, float>;
template struct EmitConversion<PipboyPrimitiveValue<bool>, bool>;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, PipboyValue *, BSTDefaultScatterTable<BSFixedString, PipboyValue *>>>::GetAt(BSFixedString const &, PipboyValue *&) const;
template BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, PipboyValue *&) const;
template BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, PipboyValue *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template PipboyValue *const & BSTScatterTableDefaultKVStorage<BSFixedString, PipboyValue *>::QValue() const;
template PipboyValue *const & BSTScatterTableEntry<BSFixedString, PipboyValue *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
