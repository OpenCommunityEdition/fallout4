#pragma once
#include "game/ai/actor.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/ai/movement/pathingstreamsaveloadgame.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/pathfind.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowSearchDistanceMult;
extern SettingT<GameSettingCollection> fCombatSharedPathPartnerSearchDistanceMult;
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime;
extern SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerFollowPathMinimumLength;
extern SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerStartPathDistance;
extern CombatBlackboardFlag CombatBlackboardDisableMovementRequestFlag;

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
CombatSharedPathT<T>::~CombatSharedPathT() {
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor && spactor->QCombatController())
        spactor->QCombatController()->QCombatBlackboard()->SetFlag(CombatBlackboardDisableMovementRequestFlag, false);

    if (spMovementRequest)
        spMovementRequest->SetState(QFailed() ? CombatMovementRequest::FAILED : CombatMovementRequest::COMPLETED);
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
void CombatSharedPathT<T>::BeginPath() {
    if (!spMovementRequest && eInternalState != CombatPath::FOLLOWING && QInternalFlag(CombatSharedPath::PARTNER_REQUIRED)) {
        SetStates(CombatPath::FAILED, CombatPath::FAILED);
    } else if (QQueued()) {
        SetStates(CombatPath::BUILT, CombatPath::BUILT);
    } else if (spMovementRequest && eInternalState != CombatPath::FOLLOWING) {
        // The partner gets the request to follow, and this path waits for him unless the request does so itself.
        SetStates(CombatPath::FOLLOWING, CombatPath::BUILT);
        AcquirePartnerLock partnerLock(hActor, QPartner(), true);
        if (partnerLock.QValid() && CombatSharedPath::SendMovementRequest(partnerLock.QPartner(), spMovementRequest)) {
            partnerLock.Unlock();
            partnerLock.QActor().QCombatController()->QCombatBlackboard()->SetFlag(CombatBlackboardDisableMovementRequestFlag, true);
            spPartnerFollowPath = 0;
            if (spMovementRequest->QWaiting() && !StartQueuedPath())
                ClearCurrentPartner();
        } else {
            ClearCurrentPartner();
        }
    } else if (!StartQueuedPath() && !QFailed()) {
        Repath();
    }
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
bool CombatSharedPathT<T>::StartQueuedPath() {
    bool bresult = false;
    if (spMeetPartnerPath) {
        spMeetPartnerPath->Start();
        CombatPathManager::QInstance().RemovePath(this);
        bresult = true;
    } else if (UpdateCurrentRequest()) {
        bresult = T::StartQueuedPath();
    }

    if (bresult) {
        SetStates(CombatPath::FOLLOWING, CombatPath::FOLLOWING);
        spPath = 0;
        CombatHandlePtr<Actor> spactor(hActor);
        CombatHandlePtr<Actor> sppartner(QPartner());
        AddPathController(spactor && sppartner ? new CombatFollowTargetPathController(QPartner(),
                              CombatPathUtilities::CalculateFollowDistance(*sppartner, *spactor, fCombatSharedPathPartnerFollowDistance.Float()),
                              CombatFollowTargetPathController::LEADER) : 0);
    }
    return bresult;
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
                arbShouldDelete = !sppartner || CombatUtilities::CheckDistance(sppartner, spPath->GetFirstNode()->GetLocation().GetLocation()) > fPathLength;
                return BSContainer::Continue;
            });
        }
        SetStates(eState, CombatPath::BUILT);
    } else if (enewState == CombatPath::FAILED) {
        RetryPath();
    }
}

template <class T>
void CombatSharedPathT<T>::BuildPartnerPath() {
    if (spPartnerPath || spPartnerFollowPath->GetRequest()->GetActorRadius() <= GetRequest()->GetActorRadius()) {
        spMovementRequest = new CombatMovementRequestFollowActor(QPartner(), hActor, fCombatSharedPathPartnerFollowDistance.Float(),
                                                                 spPartnerFollowPath, CombatMovementRequest::MEDIUM);
        BeginPath();
    } else {
        // The partner is too large for this path and needs his own.
        AcquirePartnerLock partnerLock(hActor, QPartner(), true);
        if (partnerLock.QValid()) {
            spPartnerPath = CombatSharedPath::CreatePartnerPath(partnerLock.QActor(), partnerLock.QPartner(), *GetRequest(),
                                spPath->GetFirstNode()->GetLocation(), spPath->GetLastNode()->GetLocation(),
                                fCombatSharedPathPartnerSearchDistanceMult.Float() * fPathLength);
            spPartnerPath->Queue();
        } else {
            ClearCurrentPartner();
        }
    }
}

