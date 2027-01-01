#pragma once
#include <string.h>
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

namespace {

// Objects from an array, and from the heap when all of those are in use.
template <class T, int Size>
class StaticObjectCache {
    unsigned int FindFirstFree();
    void SetStatus(unsigned int auiIndex, bool abInUse);

public:
    StaticObjectCache() : iOverflowCount(0) { memset(ObjectStatus, 0, sizeof(ObjectStatus)); }
    ~StaticObjectCache();

    T *Acquire();
    void Release(T *apObject);

private:
    static const unsigned int uiStatusBytesC = Size / 8;

    T ObjectCache[Size];
    unsigned char ObjectStatus[uiStatusBytesC];
    int iOverflowCount;
};

struct SceneChannel {
    struct Handles {
        void Stop(unsigned short);
        BSSoundHandle hVoice;
        BSSoundHandle hMusic;
    };
    SceneChannel();
    ~SceneChannel();
    void UpdateMusicState(BSSoundHandle &);
    void GetBestHandles(SceneChannel::Handles &);
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, SceneChannel::Handles, BSTDefaultScatterTable> ReceiverMap;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PrimaryReceiver;
    unsigned int uiSoundID;
    float fDesiredDuration;
    bool bSoundQueued;
};

struct TransmitterData {
    TransmitterData();
    ~TransmitterData();
    BSTHashMap<unsigned int, SceneChannel *, BSTDefaultScatterTable> SceneMap;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRepeaterSource;
    float fFreq;
    unsigned short usRegCount;
    bool bPlayerDetected;
};

struct RangeInfo {
    RangeInfo();
    bool LocationChanged(const NiPoint3 &, const NiPoint3 &, unsigned int, unsigned int);
    void ForceRangeUpdateNextCycle();
    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;
    unsigned int LastTransParent;
    unsigned int LastRcvrParent;
    float LastRange;
    float fSignalLevel;
    float fNextCheckCountdown;
    float BestRange;
    float BestSignalLevel;
    bool BestInOuterRadius;
    bool IsSynced;
    bool bInOuterRadius;
    bool CurrentInteriorCanReceive;
};

struct ReceiverData {
private:
    ReceiverData(const ReceiverData &);
public:
    ReceiverData();
    ~ReceiverData();
    float GetTunedFreqDist();
    void SetTunedFreq(float);
    void SetCurrFreq(float);
    float RecalcTunedFreq();
    bool ActivelyReceives(TransmitterData &);
    void StopStatic();
    const RangeInfo &UpdateRangeInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const RADIO_DATA &,
                                      BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo *);
    void UpdateStaticHandle(float);
private:
    void ClearRangeMap();
    ReceiverData & operator=(const ReceiverData &);
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo *, BSTDefaultScatterTable> RangeMap;
    BSSoundHandle hStatic;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;
    const BGSSoundOutput *pOutputModel;
    float fTunedFreq;
    float fCurrFreq;
    float fVolume;
    float fLastTotalStatic;
    float fFreqStatic;
    bool bEnabled;
    bool NoStatic;
};

struct RepeaterData {
private:
    RepeaterData(const RepeaterData &);
public:
    RepeaterData();
private:
    RepeaterData & operator=(const RepeaterData &);
public:
    BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> RepeaterRefs;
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

}  // namespace
