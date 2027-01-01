#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbDetectCloseToGroundModifier;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag);
protected:
    hkbDetectCloseToGroundModifier(const hkbDetectCloseToGroundModifier &);
public:
    hkbDetectCloseToGroundModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkbEventProperty m_closeToGroundEvent;  // 0x58
    float m_closeToGroundHeight;  // 0x68
    float m_raycastDistanceDown;  // 0x6c
    unsigned int m_collisionFilterInfo;  // 0x70
    short m_boneIndex;  // 0x74
    short m_animBoneIndex;  // 0x76
protected:
    hkBool m_isCloseToGround;  // 0x78
};
