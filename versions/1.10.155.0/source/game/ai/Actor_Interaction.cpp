#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/passengerinteraction.h"
#include "game/ai/refrinteraction.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace InteractionUtils { const BGSKeyword *GetPassengerMountKeyword(); }

bool Actor::Mount(Actor *apMount, bool abQuick) {
    bool bmounted = false;
    bool balreadyMounted = false;
    if (apMount) {
        BSTSmartPointer<RefrInteraction> spinteraction;
        if (!abQuick && !SeatAvailableOnMount(apMount)) {
            bmounted = true;
            balreadyMounted = true;
        } else {
            AutoMemContext tempMemContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);
            if (GetCurrentAIProcess())
                GetCurrentAIProcess()->SetSitSleepState(this, SIT_SLEEP_WANT_TO_SIT);
            if (!abQuick)
                CreateAndAssignInteraction(*apMount, spinteraction);
            else
                GetInteraction(spinteraction);
            bmounted = RefrInteraction::BeginInteraction(this, spinteraction, abQuick);
            if (abQuick && apMount->nFlyState) {
                TESWorldSpace *pworld = GetWorldSpace();
                if (pworld)
                    pworld->AddToSky(this);
            }
        }
    }
    if (!bmounted || balreadyMounted) {
        SetMountDismount(false);
        apMount->SetMountDismount(false);
    }
    return bmounted;
}

bool Actor::GetControllingActor(NiPointer<Actor> &arspActor) {
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (!GetInteraction(spinteraction)) {
        arspActor = this;
    } else if (!spinteraction || spinteraction->QInteractMethod() == RefrInteraction::PASSENGER_MOUNT)
        arspActor = this;
    else
        spinteraction->GetTargetAsActor(arspActor);
    return arspActor ? true : false;
}

bool Actor::SeatAvailableOnMount(const Actor *apMount) const {
    if (const_cast<Actor *>(apMount)->IsBeingRidden()) {
        const BGSKeyword *subject = InteractionUtils::GetPassengerMountKeyword();
        if (!apMount->HasKeywordDirect(subject) || !PassengerInteraction::SeatIsAvailable(*this, *apMount, 0))
            return false;
    }
    return true;
}

bool Actor::IsPassengerOnMount() const {
    bool result = false;
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (GetInteraction(spinteraction)) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(spinteraction->QActorHandle());
        result = spactor == this && spinteraction->QInteractMethod() == RefrInteraction::PASSENGER_MOUNT;
    }
    return result;
}
