// The inline functions and templates of headers that the original's compiler wrote out for BGSCameraPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSCameraPath;
class __declspec(dllexport) BGSCameraShot;

#include "bscore/bssimplelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESForm *>(BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESForm *const &, TESForm *&) const;
template BSSimpleList<BGSCameraShot *>::BSSimpleList(BGSCameraShot *const &);
template BSSimpleList<BGSCameraShot *>::BSSimpleList();
template ConcreteFormFactory<BGSCameraPath, 100>::ConcreteFormFactory(char const *);
template NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::NiTLargeArray(unsigned int, unsigned int);
template NiTLargePrimitiveArray<TESForm *>::NiTLargePrimitiveArray(unsigned int, unsigned int);
template BSSimpleList<BGSCameraShot *>::~BSSimpleList();
template ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory();
template NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::~NiTLargeArray();
template NiTLargePrimitiveArray<TESForm *>::~NiTLargePrimitiveArray();
template void BSSimpleList<BGSCameraShot *>::AddHead(BGSCameraShot *const &, BSSimpleList<BGSCameraShot *> * (*)(BGSCameraShot *, void *), void *);
template void BSSimpleList<BGSCameraShot *>::AddTail(BGSCameraShot *const &, BSSimpleList<BGSCameraShot *> * (*)(BGSCameraShot *, void *), void *);
template bool BSTHashMapBase<BSTHashMapTraits<TESForm *, TESForm *, BSTDefaultScatterTable<TESForm *, TESForm *>>>::GetAt(TESForm *const &, TESForm *&) const;
template BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESForm *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESForm *const &, TESForm *&) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSCameraPath, 100>::GetFormID() const;
template char const * ConcreteFormFactory<BGSCameraPath, 100>::GetFormName() const;
template BGSCameraShot *const & BSSimpleList<BGSCameraShot *>::GetItem() const;
template BSSimpleList<BGSCameraShot *> * BSSimpleList<BGSCameraShot *>::GetNext() const;
template struct Emit<BSSimpleList<BGSCameraShot *> * (BGSCameraPath::*)(), &BGSCameraPath::GetShotList>;
template BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESForm *, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template bool BSSimpleList<BGSCameraShot *>::IsEmpty() const;
template TESForm * NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::RemoveAt(unsigned int);
template void BSSimpleList<BGSCameraShot *>::SetItem(BGSCameraShot *const &);
