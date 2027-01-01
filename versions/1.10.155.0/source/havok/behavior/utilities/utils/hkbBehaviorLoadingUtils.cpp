#include "havok/animation/animation/animation/util/hkapartitionedanimationutility.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorloadingutils.h"
#include "havok/source/common/base/types/hkrefptr.h"

bool hkbBehaviorLoadingUtils::assignAnimationBinding(hkbAnimationBindingWithTriggers *bwt, hkaAnimationBinding *animationBinding,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap, const hkaSkeleton &skeleton) {
    if (!bwt || !animationBinding)
        return false;
    hkaAnimation *animation = animationBinding->m_animation.val();
    if (animation && animation->requiresSkeleton() && !animationBinding->m_animation->getSkeleton())
        animationBinding->m_animation->setSkeleton(&skeleton);
    if (!hkaPartitionedAnimationUtility::hasValidPartitions(*animationBinding, skeleton))
        return false;
    bwt->m_binding.setAndDontIncrementRefCount(animationBinding);
    if (annotationToEventIdMap)
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(bwt, *annotationToEventIdMap);
    return true;
}
