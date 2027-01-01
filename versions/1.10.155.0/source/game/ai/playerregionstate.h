#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BGSLoadFormBuffer;
class BGSMusicType;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class NiPoint3;
class PlayerRegionState;
class TESObjectCELL;
class TESRegion;
struct BGSActorCellEvent;
struct BGSHotloadCompletedEvent;
struct TESRegionSound;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class PlayerRegionState : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSHotloadCompletedEvent>, public BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Data {
        Data()
            : pLastKnownWeatherRegion(0), pLastKnownRegionMusic(0), OcclusionAccuracy(0.0f), bPlayerCellFullyBorderContained(false),
              bLastTestInBorderRegion(false) {}
        BSTArray<TESRegionSound *, BSTArrayHeapAllocator> RegionSoundsA;  // 0x0
        BSTArray<TESRegion *, BSTArrayHeapAllocator> BorderRegions;  // 0x18
        TESRegion * pLastKnownWeatherRegion;  // 0x30
        BGSMusicType * pLastKnownRegionMusic;  // 0x38
        float OcclusionAccuracy;  // 0x40
        float LODMult;  // 0x44
        bool bPlayerCellFullyBorderContained;  // 0x48
        bool bLastTestInBorderRegion;  // 0x49
    };
    PlayerRegionState(BSTEventSource<BGSActorCellEvent> * apSource = nullptr);
    virtual ~PlayerRegionState();
    virtual BSEventNotifyControl ProcessEvent(const BGSHotloadCompletedEvent &, BSTEventSource<BGSHotloadCompletedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
    void GetRegionSoundsCopy(BSTArray<TESRegionSound *, BSTArrayHeapAllocator> & arOutSounds);
    bool QCellFullyBorderContained() const { return MyData.bPlayerCellFullyBorderContained; }
    bool QLastTestInBorderRegion() const { return MyData.bLastTestInBorderRegion; }
    TESRegion * QLastKnownWeatherRegion() { return MyData.pLastKnownWeatherRegion; }
    BGSMusicType * QLastKnownRegionMusic() { return MyData.pLastKnownRegionMusic; }
    float QLastKnownOcclusionAccuracy() { return MyData.OcclusionAccuracy; }
    float QLastKnownDistantLODMultiplier() { return MyData.LODMult; }
    void ClearLastKnownWeatherRegion() { MyData.pLastKnownWeatherRegion = 0; }
    void SetLastKnownWeatherRegion(TESRegion * apRegion) { MyData.pLastKnownWeatherRegion = apRegion; }
    bool CurrentBorderRegionPointTest(const NiPoint3 & arTestPoint);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static void DetermineRegionStateFromLocation(TESObjectCELL & arCell, const NiPoint3 & arCoordinates, PlayerRegionState::Data & arTargetData);
private:
    PlayerRegionState::Data MyData;  // 0x18
    BSReadWriteLock MyDataLock;  // 0x68
    BSTEventSource<BGSActorCellEvent> * pSource;  // 0x70
};