template <class T>
void CombatSharedPathT<T>::UpdatePartnerSearch() {
    if (spMeetPartnerPath && !spMeetPartnerPath->QBuilt()) {
        spMeetPartnerPath->Update();
        if (spMeetPartnerPath->QBuilt() || spMeetPartnerPath->QFailed()) {
            // It is worth it to meet on the way if that is shorter than when the partner comes here first.
            float fmeetPartnerTotalLength = spMeetPartnerPath->QFailed() ? FLT_MAX :
                static_cast<const CombatPath *>(spMeetPartnerPath)->GetPathDistance() + static_cast<const CombatPath *>(spPartnerPath)->GetPathDistance();
            if (fmeetPartnerTotalLength < fFollowPathLength + fPathLength) {
                spMovementRequest = new CombatMovementRequestFollowActor(QPartner(), hActor, fCombatSharedPathPartnerFollowDistance.Float(),
                                                                         CombatMovementRequest::MEDIUM);
                spMovementRequest->SetState(CombatMovementRequest::WAITING);
                BeginPath();
            } else {
                spPartnerPath = 0;
                spMeetPartnerPath = 0;
                BuildPartnerPath();
            }
        }
    } else if (spPartnerPath) {
        spPartnerPath->Update();
        if (spPartnerPath->QFailed()) {
            if (spPartnerFollowPath && spPartnerPath->GetRequest()->QStart().QLocation().GetLocation() ==
                                           spPartnerFollowPath->GetRequest()->QStart().QLocation().GetLocation()) {
                spPartnerPath = 0;
                BuildPartnerPath();
            } else {
                ClearCurrentPartner();
            }
        } else if (spPartnerPath->QBuilt()) {
            if (!spPartnerFollowPath) {
                spPartnerFollowPath = spPartnerPath;
                spPartnerPath = 0;
                fFollowPathLength = static_cast<const CombatPath *>(spPartnerFollowPath)->GetPathDistance();
            }

            AcquirePartnerLock partnerLock(hActor, QPartner(), false);
            if (partnerLock.QValid()) {
                NiPoint3 pathLocation(NiPoint3::ZERO);
                if (!spPartnerPath && fFollowPathLength > fCombatSharedPathMeetPartnerFollowPathMinimumLength.Float() &&
                    CombatUtilities::CheckDistance(&partnerLock.QPartner(), QDestination().GetLocation()) < fPathLength && partnerLock.Lock()) {
                    spPartnerPath = CombatSharedPath::CreatePartnerPath(partnerLock.QActor(), partnerLock.QPartner(), *GetRequest(),
                                        spPartnerFollowPath->GetRequest()->QStart().QLocation(), QDestination(), fPathLength);
                    spPartnerPath->Queue();
                } else if (spPartnerPath && spPartnerPath->GetRequest()->QStart().QLocation().GetLocation() ==
                                                spPartnerFollowPath->GetRequest()->QStart().QLocation().GetLocation() &&
                           spPartnerPath->CalculatePathLocation(
                               CombatPathUtilities::CalculateFollowDistance(partnerLock.QPartner(), partnerLock.QActor(),
                                                                            fCombatSharedPathPartnerFollowDistance.Float()), pathLocation)) {
                    spMeetPartnerPath = CombatPathUtilities::CreatePath(&partnerLock.QActor(), pathLocation, CombatPath::DEFAULT_RADIUS,
                                            (GetParameters() & ~CombatSharedPath::ENABLE) | CombatPathingRequest::DISABLE_ALTERNATE_PATH_START);
                    spMeetPartnerPath->GetRequest()->SetOrigin(spPath->GetFirstNode()->GetLocation());
                    spMeetPartnerPath->AddAvoidNode(CombatPathUtilities::CreateActorAvoidNode(partnerLock.QPartner(), FLT_MAX));
                    spMeetPartnerPath->GetRequest()->SetDisablePathEndIdle(true);
                    spMeetPartnerPath->Queue();
                } else {
                    BuildPartnerPath();
                }
            } else {
                ClearCurrentPartner();
            }
        }
    } else {
        if (PartnerArray.QSize() && spPath->GetNodeCount()) {
            NiPoint3 followPathDestination;
            spPath->ComputeApproxLocationForDistance(fCombatSharedPathPartnerFollowDistance.Float(), followPathDestination);
            while (PartnerArray.QSize() && !spPartnerPath && !spMeetPartnerPath) {
                AcquirePartnerLock partnerLock(hActor, QPartner(), true);
                if (partnerLock.QValid() && partnerLock.QPartner().QCombatController()->CheckMovement(*spPath)) {
                    NiPoint3 pathLocation(NiPoint3::ZERO);
                    if (partnerLock.QPartner().GetPathingRadius() <= GetRequest()->GetActorRadius() &&
                        CombatPathUtilities::CheckLocationNearPath(spPath,
                            BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::QInstance().MakePathingLocation(&partnerLock.QPartner()),
                            CombatPathUtilities::CalculateFollowDistance(partnerLock.QPartner(), partnerLock.QActor(),
                                                                         fCombatSharedPathStartPartnerPathDistance.Float()), pathLocation)) {
                        // The partner stands close to the path already, so they meet there.
                        partnerLock.Unlock();
                        spMovementRequest = new CombatMovementRequestFollowActor(QPartner(), hActor,
                                                fCombatSharedPathPartnerFollowDistance.Float(), CombatMovementRequest::MEDIUM);
                        spMovementRequest->SetState(CombatMovementRequest::WAITING);
                        BSTSmartPointer<BSPathingSolution> spmeetPath(new BSPathingSolution(*spPath));
                        spmeetPath->TrimPath(pathLocation);
                        spMeetPartnerPath = CombatPathUtilities::CreatePath(&partnerLock.QActor(), pathLocation, CombatPath::DEFAULT_RADIUS,
                                                GetParameters() & ~CombatSharedPath::ENABLE);
                        spMeetPartnerPath->GetRequest()->SetDisablePathEndIdle(true);
                        spMeetPartnerPath->SetPath(spmeetPath);
                        BeginPath();
                    } else {
                        spPartnerPath = CombatSharedPath::CreatePartnerFollowPath(partnerLock.QActor(), partnerLock.QPartner(), followPathDestination,
                                            fCombatSharedPathPartnerFollowSearchDistanceMult.Float() * QPartnerSearchDistance());
                        spPartnerPath->Queue();
                    }
                } else {
                    ClearCurrentPartner();
                }
            }
        }

        if (!spPartnerPath && !spMeetPartnerPath)
            BeginPath();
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
void CombatSharedPathT<T>::UpdatePartner() {
    CombatHandlePtr<Actor> spactor(hActor);
    CombatHandlePtr<Actor> sppartner(QPartner());
    if (!spactor || !sppartner || spMovementRequest->QFailed() || !spMovementRequest->QShared()) {
        ClearCurrentPartner();
        PartnerArray.Clear(true);
        BeginPath();
    } else if (spMovementRequest->QActive() && UpdateTimer.Check()) {
        // The path starts as soon as the partner is here or close to it.
        float ffollowDistanceOffset = CombatPathUtilities::CalculateFollowDistance(*sppartner, *spactor, 0.0f);
        bool bstartPath = CombatUtilities::CheckDistance(sppartner, spactor) < fCombatSharedPathStartPartnerDistance.Float() + ffollowDistanceOffset ||
                          CombatUtilities::CheckDistance(sppartner, spPath->GetFirstNode()->GetLocation().GetLocation()) <
                              fCombatSharedPathStartPartnerDistance.Float() + ffollowDistanceOffset;
        if (!bstartPath)
            bstartPath = CombatPathUtilities::CheckLocationNearPath(spPath,
                BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::QInstance().MakePathingLocation(sppartner),
                fCombatSharedPathStartPartnerPathDistance.Float() + ffollowDistanceOffset);

        if (bstartPath) {
            BSTSmartPointer<BSPathingSolution> sppartnerPath;
            if (spPartnerPath && CombatPathManager::QInstance().GetPath(spPartnerPath, sppartnerPath)) {
                CombatPathManager::QInstance().SetPath(this, GetPathingRequest(), sppartnerPath);
                GetRequest()->SetActorRadius(spPartnerPath->GetRequest()->GetActorRadius());
            }

            if (!StartQueuedPath())
                Repath();
        }
        UpdateTimer.Reset(fCombatSharedPathUpdatePartnerTime.Float());
    }
}

template <class T>
void CombatSharedPathT<T>::UpdatePath() {
    if (spMeetPartnerPath) {
        spMeetPartnerPath->Update();
        if (spMeetPartnerPath->QFinished() ||
            static_cast<const CombatPath *>(spMeetPartnerPath)->GetPathDistance() < fCombatSharedPathMeetPartnerStartPathDistance.Float() ||
            !spMovementRequest) {
            spMeetPartnerPath = 0;
            Repath();
            if (spMovementRequest) {
                AcquirePartnerLock partnerLock(hActor, QPartner(), true);
                if (partnerLock.QValid() && spMovementRequest->QShared() && !spMovementRequest->QFinished())
                    spMovementRequest->Start();
                else
                    spMovementRequest->SetState(CombatMovementRequest::FAILED);
            }
        }
    } else {
        T::Update();
    }

    if (spMovementRequest && (spMovementRequest->QFailed() || !spMovementRequest->QShared())) {
        spMovementRequest = 0;
        if (QInternalFlag(CombatSharedPath::PARTNER_REQUIRED) && !QInternalFlag(CombatSharedPath::CONTINUE_WITHOUT_PARTNER))
            SetStates(CombatPath::FAILED, CombatPath::FAILED);
        else
            RemovePathController(GetPathController(CombatFollowTargetPathController::GetClassType()));
    }
}

template <class T>
bool CombatSharedPathT<T>::GetPathDestination(BSPathingLocation &arDestination) const {
    bool bresult = true;
    if (spPath && spPath->GetNodeCount())
        arDestination = spPath->GetLastNode()->GetLocation();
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

#ifdef BETAVERSION
template <class T>
void CombatSharedPathT<T>::DisplayDebugText(const CombatDebugText &arDebugText) const {
    T::DisplayDebugText(arDebugText);
    if (PartnerArray.QSize()) {
        if (eInternalState == CombatPath::FOLLOWING && spMeetPartnerPath) {
            arDebugText.Indent(2);
            spMeetPartnerPath->DisplayDebugText(arDebugText);
            arDebugText.Indent(-2);
        }

        CombatHandlePtr<Actor> sppartner(QPartner());
        const char *pstate = eInternalState == CombatPath::QUEUED ? "- Building Path" :
                             eInternalState == CombatPath::BUILT && spMovementRequest ? "- Waiting for Partner" :
                             eInternalState == CombatPath::BUILT ? "- Searching For Partner" :
                             eInternalState == CombatPath::FOLLOWING && spMeetPartnerPath ? "- Meeting Partner" : "";
        arDebugText.PrintLine("  Shared Path Partner: %s (%08X) %s", sppartner ? sppartner->GetFormEditorID() : "NONE",
                              sppartner ? sppartner->GetFormID() : 0, pstate);
    }
}
#endif

template <class T>
void CombatSharedPathT<T>::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    T::SaveGame(apSaveGameBuffer);

    PathingStreamSaveGame stream(apSaveGameBuffer);
    stream.Write(spPath);

    CombatObject::Save(apSaveGameBuffer, spMeetPartnerPath);
    CombatObject::Save(apSaveGameBuffer, spPartnerPath);
    CombatObject::Save(apSaveGameBuffer, spPartnerFollowPath);
    CombatSharedObject::SavePointer(apSaveGameBuffer, spMovementRequest);

    unsigned int saveGameArrayCount = &PartnerArray ? PartnerArray.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; arrayLoop++)
        apSaveGameBuffer->SaveFormID(PartnerArray[arrayLoop], 0);

    apSaveGameBuffer->SaveDataEndian(&eInternalState, sizeof(eInternalState), sizeof(eInternalState), 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fPathLength, sizeof(fPathLength), 0);
    apSaveGameBuffer->SaveData(&fFollowPathLength, sizeof(fFollowPathLength), 0);
}

template <class T>
void CombatSharedPathT<T>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    T::LoadGame(apLoadGameBuffer);

    PathingStreamLoadGame stream(apLoadGameBuffer);
    stream.Read(spPath);

    CombatObject::Load(apLoadGameBuffer, spMeetPartnerPath);
    CombatObject::Load(apLoadGameBuffer, spPartnerPath);
    CombatObject::Load(apLoadGameBuffer, spPartnerFollowPath);
    CombatSharedObject::LoadPointer(apLoadGameBuffer, spMovementRequest);

    unsigned int saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
    PartnerArray.SetSize(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; arrayLoop++)
        apLoadGameBuffer->LoadFormID(PartnerArray[arrayLoop]);

    apLoadGameBuffer->LoadDataEndian(&eInternalState, sizeof(eInternalState), sizeof(eInternalState));
    InternalFlags.LoadGame(apLoadGameBuffer);
    UpdateTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fPathLength, sizeof(fPathLength));
    apLoadGameBuffer->LoadData(&fFollowPathLength, sizeof(fFollowPathLength));
}
