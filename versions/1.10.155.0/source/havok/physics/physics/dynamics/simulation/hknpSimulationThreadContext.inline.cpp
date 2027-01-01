// The inline functions and templates of headers that the original's compiler wrote out for hknpSimulationThreadContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBlockStreamCommandWriter;
class __declspec(dllexport) hkThreadLocalBlockStreamAllocator;

#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

template hkPadSpu<hknpDeactivationThreadData *>::hkPadSpu<hknpDeactivationThreadData *>();
template hkPadSpu<hknpGrid<hknpIdxRange> *>::hkPadSpu<hknpGrid<hknpIdxRange> *>();
template hkPadSpu<hkBlockStreamCommandWriter *>::hkPadSpu<hkBlockStreamCommandWriter *>();
template hkPadSpu<hkThreadLocalBlockStreamAllocator *>::hkPadSpu<hkThreadLocalBlockStreamAllocator *>();
template hkPadSpu<hknpDeactivationStepInfo *>::hkPadSpu<hknpDeactivationStepInfo *>();
template hkPadSpu<hknpModifierManager *>::hkPadSpu<hknpModifierManager *>();
template hkPadSpu<hknpSolverStepInfo *>::hkPadSpu<hknpSolverStepInfo *>();
template hkPadSpu<hknpBodyQuality const *>::hkPadSpu<hknpBodyQuality const *>();
template hkPadSpu<hknpMaterial const *>::hkPadSpu<hknpMaterial const *>();
template hkPadSpu<hknpMotionProperties const *>::hkPadSpu<hknpMotionProperties const *>();
template hkPadSpu<bool>::hkPadSpu<bool>();
template void hkPadSpu<hknpDeactivationThreadData *>::operator=(hknpDeactivationThreadData *);
template void hkPadSpu<hkBlockStreamCommandWriter *>::operator=(hkBlockStreamCommandWriter *);
template void hkPadSpu<hkThreadLocalBlockStreamAllocator *>::operator=(hkThreadLocalBlockStreamAllocator *);
template void hkPadSpu<hknpModifierManager *>::operator=(hknpModifierManager *);
template void hkPadSpu<hknpBodyQuality const *>::operator=(hknpBodyQuality const *);
template void hkPadSpu<hknpMaterial const *>::operator=(hknpMaterial const *);
template void hkPadSpu<hknpMotionProperties const *>::operator=(hknpMotionProperties const *);
template void hkPadSpu<bool>::operator=(bool);
template hkThreadLocalBlockStreamAllocator * hkPadSpu<hkThreadLocalBlockStreamAllocator *>::operator->() const;
