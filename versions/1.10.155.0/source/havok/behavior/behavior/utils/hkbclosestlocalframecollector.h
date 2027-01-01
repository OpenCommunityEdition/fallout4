#pragma once
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"

class hkLocalFrame;
class hkLocalFrameGroup;
class hkReferencedObject;
class hkbCharacter;

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbClosestLocalFrameCollector(const char *);
    virtual void addFrame(const hkLocalFrame *, float);
    void setRigidBody(hkReferencedObject *);
    void setCharacterAndBone(hkbCharacter *, short);
    void setMinimumDistance(float);
    void setGroup(const hkLocalFrameGroup *);
    hkbHandle m_handle;  // 0x10
    float m_closestDist;  // 0x40
private:
    hkbHandle m_defaultHandle;  // 0x48
    float m_minDistance;  // 0x78
    const char * m_localFrameName;  // 0x80
    const hkLocalFrameGroup * m_group;  // 0x88
};
