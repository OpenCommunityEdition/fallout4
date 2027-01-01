// The inline functions and templates of headers that the original's compiler wrote out for BGSGrassManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiCloningProcess;
namespace BSResource { struct __declspec(dllexport) ID; }
namespace BSResource { class __declspec(dllexport) Location; }
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) TESObjectLAND;
namespace BSResource { class __declspec(dllexport) StreamBase; }
class __declspec(dllexport) NiPoint4;
namespace BSResource { class __declspec(dllexport) IEntryDB; }
class __declspec(dllexport) BSMultiStreamInstanceTriShape;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) BSShaderProperty;
namespace BSResource { struct __declspec(dllexport) EntryBase; }
struct __declspec(dllexport) BSIOStreamTraits;
class __declspec(dllexport) BSGrassShaderProperty;
class __declspec(dllexport) NiAVObject;

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsinstancetrishape.h"
#include "bsmain/bsiostream.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesland.h"

template unsigned int BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::Add<BSInstanceTriShape *>(BSInstanceTriShape *);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::ConstructItems<BSInstanceTriShape *>(unsigned int, unsigned int, BSInstanceTriShape *);
template void BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (NiObject *const &, NiObject *const &)>(void (&)(NiObject *const &, NiObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (NiObject *const &, bool const &)>(void (&)(NiObject *const &, bool const &), bool);
template BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<48> *);
template BSTScatterTable<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::BSTScatterTable<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>();
template BSTScatterTable<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::BSTScatterTable<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableDefaultHashPolicy<NiObject *>::BSTScatterTableDefaultHashPolicy<NiObject *>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>();
template NiPointer<BSInstanceTriShape>::NiPointer(BSInstanceTriShape *);
template NiPointer<BSInstanceTriShape>::NiPointer<BSInstanceTriShape>();
template BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>();
template BSTHashMap<NiObject *, NiObject *, NiCloningProcess::TableType>::~BSTHashMap<NiObject *, NiObject *, NiCloningProcess::TableType>();
template BSTHashMap<NiObject *, bool, NiCloningProcess::TableType>::~BSTHashMap<NiObject *, bool, NiCloningProcess::TableType>();
template BSTHashMapBase<BSTHashMapTraits<NiObject *, NiObject *, NiCloningProcess::TableType<NiObject *, NiObject *>>>::~BSTHashMapBase<BSTHashMapTraits<NiObject *, NiObject *, NiCloningProcess::TableType<NiObject *, NiObject *>>>();
template BSTHashMapBase<BSTHashMapTraits<NiObject *, bool, NiCloningProcess::TableType<NiObject *, bool>>>::~BSTHashMapBase<BSTHashMapTraits<NiObject *, bool, NiCloningProcess::TableType<NiObject *, bool>>>();
template BSTScatterTable<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::~BSTScatterTable<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>();
template BSTScatterTable<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::~BSTScatterTable<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableDefaultHashPolicy<NiObject *>::~BSTScatterTableDefaultHashPolicy<NiObject *>();
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>();
template NiPointer<BSInstanceTriShape>::~NiPointer<BSInstanceTriShape>();
template NiCloningProcess::TableType<NiObject *, NiObject *>::~TableType<NiObject *, NiObject *>();
template NiCloningProcess::TableType<NiObject *, bool>::~TableType<NiObject *, bool>();
template BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::operator=(BSMultiStreamInstanceTriShape *);
template NiPointer<BSInstanceTriShape> & NiPointer<BSInstanceTriShape>::operator=(BSInstanceTriShape *);
template NiPointer<NiProperty> & NiPointer<NiProperty>::operator=(NiProperty *);
template bool BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool NiPointer<BSInstanceTriShape>::operator==(BSInstanceTriShape *) const;
template BSMultiStreamInstanceTriShape::InstanceGroup *const & BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<BSInstanceTriShape> & BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMultiStreamInstanceTriShape * BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::operator->() const;
template BSInstanceTriShape * NiPointer<BSInstanceTriShape>::operator->() const;
template BSMultiStreamInstanceTriShape * BSTSmartPointerGamebryoRefCount<BSMultiStreamInstanceTriShape>::Acquire(BSMultiStreamInstanceTriShape *);
template BSInstanceTriShape * NiPointer<BSInstanceTriShape>::Acquire(BSInstanceTriShape *);
template NiProperty * NiPointer<NiProperty>::Acquire(NiProperty *);
template unsigned int BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<48>::Allocate(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *) const;
template unsigned int volatile BSTAtomicValue<unsigned int volatile>::Decrement();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int volatile BSTAtomicValue<unsigned int volatile>::Increment();
template unsigned int BSTAtomicValue<unsigned int>::Increment();
template bool BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::NoOpFunctor(NiObject *const &, NiObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::NoOpFunctor(NiObject *const &, bool const &);
template unsigned int BSTSmallArrayHeapAllocator<48>::QAllocSize() const;
template NiObject *const & BSTScatterTableDefaultKVStorage<NiObject *, NiObject *>::QKey() const;
template NiObject *const & BSTScatterTableDefaultKVStorage<NiObject *, bool>::QKey() const;
template NiObject *const & BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::QKey() const;
template NiObject *const & BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template NiObject *const & BSTScatterTableDefaultKVStorage<NiObject *, NiObject *>::QValue() const;
template bool const & BSTScatterTableDefaultKVStorage<NiObject *, bool>::QValue() const;
template NiObject *const & BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool const & BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<48>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerGamebryoRefCount<BSMultiStreamInstanceTriShape>::Release(BSMultiStreamInstanceTriShape *);
template void NiPointer<BSInstanceTriShape>::Release(BSInstanceTriShape *);
template void NiPointer<NiProperty>::Release(NiProperty *);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
