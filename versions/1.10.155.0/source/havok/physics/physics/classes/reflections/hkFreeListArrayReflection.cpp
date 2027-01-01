#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

extern const hkClass hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass;
extern const hkClass hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass;
extern const hkClass hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass;

const hkClass hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass("hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations", 0, sizeof(hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::Members), 2, 0, 0, 0, 0);
const hkClass hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass("hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations", 0, sizeof(hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::Members), 2, 0, 0, 0, 0);
const hkClass hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass("hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance", 0, sizeof(hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Members), 2, 0, 0, 0, 0);
