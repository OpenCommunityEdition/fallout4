#pragma once
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\combatpathingrequestgeneric.inl"

template <class T, class U>
void CombatPathingRequestGeneric<T, U>::CopyTo(BSPathingRequest *apRequest) const {
    BSASSERT(15, GetType() == apRequest->GetType(), "Request types do not match");
    CombatPathingRequest::CopyTo(apRequest);
    CombatPathingRequestGeneric *prequest = static_cast<CombatPathingRequestGeneric *>(apRequest);
    prequest->GoalData = GoalData;
    prequest->SearchData = SearchData;
}

template <class T, class U>
bool CombatPathingRequestGeneric<T, U>::SetupSearch(CombatNavmeshSearch *apSearch) {
    bool bresult = CombatPathingRequest::SetupSearch(apSearch);
    if (bresult) {
        T *pgoalPolicy = apSearch->GetGoalPolicy<T>();
        if (pgoalPolicy)
            *pgoalPolicy = GoalData;
        U *psearchPolicy = apSearch->GetSearchPolicy<U>();
        if (psearchPolicy)
            *psearchPolicy = SearchData;
    }
    return bresult;
}

template <class T, class U>
void CombatPathingRequestGeneric<T, U>::FinishedBuilding(CombatPathBuilder *apPathBuilder) {
    CombatPathingRequest::FinishedBuilding(apPathBuilder);
    GoalData.FinishPath(apPathBuilder);
    SearchData.FinishPath(apPathBuilder);
}

template <class T, class U>
void CombatPathingRequestGeneric<T, U>::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingRequest::SaveGame(apSaveGameBuffer);
    GoalData.SaveGame(apSaveGameBuffer);
    SearchData.SaveGame(apSaveGameBuffer);
}

template <class T, class U>
void CombatPathingRequestGeneric<T, U>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
