#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/uidebug.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/countdowntimer.h"

class ActiveEffect;
struct CurrentRadiationSourceCount;
struct CurrentRadsDisplayMagnitude;
struct CurrentRadsPercentOfLethal;
struct EndLoadGameEvent;
struct PlayerRadiationDamageData;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace PlayerActiveEffectChanged { struct Event; }

struct PlayerRadiationDamageData {
    PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    bool operator==(const PlayerRadiationDamageData & arRHS) const;
    bool IsActive() const;
    bool IsRadsEffect() const;
    bool IsIngestionDamage() const;
    float GetDamageAmount() const;
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;  // 0x0
};

struct CurrentRadsPercentOfLethal : public BSTValueEvent<float> {
    CurrentRadsPercentOfLethal(float aValue) : BSTValueEvent(aValue) {}
    CurrentRadsPercentOfLethal(BSTValueEventFlag) {}
};

struct CurrentRadsDisplayMagnitude : public BSTValueEvent<float> {
    CurrentRadsDisplayMagnitude(float aValue) : BSTValueEvent(aValue) {}
    CurrentRadsDisplayMagnitude(BSTValueEventFlag) {}
};

struct CurrentRadiationSourceCount : public BSTValueEvent<unsigned int> {
    CurrentRadiationSourceCount(unsigned int aValue) : BSTValueEvent(aValue) {}
    CurrentRadiationSourceCount(BSTValueEventFlag) {}
};

class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp {
public:
    typedef BSStaticStringT<22> RadiationSoundString;
    typedef BSTSmallArray<PlayerRadiationDamageData, 16> PlayerRadiationDamageDataArray;
    HUDRadiationModel();
    virtual ~HUDRadiationModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent &, BSTEventSource<EndLoadGameEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event &, BSTEventSource<PlayerActiveEffectChanged::Event> *);
    void AcquireActiveRadiationEffects();
    void AddActiveEffect(const PlayerRadiationDamageData & arDamageData);
    void RemoveActiveEffect(const PlayerRadiationDamageData & arDamageData);
    void InitializeRadSoundTierThreshholds();
    void UpdateRadsSound();
    unsigned int GetTierForRads() const;
    float CalculateIngestionDamage();
    float CalculateEnvironmentalDamage();
    void LogRadiationSources();
    void GenerateCurrentSoundString();
    static const unsigned int MaxNumSoundTiersSC;
    BSStaticStringT<22> CurrentRadiationSoundString;  // 0x10
    BSTSmallArray<float, 26> RadSoundTierThresholds;  // 0x38
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;  // 0xb0
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;  // 0xc8
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;  // 0xe0
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;  // 0xf8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;  // 0x188
    CountdownTimer RadsSoundTimer;  // 0x218
    CountdownTimer RadWarningDisplayTimer;  // 0x230
    CountdownTimer IngestionRadiationTimer;  // 0x248
    BSSoundHandle RadsSoundHndl;  // 0x260
    unsigned int CurrSoundTier;  // 0x268
    BSSpinLock RadiationDamageArrayLock;  // 0x26c
};
