// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldCinfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpWorldCinfo;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/hknpworldcinfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

template hkRefPtr<hknpBodyQualityLibrary>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpBroadPhaseConfig>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpBroadPhaseConfig>::hkRefPtr();
template hkRefPtr<hknpCollisionFilter>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpCollisionFilter>::hkRefPtr();
template hkRefPtr<hknpMaterialLibrary>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpMotionPropertiesLibrary>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpShapeTagCodec>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpBroadPhaseConfig>::~hkRefPtr();
template hkRefPtr<hknpCollisionFilter>::~hkRefPtr();
template void hkEnum<hknpWorldCinfo::SimulationType, unsigned char>::operator=(hknpWorldCinfo::SimulationType);
template void hkRefPtr<hknpBodyQualityLibrary>::operator=(hknpBodyQualityLibrary *);
template void hkRefPtr<hknpBroadPhaseConfig>::operator=(hkRefPtr<hknpBroadPhaseConfig> const &);
template void hkRefPtr<hknpBroadPhaseConfig>::operator=(hknpBroadPhaseConfig *);
template void hkRefPtr<hknpCollisionFilter>::operator=(hkRefPtr<hknpCollisionFilter> const &);
template void hkRefPtr<hknpMaterialLibrary>::operator=(hknpMaterialLibrary *);
template void hkRefPtr<hknpMotionPropertiesLibrary>::operator=(hknpMotionPropertiesLibrary *);
