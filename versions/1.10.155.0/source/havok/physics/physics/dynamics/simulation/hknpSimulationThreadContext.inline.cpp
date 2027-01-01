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

template hkPadSpu<hknpDeactivationThreadData *>::hkPadSpu();
template hkPadSpu<hknpGrid<hknpIdxRange> *>::hkPadSpu();
template hkPadSpu<hkBlockStreamCommandWriter *>::hkPadSpu();
template hkPadSpu<hkThreadLocalBlockStreamAllocator *>::hkPadSpu();
template hkPadSpu<hknpDeactivationStepInfo *>::hkPadSpu();
template hkPadSpu<hknpModifierManager *>::hkPadSpu();
template hkPadSpu<hknpSolverStepInfo *>::hkPadSpu();
template hkPadSpu<hknpBodyQuality const *>::hkPadSpu();
template hkPadSpu<hknpMaterial const *>::hkPadSpu();
template hkPadSpu<hknpMotionProperties const *>::hkPadSpu();
template hkPadSpu<bool>::hkPadSpu();
template void hkPadSpu<hknpDeactivationThreadData *>::operator=(hknpDeactivationThreadData *);
template void hkPadSpu<hkBlockStreamCommandWriter *>::operator=(hkBlockStreamCommandWriter *);
template void hkPadSpu<hkThreadLocalBlockStreamAllocator *>::operator=(hkThreadLocalBlockStreamAllocator *);
template void hkPadSpu<hknpModifierManager *>::operator=(hknpModifierManager *);
template void hkPadSpu<hknpBodyQuality const *>::operator=(hknpBodyQuality const *);
template void hkPadSpu<hknpMaterial const *>::operator=(hknpMaterial const *);
template void hkPadSpu<hknpMotionProperties const *>::operator=(hknpMotionProperties const *);
template void hkPadSpu<bool>::operator=(bool);
