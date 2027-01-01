#pragma once
#include "bscore/bscoretypes.h"
#include "game/ai/processlists.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/handlemanager.h"

class Actor;
class ActorTargetCheck;
class MagicCaster;
class MagicItem;
class NiPoint3;
class PrepareSoundFunctor;
class ReleaseSoundFunctor;
class StopSoundFunctor;

class ReleaseSoundFunctor {
public:
    ReleaseSoundFunctor(MagicCaster &arCaster);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;
private:
    ReleaseSoundFunctor & operator=(ReleaseSoundFunctor &);
    MagicCaster &rCaster;
};

class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    ActorTargetCheck(const NiPoint3 &arExplosionLocation, Actor *apCaster, bool abIgnoreLOS);
    virtual bool IsValid(Actor *apActor);
private:
    ActorTargetCheck & operator=(const ActorTargetCheck &);
    const NiPoint3 &rExplosionLocation;
    Actor *pCaster;
    bool bIgnoreLOS;
};

class PrepareSoundFunctor {
public:
    PrepareSoundFunctor(MagicCaster &arCaster, MagicItem *apSpell);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;
private:
    PrepareSoundFunctor & operator=(PrepareSoundFunctor &);
    MagicCaster &rCaster;
    MagicItem *pSpell;
};

class StopSoundFunctor {
public:
    StopSoundFunctor(MagicCaster &arCaster);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;
private:
    StopSoundFunctor & operator=(StopSoundFunctor &);
    MagicCaster &rCaster;
};
