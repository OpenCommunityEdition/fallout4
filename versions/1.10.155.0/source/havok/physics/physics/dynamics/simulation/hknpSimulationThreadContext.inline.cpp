// The inline functions and templates of headers that the original's compiler wrote out for hknpSimulationThreadContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBlockStreamCommandWriter;
class __declspec(dllexport) hkThreadLocalBlockStreamAllocator;
class __declspec(dllexport) hknpBodyQualityLibrary;
class __declspec(dllexport) hknpSimulationThreadContext;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hkCommand;
namespace hkBlockStreamBase { class __declspec(dllexport) Stream; }

#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"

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

template hkPadSpu<hknpDeactivationThreadData *>::hkPadSpu();
template hkPadSpu<hknpSpaceSplitterData *>::hkPadSpu();
template hkPadSpu<hknpGrid<hknpIdxRange> *>::hkPadSpu();
template hkPadSpu<hkBlockStreamCommandWriter *>::hkPadSpu();
template hkPadSpu<hkThreadLocalBlockStreamAllocator *>::hkPadSpu();
template hkPadSpu<hknpCommandGrid *>::hkPadSpu();
template hkPadSpu<hknpDeactivationStepInfo *>::hkPadSpu();
template hkPadSpu<hknpModifierManager *>::hkPadSpu();
template hkPadSpu<hknpSolverStepInfo *>::hkPadSpu();
template hkPadSpu<hknpTriangleShape *>::hkPadSpu();
template hkPadSpu<hknpWorld *>::hkPadSpu();
template hkPadSpu<hknpBodyQuality const *>::hkPadSpu();
template hkPadSpu<hknpMaterial const *>::hkPadSpu();
template hkPadSpu<hknpMotionProperties const *>::hkPadSpu();
template hkPadSpu<hknpShapeTagCodec const *>::hkPadSpu();
template hkPadSpu<bool>::hkPadSpu();
template void hkPadSpu<hknpDeactivationThreadData *>::operator=(hknpDeactivationThreadData *);
template void hkPadSpu<hknpSpaceSplitterData *>::operator=(hknpSpaceSplitterData *);
template void hkPadSpu<hkBlockStreamCommandWriter *>::operator=(hkBlockStreamCommandWriter *);
template void hkPadSpu<hkThreadLocalBlockStreamAllocator *>::operator=(hkThreadLocalBlockStreamAllocator *);
template void hkPadSpu<hknpCommandGrid *>::operator=(hknpCommandGrid *);
template void hkPadSpu<hknpModifierManager *>::operator=(hknpModifierManager *);
template void hkPadSpu<hknpTriangleShape *>::operator=(hknpTriangleShape *);
template void hkPadSpu<hknpWorld *>::operator=(hknpWorld *);
template void hkPadSpu<hknpBodyQuality const *>::operator=(hknpBodyQuality const *);
template void hkPadSpu<hknpMaterial const *>::operator=(hknpMaterial const *);
template void hkPadSpu<hknpMotionProperties const *>::operator=(hknpMotionProperties const *);
template void hkPadSpu<hknpShapeTagCodec const *>::operator=(hknpShapeTagCodec const *);
template void hkPadSpu<bool>::operator=(bool);
template struct EmitConversion<hkPadSpu<hkBlockStreamCommandWriter *>, hkBlockStreamCommandWriter *>;
template struct EmitConversion<hkPadSpu<hknpCommandGrid *>, hknpCommandGrid *>;
template hkThreadLocalBlockStreamAllocator * hkPadSpu<hkThreadLocalBlockStreamAllocator *>::operator->() const;
template hkCommand const * hkBlockStream<hkCommand>::Reader::access();
template hkCommand const * hkBlockStream<hkCommand>::Reader::advanceAndAccessNext(int);
template hkCommand const * hkBlockStream<hkCommand>::Reader::advanceAndAccessNext(hkCommand const *__restrict);

template struct Emit<hknpModifierManager * (hknpWorld::*)(), &hknpWorld::getModifierManager>;
