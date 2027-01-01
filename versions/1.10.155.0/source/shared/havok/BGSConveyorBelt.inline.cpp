// The inline functions and templates of headers that the original's compiler wrote out for BGSConveyorBelt.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFlattenedBoneRef;
class __declspec(dllexport) InitActionI;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hknpLinearSurfaceVelocity;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSUtilities;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hkReferencedObject;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknplinearsurfacevelocity.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/havok/bgsconveyorbelt.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, IBSTCreator<InitActionI> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor>(unsigned int const &, IBSTCreator<InitActionI> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor &);
template hkSimdFloat32 const hkVector4f::getComponent<1>() const;
template hkSimdFloat32 const hkVector4f::getComponent<2>() const;
template hkSimdFloat32 const hkVector4f::getComponent<3>() const;
template hkSimdFloat32 const hkVector4f::getComponent<0>() const;
template hkVector4f const & hkVector4f::getConstant<1>();
template hkVector4f const & hkVector4f::getConstant<2>();
template hkVector4f const & hkVector4f::getConstant<3>();
template hknpThreadSafetyCheck::Accessor<1>::Accessor(hknpThreadSafetyCheck &);
template hknpThreadSafetyCheck::Accessor<0>::Accessor(hknpThreadSafetyCheck &);
template AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<InitActionI> const *>::BSTScatterTableDefaultKVStorage(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<InitActionI> const *const &);
template IBSTCreator<InitActionI>::IBSTCreator();
template hkFlags<void, int>::hkFlags();
template hkRefPtr<hknpLinearSurfaceVelocity>::hkRefPtr();
template hknpThreadSafetyCheck::Accessor<1>::~Accessor();
template hknpThreadSafetyCheck::Accessor<0>::~Accessor();
template AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>::~BSTDerivedCreator();
template IBSTCreator<InitActionI>::~IBSTCreator();
template hkRefPtr<hknpLinearSurfaceVelocity>::~hkRefPtr();
template void hkEnum<hknpSurfaceVelocity::Space, unsigned char>::operator=(hknpSurfaceVelocity::Space);
template void hkRefPtr<hknpLinearSurfaceVelocity>::operator=(hknpLinearSurfaceVelocity *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<InitActionI> const *const &);
template hkFreeListArrayElement<hknpMaterial> const & hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::operator[](int) const;
template hknpMaterial const & hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::operator[](hknpMaterialId) const;
template struct EmitConversion<NiPointer<NiCollisionObject>, NiCollisionObject *>;
template struct EmitConversion<hkRefPtr<hknpLinearSurfaceVelocity>, hknpLinearSurfaceVelocity *>;
template struct EmitConversion<hkRefPtr<hknpMaterialLibrary>, hknpMaterialLibrary *>;
template hknpLinearSurfaceVelocity * hkRefPtr<hknpLinearSurfaceVelocity>::operator->() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>, 16>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::ConstructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<InitActionI> const *const &);
template void BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>::Destroy(InitActionI const *) const;
template struct Emit<bool (LOADED_REF_DATA::*)(unsigned int), &LOADED_REF_DATA::GetFlag>;
template struct Emit<bool (TESObjectREFR::*)(unsigned int) const, &TESObjectREFR::GetLoadedDataFlag>;
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::GetNewEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::InitializeTable(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<void (bhkAutoWorldMark::*)() const, &bhkAutoWorldMark::MarkWorld>;
template bool BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>::RegisterFactory(unsigned int const &, IBSTCreator<InitActionI> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>>>::SetAt(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetAtImpl(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<InitActionI> const *>::SetValue(IBSTCreator<InitActionI> const *const &);
template void BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<InitActionI> const *const &);
template struct Emit<void (bhkAutoWorldMark::*)() const, &bhkAutoWorldMark::UnmarkWorld>;
template void hkRefPtr<hknpLinearSurfaceVelocity>::setAndDontIncrementRefCount(hknpLinearSurfaceVelocity *);
template hknpLinearSurfaceVelocity * hkRefPtr<hknpLinearSurfaceVelocity>::val() const;
template hknpMaterialLibrary * hkRefPtr<hknpMaterialLibrary>::val() const;
template unsigned short hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::value() const;

#ifdef BETAVERSION
template struct Emit<hknpMaterialLibrary * (hknpWorld::*)(), &hknpWorld::accessMaterialLibrary>;
template struct Emit<void (hknpWorld::*)(int) const, &hknpWorld::checkNotInSimulation>;
template struct Emit<const hknpMaterialLibrary * (hknpWorld::*)() const, &hknpWorld::getMaterialLibrary>;
#endif
