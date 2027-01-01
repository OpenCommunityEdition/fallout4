#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbGetUpModifier;
class hkbNode;
struct hkInternalClassMember;

class hkbGetUpModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbGetUpModifier(hkFinishLoadedObjectFlag);
protected:
    hkbGetUpModifier(const hkbGetUpModifier &);
public:
    hkbGetUpModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_groundNormal;  // 0x60
    float m_duration;  // 0x70
    float m_alignWithGroundDuration;  // 0x74
    short m_rootBoneIndex;  // 0x78
    short m_otherBoneIndex;  // 0x7a
    short m_anotherBoneIndex;  // 0x7c
protected:
    float m_timeSinceBegin;  // 0x80
    float m_timeStep;  // 0x84
    hkBool m_initNextModify;  // 0x88
};
