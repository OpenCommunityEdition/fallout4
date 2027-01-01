#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { namespace {

AnimationEventArguments::AnimationEventArguments(const TESObjectREFR *apSenderObj, const BSFixedString &asEventName,
                                                 BSScript::IVirtualMachine &arVM) : pSender(apSenderObj), sEventName(asEventName),
                                                 rVM(arVM) {}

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

CleanupListFunctor::CleanupListFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspTargetObj) :
                                       spTargetObj(aspTargetObj) {}

}}  // namespace GameScript
