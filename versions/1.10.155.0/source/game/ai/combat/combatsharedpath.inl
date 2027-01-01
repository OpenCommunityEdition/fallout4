#pragma once
#include "game/ai/actor.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatutilities.h"

// Swaps the lock of an actor's combat controller, which this thread has, for the lock of the partner's. Has no actors if one of them is
// not in combat.
class AcquirePartnerLock : public CombatAutoSwapSpinlocks {
public:
    AcquirePartnerLock(BSPointerHandle<Actor> ahActor, BSPointerHandle<Actor> ahPartner, bool abLock) : spActor(ahActor),
                       spPartner(ahPartner) {
        if (!spActor || !spPartner || !spActor->QCombatController() || !spPartner->QCombatController())
            Clear();
        else if (abLock)
            Lock();
    }

    bool Lock() {
        CombatAutoSwapSpinlocks::Lock(spActor->QCombatController()->QLock(), spPartner->QCombatController()->QLock());
        return true;
    }
    void Clear() { spActor = spPartner = 0; }

    bool QValid() const { return spActor && spPartner; }
    Actor &QActor() const { return *spActor; }
    Actor &QPartner() const { return *spPartner; }

protected:
    CombatHandlePtr<Actor> spActor;
    CombatHandlePtr<Actor> spPartner;
};

template <class T>
CombatSharedPathT<T>::CombatSharedPathT() : InternalFlags(0) {}

template <class T>
CombatSharedPathT<T>::CombatSharedPathT(Actor *apActor, CombatFlagsT<__int64> aParameters)
    : T(apActor, aParameters), eInternalState(CombatPath::NONE), InternalFlags(0) {
    InternalFlags = static_cast<int>(aParameters >> 32);
}

template <class T>
void CombatSharedPathT<T>::BuildRequest(CombatFlagsT<__int64> aParameters) {
    T::BuildRequest(aParameters);
    if (eState != CombatPath::FAILED && !CombatSharedPath::FindPartner(*CombatHandlePtr<Actor>(hActor), aParameters, PartnerArray) &&
        aParameters.Check(CombatSharedPath::PARTNER_REQUIRED))
        SetStates(CombatPath::FAILED, CombatPath::FAILED);
}

template <class T>
void CombatSharedPathT<T>::Update() {
    if (!QPaused() && !QFinished()) {
        SetLastState(eState);
        if (eInternalState == CombatPath::FOLLOWING)
            UpdatePath();
        else if (eInternalState == CombatPath::QUEUED || eInternalState == CombatPath::REQUEUING)
            UpdateQueuedPath();
        else if (spMovementRequest)
            UpdatePartner();
        else if (spPath)
            UpdatePartnerSearch();
        else
            SetStates(CombatPath::FAILED, CombatPath::FAILED);
    } else if (QPaused()) {
        T::Update();
    }
}

template <class T>
void CombatSharedPathT<T>::Start() {
    if (eInternalState == CombatPath::NONE) {
        if (eState != CombatPath::COMPLETED && eState != CombatPath::FAILED)
            QueueRequest();
        SetStates(eState == CombatPath::FOLLOWING && GetRequest()->QRepathing() ? CombatPath::FOLLOWING : CombatPath::BUILDING,
                  CombatPath::QUEUED);
    } else if (eInternalState == CombatPath::FOLLOWING) {
        T::Start();
    } else {
        BeginPath();
    }
}

template <class T>
void CombatSharedPathT<T>::Queue() {
    if (eState != CombatPath::COMPLETED && eState != CombatPath::FAILED)
        QueueRequest();
    SetStates(CombatPath::QUEUED, CombatPath::QUEUED);
}

template <class T>
void CombatSharedPathT<T>::SetStates(CombatPath::STATE aeState, CombatPath::STATE aeInternalState) {
    SetState(aeState);
    eInternalState = aeInternalState;
}

template <class T>
void CombatSharedPathT<T>::RetryPath() {
    if (eInternalState != CombatPath::REQUEUING && !CanRetryPath()) {
        SetStates(CombatPath::FAILED, CombatPath::FAILED);
    } else if (eInternalState == CombatPath::QUEUED) {
        CombatPath::STATE estate = StartRetryWaitTimer() ? CombatPath::REQUEUING : CombatPath::FAILED;
        SetStates(estate == CombatPath::FAILED ? CombatPath::FAILED : eState, estate);
    } else if (WaitTimer.Check()) {
        Repath();
    }
}

template <class T>
void CombatSharedPathT<T>::UpdateQueuedPath() {
    CombatPath::STATE enewState =
        eInternalState == CombatPath::REQUEUING ? CombatPath::FAILED : CombatPathManager::QInstance().UpdatePath(this);
    if (enewState == CombatPath::BUILT) {
        CombatPathManager::QInstance().GetPath(this, spPath);
        fPathLength = spPath->ComputeTotalPathLength();
        // A partner who is farther away than the whole path is long is of no use.
        if (fPathLength < QPartnerSearchDistance()) {
            PartnerArray.ConditionalRemove([this](const BSPointerHandle<Actor> &arhPartner,
                                           bool &arbShouldDelete) -> BSContainer::ForEachResult {
                CombatHandlePtr<Actor> sppartner(arhPartner);
                if (!sppartner || CombatUtilities::CheckDistance(sppartner, spPath->GetNode(0)->GetLocation()) > fPathLength)
                    arbShouldDelete = true;
                return BSContainer::Continue;
            });
        }
        SetStates(eState, CombatPath::BUILT);
    } else if (enewState == CombatPath::FAILED) {
        RetryPath();
    }
}

template <class T>
void CombatSharedPathT<T>::ClearCurrentPartner() {
    spMeetPartnerPath = 0;
    spPartnerPath = 0;
    spPartnerFollowPath = 0;
    spMovementRequest = 0;
    PartnerArray.RemoveFirst();
}

template <class T>
bool CombatSharedPathT<T>::GetPathDestination(BSPathingLocation &arDestination) const {
    bool bresult = true;
    if (spPath && spPath->GetNodeCount())
        arDestination = QDestination();
    else
        bresult = T::GetPathDestination(arDestination);
    return bresult;
}

template <class T>
bool CombatSharedPathT<T>::GetPathDistance(float &arfPathDistance) const {
    bool bresult = true;
    if (spPath && spPath->GetNodeCount())
        arfPathDistance = fPathLength;
    else
        bresult = T::GetPathDistance(arfPathDistance);
    return bresult;
}
