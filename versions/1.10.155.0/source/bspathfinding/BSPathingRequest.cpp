#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/ipathbuilder.h"
#include "bspathfinding/movementactoravoidanceparameters.h"

extern SettingT<INISettingCollection> fPathingLargeActorRadius;

void BSPathingRequest::InitSDM() {}

void BSPathingRequest::KillSDM() {}

const MovementActorAvoidanceParameters &BSPathingRequest::QActorAvoidanceParameters() const {
    return ActorAvoidanceParameters;
}

MovementActorAvoidanceParameters &BSPathingRequest::QActorAvoidanceParameters() {
    return ActorAvoidanceParameters;
}

void BSPathingRequest::SetActorAvoidanceParametersAllActors() {
    ActorAvoidanceParameters.SetActorAvoidanceType(MovementActorAvoidanceParameters::AVOID_ALL_ACTORS);
}

void BSPathingRequest::SetActorAvoidanceParametersNoActor() {
    ActorAvoidanceParameters.SetActorAvoidanceType(MovementActorAvoidanceParameters::AVOID_NO_ACTORS);
}

void BSPathingRequest::SetActorAvoidanceParametersIgnoreOneActor(unsigned int aiActorID) {
    ActorAvoidanceParameters.SetActorAvoidanceType(MovementActorAvoidanceParameters::IGNORE_SELECTED);
    ActorAvoidanceParameters.AddActor(aiActorID);
}

void BSPathingRequest::CheckValid() const {}

void BSPathingRequest::SetPathBuilderTracker(IPathBuilderTracker &arBuilderTracker) {}

IPathBuilderTracker &BSPathingRequest::GetPathBuilderTracker() const {
    return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
}

bool BSPathingRequest::GetLargeCreature() const {
    return (ActorAttributes.QTraversalFlags() & BSPathingActorAttributes::IS_LARGE) != 0 ||
        fPathingLargeActorRadius.Float() <= ActorAttributes.QRadius();
}

bool BSPathingRequest::UpdateRequest() {
    return true;
}
