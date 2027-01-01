#pragma once
#include "havok/behavior/physicsbridge/charactercontroller/hkbnpcharactercontroller.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;
class hkbnpPhysicsInterface;
class hknpCharacterProxy;
class hknpWorld;
struct hkBinaryReal;
struct hknpBodyId;
struct hknpCharacterProxyCinfo;

class hkbnpCharacterProxyController : public hkbnpCharacterController {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbnpCharacterProxyController);
    hkbnpCharacterProxyController(const hkbnpPhysicsInterface &, hknpCharacterProxyCinfo &);
    virtual ~hkbnpCharacterProxyController();
    virtual void applyVelocityModifiers(const hkbContext &, const hkbGeneratorOutput &, const hkVector4f &, hkBinaryReal, float, hkVector4f &);
    virtual void integrate(const hkVector4f &, float);
    virtual bool isIntegratedWithPhysics() const;
    virtual void getPosition(hkVector4f &) const;
    virtual void setPosition(const hkVector4f &);
    virtual void getLinearVelocity(hkVector4f &) const;
    virtual bool checkSupport(const hkVector4f &, float, hkVector4f &);
    virtual hknpWorld * getWorld() const;
    virtual hknpBodyId getBodyId() const;
protected:
    hkRefPtr<hknpCharacterProxy> m_characterProxy;  // 0x50
};
