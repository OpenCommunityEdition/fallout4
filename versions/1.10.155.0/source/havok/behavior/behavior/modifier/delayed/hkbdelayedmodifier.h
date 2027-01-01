#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbDelayedModifier;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
struct hkInternalClassMember;

class hkbDelayedModifier : public hkbModifierWrapper {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbDelayedModifier(hkFinishLoadedObjectFlag);
protected:
    hkbDelayedModifier(const hkbDelayedModifier &);
public:
    hkbDelayedModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
protected:
    bool isChildActive() const;
public:
    static const hkInternalClassMember Members[0];
    float m_delaySeconds;  // 0x60
    float m_durationSeconds;  // 0x64
protected:
    float m_secondsElapsed;  // 0x68
    hkBool m_isActive;  // 0x6c
};
