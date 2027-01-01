#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"

namespace GameScript { namespace {

BSContainer::ForEachResult SendEventFunctor(const BSScript::Object *apObject,
                                            const BSTSmartPointer<Internal::AnimationEventCallback,
                                            BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    if (arTSmartPointer)
        arTSmartPointer->Send();
    return BSContainer::Continue;
}

BSContainer::ForEachResult GraphDeadFunctor(const BSScript::Object *apObject,
                                            const BSTSmartPointer<Internal::AnimationEventCallback,
                                            BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    if (arTSmartPointer)
        arTSmartPointer->SendGraphDead();
    return BSContainer::Continue;
}

}}  // namespace GameScript
