#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418b8700
// hkbBehaviorLoadingUtils::assignAnimationBinding   hkbbehaviorloadingutils.cpp:577
namespace f4m_1418b8710 {
template <typename V, typename A>
class hkStringMap
{
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton* getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton* skeleton);
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    char m_pad[0x08];
    hkaAnimation* m_animation;
};

class hkaPartitionedAnimationUtility
{
public:
    static bool hasValidPartitions(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton);
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers* bindingWithTriggers,
                                             const hkStringMap<int, hkContainerHeapAllocator>& annotationToEventIdMap);
};

class hkbBehaviorLoadingUtils
{
private:
    static bool assignAnimationBinding(hkbAnimationBindingWithTriggers* bwt, hkaAnimationBinding* animationBinding,
                                       const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                       const hkaSkeleton& skeleton);
};

// src: PC_PDB_2019 0x1418b8710
bool hkbBehaviorLoadingUtils::assignAnimationBinding(hkbAnimationBindingWithTriggers* bwt,
                                                     hkaAnimationBinding* animationBinding,
                                                     const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                                     const hkaSkeleton& skeleton)
{
    if (bwt == 0 || animationBinding == 0)
    {
        return false;
    }

    hkaAnimation* animation = animationBinding->m_animation;
    if (animation != 0 && animation->requiresSkeleton() && animationBinding->m_animation->getSkeleton() == 0)
    {
        animationBinding->m_animation->setSkeleton(&skeleton);
    }

    if (!hkaPartitionedAnimationUtility::hasValidPartitions(*animationBinding, skeleton))
    {
        return false;
    }

    bwt->m_binding.setAndDontIncrementRefCount(animationBinding);

    if (annotationToEventIdMap != 0)
    {
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(bwt, *annotationToEventIdMap);
    }
    return true;
}
}   // namespace f4m_1418b8710
