#pragma once
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbExtrapolatingTransitionEffect;
class hkbGeneratorOutput;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbExtrapolatingTransitionEffect(hkFinishLoadedObjectFlag);
protected:
    hkbExtrapolatingTransitionEffect(const hkbExtrapolatingTransitionEffect &);
public:
    hkbExtrapolatingTransitionEffect(float, unsigned short, hkbBlendingTransitionEffect::EndMode);
    hkbExtrapolatingTransitionEffect();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> &, const hkbContext &);
    virtual bool canRecycleOutput() const;
    virtual bool isDone();
protected:
    virtual bool isSyncable(hkbBehaviorGraph &);
    virtual bool hasToGeneratorBeenActivatedInThisFrame() const;
    virtual bool useFromGeneratorToSyncOnly() const;
    virtual const hkbGeneratorSyncInfo & getFromGeneratorSyncInfo(hkbBehaviorGraph &);
    virtual float getTransitionDuration() const;
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
protected:
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;  // 0x140
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;  // 0x1e8
    hkQsTransformf m_worldFromModel;  // 0x210
    hkQsTransformf m_motion;  // 0x240
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;  // 0x270
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;  // 0x280
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;  // 0x290
    float m_toGeneratorDuration;  // 0x2a0
    hkBool m_isFromGeneratorActive;  // 0x2a4
    hkBool m_gotPose;  // 0x2a5
    hkBool m_gotAdditivePose;  // 0x2a6
};
