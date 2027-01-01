#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bsuniquebehaviorserver.local.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"

extern MEM_CONTEXT etMemContextS;

namespace {

const char *BehaviorGraphQueuePolicy::QName() {
    return "DeferredDeleter:hkbBehaviorGraph";
}

}  // namespace

UniqueBehaviorServerHelper::~UniqueBehaviorServerHelper() {}

namespace UniqueBehaviorServer {

void GetUniqueBehaviors(BSTSmallArray<LoadedBehavior, 1> &arBehaviorToMakeUniqueA) {
    AutoMemContext memContext(MC_HAVOK_BEHAVIOR, true, __FILE__, __LINE__);
    if (&UniqueBehaviorServerHelper::QInstance())
        UniqueBehaviorServerHelper::QInstance().GetUniqueBehaviors(arBehaviorToMakeUniqueA);
}

void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> &arBehaviorToReturnA) {
    AutoMemContext memContext(MC_HAVOK_BEHAVIOR, true, __FILE__, __LINE__);
    if (&UniqueBehaviorServerHelper::QInstance())
        UniqueBehaviorServerHelper::QInstance().ReturnBehaviors(arBehaviorToReturnA);
}

}  // namespace UniqueBehaviorServer
