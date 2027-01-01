#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bspathfinding/bspathfind.h"
#include "game/ai/actor.h"
#include "game/ai/movement/pathingstreamsaveloadgame.h"

template <class T, class U, class V>
void CombatPathT<T, U, V>::UpdateDestination() {
    switch (V::Update(this)) {
    case CombatPathDestination::FAILED:
        SetState(CombatPath::FAILED);
        break;
    case CombatPathDestination::UPDATED:
        Restart();
        break;
    }
}

template <class T, class U, class V>
void *CombatPathT<T, U, V>::GetPathRequest(unsigned int auiType) {
    return U::GetClassType() == auiType ? static_cast<U *>(this) : 0;
}

template <class T, class U, class V>
void *CombatPathT<T, U, V>::GetPathDestination(unsigned int auiType) {
    return V::GetClassType() == auiType ? static_cast<V *>(this) : 0;
}

// A path that has been built but not started is still with the manager.
template <class T, class U, class V>
void CombatPathT<T, U, V>::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    T::SaveGame(apSaveGameBuffer);
    U::SaveGame(apSaveGameBuffer);
    V::SaveGame(apSaveGameBuffer);
    if (QInternalState() == CombatPath::BUILT) {
        PathingStreamSaveGame pathingStream(apSaveGameBuffer);
        BSTSmartPointer<BSPathingSolution> spPath;
        CombatPathManager::QInstance().GetPath(this, spPath);
        pathingStream.Write(spPath);
    }
}

template <class T, class U, class V>
void CombatPathT<T, U, V>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    T::LoadGame(apLoadGameBuffer);
    U::LoadGame(apLoadGameBuffer);
    V::LoadGame(apLoadGameBuffer);
    if (QInternalState() == CombatPath::BUILT) {
        PathingStreamLoadGame pathingStream(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> spPath;
        pathingStream.Read(spPath);
        CombatPathManager::QInstance().SetPath(this, GetPathingRequest(), spPath);
    } else if (QInternalState() == CombatPath::QUEUED) {
        CombatPathManager::QInstance().QueueRequest(this, GetPathingRequest());
    }
}

template <class T>
bool CombatPathRequest<T>::Start(CombatPath *apPath) {
    bool bResult = true;
    CombatHandlePtr<Actor> spActor(apPath->QActor());
    if (!spActor || !spActor->SetPathfindingGoal(spRequest)) {
        BSWARNING(WARN_COMBAT, "Path for actor %s (%08X) could not start at time %.2f", spActor ? spActor->GetFormEditorID() : "NULLPTR",
                  spActor ? spActor->GetFormID() : 0, AITimer::QTimer());
        bResult = false;
    }
    return bResult;
}

template <class T>
bool CombatPathRequest<T>::Queue(CombatPath *apPath) {
    return CombatPathManager::QInstance().QueuePath(apPath, spRequest);
}

template <class T>
bool CombatPathRequest<T>::Build(CombatPath *apPath) {
    BSTSmartPointer<BSPathingSolution> spPath = new BSPathingSolution;
    bool bResult = BSPathing::QInstance().BuildPath(spRequest, spPath);
    return bResult ? CombatPathManager::QInstance().SetPath(apPath, spRequest, spPath) : false;
}

template <class T>
bool CombatPathRequestAdapter<T>::Start(CombatPath *apPath) {
    bool bResult = true;
    CombatHandlePtr<Actor> spActor(apPath->QActor());
    TAdaptedRequestSmartPtr spAdaptedRequest = GetAdaptedRequest();
    spRequest->BSPathingRequest::CopyTo(spAdaptedRequest.GetPtr());
    if (!spActor || !spActor->SetPathfindingGoal(spAdaptedRequest)) {
        BSWARNING(WARN_COMBAT, "Path for actor %s (%08X) could not start at time %.2f", spActor ? spActor->GetFormEditorID() : "NULLPTR",
                  spActor ? spActor->GetFormID() : 0, AITimer::QTimer());
        bResult = false;
    }
    return bResult;
}

template <class T>
bool CombatPathRequestAdapter<T>::Queue(CombatPath *apPath) {
    TAdaptedRequestSmartPtr spAdaptedRequest = GetAdaptedRequest();
    spRequest->BSPathingRequest::CopyTo(spAdaptedRequest.GetPtr());
    return CombatPathManager::QInstance().QueuePath(apPath, spAdaptedRequest);
}

template <class T>
bool CombatPathRequestAdapter<T>::Build(CombatPath *apPath) {
    TAdaptedRequestSmartPtr spAdaptedRequest = GetAdaptedRequest();
    spRequest->BSPathingRequest::CopyTo(spAdaptedRequest.GetPtr());
    BSTSmartPointer<BSPathingSolution> spPath = new BSPathingSolution;
    bool bResult = BSPathing::QInstance().BuildPath(spAdaptedRequest, spPath);
    return bResult ? CombatPathManager::QInstance().SetPath(apPath, spAdaptedRequest, spPath) : false;
}

template <class T>
void CombatPathRequest<T>::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    PathingStreamSaveGame pathingStream(apSaveGameBuffer);
    pathingStream.Write(BSTSmartPointer<BSPathingRequest>(spRequest));
}

template <class T>
void CombatPathRequest<T>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    PathingStreamLoadGame pathingStream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> spPathingRequest;
    pathingStream.Read(spPathingRequest);
    spRequest = BSTSmartPointer<CombatPathingRequest>(static_cast<CombatPathingRequest *>(spPathingRequest.GetPtr()));
}

template <class T, class U>
void CombatPathRequestGeneric<T, U>::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    RequestBase::SaveGame(apSaveGameBuffer);
    GoalData.SaveGame(apSaveGameBuffer);
    SearchData.SaveGame(apSaveGameBuffer);
}

template <class T, class U>
void CombatPathRequestGeneric<T, U>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    RequestBase::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
