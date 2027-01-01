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
    void RegisterSink(BSTEventSink<PipboyValueChangedEvent> & rSink, PipboyDataManager::DATA_GROUP aeGroup);
    void UnregisterSink(BSTEventSink<PipboyValueChangedEvent> & rSink, PipboyDataManager::DATA_GROUP aeGroup);
    void SerializeChanges(BSBinarySerializer & arSerializer, bool aFullSerialize);
    bool QIsDirtyToGame() const;
    bool QIsDirtyToCompanion() const;
    const PipboyStatsData & QStatsData() const;
    const PipboySpecialData & QSpecialData() const;
    const PipboyPerksData & QPerksData() const;
    const PipboyInventoryData & QInventoryData();
    const PipboyQuestData & QQuestData() const;
    const PipboyWorkshopData & QWorkshopData() const;
    const PipboyLogData & QLogData() const;
    const PipboyMapData & QMapData() const;
    const PipboyRadioData & QRadioData() const;
    const PipboyPlayerInfoData & QPlayerInfoData() const;
    void SetInventoryItemSorting(PipboyInventoryData::SORT_ON_FIELD aSortType);
    void RepopulateItemCards();
private:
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
    PipboyObject RootObject;  // 0x8
    PipboyStatsData StatsData;  // 0xa0
    PipboySpecialData SpecialData;  // 0x1d8
    PipboyPerksData PerksData;  // 0x280
    PipboyInventoryData InventoryData;  // 0x358
    PipboyQuestData QuestData;  // 0x4f0
    PipboyWorkshopData WorkshopData;  // 0x5d8
    PipboyLogData LogData;  // 0x718
    PipboyMapData MapData;  // 0x7f0
    PipboyRadioData RadioData;  // 0xa28
    PipboyPlayerInfoData PlayerInfoData;  // 0xad8
    PipboyStatusData StatusData;  // 0xbe0
    PipboyDataGroup * DataGroups[11];  // 0xcc0
    PipboyThrottleManager ThrottleManager;  // 0xd18
};
