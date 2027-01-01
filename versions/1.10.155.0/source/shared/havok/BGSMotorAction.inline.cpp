// The inline functions and templates of headers that the original's compiler wrote out for BGSMotorAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hknpAction;
class __declspec(dllexport) hknpUnaryAction;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hknpBody;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/havok/bgsmotoraction.local.h"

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

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setNeg<3>>;
template AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::BSTDerivedCreator();
template hkRefPtr<BGSMotorAction::Action>::hkRefPtr();
template AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::~BSTDerivedCreator();
template hkRefPtr<BGSMotorAction::Action>::~hkRefPtr();
template void hkRefPtr<BGSMotorAction::Action>::operator=(BGSMotorAction::Action *);
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator==(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template hknpBody const & hkArrayBase<hknpBody>::operator[](int) const;
template struct EmitConversion<hkRefPtr<BGSMotorAction::Action>, BGSMotorAction::Action *>;
template BGSMotorAction::Action * hkRefPtr<BGSMotorAction::Action>::operator->() const;
template struct Emit<bool (*)(float, float, float), &BSCloseTo>;
template void BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::Destroy(InitActionI const *) const;
template unsigned int hkFlags<void, int>::anyIsSet(int) const;
template int hkArrayBase<hknpBody>::getCapacity() const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::isValid() const;
template BGSMotorAction::Action * hkRefPtr<BGSMotorAction::Action>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::value() const;

#ifdef BETAVERSION
template struct Emit<const hknpBody & (hknpWorld::*)(hknpBodyId) const, &hknpWorld::getBodyUnchecked>;
template struct Emit<unsigned int (hknpWorld::*)(hknpBodyId) const, &hknpWorld::isBodyValid>;
#endif
