#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkQsTransformf;
class hkbCharacterController;
class hkbContext;
class hkbGeneratorOutput;
class hkbPhysicsInterface;

class hkbCharacterControllerDriver : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterControllerDriver();
    virtual ~hkbCharacterControllerDriver();
    bool isEnabled() const;
    void setEnabled(bool);
    void drive(float, hkbContext &, const hkbGeneratorOutput &);
    void postPhysics(float, hkbContext &, hkbGeneratorOutput &);
    bool isIntegratedWithPhysics() const;
    const hkVector4f & getPosition() const;
    const hkVector4f & getLinearVelocity() const;
    bool isSupported() const;
    const hkVector4f & getSupportingNormal() const;
    void reset();
    const hkbCharacterController * getController() const;
    void setCollisionFilterInfo(unsigned int);
protected:
    void createController(hkbPhysicsInterface *, const hkbContext &, const hkQsTransformf &);
    hkRefPtr<hkbCharacterController> m_controller;  // 0x10
    hkVector4f m_expectedPosition;  // 0x20
    hkVector4f m_horizontalDisplacement;  // 0x30
    float m_verticalDisplacement;  // 0x40
    hkBool m_isSupported;  // 0x44
    hkVector4f m_supportingNormal;  // 0x50
    hkVector4f m_storedPosition;  // 0x60
    hkVector4f m_storedLinearVelocity;  // 0x70
    hkBool m_isEnabled;  // 0x80
};
