#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class BGSGamebryoSequenceGenerator;
class BGSGamebryoSequenceTrigger;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class BGSGamebryoSequenceTrigger {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BGSGamebryoSequenceTrigger);
    BGSGamebryoSequenceTrigger(const BGSGamebryoSequenceTrigger &);
    BGSGamebryoSequenceTrigger(float, int, const char *);
    BGSGamebryoSequenceTrigger(float, int);
    BGSGamebryoSequenceTrigger();
    float QTriggerTime() const { return m_fTime; }
    const hkbEventProperty & QEvent() const { return m_Event; }
protected:
    float m_fTime;  // 0x0
    hkbEventProperty m_Event;  // 0x8
};

class BGSGamebryoSequenceGenerator : public hkbGenerator {
public:
    enum BlendModeFunction {
        BMF_NONE,
        BMF_PERCENT,
        BMF_ONE_MINUS_PERCENT,
    };
    enum UseTimeVariable {
        NOT_USING_TIME_PERCENTAGE,
        USING_TIME_PERCENTAGE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(BGSGamebryoSequenceGenerator);
    static const hkClass & staticClass();
protected:
    BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator &);
public:
    BGSGamebryoSequenceGenerator(hkFinishLoadedObjectFlag flag);
    BGSGamebryoSequenceGenerator();
    virtual ~BGSGamebryoSequenceGenerator();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const { return true; }
    virtual void setLocalTime(const hkbContext &arHkbContext, float afValue) { m_fTime = afValue; }
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    float QCurrentTime() const { return m_fTime; }
    float GetBlendPercentage() const;
    void SetLooping(bool abLooping) { m_bLooping = abLooping; }
    bool QLooping() const { return m_bLooping; }
    static const hkInternalClassMember Members[0];
    char * m_pSequence;  // 0x88
    hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char> m_eBlendModeFunction;  // 0x90
    float m_fPercent;  // 0x94
    hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char> m_eUseTimePercentage;  // 0x98
    float m_fTimePercent;  // 0x9c
protected:
    hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> m_events;  // 0xa0
    float m_fTime;  // 0xb0
    hkBool m_bDelayedActivate;  // 0xb4
    hkBool m_bLooping;  // 0xb5
};
