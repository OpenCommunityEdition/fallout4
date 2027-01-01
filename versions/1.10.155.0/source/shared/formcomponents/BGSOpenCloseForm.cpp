#include <string.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgsopencloseform.local.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace FixedStrings { extern BSFixedString strCloseString; }
namespace FixedStrings { extern BSFixedString strOpenString; }
static BSFixedString sCloseEvent;
static BSFixedString sOpenEvent;
namespace { bool GetQueuedState(const TESObjectREFR *apRef, BGSOpenCloseForm::OPEN_STATE &arState); }
extern SettingT<INISettingCollection> fAutoCloseDelay;

SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);
const BSFixedString BGSOpenCloseForm::OpenStringSC("Open");
const BSFixedString BGSOpenCloseForm::CloseStringSC("Close");
BSFixedString OpenCloseStringSC("OpenClose");

bool BGSOpenCloseForm::IsOpenCloseEvent(const BSFixedString &arEvent, bool &arbOpen) {
    bool recognized = false;
    if (operator==(arEvent, FixedStrings::strOpenString) || operator==(arEvent, FixedStrings::strCloseString) || operator==(arEvent,
        sOpenEvent) || operator==(arEvent, sCloseEvent)) {
        recognized = true;
        arbOpen = operator==(arEvent, FixedStrings::strOpenString) || operator==(arEvent, sOpenEvent);
    }
    return recognized;
}

namespace {

const NiRTTI *BSAutoCloseController::GetRTTI() const {
    return &ms_RTTI;
}

BSAutoCloseController::BSAutoCloseController(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : hRef(ahRef),
                                             fTimer(fAutoCloseDelay.Float()) {}

void BSAutoCloseController::ResetTime() {
    fTimer = fAutoCloseDelay.Float();
}

bool BSAutoCloseController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiNode::ms_RTTI)
                return true;
        }
    }
    return false;
}

BSReadWriteLock QueuedStateLock;

}  // namespace

BSFixedString sStartOpenEvent("TurnOff");
BSFixedString sStartCloseEvent("TurnOn");

void BGSOpenCloseForm::HandleAnimEnd(TESObjectREFR *apAnimRef, NiControllerSequence *apEndSeq) {
    if (!apAnimRef || !apEndSeq)
        return;
    const char *text = apEndSeq->GetName().QString();
    bool bopen = !BSstrcmp(text, "Open");
    if (!bopen && BSstrcmp(apEndSeq->GetName().QString(), "Close"))
        return;
    HandleAnimEndHavok(apAnimRef, apEndSeq);
    HandleAnimEnd(apAnimRef, bopen);
}

BGSOpenCloseForm::OPEN_STATE BGSOpenCloseForm::GetOpenState(const TESObjectREFR *apRef) {
    BGSOpenCloseForm::OPEN_STATE eretval = OBJECT_NONE;
    if (apRef) {
        if (IsOpenCloseForm(apRef->GetObjectReference())) {
            if (!GetQueuedState(apRef, eretval)) {
                OBJECT_ACTION ebp = OBJECT_ACTION_OPEN;
                bool result = const_cast<TESObjectREFR *>(apRef)->GetAction(ebp);
                int ebx = result ? 1 : 3;
                NiAVObject *pAVObject = const_cast<TESObjectREFR *>(apRef)->Get3D();
                NiControllerManager *pmanager = NiControllerManager::GetNiControllerManager(pAVObject);
                if (pmanager) {
                    NiControllerSequence *popenseq = pmanager->GetSequenceByName(FixedStrings::strOpenString);
                    NiControllerSequence *pcloseseq = pmanager->GetSequenceByName(FixedStrings::strCloseString);
                    if (popenseq && pcloseseq) {
                        if (popenseq->GetState() == NiControllerSequence::ANIMATING)
                            return static_cast<BGSOpenCloseForm::OPEN_STATE>(ebp - 2);
                        if (pcloseseq->GetState() == NiControllerSequence::ANIMATING)
                            ebx = ebp;
                    }
                }
                return static_cast<BGSOpenCloseForm::OPEN_STATE>(ebx);
            }
            return eretval;
        }
    }
    return OBJECT_NONE;
}
