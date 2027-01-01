#pragma once
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaSkeleton;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbHoldFromBlendingTransitionEffect;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;
template <class T, class U> class hkArray;

class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbHoldFromBlendingTransitionEffect(hkFinishLoadedObjectFlag);
protected:
    hkbHoldFromBlendingTransitionEffect(const hkbHoldFromBlendingTransitionEffect &);
public:
    hkbHoldFromBlendingTransitionEffect();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> &, const hkbContext &);
    static const hkInternalClassMember Members[0];
private:
    hkQsTransformf * m_heldFromPose;  // 0x140
    int m_heldFromPoseSize;  // 0x148
    hkQsTransformf m_heldWorldFromModel;  // 0x150
    const hkaSkeleton * m_heldFromSkeleton;  // 0x180
};
