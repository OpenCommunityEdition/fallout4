#pragma once
#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"

class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;
class hkbnpPhysicsInterface;
class hknpWorld;
struct hkBinaryReal;
struct hknpBodyId;

class hkbnpCharacterController : public hkbCharacterController {
public:
    virtual hknpWorld * getWorld() const = 0;
    virtual hknpBodyId getBodyId() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbnpCharacterController(const hkbnpPhysicsInterface &);
    virtual ~hkbnpCharacterController();
    virtual void applyVelocityModifiers(const hkbContext &, const hkbGeneratorOutput &, const hkVector4f &, hkBinaryReal, float, hkVector4f &);
    virtual void setCollisionFilterInfo(unsigned int);
    bool isInWorld() const;
protected:
    const hkbnpPhysicsInterface & m_physicsInterface;  // 0x10
    hknpCharacterSurfaceInfo m_groundInfo;  // 0x20
};
