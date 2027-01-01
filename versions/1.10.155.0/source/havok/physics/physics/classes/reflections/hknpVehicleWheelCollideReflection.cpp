#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

extern const hkClass hknpVehicleWheelCollideClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hknpVehicleWheelCollideWheelCollideTypeEnumItems[] = {
    {0, "INVALID_WHEEL_COLLIDE"},
    {1, "RAY_CAST_WHEEL_COLLIDE"},
    {2, "LINEAR_CAST_WHEEL_COLLIDE"},
    {3, "USER_WHEEL_COLLIDE1"},
    {4, "USER_WHEEL_COLLIDE2"},
    {5, "USER_WHEEL_COLLIDE3"},
    {6, "USER_WHEEL_COLLIDE4"},
    {7, "USER_WHEEL_COLLIDE5"},
};

static const hkInternalClassEnum hknpVehicleWheelCollideEnums[] = {
    {"WheelCollideType", hknpVehicleWheelCollideWheelCollideTypeEnumItems, 8, 0, 0},
};

const hkClassEnum *hknpVehicleWheelCollideWheelCollideTypeEnum = reinterpret_cast<const hkClassEnum *>(&hknpVehicleWheelCollideEnums[0]);

static const hkInternalClassMember hknpVehicleWheelCollideClass_Members[] = {
    {"alreadyUsed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleWheelCollide, m_alreadyUsed), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpVehicleWheelCollide, m_type), 0},
    {"wheelCollisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpVehicleWheelCollide, m_wheelCollisionFilterInfo), 0},
};

const hkClass hknpVehicleWheelCollideClass(
    "hknpVehicleWheelCollide",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleWheelCollide),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpVehicleWheelCollideEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpVehicleWheelCollideClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleWheelCollide::staticClass() {
    return hknpVehicleWheelCollideClass;
}
