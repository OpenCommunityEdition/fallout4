#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/package.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class DialoguePackage : public TESPackage {
public:
    DialoguePackage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahAct, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarg, bool abCreated);
    DialoguePackage() : bActorHeadTrack(true), bCreatedPack(false), fEventWaitTimer(0.0f), fListenTimer(0.0f) {}
    virtual ~DialoguePackage();
    virtual void Copy(TESForm * apCopy);
    bool IsCreated();
    void SetShouldHeadTrackTarget(bool);
    bool GetShouldHeadTrackTarget();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual bool IsPackageOwner(Actor * apOwner);
    bool Update();
    bool QWaitForEvent() const;
    void UpdateWaitTimer(float);
    float QEventWaitTimer() const;
    void SetEventWaitTimer(float afTime) { fEventWaitTimer = afTime; }
    float QListenTimer() const;
    void SetListenTimer(float afTime) { fListenTimer = afTime; }
    void SetSceneGenerated(bool abFlag);
    bool QSceneGenerated() const { return bSceneGenerated; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorStartedConversation();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetOfConversation();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTalkingActor;  // 0xc8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLoc;  // 0xcc
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0xd0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;  // 0xd4
    bool bActorHeadTrack;  // 0xd8
    bool bCreatedPack;  // 0xd9
    float fEventWaitTimer;  // 0xdc
    float fListenTimer;  // 0xe0
    bool bSceneGenerated;  // 0xe4
};
