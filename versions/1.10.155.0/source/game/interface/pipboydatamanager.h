#pragma once
#include "bscore/bstsingleton.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboylogdata.h"
#include "game/interface/pipboymapdata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyperksdata.h"
#include "game/interface/pipboyplayerinfodata.h"
#include "game/interface/pipboyquestdata.h"
#include "game/interface/pipboyradiodata.h"
#include "game/interface/pipboyspecialdata.h"
#include "game/interface/pipboystatsdata.h"
#include "game/interface/pipboystatusdata.h"
#include "game/interface/pipboythrottlemanager.h"
#include "game/interface/pipboyworkshopdata.h"
#ifdef BETAVERSION
#include "bsmain/bslog.h"
#endif

class BSBinarySerializer;
class BSFixedString;
class PipboyDataGroup;
class PipboyDataManager;
struct PipboyValueChangedEvent;
template <class T> class BSTEventSink;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class PipboyDataManager : public BSTSingletonSDM<PipboyDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum DATA_GROUP {
        STATS,
        SPECIAL,
        PERKS,
        INVENTORY,
        QUEST,
        WORKSHOP,
        LOG,
        MAP,
        RADIO,
        PLAYER_INFO,
        STATUS,
        DATA_GROUP_COUNT,
    };
    PipboyDataManager();
    ~PipboyDataManager();
    void Update();
    void PrintToLog();
    void Clear();
    void Populate(bool abNewGame);
    bool IsDataAvailable() const;
    bool IsReadOnly() const;
    void RegisterSink(BSTEventSink<PipboyValueChangedEvent> &rSink, PipboyDataManager::DATA_GROUP aeGroup);
    void UnregisterSink(BSTEventSink<PipboyValueChangedEvent> &rSink, PipboyDataManager::DATA_GROUP aeGroup);
    void SerializeChanges(BSBinarySerializer &arSerializer, bool aFullSerialize);
    bool QIsDirtyToGame() const;
    bool QIsDirtyToCompanion() const { return RootObject.QIsDirtyToCompanion(); }
    const PipboyStatsData &QStatsData() const { return StatsData; }
    const PipboySpecialData &QSpecialData() const { return SpecialData; }
    const PipboyPerksData &QPerksData() const { return PerksData; }
    const PipboyInventoryData &QInventoryData() { return InventoryData; }
    const PipboyQuestData &QQuestData() const { return QuestData; }
    const PipboyWorkshopData &QWorkshopData() const { return WorkshopData; }
    const PipboyLogData &QLogData() const { return LogData; }
    const PipboyMapData &QMapData() const { return MapData; }
    const PipboyRadioData &QRadioData() const { return RadioData; }
    const PipboyPlayerInfoData &QPlayerInfoData() const { return PlayerInfoData; }
    void SetInventoryItemSorting(PipboyInventoryData::SORT_ON_FIELD aSortType) { InventoryData.SortItems(aSortType); }
    void RepopulateItemCards() { InventoryData.RepopulateItemCards(true); }
private:
    template <class Functor>
    void ForEachDataGroup(const Functor &arFunc) {
        for (unsigned int i = 0; i < DATA_GROUP_COUNT; ++i)
            arFunc(DataGroups[i]);
    }

    template <class Functor>
    void ForEachDataGroupReverse(const Functor &arFunc) {
        for (int i = DATA_GROUP_COUNT - 1; i >= 0; --i)
            arFunc(DataGroups[i]);
    }

    void LockData();
    void UnlockData();
    static const BSFixedString StatsObjectKeySC;
    static const BSFixedString SpecialObjectKeySC;
    static const BSFixedString PerksObjectKeySC;
    static const BSFixedString PlayerInventoryObjectKeySC;
    static const BSFixedString QuestObjectKeySC;
    static const BSFixedString WorkshopObjectKeySC;
    static const BSFixedString LogObjectKeySC;
    static const BSFixedString MapObjectKeySC;
    static const BSFixedString RadioObjectKeySC;
    static const BSFixedString PlayerInfoObjectKeySC;
    static const BSFixedString StatusObjectKeySC;
#ifdef BETAVERSION
    static const BSFixedString LogNameSC;
    static const BSFixedString LogDirectorySC;
#endif
    PipboyObject RootObject;
    PipboyStatsData StatsData;
    PipboySpecialData SpecialData;
    PipboyPerksData PerksData;
    PipboyInventoryData InventoryData;
    PipboyQuestData QuestData;
    PipboyWorkshopData WorkshopData;
    PipboyLogData LogData;
    PipboyMapData MapData;
    PipboyRadioData RadioData;
    PipboyPlayerInfoData PlayerInfoData;
    PipboyStatusData StatusData;
    PipboyDataGroup *DataGroups[11];
    PipboyThrottleManager ThrottleManager;
#ifdef BETAVERSION
    BSLog Log;
#endif
};
