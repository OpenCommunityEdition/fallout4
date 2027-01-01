#pragma once
#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackagedata.h"
#include "shared/ai/packagedefs.h"

class Actor;
class ActorPackageLoadFormBuffer;
class BGSSaveFormBuffer;
class TESBoundObject;
class TESEscortPackageData;
class TESPackage;
template <int T, int U> class BSUntypedPointerHandle;

class EscortActorPackageData : public ActorPackageData {
public:
    EscortActorPackageData();
    virtual ~EscortActorPackageData();
    void Init(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, TESPackage * apPackage);
    void AddEscortedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void RemoveEscortedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    virtual PTYPE GetPackageType() { return PTYPE_ESCORT; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(ActorPackageLoadFormBuffer * apCustomLoadGameBuffer);
    int GetNumEscortedActorsOfType(Actor * apEscorter, TESBoundObject * apType);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x8
    TESPackage * pPackage;  // 0x10
    const TESEscortPackageData * pPackageData;  // 0x18
    BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > EscortedActors;  // 0x20
};
