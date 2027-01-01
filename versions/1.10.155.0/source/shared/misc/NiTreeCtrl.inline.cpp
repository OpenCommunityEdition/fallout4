// The inline functions and templates of headers that the original's compiler wrote out for NiTreeCtrl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiMultiTargetTransformController;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) NiExtraDataContainer;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) bhkNPCollisionObject;
class __declspec(dllexport) NiFilename;
class __declspec(dllexport) hknpConstraintManager;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hknpConstraint;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"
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

#ifdef BETAVERSION
template NiTArray<char const *, NiTMallocInterface<char const *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<char const *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<char const *, NiTMallocInterface<char const *>>::~NiTArray();
template NiTPrimitiveArray<char const *>::~NiTPrimitiveArray();
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int) const;
template hkcdVertex const & hkRelArray<hkcdVertex>::operator[](int) const;
template struct EmitConversion<NiPointer<bhkPhysicsSystem>, bhkPhysicsSystem *>;
template struct EmitConversion<hkRefPtr<hknpPhysicsSystem>, hknpPhysicsSystem *>;
template struct EmitConversion<hkRefPtr<hknpWorld>, hknpWorld *>;
template struct EmitConversion<hkRefPtr<hkpConstraintData>, hkpConstraintData *>;
template hknpPhysicsSystem * hkRefPtr<hknpPhysicsSystem>::operator->() const;
template hkpConstraintData * hkRefPtr<hkpConstraintData>::operator->() const;
template char const *const & NiTArray<char const *, NiTMallocInterface<char const *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::GetSize() const;
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetSize() const;
template void NiTArray<char const *, NiTMallocInterface<char const *>>::RemoveAll();
template struct Emit<hkRelArray<hkVector4f> & (hknpConvexPolytopeShape::*)(), &hknpConvexPolytopeShape::accessPlanes>;
template struct Emit<const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> & (hknpPhysicsSystem::*)() const, &hknpPhysicsSystem::getConstraints>;
template int hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::getSize() const;
template unsigned short hkRelArray<hkVector4f>::getSize() const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::isValid() const;
template hknpPhysicsSystem * hkRefPtr<hknpPhysicsSystem>::val() const;
template hknpWorld * hkRefPtr<hknpWorld>::val() const;
template hkpConstraintData * hkRefPtr<hkpConstraintData>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::value() const;
#endif
