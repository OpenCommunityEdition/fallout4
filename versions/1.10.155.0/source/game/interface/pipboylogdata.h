#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "game/interface/pipboydatagroup.h"
#include "shared/misc/miscstats.h"

class BSFixedString;
class PipboyArray;
class PipboyLogData;
class PipboyObject;
class PipboyThrottleManager;
struct TESTrackedStatsEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;

class PipboyLogData : public PipboyDataGroup, public BSTEventSink<TESTrackedStatsEvent> {
public:
    struct PopulateStatsVisitor : public MiscStatManager::IMiscStatVisitor {
    private:
        PopulateStatsVisitor(const PipboyLogData::PopulateStatsVisitor &arLogData);
    public:
        PopulateStatsVisitor(PipboyLogData &arLogData);
        virtual BSContainer::ForEachResult Visit(const BSFixedString &arStatID, const BSFixedString &arDisplayName,
                                                 MiscStatManager::MISC_STAT_TYPE aeType, int aiValue, bool aShowIfZero);
    private:
        PipboyLogData::PopulateStatsVisitor &operator=(const PipboyLogData::PopulateStatsVisitor &);
        PipboyLogData &rLogData;
    };
private:
    PipboyLogData(const PipboyLogData &);
public:
    PipboyLogData(PipboyThrottleManager &arThrottleManager, PipboyArray &arStatTypeList);
    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
    const PipboyArray &QStatTypeArray() const { return rStatTypeArray; }
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESTrackedStatsEvent &, BSTEventSource<TESTrackedStatsEvent> *);
private:
    static unsigned int GetStatTypeIndex(MiscStatManager::MISC_STAT_TYPE aeStatType);
    static PipboyArray &GetStatArray(PipboyArray &, MiscStatManager::MISC_STAT_TYPE);
    static bool IsVisibleStatType(MiscStatManager::MISC_STAT_TYPE aeType);
    void UpdateStat(const BSFixedString &arId, int aiValue);
    PipboyLogData &operator=(const PipboyLogData &);
public:
    static const BSFixedString StatTypeNameKeySC;
    static const BSFixedString StatArrayKeySC;
    static const BSFixedString StatNameKeySC;
    static const BSFixedString StatShowIfZeroKeySC;
    static const BSFixedString StatValueKeySC;
private:
    static const unsigned int VisibleStatTypesCount;
    static const MiscStatManager::MISC_STAT_TYPE VisibleStatTypes[5];
    PipboyArray &rStatTypeArray;
    BSTHashMap<BSFixedString, PipboyObject *, BSTDefaultScatterTable> StatMap;
};
