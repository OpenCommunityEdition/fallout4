#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a6b7c0
// hkbnpCharacterController::hkbnpCharacterController   hkbnpcharactercontroller.cpp:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a6b7d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141a6b7d0 (symbol map: hkbnpCharacterController::hkbnpCharacterController(hkbnpPhysicsInterface const&);
//      m_surfaceInfo at +0x20 is the hknpCharacterSurfaceInfo passed to hknpCharacterProxy::checkSupportWithCollector)

class hkbnpPhysicsInterface;

struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hknpCharacterSurfaceInfo()
        : m_isSurfaceDynamic(false)
        , m_supportedState(SUPPORTED)
        , m_surfaceDistanceExcess(0.0f)
    {
        m_surfaceNormal = hkVector4::getConstant<HK_QUADREAL_0010>();
        m_surfaceVelocity.setZero();
    }

    hkBool m_isSurfaceDynamic;                          // 00
    hkEnum<SupportedState, hkUint8> m_supportedState;   // 01
    hkReal m_surfaceDistanceExcess;                     // 04
    hkVector4 m_surfaceNormal;                          // 10
    hkVector4 m_surfaceVelocity;                        // 20
};

class hkbCharacterController : public hkReferencedObject
{
public:
    virtual ~hkbCharacterController() {}
};

class hkbnpCharacterController : public hkbCharacterController
{
public:
    hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface);
    virtual ~hkbnpCharacterController();

protected:
    const hkbnpPhysicsInterface* m_physicsInterface;   // 10
    hknpCharacterSurfaceInfo m_surfaceInfo;            // 20
};

hkbnpCharacterController::hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface)
    : m_physicsInterface(&physicsInterface)
{
    m_surfaceInfo.m_surfaceNormal.setAll(5.0f);
}
}   // namespace f4m_141a6b7d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a6bcb0
// hkbnpCharacterController::setCollisionFilterInfo   hkbnpcharactercontroller.cpp:184
namespace f4m_141a6bcc0 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hknpWorld_setBodyCollisionFilterInfo(uint64_t, uint32_t, uint32_t, uint64_t);

void hkbnpCharacterController_setCollisionFilterInfo(int64_t *argument1,uint32_t argument2)
{
  uint64_t value1;
  uint32_t buffer8 [2];

  ((Callback2V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(buffer8));
  value1 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x60)))((uint64_t)(argument1));
  hknpWorld_setBodyCollisionFilterInfo((uint64_t)(value1), (uint32_t)(buffer8[0]), (uint32_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_141a6bcc0
