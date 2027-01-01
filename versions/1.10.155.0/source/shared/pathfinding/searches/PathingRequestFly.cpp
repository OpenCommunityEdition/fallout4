#include "bscore/bscrc32.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearchparameters.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementparameters.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

PathingRequestFly::PathingRequestFly() {
    pIdle = 0;
    fIdleTargetSpeed = 0.0f;
    fHeightOffsetMin = 0.0f;
    fHeightOffsetMax = 0.0f;
    bUseHeightOffset = false;
    SearchParameters.SetFlag(static_cast<BSPathingSearchParameters::FLAGS>(576));
}

PathingRequestFly::PathingRequestFly(const PathingRequestFly &aRequest) : PathingRequest(aRequest), hRef(aRequest.hRef),
                                     pIdle(aRequest.pIdle), fIdleTargetSpeed(aRequest.fIdleTargetSpeed),
                                     fHeightOffsetMin(aRequest.fHeightOffsetMin), fHeightOffsetMax(aRequest.fHeightOffsetMax),
                                     bUseHeightOffset(aRequest.bUseHeightOffset) {}

PathingRequestFly &PathingRequestFly::operator=(const PathingRequestFly &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestFly::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFly *>(apDest)->hRef = hRef;
    static_cast<PathingRequestFly *>(apDest)->pIdle = pIdle;
    static_cast<PathingRequestFly *>(apDest)->fIdleTargetSpeed = fIdleTargetSpeed;
    static_cast<PathingRequestFly *>(apDest)->bUseHeightOffset = bUseHeightOffset;
    static_cast<PathingRequestFly *>(apDest)->fHeightOffsetMin = fHeightOffsetMin;
    static_cast<PathingRequestFly *>(apDest)->fHeightOffsetMax = fHeightOffsetMax;
    BSPathingRequest::CopyTo(apDest);
}

unsigned int PathingRequestFly::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestFly", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

void PathingRequestFly::Read(BSPathingStreamRead &arStream) {
    PathingRequest::Read(arStream);
    bool bhasRef = false;
    arStream.Read(bhasRef);
    if (bhasRef) {
        unsigned int formID;
        arStream.ReadNumericID(formID);
        TESForm *pform = TESForm::GetFormByNumericID(formID);
        TESForm *actor = 0;
        if (pform)
            actor = pform->GetFormTypeAsChar() == ACHR_ID ? pform : 0;
        unsigned int handle;
        if (actor && !static_cast<TESObjectREFR *>(actor)->QRefCount()) {
            handle = BSUntypedPointerHandle<>::hNull;
        } else {
            BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR,
                HandleManager>::CreateHandle(static_cast<TESObjectREFR *>(actor));
            handle = hRef;
        }
        this->hRef = handle;
    }
    bool bhasIdle = false;
    arStream.Read(bhasIdle);
    if (bhasIdle) {
        unsigned int uiValue;
        arStream.ReadNumericID(uiValue);
        TESForm *form = TESForm::GetFormByNumericID(uiValue);
        const TESIdleForm *furniture = 0;
        if (form && form->GetFormTypeAsChar() == IDLE_ID)
            furniture = static_cast<const TESIdleForm *>(form);
        pIdle = furniture;
    }
    arStream.Read(fIdleTargetSpeed);
    arStream.Read(bUseHeightOffset);
    arStream.Read(fHeightOffsetMin);
    arStream.Read(fHeightOffsetMax);
}
