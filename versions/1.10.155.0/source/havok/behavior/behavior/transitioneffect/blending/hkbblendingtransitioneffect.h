#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbBlendingTransitionEffect;
class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits {
        FLAG_NONE,
        FLAG_IGNORE_FROM_WORLD_FROM_MODEL,
        FLAG_SYNC,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION = 8,
    };
    enum EndMode {
        END_MODE_NONE,
        END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR,
        END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR,
    };
    typedef unsigned short Flags;
protected:
    virtual bool isSyncable(hkbBehaviorGraph &);
    virtual bool hasToGeneratorBeenActivatedInThisFrame() const;
    virtual bool useFromGeneratorToSyncOnly() const;
    virtual const hkbGeneratorSyncInfo & getFromGeneratorSyncInfo(hkbBehaviorGraph &);
    virtual float getTransitionDuration() const;
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBlendingTransitionEffect);
    static const hkClass & staticClass();
    hkbBlendingTransitionEffect(hkFinishLoadedObjectFlag flag) : hkbTransitionEffect(flag), m_characterPoseAtBeginningOfTransition(flag) {}

    hkbBlendingTransitionEffect(float duration, unsigned short flags, hkbBlendingTransitionEffect::EndMode endMode)
        : hkbTransitionEffect(HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT), m_duration(duration), m_toGeneratorStartTimeFraction(0.0f),
          m_flags(flags), m_endMode(endMode), m_blendCurve(hkbBlendCurveUtils::BLEND_CURVE_SMOOTH), m_alignmentBone(-1),
          m_timeRemaining(0.0f), m_timeInTransition(0.0f),
          m_toGeneratorSelfTranstitionMode(static_cast<hkbTransitionEffect::SelfTransitionMode>(-1)), m_initializeCharacterPose(false),
          m_alignThisFrame(false) {}

protected:
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect &);
public:

    hkbBlendingTransitionEffect()
        : hkbTransitionEffect(HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT), m_duration(0.0f), m_toGeneratorStartTimeFraction(0.0f),
          m_flags(FLAG_NONE), m_endMode(END_MODE_NONE), m_blendCurve(hkbBlendCurveUtils::BLEND_CURVE_SMOOTH), m_alignmentBone(-1),
          m_timeRemaining(0.0f), m_timeInTransition(0.0f),
          m_toGeneratorSelfTranstitionMode(static_cast<hkbTransitionEffect::SelfTransitionMode>(-1)), m_initializeCharacterPose(false),
          m_alignThisFrame(false) {}

    virtual void activate(const hkbContext &);
    void update(const hkbContext &, float, const hkbGenerator *);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    void updateSync(const hkbContext &, const hkbGenerator *);
    virtual void updateSync(const hkbContext &);
    virtual bool isDone();
    virtual float getFromGeneratorBlendOutTime();
    virtual float getToGeneratorBlendInTime();
    float QDuration() const;
    float QTimeInTransition() const { return m_timeInTransition; }
    hkBool QApplySelfTransition() const;
    void SetTransitionPercent(float);
    void SetTimeInTransition(float afTimeInTransition);
    void SetApplySelfTransition(hkBool abApplySelfTransition);
    const hkbGenerator * QFromGenerator() const;
protected:
    void updateTimeRemaining(float, const hkbGeneratorSyncInfo &);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    float m_duration;  // 0xa8
    float m_toGeneratorStartTimeFraction;  // 0xac
    hkFlags<hkbBlendingTransitionEffect::FlagBits, unsigned short> m_flags;  // 0xb0
    hkEnum<hkbBlendingTransitionEffect::EndMode, signed char> m_endMode;  // 0xb2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;  // 0xb3
    short m_alignmentBone;  // 0xb4
protected:
    hkVector4f m_fromPos;  // 0xc0
    hkQuaternionf m_fromRot;  // 0xd0
    hkVector4f m_toPos;  // 0xe0
    hkQuaternionf m_toRot;  // 0xf0
    hkVector4f m_lastPos;  // 0x100
    hkQuaternionf m_lastRot;  // 0x110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // 0x120
    float m_timeRemaining;  // 0x130
    float m_timeInTransition;  // 0x134
    hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // 0x138
    hkBool m_initializeCharacterPose;  // 0x139
    hkBool m_alignThisFrame;  // 0x13a
    hkBool m_alignmentFinished;  // 0x13b
};
