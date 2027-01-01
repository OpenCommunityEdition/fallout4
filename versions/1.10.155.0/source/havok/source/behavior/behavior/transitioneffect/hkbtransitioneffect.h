#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbStateMachine;
class hkbTransitionEffect;
struct hkInternalClassMember;
struct hkbSyncVariableSetup;

class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC,
        SELF_TRANSITION_MODE_CONTINUE,
        SELF_TRANSITION_MODE_RESET,
        SELF_TRANSITION_MODE_BLEND,
    };
    enum EventMode {
        EVENT_MODE_DEFAULT,
        EVENT_MODE_PROCESS_ALL,
        EVENT_MODE_IGNORE_FROM_GENERATOR,
        EVENT_MODE_IGNORE_TO_GENERATOR,
    };
    virtual bool isDone() = 0;
    virtual float getFromGeneratorBlendOutTime() = 0;
    virtual float getToGeneratorBlendInTime() = 0;
    virtual void setParentStateMachine(const hkbContext &, const hkbStateMachine &) {}
    virtual void computePatchedBindings(const hkbContext &, const hkbBehaviorGraph &);
    HK_DECLARE_CLASS_ALLOCATOR(hkbTransitionEffect);
    static const hkClass & staticClass();
    hkbTransitionEffect(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag), m_patchedBindingInfo(flag) {}
protected:
    hkbTransitionEffect(const hkbTransitionEffect &);
public:

    hkbTransitionEffect(hkbNodeType type)
        : hkbGenerator(type), m_selfTransitionMode(SELF_TRANSITION_MODE_BLEND), m_eventMode(EVENT_MODE_DEFAULT),
          m_defaultEventMode(EVENT_MODE_IGNORE_FROM_GENERATOR), m_fromGenerator(0), m_toGenerator(0) {}

    void setFromGenerator(hkbGenerator *);
    void setToGenerator(hkbGenerator *);
    const hkbGenerator * getFromGenerator() const;
    const hkbGenerator * getToGenerator() const;
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
protected:
    hkbTransitionEffect::SelfTransitionMode computeSelfTransitionMode(const hkbContext &, hkbGenerator *);
    void applySelfTransitionMode(const hkbContext &, hkbGenerator *, hkbTransitionEffect::SelfTransitionMode);
    int getEventMode();
public:
    bool isBorrowedTransitionEffect();
    static const hkInternalClassMember Members[0];
    hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char> m_selfTransitionMode;  // 0x88
    hkEnum<hkbTransitionEffect::EventMode, signed char> m_eventMode;  // 0x89
protected:
    hkEnum<hkbTransitionEffect::EventMode, signed char> m_defaultEventMode;  // 0x8a
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;  // 0x90
    hkbGenerator * m_fromGenerator;  // 0x98
    hkbGenerator * m_toGenerator;  // 0xa0
};
