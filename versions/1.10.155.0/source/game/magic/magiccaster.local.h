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
    ReleaseSoundFunctor(MagicCaster & arCaster);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;
private:
    ReleaseSoundFunctor & operator=(ReleaseSoundFunctor &);
    MagicCaster & rCaster;  // 0x0
};

class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    ActorTargetCheck(const NiPoint3 & arExplosionLocation, Actor * apCaster, bool abIgnoreLOS);
    virtual bool IsValid(Actor * apActor);
private:
    ActorTargetCheck & operator=(const ActorTargetCheck &);
    const NiPoint3 & rExplosionLocation;  // 0x8
    Actor * pCaster;  // 0x10
    bool bIgnoreLOS;  // 0x18
};

class PrepareSoundFunctor {
public:
    PrepareSoundFunctor(MagicCaster & arCaster, MagicItem * apSpell);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;
private:
    PrepareSoundFunctor & operator=(PrepareSoundFunctor &);
    MagicCaster & rCaster;  // 0x0
    MagicItem * pSpell;  // 0x8
};

class StopSoundFunctor {
public:
    StopSoundFunctor(MagicCaster & arCaster);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;
private:
    StopSoundFunctor & operator=(StopSoundFunctor &);
    MagicCaster & rCaster;  // 0x0
};
