#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class Actor;
class BGSLoadGameBuffer;
class BGSMusicType;
class BGSPlayerMusicChanger;
class BGSSaveGameBuffer;
class PlayerCharacter;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
template <class T> class BSTEventSource;

class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>, public BSTSingletonImplicit<BGSPlayerMusicChanger> {
public:
    BGSPlayerMusicChanger() : pPlayer(0), pLastCellMusic(0) {}
    virtual BSEventNotifyControl ProcessEvent(const BGSActorDeathEvent &, BSTEventSource<BGSActorDeathEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
    void SetPlayer(PlayerCharacter * apPlayer);
    void Revert();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
private:
    Actor * pPlayer;  // 0x10
    BGSMusicType * pLastCellMusic;  // 0x18
};
