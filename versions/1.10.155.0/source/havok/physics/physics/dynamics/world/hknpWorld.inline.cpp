// The inline functions and templates of headers that the original's compiler wrote out for hknpWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) LinkedRange; }
namespace hkBlockStreamBase { class __declspec(dllexport) Range; }
namespace hkBlockStreamBase { class __declspec(dllexport) Stream; }
class __declspec(dllexport) hkDebugCommandProcessor;
struct __declspec(dllexport) hkMassElement;
class __declspec(dllexport) hkTask;
struct __declspec(dllexport) hknpAddBodyCommand;
class __declspec(dllexport) hknpApiCommandProcessor;
class __declspec(dllexport) hknpCollisionDetector;
class __declspec(dllexport) hknpCompositeCollisionDetector;
struct __declspec(dllexport) hknpCreateBodyCommand;
struct __declspec(dllexport) hknpDestroyBodyCommand;
struct __declspec(dllexport) hknpDetachBodyCommand;
class __declspec(dllexport) hknpInternalCommandProcessor;
class __declspec(dllexport) hknpMotionWeldingModifier;
class __declspec(dllexport) hknpNeighborWeldingModifier;
struct __declspec(dllexport) hknpRemoveBodyCommand;
class __declspec(dllexport) hknpRestitutionModifier;
class __declspec(dllexport) hknpTriangleWeldingModifier;
class __declspec(dllexport) hknpTriggerCollisionDetector;
class __declspec(dllexport) hkSecondaryCommandDispatcher;
class __declspec(dllexport) hkThreadLocalBlockStreamAllocator;
class __declspec(dllexport) hknpConstraint;
class __declspec(dllexport) hknpConstraintSolver;
class __declspec(dllexport) hknpSimulation;
class __declspec(dllexport) hknpWeldingModifier;
class __declspec(dllexport) hkPrimaryCommandDispatcher;
class __declspec(dllexport) hknpActionManager;
class __declspec(dllexport) hknpBodyQualityLibrary;
class __declspec(dllexport) hknpCollisionCacheManager;
class __declspec(dllexport) hknpCollisionDispatcher;
class __declspec(dllexport) hknpCollisionQueryDispatcher;
class __declspec(dllexport) hknpDefaultBroadPhaseConfig;
class __declspec(dllexport) hknpDefaultModifierSet;
class __declspec(dllexport) hknpDynamicSpaceSplitter;
class __declspec(dllexport) hknpEventDispatcher;
class __declspec(dllexport) hknpEventMergeAndDispatcher;
class __declspec(dllexport) hknpHybridBroadPhase;
class __declspec(dllexport) hknpMaterialLibrary;
class __declspec(dllexport) hknpModifierManager;
class __declspec(dllexport) hknpMotionPropertiesLibrary;
class __declspec(dllexport) hknpMultithreadedSimulation;
class __declspec(dllexport) hknpNullShapeTagCodec;
class __declspec(dllexport) hknpSimulationContext;
class __declspec(dllexport) hknpSingleCellSpaceSplitter;
class __declspec(dllexport) hknpSingleThreadedSimulation;
class __declspec(dllexport) hknpCollisionQueryDispatcherBase;
class __declspec(dllexport) hknpCompositeCompositeCollisionDetector;
class __declspec(dllexport) hknpConstraintForceEventCreator;
class __declspec(dllexport) hknpConstraintForceExceededEventCreator;
class __declspec(dllexport) hknpContactImpulseClippedEventCreator;
class __declspec(dllexport) hknpContactImpulseEventCreator;
class __declspec(dllexport) hknpConvexCompositeCollisionDetector;
class __declspec(dllexport) hknpConvexConvexCollisionDetector;
class __declspec(dllexport) hknpManifoldEventCreator;
class __declspec(dllexport) hknpMassChangerModifier;
class __declspec(dllexport) hknpSignedDistanceFieldCollisionDetector;
class __declspec(dllexport) hknpSoftContactModifier;
class __declspec(dllexport) hknpTriggerModifier;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpConstraintManager;
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
namespace hkBlockStreamBase { struct __declspec(dllexport) Block; }
class __declspec(dllexport) hknpMotionUtil;
class __declspec(dllexport) hknpBody;
struct __declspec(dllexport) hkContainerTempAllocator;
class __declspec(dllexport) hknpMotionManager;
class __declspec(dllexport) hknpMxContactSolver;
class __declspec(dllexport) hknpStreamContactSolver;
class __declspec(dllexport) hkMonitorStream;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hknpSpaceSplitter;
struct __declspec(dllexport) hkSignal;
class __declspec(dllexport) hknpDeactivationManager;
struct __declspec(dllexport) hknpDeactivationState;
struct __declspec(dllexport) hkAabb16;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/common/visualize/container/commandstream/debugcommands/hkdebugcommands.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/physics/physics/collide/dispatcher/hknpcollisiondispatcher.h"
#include "havok/physics/physics/collide/modifier/manifoldeventcreator/hknpmanifoldeventcreator.h"
#include "havok/physics/physics/collide/modifier/welding/hknpweldingmodifier.h"
#include "havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpcompositecompositecollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpconvexcompositecollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpsigneddistancefieldcollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/trigger/hknptriggercollisiondetector.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/shape/tagcodec/null/hknpnullshapetagcodec.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/physics/physics/dynamics/modifier/defaultmodifierset/hknpdefaultmodifierset.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpconstraintforceeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/constraintforceexceeded/hknpconstraintforceexceededeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpcontactimpulseeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpcontactimpulseclippedeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/dynamics/modifier/masschanger/hknpmasschangermodifier.h"
#include "havok/physics/physics/dynamics/modifier/restitution/hknprestitutionmodifier.h"
#include "havok/physics/physics/dynamics/modifier/softcontact/hknpsoftcontactmodifier.h"
#include "havok/physics/physics/dynamics/modifier/trigger/hknptriggermodifier.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionutil.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpconstraintsetuptask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpmultithreadedsimulation.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknppreparenarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpsolvertask.h"
#include "havok/physics/physics/dynamics/simulation/singlethreaded/hknpsinglethreadedsimulation.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/cachemanager/hknpcollisioncachemanager.h"
#include "havok/physics/physics/dynamics/world/commands/hknpcommands.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/events/dispatchers/hknpeventmergeanddispatcher.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/dynamics/world/hknpworld.local.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/hknpstepinput.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/source/physics/physics/hknptypes.h"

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
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
template hkSignal1<hknpBodyQualityId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWorldEx *, char const *);
template hkSignal1<hknpMaterialId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWorldEx *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWorldEx *, char const *);
template void hknpGrid<hkBlockStreamBase::LinkedRange>::addRange<hkBlockStream<hkCommand>::Writer, hkBlockStreamBase::LinkedRange>(hkBlockStream<hkCommand>::Writer &, int, hkBlockStreamBase::LinkedRange const &);
template void hkBlockStreamBase::LinkedRange::appendPersistentRange<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *);
template void hkArrayUtil::construct<hkTaskGraph::TaskInfo>(hkTaskGraph::TaskInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMassElement>(hkMassElement *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpDeactivationState>(hknpDeactivationState *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBlockStreamBase::Block *>(hkBlockStreamBase::Block **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkTaskGraph::TaskInfo>(hkTaskGraph::TaskInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMassElement>(hkMassElement *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpDeactivationState>(hknpDeactivationState *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCollisionCacheRange>(hknpCollisionCacheRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpSolverSumVelocity>(hknpSolverSumVelocity *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpSolverVelocity>(hknpSolverVelocity *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<1>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<3>();
template void * hkAddByteOffset<void>(void *, __int64);
template void hkDeallocateChunk<char>(char *, int, int);
template hkSimdFloat32 const hkVector4f::length<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>() const;
template void hkSimdFloat32::load<1>(hkHalf const *);
template void hkMemUtil::memCpyOneAligned<8, 4>(void *, void const *);
template hkBlockStreamBase::LinkedRange * hkBlockStream<hkCommand>::Writer::reserve<hkBlockStreamBase::LinkedRange>();
template hkSimdFloat32 const hkSimdFloat32::sqrt<(hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>() const;
template void hkSimdFloat32::store<1>(hkHalf *) const;
template void hkVector4f::store<4, (hkMathIoMode)1, (hkMathRoundingMode)2>(hkHalf *) const;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpWorldEx *, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal1<hknpBodyQualityId>::Slot * hkSignal1<hknpBodyQualityId>::subscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>(hknpWorldEx *, void (hknpWorldEx::*)(hknpBodyQualityId), char const *);
template hkSignal1<hknpMaterialId>::Slot * hkSignal1<hknpMaterialId>::subscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>(hknpWorldEx *, void (hknpWorldEx::*)(hknpMaterialId), char const *);
template hkBool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::unsubscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpWorldEx *, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &));
template hkBool hkSignal1<hknpBodyQualityId>::unsubscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>(hknpWorldEx *, void (hknpWorldEx::*)(hknpBodyQualityId));
template hkBool hkSignal1<hknpMaterialId>::unsubscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>(hknpWorldEx *, void (hknpWorldEx::*)(hknpMaterialId));
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWorldEx *, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWorldEx *, void (hknpWorldEx::*)(hknpBodyQualityId), char const *);
template hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWorldEx *, void (hknpWorldEx::*)(hknpMaterialId), char const *);
template hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::hkArray(hkBlockStreamBase::Block **, int, int);
template hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator>::hkArray();
template hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMassElement, hkContainerHeapAllocator>::hkArray(hkMassElement *, int, int);
template hkArray<hkMassElement, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpBodyId, hkContainerTempAllocator>::hkArray();
template hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::hkArray(hknpBodyIdPair *, int, int);
template hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkBlockStreamBase::Block *>::hkArrayBase(hkBlockStreamBase::Block **, int, int);
template hkArrayBase<hkTaskGraph::Dependency>::hkArrayBase();
template hkArrayBase<hkTaskGraph::TaskInfo>::hkArrayBase();
template hkArrayBase<hkMassElement>::hkArrayBase(hkMassElement *, int, int);
template hkArrayBase<hkMassElement>::hkArrayBase();
template hkArrayBase<hknpBodyIdPair>::hkArrayBase(hknpBodyIdPair *, int, int);
template hkArrayBase<hkBlockStreamBase::LinkedRange>::hkArrayBase();
template hkArrayBase<hknpSolverSumVelocity>::hkArrayBase();
template hkArrayBase<hknpSolverVelocity>::hkArrayBase();
template hkBlockStream<char>::hkBlockStream();
template hkBlockStream<hknpBodyIdPair>::hkBlockStream();
template hkBlockStream<hknpCollisionCache>::hkBlockStream();
template hkBlockStream<hkCommand>::hkBlockStream();
template hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char>::hkEnum();
template hkEnum<hknpWorld::SimulationStage, unsigned int>::hkEnum();
template hkEnum<hknpWorldCinfo::SimulationType, unsigned char>::hkEnum();
template hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>::hkFlags();
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::hkHandle(int);
template hkInplaceArray<hkMassElement, 2, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpBodyId, 512, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpBodyId, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpBodyIdPair, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArrayAligned16<hkBlockStreamBase::Block *, 24, hkContainerHeapAllocator>::hkInplaceArrayAligned16(int);
template hkPadSpu<int>::hkPadSpu(int);
template hkPadSpu<hkBlockStreamAllocator *>::hkPadSpu(hkBlockStreamAllocator *);
template hkRefPtr<hkBlockStreamAllocator>::hkRefPtr();
template hkRefPtr<hkReferencedObject>::hkRefPtr();
template hkRefPtr<hkSecondaryCommandDispatcher>::hkRefPtr();
template hkRefPtr<hkTask>::hkRefPtr();
template hkRefPtr<hknpBodyQualityLibrary>::hkRefPtr();
template hkRefPtr<hknpEventDispatcher>::hkRefPtr();
template hkRefPtr<hknpInternalCommandProcessor>::hkRefPtr();
template hkRefPtr<hknpMaterialLibrary>::hkRefPtr();
template hkRefPtr<hknpMotionPropertiesLibrary>::hkRefPtr();
template hkRefPtr<hknpShapeTagCodec>::hkRefPtr();
template hkSignal1<hknpWorld *>::hkSignal1(char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hkVector4f const &>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpBodyManager *>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpConstraint *>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpConstraintManager *>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpMotionManager *>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::hkSignal2(char const *);
template hkSignal2<hknpWorld *, hknpMotionId>::hkSignal2(char const *);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::hkSignal3(char const *);
template hkSignal3<hknpWorld *, hknpMotionCinfo const *, hknpMotionId>::hkSignal3(char const *);
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::hkSignal3(char const *);
template hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::hkSignal3(char const *);
template hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>::hkSignal3(char const *);
template hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>::hkSignal3(char const *);
template hkSignal3<hknpWorld *, hknpBodyId, bool>::hkSignal3(char const *);
template hknpGrid<hkBlockStreamBase::LinkedRange>::hknpGrid();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>::~MemberSlot();
template hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::~MemberSlot();
template hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMassElement, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpBodyId, hkContainerTempAllocator>::~hkArray();
template hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkBlockStreamBase::Block *>::~hkArrayBase();
template hkArrayBase<hkTaskGraph::Dependency>::~hkArrayBase();
template hkArrayBase<hkTaskGraph::TaskInfo>::~hkArrayBase();
template hkArrayBase<hkMassElement>::~hkArrayBase();
template hkArrayBase<hknpBodyIdPair>::~hkArrayBase();
template hkArrayBase<hkBlockStreamBase::LinkedRange>::~hkArrayBase();
template hkArrayBase<hknpSolverSumVelocity>::~hkArrayBase();
template hkArrayBase<hknpSolverVelocity>::~hkArrayBase();
template hkBlockStream<char>::~hkBlockStream();
template hkBlockStream<hknpBodyIdPair>::~hkBlockStream();
template hkBlockStream<hknpCollisionCache>::~hkBlockStream();
template hkBlockStream<hkCommand>::~hkBlockStream();
template hkInplaceArray<hkMassElement, 2, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpBodyId, 512, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpBodyId, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpBodyIdPair, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArrayAligned16<hkBlockStreamBase::Block *, 24, hkContainerHeapAllocator>::~hkInplaceArrayAligned16();
template hkRefPtr<hkBlockStreamAllocator>::~hkRefPtr();
template hkRefPtr<hkReferencedObject>::~hkRefPtr();
template hkRefPtr<hkSecondaryCommandDispatcher>::~hkRefPtr();
template hkRefPtr<hkTask>::~hkRefPtr();
template hkRefPtr<hknpBodyQualityLibrary>::~hkRefPtr();
template hkRefPtr<hknpEventDispatcher>::~hkRefPtr();
template hkRefPtr<hknpInternalCommandProcessor>::~hkRefPtr();
template hkRefPtr<hknpMaterialLibrary>::~hkRefPtr();
template hkRefPtr<hknpMotionPropertiesLibrary>::~hkRefPtr();
template hkRefPtr<hknpShapeTagCodec>::~hkRefPtr();
template hkSignal1<hknpWorld *>::~hkSignal1();
template hkSignal2<hknpWorld *, hknpStepInput const &>::~hkSignal2();
template hkSignal2<hknpWorld *, hkVector4f const &>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpBodyManager *>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpConstraint *>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpConstraintManager *>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpMotionManager *>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpSolverData *>::~hkSignal2();
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpBodyId>::~hkSignal2();
template hkSignal2<hknpWorld *, hknpMotionId>::~hkSignal2();
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::~hkSignal3();
template hkSignal3<hknpWorld *, hknpMotionCinfo const *, hknpMotionId>::~hkSignal3();
template hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::~hkSignal3();
template hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::~hkSignal3();
template hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>::~hkSignal3();
template hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>::~hkSignal3();
template hkSignal3<hknpWorld *, hknpBodyId, bool>::~hkSignal3();
template hknpGrid<hkBlockStreamBase::LinkedRange>::~hknpGrid();
template hkSignal1<hknpBodyQualityId>::Slot::~Slot();
template hkSignal1<hknpMaterialId>::Slot::~Slot();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void * hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>::operator new(unsigned __int64);
template void * hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpBodyQualityId>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpMaterialId>::Slot::operator delete(void *, unsigned __int64);
template void hkEnum<hknpWorld::SimulationStage, unsigned int>::operator=(hknpWorld::SimulationStage);
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> & hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkRefPtr<hkBlockStreamAllocator>::operator=(hkBlockStreamAllocator *);
template void hkRefPtr<hkReferencedObject>::operator=(hkReferencedObject *);
template void hkRefPtr<hkSecondaryCommandDispatcher>::operator=(hkSecondaryCommandDispatcher *);
template void hkRefPtr<hkTask>::operator=(hkTask *);
template void hkRefPtr<hknpBodyQualityLibrary>::operator=(hkRefPtr<hknpBodyQualityLibrary> const &);
template void hkRefPtr<hknpCollisionFilter>::operator=(hknpCollisionFilter *);
template void hkRefPtr<hknpEventDispatcher>::operator=(hknpEventDispatcher *);
template void hkRefPtr<hknpInternalCommandProcessor>::operator=(hknpInternalCommandProcessor *);
template void hkRefPtr<hknpMaterialLibrary>::operator=(hkRefPtr<hknpMaterialLibrary> const &);
template void hkRefPtr<hknpMotionPropertiesLibrary>::operator=(hkRefPtr<hknpMotionPropertiesLibrary> const &);
template void hkRefPtr<hknpShapeTagCodec>::operator=(hkRefPtr<hknpShapeTagCodec> const &);
template void hkRefPtr<hknpShapeTagCodec>::operator=(hknpShapeTagCodec *);
template hkBool hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char>::operator==(hknpWorldCinfo::LeavingBroadPhaseBehavior) const;
template hkBool hkEnum<hknpWorldCinfo::SimulationType, unsigned char>::operator==(hknpWorldCinfo::SimulationType) const;
template hkBool hkEnum<hknpCollisionFilter::Type, unsigned char>::operator==(hknpCollisionFilter::Type) const;
template bool hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::operator==(hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>) const;
template hkBool hkEnum<hknpWorld::SimulationStage, unsigned int>::operator!=(hknpWorld::SimulationStage) const;
template hkBool hkEnum<hknpWorldCinfo::SimulationType, unsigned char>::operator!=(hknpWorldCinfo::SimulationType) const;
template bool hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::operator!=(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>) const;
template hkTaskGraph::TaskInfo const & hkArrayBase<hkTaskGraph::TaskInfo>::operator[](int) const;
template hknpSolverData::ThreadData & hkArrayBase<hknpSolverData::ThreadData>::operator[](int);
template hkAabb16 const & hkArrayBase<hkAabb16>::operator[](int) const;
template hkMassElement & hkArrayBase<hkMassElement>::operator[](int);
template hkBlockStreamBase::LinkedRange & hkArrayBase<hkBlockStreamBase::LinkedRange>::operator[](int);
template hkBlockStreamBase::Range & hkArrayBase<hkBlockStreamBase::Range>::operator[](int);
template struct EmitConversion<hkEnum<hknpWorld::SimulationStage, unsigned int>, hknpWorld::SimulationStage>;
template struct EmitConversion<hkPadSpu<int>, int>;
template struct EmitConversion<hkPadSpu<hkThreadLocalBlockStreamAllocator *>, hkThreadLocalBlockStreamAllocator *>;
template struct EmitConversion<hkRefPtr<hkBlockStreamAllocator>, hkBlockStreamAllocator *>;
template struct EmitConversion<hkRefPtr<hkSecondaryCommandDispatcher>, hkSecondaryCommandDispatcher *>;
template struct EmitConversion<hkRefPtr<hknpBroadPhaseConfig>, hknpBroadPhaseConfig *>;
template struct EmitConversion<hkRefPtr<hknpEventDispatcher>, hknpEventDispatcher *>;
template struct EmitConversion<hkRefPtr<hknpShapeTagCodec>, hknpShapeTagCodec *>;
template hkBlockStreamCommandWriter * hkPadSpu<hkBlockStreamCommandWriter *>::operator->() const;
template hknpCommandGrid * hkPadSpu<hknpCommandGrid *>::operator->() const;
template hknpWorld * hkPadSpu<hknpWorld *>::operator->() const;
template hkTask * hkRefPtr<hkTask>::operator->() const;
template hknpBodyQualityLibrary * hkRefPtr<hknpBodyQualityLibrary>::operator->() const;
template hknpEventDispatcher * hkRefPtr<hknpEventDispatcher>::operator->() const;
template hknpInternalCommandProcessor * hkRefPtr<hknpInternalCommandProcessor>::operator->() const;
template hknpMaterialLibrary * hkRefPtr<hknpMaterialLibrary>::operator->() const;
template hknpMotionPropertiesLibrary * hkRefPtr<hknpMotionPropertiesLibrary>::operator->() const;
template hkpConstraintData * hkRefPtr<hkpConstraintData>::operator->() const;
template void hkArrayBase<hkBlockStreamBase::Block *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskGraph::Dependency>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskGraph::TaskInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMassElement>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBodyIdPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkBlockStreamBase::LinkedRange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpSolverSumVelocity>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpSolverVelocity>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpBodyIdPair * hkArrayBase<hknpBodyIdPair>::_expandBy(hkMemoryAllocator &, int);
template hkTaskGraph::TaskInfo & hkArrayBase<hkTaskGraph::TaskInfo>::_expandOne(hkMemoryAllocator &);
template hkMassElement & hkArrayBase<hkMassElement>::_expandOne(hkMemoryAllocator &);
template void hkSignal1<hknpWorld *>::_fire(hknpWorld *);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::_fire(hknpWorld *, hknpStepInput const &);
template void hkSignal2<hknpWorld *, hknpBodyManager *>::_fire(hknpWorld *, hknpBodyManager *);
template void hkSignal2<hknpWorld *, hknpConstraintManager *>::_fire(hknpWorld *, hknpConstraintManager *);
template void hkSignal2<hknpWorld *, hknpMotionManager *>::_fire(hknpWorld *, hknpMotionManager *);
template void hkSignal2<hknpWorld *, hknpSolverData *>::_fire(hknpWorld *, hknpSolverData *);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::_fire(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal2<hknpWorld *, hknpMotionId>::_fire(hknpWorld *, hknpMotionId);
template void hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::_fire(hknpWorld *, hknpBodyCinfo const *, hknpBodyId);
template void hkSignal3<hknpWorld *, hknpMotionCinfo const *, hknpMotionId>::_fire(hknpWorld *, hknpMotionCinfo const *, hknpMotionId);
template void hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::_fire(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>::_fire(hknpWorld *, hknpBodyId, hknpBodyId);
template void hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>::_fire(hknpWorld *, hknpBodyId, hknpMotionId);
template struct Emit<hknpCollisionQueryDispatcherBase::BaseType (*)(hknpShapeType::Enum), &_getDefaultBaseType>;
template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> &), &_initializeGetClosestPoints>;
template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> &), &_initializeShapeCast>;
template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> &), &_initializeUnwrapClosestPointsFunctions>;
template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> &), &_initializeUnwrapShapeCastFunctions>;
template void hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &);
template hkResult hkArrayBase<hknpDeactivationState>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkBlockStreamBase::LinkedRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpSolverSumVelocity>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpSolverVelocity>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpDeactivationState>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkBlockStreamBase::LinkedRange>::_setSize(hkMemoryAllocator &, int);
template struct Emit<hknpConstraint & (hknpWorld::*)(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), &hknpWorld::accessConstraint>;
template struct Emit<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> (hkTaskGraph::*)(hkTask *, int), &hkTaskGraph::addTask>;
template unsigned int hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>::anyIsSet(unsigned char) const;
template unsigned int hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::anyIsSet(unsigned int) const;
template unsigned int hkFlags<hknpConstraint::FlagsEnum, unsigned char>::anyIsSet(unsigned char) const;
template unsigned int hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::anyIsSet(unsigned int) const;
template unsigned int hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::anyIsSet(unsigned short) const;
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::assignAll(int);
template hknpBodyIdPair * hkArrayBase<hknpBodyIdPair>::begin();
template hknpBody * hkArrayBase<hknpBody>::begin();
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template void hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>::call(hknpBodyQualityId);
template void hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::call(hknpMaterialId);
template void hkArrayBase<hkBlockStreamBase::Block *>::clear();
template void hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::clear();
template void hkArrayBase<hkTaskGraph::Dependency>::clear();
template void hkArrayBase<hkTaskGraph::TaskInfo>::clear();
template void hkArrayBase<hkMassElement>::clear();
template void hkArrayBase<hknpBodyIdPair>::clear();
template void hkArrayBase<hkBlockStreamBase::LinkedRange>::clear();
template void hkArrayBase<hknpCollisionCacheRange>::clear();
template void hkArrayBase<hknpSolverSumVelocity>::clear();
template void hkArrayBase<hknpSolverVelocity>::clear();
template void hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>::clear(unsigned char);
template void hkFlags<hknpConstraint::FlagsEnum, unsigned char>::clear(unsigned char);
template void hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::clear(unsigned short);
template void hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMassElement, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpBodyId, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
template void hknpGrid<hkBlockStreamBase::LinkedRange>::clearGrid();
template void hknpGrid<hkBlockStreamBase::Range>::clearGrid();
template hknpBodyIdPair * hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandBy(int);
template hkTaskGraph::TaskInfo & hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator>::expandOne();
template hkMassElement & hkArray<hkMassElement, hkContainerHeapAllocator>::expandOne();
template void hkSignal1<hknpWorld *>::fire(hknpWorld *);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::fire(hknpWorld *, hknpStepInput const &);
template void hkSignal2<hknpWorld *, hknpBodyManager *>::fire(hknpWorld *, hknpBodyManager *);
template void hkSignal2<hknpWorld *, hknpConstraintManager *>::fire(hknpWorld *, hknpConstraintManager *);
template void hkSignal2<hknpWorld *, hknpMotionManager *>::fire(hknpWorld *, hknpMotionManager *);
template void hkSignal2<hknpWorld *, hknpSolverData *>::fire(hknpWorld *, hknpSolverData *);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::fire(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal2<hknpWorld *, hknpMotionId>::fire(hknpWorld *, hknpMotionId);
template void hkSignal3<hknpWorld *, hknpMotionCinfo const *, hknpMotionId>::fire(hknpWorld *, hknpMotionCinfo const *, hknpMotionId);
template void hkSignal3<hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::fire(hknpWorld *, hknpConstraintCinfo const *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template void hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>::fire(hknpWorld *, hknpBodyId, hknpBodyId);
template void hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>::fire(hknpWorld *, hknpBodyId, hknpMotionId);
template unsigned char hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>::get(unsigned char) const;
template int hkArrayBase<hkBlockStreamBase::Block *>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkTaskGraph::Dependency>::getCapacity() const;
template int hkArrayBase<hkTaskGraph::TaskInfo>::getCapacity() const;
template int hkArrayBase<hkMassElement>::getCapacity() const;
template int hkArrayBase<hknpDeactivationState>::getCapacity() const;
template int hkArrayBase<hkBlockStreamBase::LinkedRange>::getCapacity() const;
template int hkArrayBase<hknpMotion>::getCapacity() const;
template int hkArrayBase<hknpSolverSumVelocity>::getCapacity() const;
template int hkArrayBase<hknpSolverVelocity>::getCapacity() const;
template struct Emit<const hknpConstraint & (hknpConstraintManager::Iterator::*)() const, &hknpConstraintManager::Iterator::getConstraint>;
template struct Emit<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> (hknpConstraintManager::Iterator::*)() const, &hknpConstraintManager::Iterator::getConstraintId>;
template struct Emit<hknpConstraintManager::Iterator (hknpWorld::*)() const, &hknpWorld::getConstraintIterator>;
template struct Emit<hknpEventDispatcher * (hknpWorld::*)() const, &hknpWorld::getEventDispatcher>;
template struct Emit<void (hknpWorld::*)(hknpMotionId, hknpMotionCinfo &) const, &hknpWorld::getMotionCinfo>;
template int hkArrayBase<unsigned int>::getSize() const;
template int hkArrayBase<hknpDeactivatedIsland *>::getSize() const;
template int hkArrayBase<hkTaskGraph::TaskInfo>::getSize() const;
template int hkArrayBase<hknpSolverData::ThreadData>::getSize() const;
template int hkArrayBase<hknpDeactivationState>::getSize() const;
template int hkArrayBase<hkBlockStreamBase::LinkedRange>::getSize() const;
template int hkArrayBase<hkBlockStreamBase::Range>::getSize() const;
template int hkArrayBase<hknpBody>::getSize() const;
template struct Emit<const hkArray<hkTaskGraph::TaskInfo, hkContainerHeapAllocator> & (hkTaskGraph::*)() const, &hkTaskGraph::getTasks>;
template struct Emit<void (*)(hknpConstraint &), &hknpConstraintManager::ConstraintOps::invalidate>;
template hkBool hkArrayBase<hknpBodyManager::ScheduledBodyChange>::isEmpty() const;
template hkBool hkArrayBase<hkTaskGraph::TaskInfo>::isEmpty() const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::isValid() const;
template bool hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::isValid() const;
template bool hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::isValid() const;
template struct Emit<bool (hknpConstraintManager::Iterator::*)() const, &hknpConstraintManager::Iterator::isValid>;
template unsigned int hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpEventHandlerInput const &, hknpEvent const &)>::matchMethod(void const *, int) const;
template unsigned int hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpBodyQualityId)>::matchMethod(void const *, int) const;
template unsigned int hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::matchMethod(void const *, int) const;
template struct Emit<void (hknpConstraintManager::Iterator::*)(), &hknpConstraintManager::Iterator::next>;
template unsigned int hkFlags<hknpConstraint::FlagsEnum, unsigned char>::noneIsSet(unsigned char) const;
template unsigned int hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::noneIsSet(unsigned short) const;
template void hkFlags<hknpConstraint::FlagsEnum, unsigned char>::orWith(unsigned char);
template void hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &);
template void hkArrayBase<hknpBodyIdPair>::removeAt(int);
template hkResult hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::reserve(int);
template void hkRefPtr<hknpBodyQualityLibrary>::setAndDontIncrementRefCount(hknpBodyQualityLibrary *);
template void hkRefPtr<hknpMaterialLibrary>::setAndDontIncrementRefCount(hknpMaterialLibrary *);
template void hkRefPtr<hknpMotionPropertiesLibrary>::setAndDontIncrementRefCount(hknpMotionPropertiesLibrary *);
template struct Emit<void (*)(hknpConstraint &, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), &hknpConstraintManager::ConstraintOps::setNextId>;
template void hkArray<hknpDeactivationState, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::setSize(int);
template void hknpGrid<hkBlockStreamBase::LinkedRange>::setSize(int);
template void hkArrayBase<hkMassElement>::setSizeUnchecked(int);
template hkBlockStreamAllocator * hkRefPtr<hkBlockStreamAllocator>::val() const;
template hkSecondaryCommandDispatcher * hkRefPtr<hkSecondaryCommandDispatcher>::val() const;
template hknpBroadPhaseConfig * hkRefPtr<hknpBroadPhaseConfig>::val() const;
template hknpEventDispatcher * hkRefPtr<hknpEventDispatcher>::val() const;
template hknpShapeTagCodec * hkRefPtr<hknpShapeTagCodec>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::value() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpWorldSignals::BodyAddedSignal(); }
void EmitCall2(void *p) { ::new (p) hknpWorldSignals::BodyAttachToCompoundSignal(); }
void EmitCall3(void *p) { ::new (p) hknpWorldSignals::BodyBufferChangedSignal(); }
void EmitCall4(void *p) { ::new (p) hknpWorldSignals::BodyBufferFullSignal(); }
void EmitCall5(void *p) { ::new (p) hknpWorldSignals::BodyChangedSignal(); }
void EmitCall6(void *p) { ::new (p) hknpWorldSignals::BodyCreatedSignal(); }
void EmitCall7(void *p) { ::new (p) hknpWorldSignals::BodyDestroyedSignal(); }
void EmitCall8(void *p) { ::new (p) hknpWorldSignals::BodyDetachToCompoundSignal(); }
void EmitCall9(void *p) { ::new (p) hknpWorldSignals::BodyRemovedSignal(); }
void EmitCall10(void *p) { ::new (p) hknpWorldSignals::BodyShapeSetSignal(); }
void EmitCall11(void *p) { ::new (p) hknpWorldSignals::BodySwitchStaticDynamicSignal(); }
void EmitCall12(void *p) { ::new (p) hknpWorldSignals::ConstraintBufferChangedSignal(); }
void EmitCall13(void *p) { ::new (p) hknpWorldSignals::ConstraintBufferFullSignal(); }
void EmitCall14(void *p) { ::new (p) hknpWorldSignals::ConstraintCreatedSignal(); }
void EmitCall15(void *p) { ::new (p) hknpWorldSignals::ConstraintDestroyedSignal(); }
void EmitCall16(void *p) { ::new (p) hknpWorldSignals::ConstraintDisabledSignal(); }
void EmitCall17(void *p) { ::new (p) hknpWorldSignals::ConstraintEnabledSignal(); }
void EmitCall18(void *p) { ::new (p) hknpWorldSignals::ImmediateConstraintAddedSignal(); }
void EmitCall19(void *p) { ::new (p) hknpWorldSignals::MotionBufferChangedSignal(); }
void EmitCall20(void *p) { ::new (p) hknpWorldSignals::MotionBufferFullSignal(); }
void EmitCall21(void *p) { ::new (p) hknpWorldSignals::MotionCreatedSignal(); }
void EmitCall22(void *p) { ::new (p) hknpWorldSignals::MotionDestroyedSignal(); }
void EmitCall23(void *p) { ::new (p) hknpWorldSignals::PostCollideSignal(); }
void EmitCall24(void *p) { ::new (p) hknpWorldSignals::PostSolveSignal(); }
void EmitCall25(void *p) { ::new (p) hknpWorldSignals::PreCollideSignal(); }
void EmitCall26(void *p) { ::new (p) hknpWorldSignals::PreSolveSignal(); }
void EmitCall27(void *p) { ::new (p) hknpWorldSignals::StaticBodyMovedSignal(); }
void EmitCall28(void *p) { ::new (p) hknpWorldSignals::WorldDestroyedSignal(); }
void EmitCall29(void *p) { ::new (p) hknpWorldSignals::WorldShiftedSignal(); }
#pragma inline_depth()
