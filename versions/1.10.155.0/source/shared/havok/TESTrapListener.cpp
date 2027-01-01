#include "bscore/bsassert.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/testraplistener.h"
#include "shared/havok/testraplistener.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Havok\\TESTrapListener.cpp"
namespace ActiveTriggers { extern __declspec(thread) TESObjectREFR *pIgnoreTriggerExitRefr; }

SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);

namespace ActiveTriggers {

BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggersA;
BSSpinLock TriggerDataLock;

bool FindTrigger(const TrapTriggerInfo &arOne, const TrapTriggerInfo &arTwo) {
    return arOne.hTriggerRef == arTwo.hTriggerRef;
}

bool FindHitRef(const TrapTriggerInfo &arOne, const TrapTriggerInfo &arTwo) {
    return arOne.hHitRef == arTwo.hHitRef;
}

bool CompareTrapTriggerInfo(const TrapTriggerInfo &arOne, const TrapTriggerInfo &arTwo) {
    return arOne.hHitRef == arTwo.hHitRef && arOne.hTriggerRef == arTwo.hTriggerRef;
}

RemoveFoundTrigger::RemoveFoundTrigger(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRemoveTrigger) :
                                       hRemoveTrigger(ahRemoveTrigger) {}

}  // namespace ActiveTriggers

namespace ActiveTriggers { namespace {

hknpBSSpecificBodiesCollector::~hknpBSSpecificBodiesCollector() {}

}}  // namespace ActiveTriggers

namespace ActiveTriggers {

void IgnoreActiveTriggerDeletion(TESObjectREFR *apRefr) {
    BSASSERT(637, !pIgnoreTriggerExitRefr || !apRefr,
        "pIgnoreTriggerExitRefr should be reset to nullptr before being assigned a non-nullptr value");
    pIgnoreTriggerExitRefr = apRefr;
}

}  // namespace ActiveTriggers

TESTrapListener::~TESTrapListener() {}

bool TESTrapListener::CheckTargetValid(TESObjectREFR *apTrigger, TESObjectREFR *apTarget) {
    if (apTrigger->GetObjectReference()->GetFormTypeAsChar() == 27)
        return TESObjectACTI::GetCanInteract(*apTarget, *apTrigger);
    return true;
}
