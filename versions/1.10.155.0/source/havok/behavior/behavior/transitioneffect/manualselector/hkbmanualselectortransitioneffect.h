#pragma once
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbCustomIdSelector;
class hkbGeneratorOutput;
class hkbManualSelectorTransitionEffect;
class hkbStateMachine;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbManualSelectorTransitionEffect);
    static const hkClass & staticClass();

    hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag)
        : hkbTransitionEffect(flag), m_transitionEffects(flag), m_indexSelector(flag) {}

protected:
    hkbManualSelectorTransitionEffect(const hkbManualSelectorTransitionEffect &);
public:

    hkbManualSelectorTransitionEffect()
        : hkbTransitionEffect(HKB_NODE_TYPE_END_OF_SPU_TRANSITION_EFFECTS), m_selectedIndex(0), m_currentTransitionEffect(0),
          m_parentStateMachine(0), m_referenceBehavior(0) {}

    virtual ~hkbManualSelectorTransitionEffect();
    const hkbStateMachine * getCurrentStateMachine() const;
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const { return true; }
    virtual void updateSync(const hkbContext &);
    virtual bool isDone();
    virtual void setParentStateMachine(const hkbContext &, const hkbStateMachine &);
    virtual float getFromGeneratorBlendOutTime();
    virtual float getToGeneratorBlendInTime();
    virtual void computePatchedBindings(const hkbContext &, const hkbBehaviorGraph &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
protected:
    void selectCurrentTransitionEffect(const hkbContext &);
public:
    static const hkInternalClassMember Members[0];
    hkArray<hkbTransitionEffect *, hkContainerHeapAllocator> m_transitionEffects;  // 0xa8
    unsigned char m_selectedIndex;  // 0xb8
    hkRefPtr<hkbCustomIdSelector> m_indexSelector;  // 0xc0
protected:
    unsigned char m_currentTransitionEffectIndex;  // 0xc8
    hkbTransitionEffect * m_currentTransitionEffect;  // 0xd0
    const hkbStateMachine * m_parentStateMachine;  // 0xd8
    const hkbBehaviorGraph * m_referenceBehavior;  // 0xe0
};
