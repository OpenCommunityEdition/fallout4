// The inline functions and templates of headers that the original's compiler wrote out for BGSConveyorBelt.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFlattenedBoneRef;
class __declspec(dllexport) InitActionI;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSUtilities;
class __declspec(dllexport) hkReferencedObject;

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"
#include "shared/extradata/extrainitactions.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, IBSTCreator<InitActionI> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor>(unsigned int const &, IBSTCreator<InitActionI> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor &);
template BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<InitActionI> const *>::BSTScatterTableDefaultKVStorage(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<InitActionI> const *const &);
template hkFlags<void, int>::hkFlags();
template IBSTCreator<InitActionI>::~IBSTCreator();
template void hkEnum<hknpSurfaceVelocity::Space, unsigned char>::operator=(hknpSurfaceVelocity::Space);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<InitActionI> const *const &);
template hkFreeListArrayElement<hknpMaterial> const & hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::operator[](int) const;
template hknpMaterial const & hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::operator[](hknpMaterialId) const;
template NiPointer<NiCollisionObject>::operator NiCollisionObject *() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>, 16>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::ConstructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<InitActionI> const *const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::GetNewEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::InitializeTable(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>::RegisterFactory(unsigned int const &, IBSTCreator<InitActionI> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>>>::SetAt(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAtImpl(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<InitActionI> const *>::SetValue(IBSTCreator<InitActionI> const *const &);
template void BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<InitActionI> const *const &);
template hknpMaterialLibrary * hkRefPtr<hknpMaterialLibrary>::val() const;
template unsigned short hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::value() const;
