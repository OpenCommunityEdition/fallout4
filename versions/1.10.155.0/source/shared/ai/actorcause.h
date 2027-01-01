#pragma once
#include "bscore/bscoremath.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class ActorCause;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
template <int T, int U> class BSUntypedPointerHandle;

class ActorCause {
public:
    ActorCause(Actor * apActor);
    ActorCause();
    ~ActorCause();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() { return hActor; }
    bool IsValid();
    void Invalidate();
    const NiPoint3 & GetOrigin();
    void SetOrigin(const NiPoint3 &);
    int GetRefCount() { return iRefCount; }
    void DecRefCount();
    void IncRefCount() { BSAtomicIncrement(iRefCount); }
    void ModRefCount(short asVal);
    int GetActorCauseID() { return iActorCauseID; }
    static ActorCause * GetActorCauseByID(int aiActorCauseID);
    static void ClearActor(Actor * apActor);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
    static void SaveActorCausesList(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadActorCausesList(BGSLoadGameBuffer * apLoadGameBuffer);
    static void InitLoadActorCausesList(BGSLoadGameBuffer *);
    static void RevertActorCausesList(BGSLoadGameBuffer *);
protected:
    void SetActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) { hActor = ahActor; }
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    NiPoint3 kOrigin;  // 0x4
    int iActorCauseID;  // 0x10
    int iRefCount;  // 0x14
};
