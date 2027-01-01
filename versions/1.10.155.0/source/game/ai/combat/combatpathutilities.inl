#pragma once
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatsharedpath.h"

template <class GoalPolicy, class SearchPolicy, class Destination>
CombatPath *CombatPathUtilities::CreateGenericPath(Actor *apActor, const GoalPolicy &arGoalPolicy, const SearchPolicy &arSearchPolicy,
                                                   const Destination &arDestination, CombatFlagsT<__int64> aParameters) {
    return CreateCombatPath<CombatPathRequestGeneric<GoalPolicy, SearchPolicy>, Destination>(
        apActor, CombatPathRequestGeneric<GoalPolicy, SearchPolicy>(arGoalPolicy, arSearchPolicy), arDestination, aParameters);
}

template <class Request, class Destination>
CombatPath *CombatPathUtilities::CreateCombatPath(Actor *apActor, const Request &arRequest, CombatFlagsT<__int64> aParameters) {
    CombatPath *ppath;
    if (CheckUseCoveredPath(apActor, aParameters)) {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, Request, Destination>(apActor, arRequest, aParameters);
        else
            ppath = new CombatPathT<CombatCoveredPath, Request, Destination>(apActor, arRequest, aParameters);
    } else {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatPath>, Request, Destination>(apActor, arRequest, aParameters);
        else
            ppath = new CombatPathT<CombatPath, Request, Destination>(apActor, arRequest, aParameters);
    }
    ppath->BuildRequest(aParameters);
    return ppath;
}

template <class Request, class Destination>
CombatPath *CombatPathUtilities::CreateCombatPath(Actor *apActor, const Destination &arDestination, CombatFlagsT<__int64> aParameters) {
    CombatPath *ppath;
    if (CheckUseCoveredPath(apActor, aParameters)) {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, Request, Destination>(apActor, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatCoveredPath, Request, Destination>(apActor, arDestination, aParameters);
    } else {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatPath>, Request, Destination>(apActor, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatPath, Request, Destination>(apActor, arDestination, aParameters);
    }
    ppath->BuildRequest(aParameters);
    return ppath;
}

template <class Request, class Destination>
CombatPath *CombatPathUtilities::CreateCombatPath(Actor *apActor, const Request &arRequest, const Destination &arDestination,
                                                  CombatFlagsT<__int64> aParameters) {
    CombatPath *ppath;
    if (CheckUseCoveredPath(apActor, aParameters)) {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, Request, Destination>(apActor, arRequest, arDestination,
                                                                                                aParameters);
        else
            ppath = new CombatPathT<CombatCoveredPath, Request, Destination>(apActor, arRequest, arDestination, aParameters);
    } else {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatPath>, Request, Destination>(apActor, arRequest, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatPath, Request, Destination>(apActor, arRequest, arDestination, aParameters);
    }
    ppath->BuildRequest(aParameters);
    return ppath;
}
