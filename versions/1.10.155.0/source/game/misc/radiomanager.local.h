#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSSoundOutput;
class BSActorPathingMessageQueue;
class TESObjectREFR;
struct BGSActorCellEvent;
struct RADIO_DATA;
struct TESLoadGameEvent;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace MainStatus { struct StageEvent; }
namespace Workshop { struct ItemDestroyedEvent; }

namespace `anonymous-namespace' {

template <class T, int U>
class StaticObjectCache {
    unsigned int FindFirstFree();
    void SetStatus(unsigned int, bool);
public:
    StaticObjectCache();
    ~StaticObjectCache();
    // TODO Acquire: DEPENDENT * Acquire()
    // TODO Release: void Release(DEPENDENT *)
private:
    static const unsigned int uiStatusBytesC;
    // TODO ObjectCache: its type differs between instantiations, such as ?
    // TODO ObjectStatus: its type differs between instantiations, such as unsigned char[8]
    int iOverflowCount;
};

struct SceneChannel {
    struct Handles {
        void Stop(unsigned short);
        BSSoundHandle hVoice;  // 0x0
        BSSoundHandle hMusic;  // 0x8
    };
    SceneChannel();
    ~SceneChannel();
    void UpdateMusicState(BSSoundHandle &);
    void GetBestHandles(`anonymous-namespace'::SceneChannel::Handles &);
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, SceneChannel::Handles, BSTDefaultScatterTable> ReceiverMap;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PrimaryReceiver;  // 0x30
    unsigned int uiSoundID;  // 0x34
    float fDesiredDuration;  // 0x38
    bool bSoundQueued;  // 0x3c
};

struct TransmitterData {
    TransmitterData();
    ~TransmitterData();
    BSTHashMap<unsigned int, SceneChannel *, BSTDefaultScatterTable> SceneMap;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRepeaterSource;  // 0x34
    float fFreq;  // 0x38
    unsigned short usRegCount;  // 0x3c
    bool bPlayerDetected;  // 0x3e
};

struct RangeInfo {
    RangeInfo();
    bool LocationChanged(const NiPoint3 &, const NiPoint3 &, unsigned int, unsigned int);
    void ForceRangeUpdateNextCycle();
    NiPoint3 LastTransLoc;  // 0x0
    NiPoint3 LastRcvrLoc;  // 0xc
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 0x18
    unsigned int LastTransParent;  // 0x20
    unsigned int LastRcvrParent;  // 0x24
    float LastRange;  // 0x28
    float fSignalLevel;  // 0x2c
    float fNextCheckCountdown;  // 0x30
    float BestRange;  // 0x34
    float BestSignalLevel;  // 0x38
    bool BestInOuterRadius;  // 0x3c
    bool IsSynced;  // 0x3d
    bool bInOuterRadius;  // 0x3e
    bool CurrentInteriorCanReceive;  // 0x3f
};

struct ReceiverData {
private:
    ReceiverData(const `anonymous-namespace'::ReceiverData &);
public:
    ReceiverData();
    ~ReceiverData();
    float GetTunedFreqDist();
    void SetTunedFreq(float);
    void SetCurrFreq(float);
    float RecalcTunedFreq();
    bool ActivelyReceives(`anonymous-namespace'::TransmitterData &);
    void StopStatic();
    const `anonymous-namespace'::RangeInfo & UpdateRangeInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const RADIO_DATA &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, `anonymous-namespace'::RangeInfo *);
    void UpdateStaticHandle(float);
private:
    void ClearRangeMap();
    `anonymous-namespace'::ReceiverData & operator=(const `anonymous-namespace'::ReceiverData &);
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo *, BSTDefaultScatterTable> RangeMap;  // 0x0
    BSSoundHandle hStatic;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;  // 0x38
    const BGSSoundOutput * pOutputModel;  // 0x40
    float fTunedFreq;  // 0x48
    float fCurrFreq;  // 0x4c
    float fVolume;  // 0x50
    float fLastTotalStatic;  // 0x54
    float fFreqStatic;  // 0x58
    bool bEnabled;  // 0x5c
    bool NoStatic;  // 0x5d
};

struct RepeaterData {
private:
    RepeaterData(const `anonymous-namespace'::RepeaterData &);
public:
    RepeaterData();
private:
    `anonymous-namespace'::RepeaterData & operator=(const `anonymous-namespace'::RepeaterData &);
public:
    BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> RepeaterRefs;  // 0x0
};

class PlayerCellListener : public BSTEventSink<BGSActorCellEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
};

class LoadGameListener : public BSTEventSink<TESLoadGameEvent> {
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent &, BSTEventSource<TESLoadGameEvent> *);
};

class WorkshopListener : public BSTEventSink<Workshop::ItemDestroyedEvent> {
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemDestroyedEvent &, BSTEventSource<Workshop::ItemDestroyedEvent> *);
};

class InitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

}  // namespace `anonymous-namespace'
