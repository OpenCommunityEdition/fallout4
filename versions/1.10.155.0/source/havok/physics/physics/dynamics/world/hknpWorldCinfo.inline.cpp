// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldCinfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"

template hkRefPtr<hknpBodyQualityLibrary>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpBroadPhaseConfig>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpBroadPhaseConfig>::hkRefPtr<hknpBroadPhaseConfig>();
template hkRefPtr<hknpMaterialLibrary>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpMotionPropertiesLibrary>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpBroadPhaseConfig>::~hkRefPtr<hknpBroadPhaseConfig>();
template void hkRefPtr<hknpBodyQualityLibrary>::operator=(hknpBodyQualityLibrary *);
template void hkRefPtr<hknpBroadPhaseConfig>::operator=(hkRefPtr<hknpBroadPhaseConfig> const &);
template void hkRefPtr<hknpBroadPhaseConfig>::operator=(hknpBroadPhaseConfig *);
template void hkRefPtr<hknpMaterialLibrary>::operator=(hknpMaterialLibrary *);
template void hkRefPtr<hknpMotionPropertiesLibrary>::operator=(hknpMotionPropertiesLibrary *);
