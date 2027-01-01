// The inline functions and templates of headers that the original's compiler wrote out for BGSWaterCollisionManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CFilter;
class __declspec(dllexport) PlayerCamera;
namespace BGSWaterCollisionManager { class __declspec(dllexport) BGSWaterUpdateI; }
namespace BSCurrent { class __declspec(dllexport) Point; }
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bscurrent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/camera/playercamera.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/water/bgswatercollisionmanager.h"
#include "shared/water/bgswatercollisionmanager.local.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, BGSWaterCollisionManager::AutoWater *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, BGSWaterCollisionManager::bhkPlaceableWater *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, BGSWaterCollisionManager::bhkWaterfall *, char const *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, unsigned int, hknpBodyId const &, BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::ConstructItems<BGSWaterCollisionManager::RefInWater *const &>(unsigned int, unsigned int, BGSWaterCollisionManager::RefInWater *const &);
template unsigned int Find<BGSWaterCollisionManager::RefInWater *, bool (BGSWaterCollisionManager::RefInWater const *, hknpBodyId), BSTArrayHeapAllocator, hknpBodyId>(BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int, bool (&)(BGSWaterCollisionManager::RefInWater const *, hknpBodyId));
template unsigned int Find<BGSWaterCollisionManager::RefInWater *, bool (BGSWaterCollisionManager::RefInWater const *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>), BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, bool (&)(BGSWaterCollisionManager::RefInWater const *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>));
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<hknpBodyId>(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const *, unsigned int, hknpBodyId const &, hknpBodyId &) const;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>(BGSWaterCollisionManager::AutoWater *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>(BGSWaterCollisionManager::bhkPlaceableWater *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>(BGSWaterCollisionManager::bhkWaterfall *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkBool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::unsubscribe<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>(BGSWaterCollisionManager::AutoWater *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &));
template hkBool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::unsubscribe<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>(BGSWaterCollisionManager::bhkPlaceableWater *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &));
template hkBool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::unsubscribe<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>(BGSWaterCollisionManager::bhkWaterfall *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &));
template BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSWaterCollisionManager::RefInWater *>::BSTArrayConstIterator(BGSWaterCollisionManager::RefInWater *const *);
template BSTArrayIterator<BGSWaterCollisionManager::RefInWater *>::BSTArrayIterator(BGSWaterCollisionManager::RefInWater **);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, BGSWaterCollisionManager::AutoWater *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, BGSWaterCollisionManager::bhkPlaceableWater *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, BGSWaterCollisionManager::bhkWaterfall *, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSWaterCollisionManager::RefInWater *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSWaterCollisionManager::RefInWater *>::~BSTArrayIterator();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template hkBool hkEnum<hknpMaterial::TriggerType, unsigned char>::operator==(hknpMaterial::TriggerType) const;
template bool BSTArrayConstIterator<BGSWaterCollisionManager::RefInWater *>::operator!=(BSTArrayConstIterator<BGSWaterCollisionManager::RefInWater *> const &) const;
template bool NiPointer<bhkNPCollisionObject>::operator!=(bhkNPCollisionObject *) const;
template BGSWaterCollisionManager::RefInWater *& BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSWaterCollisionManager::RefInWater *const & BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hkFreeListArrayElement<hknpMotionProperties> const & hkArrayBase<hkFreeListArrayElement<hknpMotionProperties>>::operator[](int) const;
template hknpMotionProperties const & hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::operator[](hknpMotionPropertiesId) const;
template struct EmitConversion<hkRefPtr<hknpMotionPropertiesLibrary>, hknpMotionPropertiesLibrary *>;
template BGSWaterCollisionManager::RefInWater *& BSTArrayIterator<BGSWaterCollisionManager::RefInWater *>::operator*() const;
template BSTArrayIterator<BGSWaterCollisionManager::RefInWater *> & BSTArrayIterator<BGSWaterCollisionManager::RefInWater *>::operator++();
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(hknpBodyId const &, hknpBodyId const &) const;
template unsigned int BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::Add(BGSWaterCollisionManager::RefInWater *const &);
template unsigned int BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const *, unsigned int, hknpBodyId const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(hknpBodyId const &, hknpBodyId &) const;
template bool BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(hknpBodyId const &) const;
template BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template void BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<float (*)(float), &NiSign>;
template bool BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy> *, unsigned int, hknpBodyId const &);
template bool BSTSetBase<BSTSetTraits<hknpBodyId, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(hknpBodyId const &);
template void BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(hknpBodyId const &);
template struct Emit<void (TESObjectREFR::*)(), &TESObjectREFR::ResetRelevantWaterData>;
template struct Emit<void (TESObjectREFR::*)(float, bool), &TESObjectREFR::SetRelevantWaterHeight>;
template struct Emit<void (TESObjectREFR::*)(TESWaterForm *), &TESObjectREFR::SetRelevantWaterType>;
template BSTArrayIterator<BGSWaterCollisionManager::RefInWater *> BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::begin();
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall, void (BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template BSTArrayIterator<BGSWaterCollisionManager::RefInWater *> BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator>::end();
template hknpMotionPropertiesLibrary * hkRefPtr<hknpMotionPropertiesLibrary>::val() const;
template unsigned short hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::value() const;

#ifdef BETAVERSION
template struct Emit<hknpMotionPropertiesLibrary * (hknpWorld::*)(), &hknpWorld::accessMotionPropertiesLibrary>;
template struct Emit<const hkVector4f & (hknpWorld::*)() const, &hknpWorld::getGravity>;
template struct Emit<const hknpMotionPropertiesLibrary * (hknpWorld::*)() const, &hknpWorld::getMotionPropertiesLibrary>;
#endif
