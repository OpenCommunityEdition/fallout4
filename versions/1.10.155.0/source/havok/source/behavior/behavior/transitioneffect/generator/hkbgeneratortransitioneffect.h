#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorTransitionEffect;
struct hkInternalClassMember;

class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
public:
    enum ToGeneratorState {
        STATE_INACTIVE,
        STATE_READY_FOR_SET_LOCAL_TIME,
        STATE_READY_FOR_APPLY_SELF_TRANSITION_MODE,
        STATE_ACTIVE,
    };
    enum Stage {
        STAGE_BLENDING_IN,
        STAGE_PLAYING_TRANSITION_GENERATOR,
        STAGE_BLENDING_OUT,
    };
    enum ChildState {
        CHILD_FROM_GENERATOR,
        CHILD_TRANSITION_GENERATOR,
        CHILD_TO_GENERATOR,
        CHILD_NONE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbGeneratorTransitionEffect);
    static const hkClass & staticClass();
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag) : hkbTransitionEffect(flag), m_transitionGenerator(flag) {}
protected:
    hkbGeneratorTransitionEffect(const hkbGeneratorTransitionEffect &);
public:

    hkbGeneratorTransitionEffect()
        : hkbTransitionEffect(HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT), m_blendInDuration(0.0f), m_blendOutDuration(0.0f),
          m_syncToGeneratorStartTime(true), m_timeInTransition(0.0f), m_duration(0.0f), m_effectiveBlendInDuration(0.0f),
          m_effectiveBlendOutDuration(0.0f), m_toGeneratorState(STATE_INACTIVE), m_echoTransitionGenerator(false),
          m_toGeneratorSelfTransitionMode(static_cast<hkbTransitionEffect::SelfTransitionMode>(-1)), m_justActivated(false),
          m_updateActiveNodes(false), m_stage(STAGE_BLENDING_IN) {}

    virtual ~hkbGeneratorTransitionEffect();
    void setTransitionGenerator(hkbGenerator *);
    hkbGenerator * getTransitionGenerator() const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual bool isDone();
    virtual float getFromGeneratorBlendOutTime();
    virtual float getToGeneratorBlendInTime();
    float QTimeInTransition() const { return m_timeInTransition; }
    hkBool QApplySelfTransition() const;
    void SetTimeInTransition(float);
    void SetApplySelfTransition(hkBool abApplySelfTransition);
private:
    void updateInternal(const hkbContext &);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
protected:
    void computeStage();
public:
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbGenerator> m_transitionGenerator;  // 0xa8
    float m_blendInDuration;  // 0xb0
    float m_blendOutDuration;  // 0xb4
    hkBool m_syncToGeneratorStartTime;  // 0xb8
protected:
    hkEnum<hkbGeneratorTransitionEffect::ChildState, signed char> m_childState[2];  // 0xb9
    float m_timeInTransition;  // 0xbc
    float m_duration;  // 0xc0
    float m_effectiveBlendInDuration;  // 0xc4
    float m_effectiveBlendOutDuration;  // 0xc8
    hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char> m_toGeneratorState;  // 0xcc
    hkBool m_echoTransitionGenerator;  // 0xcd
    hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char> m_toGeneratorSelfTransitionMode;  // 0xce
    hkBool m_justActivated;  // 0xcf
    hkBool m_updateActiveNodes;  // 0xd0
    hkEnum<hkbGeneratorTransitionEffect::Stage, signed char> m_stage;  // 0xd1
};
