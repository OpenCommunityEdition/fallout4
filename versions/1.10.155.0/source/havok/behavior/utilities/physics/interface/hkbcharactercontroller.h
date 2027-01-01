#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;
struct hkBinaryReal;

class hkbCharacterController : public hkReferencedObject {
public:
    virtual void applyVelocityModifiers(const hkbContext &, const hkbGeneratorOutput &, const hkVector4f &, hkBinaryReal, float, hkVector4f &);
    virtual void integrate(const hkVector4f &, float) = 0;
    virtual bool isIntegratedWithPhysics() const = 0;
    virtual void getPosition(hkVector4f &) const = 0;
    virtual void setPosition(const hkVector4f &) = 0;
    virtual void getLinearVelocity(hkVector4f &) const = 0;
    virtual bool checkSupport(const hkVector4f &, float, hkVector4f &) = 0;
    virtual void setCollisionFilterInfo(unsigned int) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
