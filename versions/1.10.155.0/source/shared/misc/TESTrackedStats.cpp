#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1401e70d0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401e70e0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401e70e0

// @f4 0x1401e7130
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1401e7140 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401e7140;

class Checker_1401e7140 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401e7140* a_item);  // 20
};

struct Callback_1401e7140 {
    bool*              result;   // 00
    Checker_1401e7140* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1401e7140* a_item);
};

uint32_t Callback_1401e7140::lambda_8070c6ed_op_call(void* a_key, Item_1401e7140* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401e7140

// @f4 0x1401e7170
// TESTrackedEvents::InstallStats   testrackedstats.cpp:234
namespace f4m_1401e7180 {
struct BSFixedString;
extern void MiscStatManager_AddStat(unsigned category, const BSFixedString& statistic, const char* displayName, unsigned value, bool enabled);

extern BSFixedString TESTrackedEvents_strLocationsDiscovered;
extern BSFixedString TESTrackedEvents_strDungeonsCleared;
extern BSFixedString TESTrackedEvents_strDaysPassed;
extern BSFixedString TESTrackedEvents_strHoursSlept;
extern BSFixedString TESTrackedEvents_strHoursWaiting;
extern BSFixedString TESTrackedEvents_strCapsFound;
extern BSFixedString TESTrackedEvents_strMostCapsCarried;
extern BSFixedString TESTrackedEvents_strJunkCollected;
extern BSFixedString TESTrackedEvents_strChestsLooted;
extern BSFixedString TESTrackedEvents_strSkillBooksRead;
extern BSFixedString TESTrackedEvents_strFoodEaten;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;
extern BSFixedString TESTrackedEvents_strRadXTaken;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;
extern BSFixedString TESTrackedEvents_strChemsTaken;
extern BSFixedString TESTrackedEvents_strFusionCoresConsumed;
extern BSFixedString TESTrackedEvents_strTimesAddicted;
extern BSFixedString TESTrackedEvents_strMinesDisarmed;
extern BSFixedString TESTrackedEvents_strPantsExploded;
extern BSFixedString TESTrackedEvents_strCorpsesEaten;
extern BSFixedString TESTrackedEvents_strSpeechSuccesses;
extern BSFixedString TESTrackedEvents_strBobbleheadsCollected;
extern BSFixedString TESTrackedEvents_strSandmanKills;
extern BSFixedString TESTrackedEvents_strParalyzingPunches;
extern BSFixedString TESTrackedEvents_strRobotsDisabled;
extern BSFixedString TESTrackedEvents_strMysteriousStrangerVisits;
extern BSFixedString TESTrackedEvents_strInvestmentsMade;
extern BSFixedString TESTrackedEvents_strAnimalsFriended;
extern BSFixedString TESTrackedEvents_strWastelandWhispers;
extern BSFixedString TESTrackedEvents_strIntimidations;
extern BSFixedString TESTrackedEvents_strCoresEjected;
extern BSFixedString TESTrackedEvents_strBrightIdeas;
extern BSFixedString TESTrackedEvents_strSurvivalLevelUps;
extern BSFixedString TESTrackedEvents_strDaysSurvived;
extern BSFixedString TESTrackedEvents_strFatmanDeaths;
extern BSFixedString TESTrackedEvents_strGameDifficulty;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;
extern BSFixedString TESTrackedEvents_strQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMiscObjectivesCompleted;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;
extern BSFixedString TESTrackedEvents_strBoSQuestsCompleted;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;
extern BSFixedString TESTrackedEvents_strDLC01QuestsCompleted;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern BSFixedString TESTrackedEvents_strCreaturesKilled;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
extern BSFixedString TESTrackedEvents_strTurretsKilled;
extern BSFixedString TESTrackedEvents_strLegendaryEnemiesKilled;
extern BSFixedString TESTrackedEvents_strCriticalStrikes;
extern BSFixedString TESTrackedEvents_strSneakAttacks;
extern BSFixedString TESTrackedEvents_strBackstabs;
extern BSFixedString TESTrackedEvents_strWeaponsDisarmed;
extern BSFixedString TESTrackedEvents_strGrandSlams;
extern BSFixedString TESTrackedEvents_strFitsOfRage;
extern BSFixedString TESTrackedEvents_strMoneyShots;
extern BSFixedString TESTrackedEvents_strGrimReaperSprints;
extern BSFixedString TESTrackedEvents_strFourLeafClovers;
extern BSFixedString TESTrackedEvents_strRicochets;
extern BSFixedString TESTrackedEvents_strWeaponsImproved;
extern BSFixedString TESTrackedEvents_strArmorImproved;
extern BSFixedString TESTrackedEvents_strPlantsHarvested;
extern BSFixedString TESTrackedEvents_strChemsCrafted;
extern BSFixedString TESTrackedEvents_strFoodCooked;
extern BSFixedString TESTrackedEvents_strWorkshopsUnlocked;
extern BSFixedString TESTrackedEvents_strItemsScrapped;
extern BSFixedString TESTrackedEvents_strObjectsBuilt;
extern BSFixedString TESTrackedEvents_strSupplyLinesCreated;
extern BSFixedString TESTrackedEvents_strLocksPicked;
extern BSFixedString TESTrackedEvents_strComputersHacked;
extern BSFixedString TESTrackedEvents_strPocketsPicked;
extern BSFixedString TESTrackedEvents_strItemsStolen;
extern BSFixedString TESTrackedEvents_strAssaults;
extern BSFixedString TESTrackedEvents_strMurders;
extern BSFixedString TESTrackedEvents_strTrespasses;
extern BSFixedString TESTrackedEvents_strPeople;
extern BSFixedString TESTrackedEvents_strBuildings;
extern BSFixedString TESTrackedEvents_strPower;
extern BSFixedString TESTrackedEvents_strFood;
extern BSFixedString TESTrackedEvents_strWater;
extern BSFixedString TESTrackedEvents_strHappiness;
extern BSFixedString TESTrackedEvents_strMinigameRedMenace;
extern BSFixedString TESTrackedEvents_strMinigameAtomicCommand;
extern BSFixedString TESTrackedEvents_strMinigameZetaInvaders;
extern BSFixedString TESTrackedEvents_strMinigamePipfall;
extern BSFixedString TESTrackedEvents_strMinigameJangles;
extern BSFixedString TESTrackedEvents_strMinigameGrognak;
extern BSFixedString TESTrackedEvents_strMinigameAutomatron;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;
extern BSFixedString TESTrackedEvents_strRobotsImproved;
extern BSFixedString TESTrackedEvents_strLocationsDiscoveredDLC03;
extern BSFixedString TESTrackedEvents_strCreaturesKilledDLC03;
extern BSFixedString TESTrackedEvents_strItemsCraftedDLC03;
extern BSFixedString TESTrackedEvents_strNukaColaFlavorsCreated;
extern BSFixedString TESTrackedEvents_strCreaturesKilledNukaWorld;

extern const char* DAT_1436db040;
extern const char* DAT_1436db058;
extern const char* DAT_1436db070;
extern const char* DAT_1436db088;
extern const char* DAT_1436db0a0;
extern const char* DAT_1436db0b8;
extern const char* DAT_1436db0d0;
extern const char* DAT_1436db0e8;
extern const char* DAT_1436db100;
extern const char* DAT_1436db118;
extern const char* DAT_1436db130;
extern const char* DAT_1436db148;
extern const char* DAT_1436db160;
extern const char* DAT_1436db178;
extern const char* DAT_1436db190;
extern const char* DAT_1436db1a8;
extern const char* DAT_1436db1c0;
extern const char* DAT_1436db1d8;
extern const char* DAT_1436db1f0;
extern const char* DAT_1436db208;
extern const char* DAT_1436db220;
extern const char* DAT_1436db238;
extern const char* DAT_1436db250;
extern const char* DAT_1436db268;
extern const char* DAT_1436db280;
extern const char* DAT_1436db298;
extern const char* DAT_1436db2b0;
extern const char* DAT_1436db2c8;
extern const char* DAT_1436db2e0;
extern const char* DAT_1436db2f8;
extern const char* DAT_1436db310;
extern const char* DAT_1436db328;
extern const char* DAT_1436db340;
extern const char* DAT_1436db358;
extern const char* DAT_1436db760;
extern const char* DAT_1436db370;
extern const char* DAT_1436db388;
extern const char* DAT_1436db3a0;
extern const char* DAT_1436db3b8;
extern const char* DAT_1436db3d0;
extern const char* DAT_1436db3e8;
extern const char* DAT_1436db400;
extern const char* DAT_1436db418;
extern const char* DAT_1436db430;
extern const char* DAT_1436db448;
extern const char* DAT_1436db460;
extern const char* DAT_1436db478;
extern const char* DAT_1436db490;
extern const char* DAT_1436db4a8;
extern const char* DAT_1436db4c0;
extern const char* DAT_1436db4d8;
extern const char* DAT_1436db4f0;
extern const char* DAT_1436db508;
extern const char* DAT_1436db520;
extern const char* DAT_1436db538;
extern const char* DAT_1436db550;
extern const char* DAT_1436db568;
extern const char* DAT_1436db580;
extern const char* DAT_1436db598;
extern const char* DAT_1436db5b0;
extern const char* DAT_1436db5c8;
extern const char* DAT_1436db5e0;
extern const char* DAT_1436db5f8;
extern const char* DAT_1436db610;
extern const char* DAT_1436db628;
extern const char* DAT_1436db640;
extern const char* DAT_1436db658;
extern const char* DAT_1436db670;
extern const char* DAT_1436db688;
extern const char* DAT_1436db6a0;
extern const char* DAT_1436db6b8;
extern const char* DAT_1436db6e8;
extern const char* DAT_1436db6d0;
extern const char* DAT_1436db700;
extern const char* DAT_1436db718;
extern const char* DAT_1436db730;
extern const char* DAT_1436db748;
extern const char* DAT_1436db778;
extern const char* DAT_1436db790;
extern const char* DAT_1436db7a8;
extern const char* DAT_1436db7c0;
extern const char* DAT_1436db7d8;
extern const char* DAT_1436db7f0;
extern const char* DAT_1436db808;
extern const char* DAT_1436db820;
extern const char* DAT_1436db838;
extern const char* DAT_1436db850;
extern const char* DAT_1436db868;
extern const char* DAT_1436db880;
extern const char* DAT_1436db898;
extern const char* DAT_1436db8b0;

void TESTrackedEvents_InstallStats() {
    MiscStatManager_AddStat(0, TESTrackedEvents_strLocationsDiscovered, DAT_1436db040, 0, true);  // Locations Discovered
    MiscStatManager_AddStat(0, TESTrackedEvents_strDungeonsCleared, DAT_1436db058, 0, true);  // Locations Cleared
    MiscStatManager_AddStat(0, TESTrackedEvents_strDaysPassed, DAT_1436db070, 0, true);  // Days Passed
    MiscStatManager_AddStat(0, TESTrackedEvents_strHoursSlept, DAT_1436db088, 0, true);  // Hours Slept
    MiscStatManager_AddStat(0, TESTrackedEvents_strHoursWaiting, DAT_1436db0a0, 0, true);  // Hours Waiting
    MiscStatManager_AddStat(0, TESTrackedEvents_strCapsFound, DAT_1436db0b8, 0, true);  // Caps Found
    MiscStatManager_AddStat(0, TESTrackedEvents_strMostCapsCarried, DAT_1436db0d0, 0, true);  // Most Caps Carried
    MiscStatManager_AddStat(0, TESTrackedEvents_strJunkCollected, DAT_1436db0e8, 0, true);  // Junk Collected
    MiscStatManager_AddStat(0, TESTrackedEvents_strChestsLooted, DAT_1436db100, 0, true);  // Chests Looted
    MiscStatManager_AddStat(0, TESTrackedEvents_strSkillBooksRead, DAT_1436db118, 0, true);  // Magazines Found
    MiscStatManager_AddStat(0, TESTrackedEvents_strFoodEaten, DAT_1436db130, 0, true);  // Food Eaten
    MiscStatManager_AddStat(0, TESTrackedEvents_strStimpaksTaken, DAT_1436db148, 0, true);  // Stimpaks Taken
    MiscStatManager_AddStat(0, TESTrackedEvents_strRadXTaken, DAT_1436db160, 0, true);  // Rad-X Taken
    MiscStatManager_AddStat(0, TESTrackedEvents_strRadAwayTaken, DAT_1436db178, 0, true);  // RadAway Taken
    MiscStatManager_AddStat(0, TESTrackedEvents_strChemsTaken, DAT_1436db190, 0, true);  // Chems Taken
    MiscStatManager_AddStat(0, TESTrackedEvents_strFusionCoresConsumed, DAT_1436db1a8, 0, true);  // Fusion Cores Used
    MiscStatManager_AddStat(0, TESTrackedEvents_strTimesAddicted, DAT_1436db1c0, 0, true);  // Times Addicted
    MiscStatManager_AddStat(0, TESTrackedEvents_strMinesDisarmed, DAT_1436db1d8, 0, true);  // Mines Disarmed
    MiscStatManager_AddStat(0, TESTrackedEvents_strPantsExploded, DAT_1436db1f0, 0, true);  // Pants Exploded
    MiscStatManager_AddStat(0, TESTrackedEvents_strCorpsesEaten, DAT_1436db208, 0, true);  // Corpses Eaten
    MiscStatManager_AddStat(0, TESTrackedEvents_strSpeechSuccesses, DAT_1436db220, 0, true);  // Persuasion Successes
    MiscStatManager_AddStat(0, TESTrackedEvents_strBobbleheadsCollected, DAT_1436db238, 0, true);  // Bobbleheads Collected
    MiscStatManager_AddStat(0, TESTrackedEvents_strSandmanKills, DAT_1436db250, 0, true);  // Sandman Kills
    MiscStatManager_AddStat(0, TESTrackedEvents_strParalyzingPunches, DAT_1436db268, 0, true);  // Paralyzing Punches
    MiscStatManager_AddStat(0, TESTrackedEvents_strRobotsDisabled, DAT_1436db280, 0, true);  // Robots Hacked
    MiscStatManager_AddStat(0, TESTrackedEvents_strMysteriousStrangerVisits, DAT_1436db298, 0, true);  // Mysterious Stranger Visits
    MiscStatManager_AddStat(0, TESTrackedEvents_strInvestmentsMade, DAT_1436db2b0, 0, true);  // Investments Made
    MiscStatManager_AddStat(0, TESTrackedEvents_strAnimalsFriended, DAT_1436db2c8, 0, true);  // Animals Friended
    MiscStatManager_AddStat(0, TESTrackedEvents_strWastelandWhispers, DAT_1436db2e0, 0, true);  // Wasteland Whispers
    MiscStatManager_AddStat(0, TESTrackedEvents_strIntimidations, DAT_1436db2f8, 0, true);  // Intimidations
    MiscStatManager_AddStat(0, TESTrackedEvents_strCoresEjected, DAT_1436db310, 0, true);  // Cores Ejected
    MiscStatManager_AddStat(0, TESTrackedEvents_strBrightIdeas, DAT_1436db328, 0, true);  // Bright Ideas
    MiscStatManager_AddStat(0, TESTrackedEvents_strSurvivalLevelUps, DAT_1436db340, 0, true);  // Levels Survived
    MiscStatManager_AddStat(0, TESTrackedEvents_strDaysSurvived, DAT_1436db358, 0, true);  // Days Survived
    MiscStatManager_AddStat(7, TESTrackedEvents_strFatmanDeaths, DAT_1436db760, 0, true);  // Fatman Deaths
    MiscStatManager_AddStat(7, TESTrackedEvents_strGameDifficulty, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strSurvivalDenied, "", 0, true);
    MiscStatManager_AddStat(1, TESTrackedEvents_strQuestsCompleted, DAT_1436db370, 0, true);  // Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strMiscObjectivesCompleted, DAT_1436db388, 0, true);  // Misc Objectives Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strMainQuestsCompleted, DAT_1436db3a0, 0, true);  // Main Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strSideQuestsCompleted, DAT_1436db3b8, 0, true);  // Side Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strBoSQuestsCompleted, DAT_1436db3d0, 0, false);  // Brotherhood of Steel Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strInstQuestsCompleted, DAT_1436db3e8, 0, false);  // Institute Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strMMQuestsCompleted, DAT_1436db400, 0, false);  // Minutemen Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strRRQuestsCompleted, DAT_1436db418, 0, false);  // Railroad Quests Completed
    MiscStatManager_AddStat(1, TESTrackedEvents_strDLC01QuestsCompleted, DAT_1436db430, 0, false);  // Automatron Quests Completed
    MiscStatManager_AddStat(2, TESTrackedEvents_strPeopleKilled, DAT_1436db448, 0, true);  // People Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strAnimalsKilled, DAT_1436db460, 0, true);  // Animals Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strCreaturesKilled, DAT_1436db478, 0, true);  // Creatures Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strRobotsKilled, DAT_1436db490, 0, true);  // Robots Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strSynthsKilled, DAT_1436db4a8, 0, true);  // Synths Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strTurretsKilled, DAT_1436db4c0, 0, true);  // Turrets Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strLegendaryEnemiesKilled, DAT_1436db4d8, 0, true);  // Legendary Enemies Killed
    MiscStatManager_AddStat(2, TESTrackedEvents_strCriticalStrikes, DAT_1436db4f0, 0, true);  // Critical Strikes
    MiscStatManager_AddStat(2, TESTrackedEvents_strSneakAttacks, DAT_1436db508, 0, true);  // Sneak Attacks
    MiscStatManager_AddStat(2, TESTrackedEvents_strBackstabs, DAT_1436db520, 0, true);  // Backstabs
    MiscStatManager_AddStat(2, TESTrackedEvents_strWeaponsDisarmed, DAT_1436db538, 0, true);  // Weapons Disarmed
    MiscStatManager_AddStat(2, TESTrackedEvents_strGrandSlams, DAT_1436db550, 0, true);  // Grand Slams
    MiscStatManager_AddStat(2, TESTrackedEvents_strFitsOfRage, DAT_1436db568, 0, true);  // Fits of Rage
    MiscStatManager_AddStat(2, TESTrackedEvents_strMoneyShots, DAT_1436db580, 0, true);  // Money Shots
    MiscStatManager_AddStat(2, TESTrackedEvents_strGrimReaperSprints, DAT_1436db598, 0, true);  // Grim Reaper Sprints
    MiscStatManager_AddStat(2, TESTrackedEvents_strFourLeafClovers, DAT_1436db5b0, 0, true);  // Four Leaf Clovers
    MiscStatManager_AddStat(2, TESTrackedEvents_strRicochets, DAT_1436db5c8, 0, true);  // Ricochets
    MiscStatManager_AddStat(3, TESTrackedEvents_strWeaponsImproved, DAT_1436db5e0, 0, true);  // Weapon Mods Created
    MiscStatManager_AddStat(3, TESTrackedEvents_strArmorImproved, DAT_1436db5f8, 0, true);  // Armor Mods Created
    MiscStatManager_AddStat(3, TESTrackedEvents_strPlantsHarvested, DAT_1436db610, 0, true);  // Plants Harvested
    MiscStatManager_AddStat(3, TESTrackedEvents_strChemsCrafted, DAT_1436db628, 0, true);  // Chems Crafted
    MiscStatManager_AddStat(3, TESTrackedEvents_strFoodCooked, DAT_1436db640, 0, true);  // Food Cooked
    MiscStatManager_AddStat(3, TESTrackedEvents_strWorkshopsUnlocked, DAT_1436db658, 0, true);  // Workshops Unlocked
    MiscStatManager_AddStat(3, TESTrackedEvents_strItemsScrapped, DAT_1436db670, 0, true);  // Items Scrapped
    MiscStatManager_AddStat(3, TESTrackedEvents_strObjectsBuilt, DAT_1436db688, 0, true);  // Objects Built
    MiscStatManager_AddStat(3, TESTrackedEvents_strSupplyLinesCreated, DAT_1436db6a0, 0, true);  // Supply Lines Created
    MiscStatManager_AddStat(4, TESTrackedEvents_strLocksPicked, DAT_1436db6b8, 0, true);  // Locks Picked
    MiscStatManager_AddStat(4, TESTrackedEvents_strComputersHacked, DAT_1436db6e8, 0, true);  // Computers Hacked
    MiscStatManager_AddStat(4, TESTrackedEvents_strPocketsPicked, DAT_1436db6d0, 0, true);  // Pockets Picked
    MiscStatManager_AddStat(4, TESTrackedEvents_strItemsStolen, DAT_1436db700, 0, true);  // Items Stolen
    MiscStatManager_AddStat(4, TESTrackedEvents_strAssaults, DAT_1436db718, 0, true);  // Assaults
    MiscStatManager_AddStat(4, TESTrackedEvents_strMurders, DAT_1436db730, 0, true);  // Murders
    MiscStatManager_AddStat(4, TESTrackedEvents_strTrespasses, DAT_1436db748, 0, true);  // Trespasses
    MiscStatManager_AddStat(5, TESTrackedEvents_strPeople, DAT_1436db778, 0, true);  // People
    MiscStatManager_AddStat(5, TESTrackedEvents_strBuildings, DAT_1436db790, 0, true);  // Buildings
    MiscStatManager_AddStat(5, TESTrackedEvents_strPower, DAT_1436db7a8, 0, true);  // Power
    MiscStatManager_AddStat(5, TESTrackedEvents_strFood, DAT_1436db7c0, 0, true);  // Food
    MiscStatManager_AddStat(5, TESTrackedEvents_strWater, DAT_1436db7d8, 0, true);  // Water
    MiscStatManager_AddStat(5, TESTrackedEvents_strHappiness, DAT_1436db7f0, 0, true);  // Happiness
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigameRedMenace, DAT_1436db808, 0, true);  // HSRedMenace
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigameAtomicCommand, DAT_1436db820, 0, true);  // HSAtomicCommand
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigameZetaInvaders, DAT_1436db838, 0, true);  // HSZetaInvaders
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigamePipfall, DAT_1436db850, 0, true);  // HSPipfall
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigameJangles, DAT_1436db868, 0, true);  // HSJangles
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigameGrognak, DAT_1436db880, 0, true);  // HSGrognak
    MiscStatManager_AddStat(7, TESTrackedEvents_strMinigameAutomatron, DAT_1436db898, 0, true);  // HSAutomatron
    MiscStatManager_AddStat(7, TESTrackedEvents_strPlayedFutureRetroHolotape, DAT_1436db8b0, 0, true);  // PlayedFutureRetroHolotape
    MiscStatManager_AddStat(7, TESTrackedEvents_strRobotsImproved, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strLocationsDiscoveredDLC03, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strCreaturesKilledDLC03, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strItemsCraftedDLC03, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strNukaColaFlavorsCreated, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strCreaturesKilledNukaWorld, "", 0, true);
}
}   // namespace f4m_1401e7180

// @f4 0x1429b5600
// TESTrackedEvents::`dynamic initializer for 'sMiscStatAnimalsFriended''   testrackedstats.cpp:152
namespace f4m_1429b5610 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatAnimalsFriended[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatAnimalsFriended();
int atexit_f(void (*callback)());

// src: string sMiscStatAnimalsFriended; registers the game setting and its exit handler.
int RegisterSMiscStatAnimalsFriended() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatAnimalsFriended);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatAnimalsFriended);
}
}   // namespace f4m_1429b5610

// @f4 0x1429b5660
// TESTrackedEvents::`dynamic initializer for 'sMiscStatAnimalsKilled''   testrackedstats.cpp:171
namespace f4m_1429b5670 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatAnimalsKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatAnimalsKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatAnimalsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatAnimalsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatAnimalsKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatAnimalsKilled);
}
}   // namespace f4m_1429b5670

// @f4 0x1429b56c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatArmorImproved''   testrackedstats.cpp:189
namespace f4m_1429b56d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatArmorImproved[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatArmorImproved();
int atexit_f(void (*callback)());

// src: string sMiscStatArmorImproved; registers the game setting and its exit handler.
int RegisterSMiscStatArmorImproved() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatArmorImproved);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatArmorImproved);
}
}   // namespace f4m_1429b56d0

// @f4 0x1429b5720
// TESTrackedEvents::`dynamic initializer for 'sMiscStatAssaults''   testrackedstats.cpp:202
namespace f4m_1429b5730 {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_pCollection;
extern GameSetting TESTrackedEvents_sMiscStatAssaults;

void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatAssaults();
int atexit_f(void (*cleanup)());

int TESTrackedEvents_init_sMiscStatAssaults()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESTrackedEvents_sMiscStatAssaults);
    *context = previous;

    return atexit_f(TESTrackedEvents_destroy_sMiscStatAssaults);
}
}   // namespace f4m_1429b5730

// @f4 0x1429b5780
// TESTrackedEvents::`dynamic initializer for 'sMiscStatBackstabs''   testrackedstats.cpp:179
namespace f4m_1429b5790 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBackstabs[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatBackstabs();
int atexit_f(void (*callback)());

// src: string sMiscStatBackstabs; registers the game setting and its exit handler.
int RegisterSMiscStatBackstabs() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatBackstabs);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatBackstabs);
}
}   // namespace f4m_1429b5790

// @f4 0x1429b57e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatBoSQuestsCompleted''   testrackedstats.cpp:164
namespace f4m_1429b57f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBoSQuestsCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatBoSQuestsCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatBoSQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatBoSQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatBoSQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatBoSQuestsCompleted);
}
}   // namespace f4m_1429b57f0

// @f4 0x1429b5840
// TESTrackedEvents::`dynamic initializer for 'sMiscStatBobbleheadsCollected''   testrackedstats.cpp:146
namespace f4m_1429b5850 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBobbleheadsCollected[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatBobbleheadsCollected();
int atexit_f(void (*callback)());

// src: string sMiscStatBobbleheadsCollected; registers the game setting and its exit handler.
int RegisterSMiscStatBobbleheadsCollected() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatBobbleheadsCollected);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatBobbleheadsCollected);
}
}   // namespace f4m_1429b5850

// @f4 0x1429b58a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatBrightIdeas''   testrackedstats.cpp:156
namespace f4m_1429b58b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBrightIdeas[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatBrightIdeas();
int atexit_f(void (*callback)());

// src: string sMiscStatBrightIdeas; registers the game setting and its exit handler.
int RegisterSMiscStatBrightIdeas() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatBrightIdeas);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatBrightIdeas);
}
}   // namespace f4m_1429b58b0

// @f4 0x1429b5900
// TESTrackedEvents::`dynamic initializer for 'sMiscStatBuildings''   testrackedstats.cpp:209
namespace f4m_1429b5910 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBuildings[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatBuildings();
int atexit_f(void (*callback)());

// src: string sMiscStatBuildings; registers the game setting and its exit handler.
int RegisterSMiscStatBuildings() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatBuildings);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatBuildings);
}
}   // namespace f4m_1429b5910

// @f4 0x1429b5960
// TESTrackedEvents::`dynamic initializer for 'sMiscStatCapsFound''   testrackedstats.cpp:130
namespace f4m_1429b5970 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCapsFound[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatCapsFound();
int atexit_f(void (*callback)());

// src: string sMiscStatCapsFound; registers the game setting and its exit handler.
int RegisterSMiscStatCapsFound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatCapsFound);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatCapsFound);
}
}   // namespace f4m_1429b5970

// @f4 0x1429b59c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatChemsCrafted''   testrackedstats.cpp:191
namespace f4m_1429b59d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatChemsCrafted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatChemsCrafted();
int atexit_f(void (*callback)());

// src: string sMiscStatChemsCrafted; registers the game setting and its exit handler.
int RegisterSMiscStatChemsCrafted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatChemsCrafted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatChemsCrafted);
}
}   // namespace f4m_1429b59d0

// @f4 0x1429b5a20
// TESTrackedEvents::`dynamic initializer for 'sMiscStatChemsTaken''   testrackedstats.cpp:139
namespace f4m_1429b5a30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatChemsTaken[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatChemsTaken();
int atexit_f(void (*callback)());

// src: string sMiscStatChemsTaken; registers the game setting and its exit handler.
int RegisterSMiscStatChemsTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatChemsTaken);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatChemsTaken);
}
}   // namespace f4m_1429b5a30

// @f4 0x1429b5a80
// TESTrackedEvents::`dynamic initializer for 'sMiscStatChestsLooted''   testrackedstats.cpp:133
namespace f4m_1429b5a90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatChestsLooted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatChestsLooted();
int atexit_f(void (*callback)());

// src: string sMiscStatChestsLooted; registers the game setting and its exit handler.
int RegisterSMiscStatChestsLooted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatChestsLooted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatChestsLooted);
}
}   // namespace f4m_1429b5a90

// @f4 0x1429b5ae0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatComputersHacked''   testrackedstats.cpp:200
namespace f4m_1429b5af0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatComputersHacked[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatComputersHacked();
int atexit_f(void (*callback)());

// src: string sMiscStatComputersHacked; registers the game setting and its exit handler.
int RegisterSMiscStatComputersHacked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatComputersHacked);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatComputersHacked);
}
}   // namespace f4m_1429b5af0

// @f4 0x1429b5b40
// TESTrackedEvents::`dynamic initializer for 'sMiscStatCoresEjected''   testrackedstats.cpp:155
namespace f4m_1429b5b50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCoresEjected[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatCoresEjected();
int atexit_f(void (*callback)());

// src: string sMiscStatCoresEjected; registers the game setting and its exit handler.
int RegisterSMiscStatCoresEjected() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatCoresEjected);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatCoresEjected);
}
}   // namespace f4m_1429b5b50

// @f4 0x1429b5ba0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatCorpsesEaten''   testrackedstats.cpp:144
namespace f4m_1429b5bb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCorpsesEaten[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatCorpsesEaten();
int atexit_f(void (*callback)());

// src: string sMiscStatCorpsesEaten; registers the game setting and its exit handler.
int RegisterSMiscStatCorpsesEaten() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatCorpsesEaten);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatCorpsesEaten);
}
}   // namespace f4m_1429b5bb0

// @f4 0x1429b5c00
// TESTrackedEvents::`dynamic initializer for 'sMiscStatCreaturesKilled''   testrackedstats.cpp:172
namespace f4m_1429b5c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCreaturesKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatCreaturesKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatCreaturesKilled; registers the game setting and its exit handler.
int RegisterSMiscStatCreaturesKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatCreaturesKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatCreaturesKilled);
}
}   // namespace f4m_1429b5c10

// @f4 0x1429b5c60
// TESTrackedEvents::`dynamic initializer for 'sMiscStatCriticalStrikes''   testrackedstats.cpp:177
namespace f4m_1429b5c70 {
struct GameSetting;

struct GameSettings {
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_pCollection;
extern GameSetting TESTrackedEvents_sMiscStatCriticalStrikes;

extern void SettingT_InitCollection();
extern void TESTrackedEvents_destroy_sMiscStatCriticalStrikes();
extern int atexit_f(void (*cleanup)());

int TESTrackedEvents_init_sMiscStatCriticalStrikes() {
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESTrackedEvents_sMiscStatCriticalStrikes);
    *context = previous;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatCriticalStrikes);
}
}   // namespace f4m_1429b5c70

// @f4 0x1429b5cc0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatDLC01QuestsCompleted''   testrackedstats.cpp:168
namespace f4m_1429b5cd0 {
struct RegistrationEntry;

struct RegistrationList
{
    virtual void Clear();
    virtual void Add(RegistrationEntry* entry);
};

extern RegistrationList* SettingT_pCollection;
extern RegistrationEntry TESTrackedEvents_sMiscStatDLC01QuestsCompleted;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatDLC01QuestsCompleted();
int atexit_f(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

int TESTrackedEvents_init_sMiscStatDLC01QuestsCompleted()
{
    AllocationContextScope scope;
    scope.Enter(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
    scope.Leave();
    return atexit_f(TESTrackedEvents_destroy_sMiscStatDLC01QuestsCompleted);
}
}   // namespace f4m_1429b5cd0

// @f4 0x1429b5d20
// TESTrackedEvents::`dynamic initializer for 'sMiscStatDaysPassed''   testrackedstats.cpp:127
namespace f4m_1429b5d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatDaysPassed[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatDaysPassed();
int atexit_f(void (*callback)());

// src: string sMiscStatDaysPassed; registers the game setting and its exit handler.
int RegisterSMiscStatDaysPassed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatDaysPassed);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatDaysPassed);
}
}   // namespace f4m_1429b5d30

// @f4 0x1429b5d80
// TESTrackedEvents::`dynamic initializer for 'sMiscStatDaysSurvived''   testrackedstats.cpp:158
namespace f4m_1429b5d90 {
extern __declspec(thread) uint32_t etMemContextS;

class StaticRegistry
{
public:
    virtual void Unknown0();
    virtual void Register(void* entry);
};

extern StaticRegistry* SettingT_pCollection;
extern char TESTrackedEvents_sMiscStatDaysSurvived[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatDaysSurvived();
int atexit_f(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry_1436db350()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatDaysSurvived);
    etMemContextS = savedContext;
    atexit_f(TESTrackedEvents_destroy_sMiscStatDaysSurvived);
}
}   // namespace f4m_1429b5d90

// @f4 0x1429b5de0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatDungeonsCleared''   testrackedstats.cpp:126
namespace f4m_1429b5df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatDungeonsCleared[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatDungeonsCleared();
int atexit_f(void (*callback)());

// src: string sMiscStatDungeonsCleared; registers the game setting and its exit handler.
int RegisterSMiscStatDungeonsCleared() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatDungeonsCleared);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatDungeonsCleared);
}
}   // namespace f4m_1429b5df0

// @f4 0x1429b5e40
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFatmanDeaths''   testrackedstats.cpp:206
namespace f4m_1429b5e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFatmanDeaths[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFatmanDeaths();
int atexit_f(void (*callback)());

// src: string sMiscStatFatmanDeaths; registers the game setting and its exit handler.
int RegisterSMiscStatFatmanDeaths() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFatmanDeaths);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFatmanDeaths);
}
}   // namespace f4m_1429b5e50

// @f4 0x1429b5ea0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFitsOfRage''   testrackedstats.cpp:182
namespace f4m_1429b5eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFitsOfRage[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFitsOfRage();
int atexit_f(void (*callback)());

// src: string sMiscStatFitsOfRage; registers the game setting and its exit handler.
int RegisterSMiscStatFitsOfRage() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFitsOfRage);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFitsOfRage);
}
}   // namespace f4m_1429b5eb0

// @f4 0x1429b5f00
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFood''   testrackedstats.cpp:211
namespace f4m_1429b5f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFood[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFood();
int atexit_f(void (*callback)());

// src: string sMiscStatFood; registers the game setting and its exit handler.
int RegisterSMiscStatFood() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFood);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFood);
}
}   // namespace f4m_1429b5f10

// @f4 0x1429b5f60
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFoodCooked''   testrackedstats.cpp:192
namespace f4m_1429b5f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFoodCooked[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFoodCooked();
int atexit_f(void (*callback)());

// src: string sMiscStatFoodCooked; registers the game setting and its exit handler.
int RegisterSMiscStatFoodCooked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFoodCooked);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFoodCooked);
}
}   // namespace f4m_1429b5f70

// @f4 0x1429b5fc0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFoodEaten''   testrackedstats.cpp:135
namespace f4m_1429b5fd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFoodEaten[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFoodEaten();
int atexit_f(void (*callback)());

// src: string sMiscStatFoodEaten; registers the game setting and its exit handler.
int RegisterSMiscStatFoodEaten() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFoodEaten);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFoodEaten);
}
}   // namespace f4m_1429b5fd0

// @f4 0x1429b6020
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFourLeafClovers''   testrackedstats.cpp:185
namespace f4m_1429b6030 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFourLeafClovers[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFourLeafClovers();
int atexit_f(void (*callback)());

// src: string sMiscStatFourLeafClovers; registers the game setting and its exit handler.
int RegisterSMiscStatFourLeafClovers() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFourLeafClovers);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFourLeafClovers);
}
}   // namespace f4m_1429b6030

// @f4 0x1429b6080
// TESTrackedEvents::`dynamic initializer for 'sMiscStatFusionCoresConsumed''   testrackedstats.cpp:140
namespace f4m_1429b6090 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFusionCoresConsumed[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatFusionCoresConsumed();
int atexit_f(void (*callback)());

// src: string sMiscStatFusionCoresConsumed; registers the game setting and its exit handler.
int RegisterSMiscStatFusionCoresConsumed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatFusionCoresConsumed);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatFusionCoresConsumed);
}
}   // namespace f4m_1429b6090

// @f4 0x1429b60e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatGrandSlams''   testrackedstats.cpp:181
namespace f4m_1429b60f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatGrandSlams[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatGrandSlams();
int atexit_f(void (*callback)());

// src: string sMiscStatGrandSlams; registers the game setting and its exit handler.
int RegisterSMiscStatGrandSlams() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatGrandSlams);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatGrandSlams);
}
}   // namespace f4m_1429b60f0

// @f4 0x1429b6140
// TESTrackedEvents::`dynamic initializer for 'sMiscStatGrimReaperSprints''   testrackedstats.cpp:184
namespace f4m_1429b6150 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatGrimReaperSprints[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatGrimReaperSprints();
int atexit_f(void (*callback)());

// src: string sMiscStatGrimReaperSprints; registers the game setting and its exit handler.
int RegisterSMiscStatGrimReaperSprints() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatGrimReaperSprints);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatGrimReaperSprints);
}
}   // namespace f4m_1429b6150

// @f4 0x1429b61a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatHappiness''   testrackedstats.cpp:213
namespace f4m_1429b61b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatHappiness[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatHappiness();
int atexit_f(void (*callback)());

// src: string sMiscStatHappiness; registers the game setting and its exit handler.
int RegisterSMiscStatHappiness() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatHappiness);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatHappiness);
}
}   // namespace f4m_1429b61b0

// @f4 0x1429b6200
// TESTrackedEvents::`dynamic initializer for 'sMiscStatHoursSlept''   testrackedstats.cpp:128
namespace f4m_1429b6210 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatHoursSlept[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatHoursSlept();
int atexit_f(void (*callback)());

// src: string sMiscStatHoursSlept; registers the game setting and its exit handler.
int RegisterSMiscStatHoursSlept() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatHoursSlept);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatHoursSlept);
}
}   // namespace f4m_1429b6210

// @f4 0x1429b6260
// TESTrackedEvents::`dynamic initializer for 'sMiscStatHoursWaiting''   testrackedstats.cpp:129
namespace f4m_1429b6270 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatHoursWaiting[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatHoursWaiting();
int atexit_f(void (*callback)());

// src: string sMiscStatHoursWaiting; registers the game setting and its exit handler.
int RegisterSMiscStatHoursWaiting() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatHoursWaiting);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatHoursWaiting);
}
}   // namespace f4m_1429b6270

// @f4 0x1429b62c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatInstQuestsCompleted''   testrackedstats.cpp:165
namespace f4m_1429b62d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatInstQuestsCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatInstQuestsCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatInstQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatInstQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatInstQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatInstQuestsCompleted);
}
}   // namespace f4m_1429b62d0

// @f4 0x1429b6320
// TESTrackedEvents::`dynamic initializer for 'sMiscStatIntimidations''   testrackedstats.cpp:154
namespace f4m_1429b6330 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatIntimidations[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatIntimidations();
int atexit_f(void (*callback)());

// src: string sMiscStatIntimidations; registers the game setting and its exit handler.
int RegisterSMiscStatIntimidations() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatIntimidations);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatIntimidations);
}
}   // namespace f4m_1429b6330

// @f4 0x1429b6380
// TESTrackedEvents::`dynamic initializer for 'sMiscStatInvestmentsMade''   testrackedstats.cpp:151
namespace f4m_1429b6390 {
struct Registry;
struct Registration;
struct Registry
{
    virtual ~Registry();
    virtual void Add(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_pCollection;
extern Registration TESTrackedEvents_sMiscStatInvestmentsMade;

void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatInvestmentsMade();
int atexit_f(void (*cleanup)());

int TESTrackedEvents_init_sMiscStatInvestmentsMade()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESTrackedEvents_sMiscStatInvestmentsMade);
    etMemContextS = previousContext;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatInvestmentsMade);
}
}   // namespace f4m_1429b6390

// @f4 0x1429b63e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatItemsScrapped''   testrackedstats.cpp:194
namespace f4m_1429b63f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatItemsScrapped[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatItemsScrapped();
int atexit_f(void (*callback)());

// src: string sMiscStatItemsScrapped; registers the game setting and its exit handler.
int RegisterSMiscStatItemsScrapped() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatItemsScrapped);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatItemsScrapped);
}
}   // namespace f4m_1429b63f0

// @f4 0x1429b6440
// TESTrackedEvents::`dynamic initializer for 'sMiscStatItemsStolen''   testrackedstats.cpp:201
namespace f4m_1429b6450 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatItemsStolen[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatItemsStolen();
int atexit_f(void (*callback)());

// src: string sMiscStatItemsStolen; registers the game setting and its exit handler.
int RegisterSMiscStatItemsStolen() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatItemsStolen);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatItemsStolen);
}
}   // namespace f4m_1429b6450

// @f4 0x1429b64a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatJunkCollected''   testrackedstats.cpp:132
namespace f4m_1429b64b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatJunkCollected[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatJunkCollected();
int atexit_f(void (*callback)());

// src: string sMiscStatJunkCollected; registers the game setting and its exit handler.
int RegisterSMiscStatJunkCollected() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatJunkCollected);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatJunkCollected);
}
}   // namespace f4m_1429b64b0

// @f4 0x1429b6500
// TESTrackedEvents::`dynamic initializer for 'sMiscStatLegendaryEnemiesKilled''   testrackedstats.cpp:176
namespace f4m_1429b6510 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatLegendaryEnemiesKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatLegendaryEnemiesKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatLegendaryEnemiesKilled; registers the game setting and its exit handler.
int RegisterSMiscStatLegendaryEnemiesKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatLegendaryEnemiesKilled);
}
}   // namespace f4m_1429b6510

// @f4 0x1429b6560
// TESTrackedEvents::`dynamic initializer for 'sMiscStatLocationsDiscovered''   testrackedstats.cpp:125
namespace f4m_1429b6570 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatLocationsDiscovered[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatLocationsDiscovered();
int atexit_f(void (*callback)());

// src: string sMiscStatLocationsDiscovered; registers the game setting and its exit handler.
int RegisterSMiscStatLocationsDiscovered() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatLocationsDiscovered);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatLocationsDiscovered);
}
}   // namespace f4m_1429b6570

// @f4 0x1429b65c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatLocksPicked''   testrackedstats.cpp:198
namespace f4m_1429b65d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatLocksPicked[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatLocksPicked();
int atexit_f(void (*callback)());

// src: string sMiscStatLocksPicked; registers the game setting and its exit handler.
int RegisterSMiscStatLocksPicked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatLocksPicked);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatLocksPicked);
}
}   // namespace f4m_1429b65d0

// @f4 0x1429b6620
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMMQuestsCompleted''   testrackedstats.cpp:166
namespace f4m_1429b6630 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMMQuestsCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMMQuestsCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatMMQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMMQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMMQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMMQuestsCompleted);
}
}   // namespace f4m_1429b6630

// @f4 0x1429b6680
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMainQuestsCompleted''   testrackedstats.cpp:162
namespace f4m_1429b6690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMainQuestsCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMainQuestsCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatMainQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMainQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMainQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMainQuestsCompleted);
}
}   // namespace f4m_1429b6690

// @f4 0x1429b66e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinesDisarmed''   testrackedstats.cpp:142
namespace f4m_1429b66f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinesDisarmed[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinesDisarmed();
int atexit_f(void (*callback)());

// src: string sMiscStatMinesDisarmed; registers the game setting and its exit handler.
int RegisterSMiscStatMinesDisarmed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinesDisarmed);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinesDisarmed);
}
}   // namespace f4m_1429b66f0

// @f4 0x1429b6740
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigameAtomicCommand''   testrackedstats.cpp:216
namespace f4m_1429b6750 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameAtomicCommand[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigameAtomicCommand();
int atexit_f(void (*callback)());

// src: string sMiscStatMinigameAtomicCommand; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameAtomicCommand() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinigameAtomicCommand);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinigameAtomicCommand);
}
}   // namespace f4m_1429b6750

// @f4 0x1429b67a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigameAutomatron''   testrackedstats.cpp:221
namespace f4m_1429b67b0 {
struct Registration;
extern Registration TESTrackedEvents_sMiscStatMinigameAutomatron;

struct RegistrationList
{
    virtual ~RegistrationList();
    virtual void Add(Registration* entry);
};

extern RegistrationList* SettingT_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigameAutomatron();
int atexit_f(void (*cleanup)());

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESTrackedEvents_init_sMiscStatMinigameAutomatron()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESTrackedEvents_sMiscStatMinigameAutomatron);
    context.Leave();
    atexit_f(TESTrackedEvents_destroy_sMiscStatMinigameAutomatron);
}
}   // namespace f4m_1429b67b0

// @f4 0x1429b6800
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigameGrognak''   testrackedstats.cpp:220
namespace f4m_1429b6810 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameGrognak[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigameGrognak();
int atexit_f(void (*callback)());

// src: string sMiscStatMinigameGrognak; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameGrognak() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinigameGrognak);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinigameGrognak);
}
}   // namespace f4m_1429b6810

// @f4 0x1429b6860
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigameJangles''   testrackedstats.cpp:219
namespace f4m_1429b6870 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameJangles[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigameJangles();
int atexit_f(void (*callback)());

// src: string sMiscStatMinigameJangles; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameJangles() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinigameJangles);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinigameJangles);
}
}   // namespace f4m_1429b6870

// @f4 0x1429b68c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigamePipfall''   testrackedstats.cpp:218
namespace f4m_1429b68d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigamePipfall[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigamePipfall();
int atexit_f(void (*callback)());

// src: string sMiscStatMinigamePipfall; registers the game setting and its exit handler.
int RegisterSMiscStatMinigamePipfall() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinigamePipfall);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinigamePipfall);
}
}   // namespace f4m_1429b68d0

// @f4 0x1429b6920
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigameRedMenace''   testrackedstats.cpp:215
namespace f4m_1429b6930 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameRedMenace[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigameRedMenace();
int atexit_f(void (*callback)());

// src: string sMiscStatMinigameRedMenace; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameRedMenace() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinigameRedMenace);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinigameRedMenace);
}
}   // namespace f4m_1429b6930

// @f4 0x1429b6980
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMinigameZetaInvaders''   testrackedstats.cpp:217
namespace f4m_1429b6990 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameZetaInvaders[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMinigameZetaInvaders();
int atexit_f(void (*callback)());

// src: string sMiscStatMinigameZetaInvaders; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameZetaInvaders() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMinigameZetaInvaders);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMinigameZetaInvaders);
}
}   // namespace f4m_1429b6990

// @f4 0x1429b69e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMiscObjectivesCompleted''   testrackedstats.cpp:161
namespace f4m_1429b69f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMiscObjectivesCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMiscObjectivesCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatMiscObjectivesCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMiscObjectivesCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMiscObjectivesCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMiscObjectivesCompleted);
}
}   // namespace f4m_1429b69f0

// @f4 0x1429b6a40
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMoneyShots''   testrackedstats.cpp:183
namespace f4m_1429b6a50 {
struct GameSetting;
struct GameSettingCollection
{
    virtual void Destroy();
    virtual void Register(GameSetting* setting);
};

extern GameSetting TESTrackedEvents_sMiscStatMoneyShots;
extern GameSettingCollection* SettingT_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMoneyShots();
void atexit_f(void (*cleanup)());

void TESTrackedEvents_init_sMiscStatMoneyShots()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&TESTrackedEvents_sMiscStatMoneyShots);
    *context = previous;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMoneyShots);
}
}   // namespace f4m_1429b6a50

// @f4 0x1429b6aa0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMostCapsCarried''   testrackedstats.cpp:131
namespace f4m_1429b6ab0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMostCapsCarried[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMostCapsCarried();
int atexit_f(void (*callback)());

// src: string sMiscStatMostCapsCarried; registers the game setting and its exit handler.
int RegisterSMiscStatMostCapsCarried() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMostCapsCarried);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMostCapsCarried);
}
}   // namespace f4m_1429b6ab0

// @f4 0x1429b6b00
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMurders''   testrackedstats.cpp:203
namespace f4m_1429b6b10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMurders[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMurders();
int atexit_f(void (*callback)());

// src: string sMiscStatMurders; registers the game setting and its exit handler.
int RegisterSMiscStatMurders() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMurders);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMurders);
}
}   // namespace f4m_1429b6b10

// @f4 0x1429b6b60
// TESTrackedEvents::`dynamic initializer for 'sMiscStatMysteriousStrangerVisits''   testrackedstats.cpp:150
namespace f4m_1429b6b70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMysteriousStrangerVisits[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatMysteriousStrangerVisits();
int atexit_f(void (*callback)());

// src: string sMiscStatMysteriousStrangerVisits; registers the game setting and its exit handler.
int RegisterSMiscStatMysteriousStrangerVisits() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatMysteriousStrangerVisits);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatMysteriousStrangerVisits);
}
}   // namespace f4m_1429b6b70

// @f4 0x1429b6bc0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatObjectsBuilt''   testrackedstats.cpp:195
namespace f4m_1429b6bd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatObjectsBuilt[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatObjectsBuilt();
int atexit_f(void (*callback)());

// src: string sMiscStatObjectsBuilt; registers the game setting and its exit handler.
int RegisterSMiscStatObjectsBuilt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatObjectsBuilt);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatObjectsBuilt);
}
}   // namespace f4m_1429b6bd0

// @f4 0x1429b6c20
// TESTrackedEvents::`dynamic initializer for 'sMiscStatPantsExploded''   testrackedstats.cpp:143
namespace f4m_1429b6c30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPantsExploded[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatPantsExploded();
int atexit_f(void (*callback)());

// src: string sMiscStatPantsExploded; registers the game setting and its exit handler.
int RegisterSMiscStatPantsExploded() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatPantsExploded);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatPantsExploded);
}
}   // namespace f4m_1429b6c30

// @f4 0x1429b6c80
// TESTrackedEvents::`dynamic initializer for 'sMiscStatParalyzingPunches''   testrackedstats.cpp:148
namespace f4m_1429b6c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatParalyzingPunches[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatParalyzingPunches();
int atexit_f(void (*callback)());

// src: string sMiscStatParalyzingPunches; registers the game setting and its exit handler.
int RegisterSMiscStatParalyzingPunches() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatParalyzingPunches);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatParalyzingPunches);
}
}   // namespace f4m_1429b6c90

// @f4 0x1429b6ce0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatPeople''   testrackedstats.cpp:208
namespace f4m_1429b6cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPeople[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatPeople();
int atexit_f(void (*callback)());

// src: string sMiscStatPeople; registers the game setting and its exit handler.
int RegisterSMiscStatPeople() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatPeople);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatPeople);
}
}   // namespace f4m_1429b6cf0

// @f4 0x1429b6d40
// TESTrackedEvents::`dynamic initializer for 'sMiscStatPeopleKilled''   testrackedstats.cpp:170
namespace f4m_1429b6d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPeopleKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatPeopleKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatPeopleKilled; registers the game setting and its exit handler.
int RegisterSMiscStatPeopleKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatPeopleKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatPeopleKilled);
}
}   // namespace f4m_1429b6d50

// @f4 0x1429b6da0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatPlantsHarvested''   testrackedstats.cpp:190
namespace f4m_1429b6db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPlantsHarvested[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatPlantsHarvested();
int atexit_f(void (*callback)());

// src: string sMiscStatPlantsHarvested; registers the game setting and its exit handler.
int RegisterSMiscStatPlantsHarvested() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatPlantsHarvested);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatPlantsHarvested);
}
}   // namespace f4m_1429b6db0

// @f4 0x1429b6e00
// TESTrackedEvents::`dynamic initializer for 'sMiscStatPocketsPicked''   testrackedstats.cpp:199
namespace f4m_1429b6e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPocketsPicked[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatPocketsPicked();
int atexit_f(void (*callback)());

// src: string sMiscStatPocketsPicked; registers the game setting and its exit handler.
int RegisterSMiscStatPocketsPicked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatPocketsPicked);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatPocketsPicked);
}
}   // namespace f4m_1429b6e10

// @f4 0x1429b6e60
// TESTrackedEvents::`dynamic initializer for 'sMiscStatPower''   testrackedstats.cpp:210
namespace f4m_1429b6e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPower[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatPower();
int atexit_f(void (*callback)());

// src: string sMiscStatPower; registers the game setting and its exit handler.
int RegisterSMiscStatPower() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatPower);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatPower);
}
}   // namespace f4m_1429b6e70

// @f4 0x1429b6ec0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatQuestsCompleted''   testrackedstats.cpp:160
namespace f4m_1429b6ed0 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_pCollection;
extern Registration TESTrackedEvents_sMiscStatQuestsCompleted;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatQuestsCompleted();
void atexit_f(void (*cleanup)());

void TESTrackedEvents_init_sMiscStatQuestsCompleted()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&TESTrackedEvents_sMiscStatQuestsCompleted);
    etMemContextS = previousContext;
    atexit_f(TESTrackedEvents_destroy_sMiscStatQuestsCompleted);
}
}   // namespace f4m_1429b6ed0

// @f4 0x1429b6f20
// TESTrackedEvents::`dynamic initializer for 'sMiscStatRRQuestsCompleted''   testrackedstats.cpp:167
namespace f4m_1429b6f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRRQuestsCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatRRQuestsCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatRRQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatRRQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatRRQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatRRQuestsCompleted);
}
}   // namespace f4m_1429b6f30

// @f4 0x1429b6f80
// TESTrackedEvents::`dynamic initializer for 'sMiscStatRadAwayTaken''   testrackedstats.cpp:138
namespace f4m_1429b6f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRadAwayTaken[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatRadAwayTaken();
int atexit_f(void (*callback)());

// src: string sMiscStatRadAwayTaken; registers the game setting and its exit handler.
int RegisterSMiscStatRadAwayTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatRadAwayTaken);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatRadAwayTaken);
}
}   // namespace f4m_1429b6f90

// @f4 0x1429b6fe0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatRadXTaken''   testrackedstats.cpp:137
namespace f4m_1429b6ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRadXTaken[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatRadXTaken();
int atexit_f(void (*callback)());

// src: string sMiscStatRadXTaken; registers the game setting and its exit handler.
int RegisterSMiscStatRadXTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatRadXTaken);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatRadXTaken);
}
}   // namespace f4m_1429b6ff0

// @f4 0x1429b7040
// TESTrackedEvents::`dynamic initializer for 'sMiscStatRicochets''   testrackedstats.cpp:186
namespace f4m_1429b7050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRicochets[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatRicochets();
int atexit_f(void (*callback)());

// src: string sMiscStatRicochets; registers the game setting and its exit handler.
int RegisterSMiscStatRicochets() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatRicochets);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatRicochets);
}
}   // namespace f4m_1429b7050

// @f4 0x1429b70a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatRobotsDisabled''   testrackedstats.cpp:149
namespace f4m_1429b70b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRobotsDisabled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatRobotsDisabled();
int atexit_f(void (*callback)());

// src: string sMiscStatRobotsDisabled; registers the game setting and its exit handler.
int RegisterSMiscStatRobotsDisabled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatRobotsDisabled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatRobotsDisabled);
}
}   // namespace f4m_1429b70b0

// @f4 0x1429b7100
// TESTrackedEvents::`dynamic initializer for 'sMiscStatRobotsKilled''   testrackedstats.cpp:173
namespace f4m_1429b7110 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRobotsKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatRobotsKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatRobotsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatRobotsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatRobotsKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatRobotsKilled);
}
}   // namespace f4m_1429b7110

// @f4 0x1429b7160
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSandmanKills''   testrackedstats.cpp:147
namespace f4m_1429b7170 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSandmanKills[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSandmanKills();
int atexit_f(void (*callback)());

// src: string sMiscStatSandmanKills; registers the game setting and its exit handler.
int RegisterSMiscStatSandmanKills() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSandmanKills);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSandmanKills);
}
}   // namespace f4m_1429b7170

// @f4 0x1429b71c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSideQuestsCompleted''   testrackedstats.cpp:163
namespace f4m_1429b71d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSideQuestsCompleted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSideQuestsCompleted();
int atexit_f(void (*callback)());

// src: string sMiscStatSideQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatSideQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSideQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSideQuestsCompleted);
}
}   // namespace f4m_1429b71d0

// @f4 0x1429b7220
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSkillBooksRead''   testrackedstats.cpp:134
namespace f4m_1429b7230 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSkillBooksRead[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSkillBooksRead();
int atexit_f(void (*callback)());

// src: string sMiscStatSkillBooksRead; registers the game setting and its exit handler.
int RegisterSMiscStatSkillBooksRead() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSkillBooksRead);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSkillBooksRead);
}
}   // namespace f4m_1429b7230

// @f4 0x1429b7280
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSneakAttacks''   testrackedstats.cpp:178
namespace f4m_1429b7290 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSneakAttacks[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSneakAttacks();
int atexit_f(void (*callback)());

// src: string sMiscStatSneakAttacks; registers the game setting and its exit handler.
int RegisterSMiscStatSneakAttacks() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSneakAttacks);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSneakAttacks);
}
}   // namespace f4m_1429b7290

// @f4 0x1429b72e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSpeechSuccesses''   testrackedstats.cpp:145
namespace f4m_1429b72f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSpeechSuccesses[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSpeechSuccesses();
int atexit_f(void (*callback)());

// src: string sMiscStatSpeechSuccesses; registers the game setting and its exit handler.
int RegisterSMiscStatSpeechSuccesses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSpeechSuccesses);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSpeechSuccesses);
}
}   // namespace f4m_1429b72f0

// @f4 0x1429b7340
// TESTrackedEvents::`dynamic initializer for 'sMiscStatStimpaksTaken''   testrackedstats.cpp:136
namespace f4m_1429b7350 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatStimpaksTaken[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatStimpaksTaken();
int atexit_f(void (*callback)());

// src: string sMiscStatStimpaksTaken; registers the game setting and its exit handler.
int RegisterSMiscStatStimpaksTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatStimpaksTaken);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatStimpaksTaken);
}
}   // namespace f4m_1429b7350

// @f4 0x1429b73a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSupplyLinesCreated''   testrackedstats.cpp:196
namespace f4m_1429b73b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSupplyLinesCreated[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSupplyLinesCreated();
int atexit_f(void (*callback)());

// src: string sMiscStatSuppyLinesCreated; registers the game setting and its exit handler.
int RegisterSMiscStatSuppyLinesCreated() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSupplyLinesCreated);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSupplyLinesCreated);
}
}   // namespace f4m_1429b73b0

// @f4 0x1429b7400
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSurvivalLevelUps''   testrackedstats.cpp:157
namespace f4m_1429b7410 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSurvivalLevelUps[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSurvivalLevelUps();
int atexit_f(void (*callback)());

// src: string sMiscStatSurvivalLevelUps; registers the game setting and its exit handler.
int RegisterSMiscStatSurvivalLevelUps() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSurvivalLevelUps);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSurvivalLevelUps);
}
}   // namespace f4m_1429b7410

// @f4 0x1429b7460
// TESTrackedEvents::`dynamic initializer for 'sMiscStatSynthsKilled''   testrackedstats.cpp:174
namespace f4m_1429b7470 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSynthsKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatSynthsKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatSynthsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatSynthsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatSynthsKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatSynthsKilled);
}
}   // namespace f4m_1429b7470

// @f4 0x1429b74c0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatTimesAddicted''   testrackedstats.cpp:141
namespace f4m_1429b74d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatTimesAddicted[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatTimesAddicted();
int atexit_f(void (*callback)());

// src: string sMiscStatTimesAddicted; registers the game setting and its exit handler.
int RegisterSMiscStatTimesAddicted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatTimesAddicted);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatTimesAddicted);
}
}   // namespace f4m_1429b74d0

// @f4 0x1429b7520
// TESTrackedEvents::`dynamic initializer for 'sMiscStatTrespasses''   testrackedstats.cpp:204
namespace f4m_1429b7530 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatTrespasses[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatTrespasses();
int atexit_f(void (*callback)());

// src: string sMiscStatTrespasses; registers the game setting and its exit handler.
int RegisterSMiscStatTrespasses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatTrespasses);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatTrespasses);
}
}   // namespace f4m_1429b7530

// @f4 0x1429b7580
// TESTrackedEvents::`dynamic initializer for 'sMiscStatTurretsKilled''   testrackedstats.cpp:175
namespace f4m_1429b7590 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatTurretsKilled[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatTurretsKilled();
int atexit_f(void (*callback)());

// src: string sMiscStatTurretsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatTurretsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatTurretsKilled);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatTurretsKilled);
}
}   // namespace f4m_1429b7590

// @f4 0x1429b75e0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatWastelandWhispers''   testrackedstats.cpp:153
namespace f4m_1429b75f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWastelandWhispers[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatWastelandWhispers();
int atexit_f(void (*callback)());

// src: string sMiscStatWastelandWhispers; registers the game setting and its exit handler.
int RegisterSMiscStatWastelandWhispers() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatWastelandWhispers);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatWastelandWhispers);
}
}   // namespace f4m_1429b75f0

// @f4 0x1429b7640
// TESTrackedEvents::`dynamic initializer for 'sMiscStatWater''   testrackedstats.cpp:212
namespace f4m_1429b7650 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWater[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatWater();
int atexit_f(void (*callback)());

// src: string sMiscStatWater; registers the game setting and its exit handler.
int RegisterSMiscStatWater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatWater);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatWater);
}
}   // namespace f4m_1429b7650

// @f4 0x1429b76a0
// TESTrackedEvents::`dynamic initializer for 'sMiscStatWeaponsDisarmed''   testrackedstats.cpp:180
namespace f4m_1429b76b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWeaponsDisarmed[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatWeaponsDisarmed();
int atexit_f(void (*callback)());

// src: string sMiscStatWeaponsDisarmed; registers the game setting and its exit handler.
int RegisterSMiscStatWeaponsDisarmed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatWeaponsDisarmed);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatWeaponsDisarmed);
}
}   // namespace f4m_1429b76b0

// @f4 0x1429b7700
// TESTrackedEvents::`dynamic initializer for 'sMiscStatWeaponsImproved''   testrackedstats.cpp:188
namespace f4m_1429b7710 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWeaponsImproved[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatWeaponsImproved();
int atexit_f(void (*callback)());

// src: string sMiscStatWeaponsImproved; registers the game setting and its exit handler.
int RegisterSMiscStatWeaponsImproved() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatWeaponsImproved);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatWeaponsImproved);
}
}   // namespace f4m_1429b7710

// @f4 0x1429b7760
// TESTrackedEvents::`dynamic initializer for 'sMiscStatWorkshopsUnlocked''   testrackedstats.cpp:193
namespace f4m_1429b7770 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWorkshopsUnlocked[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sMiscStatWorkshopsUnlocked();
int atexit_f(void (*callback)());

// src: string sMiscStatWorkshopsUnlocked; registers the game setting and its exit handler.
int RegisterSMiscStatWorkshopsUnlocked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sMiscStatWorkshopsUnlocked);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sMiscStatWorkshopsUnlocked);
}
}   // namespace f4m_1429b7770

// @f4 0x1429b77c0
// TESTrackedEvents::`dynamic initializer for 'sPlayedFutureRetroHolotape''   testrackedstats.cpp:222
namespace f4m_1429b77d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESTrackedEvents_sPlayedFutureRetroHolotape[];
void SettingT_InitCollection();
void TESTrackedEvents_destroy_sPlayedFutureRetroHolotape();
int atexit_f(void (*callback)());

// src: string sPlayedFutureRetroHolotape; registers the game setting and its exit handler.
int RegisterSPlayedFutureRetroHolotape() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESTrackedEvents_sPlayedFutureRetroHolotape);
    etMemContextS = previousCategory;
    return atexit_f(TESTrackedEvents_destroy_sPlayedFutureRetroHolotape);
}
}   // namespace f4m_1429b77d0

// @f4 0x1429b7820
// TESTrackedEvents::`dynamic initializer for 'strAnimalsFriended''   testrackedstats.cpp:46
namespace f4m_1429b7830 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strAnimalsFriended;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strAnimalsFriended();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strAnimalsFriended()
{
    BSFixedString_ctor(&TESTrackedEvents_strAnimalsFriended, "Animals Friended");
    atexit_f(TESTrackedEvents_destroy_strAnimalsFriended);
}
}   // namespace f4m_1429b7830

// @f4 0x1429b7850
// TESTrackedEvents::`dynamic initializer for 'strAnimalsKilled''   testrackedstats.cpp:65
namespace f4m_1429b7860 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strAnimalsKilled();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strAnimalsKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strAnimalsKilled, "Animals Killed");
    atexit_f(TESTrackedEvents_destroy_strAnimalsKilled);
}
}   // namespace f4m_1429b7860

// @f4 0x1429b7880
// TESTrackedEvents::`dynamic initializer for 'strArmorImproved''   testrackedstats.cpp:85
namespace f4m_1429b7890 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strArmorImproved;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strArmorImproved();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strArmorImproved()
{
    BSFixedString_ctor(&TESTrackedEvents_strArmorImproved, "Armor Improved");
    atexit_f(TESTrackedEvents_destroy_strArmorImproved);
}
}   // namespace f4m_1429b7890

// @f4 0x1429b78b0
// TESTrackedEvents::`dynamic initializer for 'strAssaults''   testrackedstats.cpp:101
namespace f4m_1429b78c0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strAssaults;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strAssaults();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strAssaults()
{
    BSFixedString_ctor(&TESTrackedEvents_strAssaults, "Assaults");
    atexit_f(TESTrackedEvents_destroy_strAssaults);
}
}   // namespace f4m_1429b78c0

// @f4 0x1429b78e0
// TESTrackedEvents::`dynamic initializer for 'strBackstabs''   testrackedstats.cpp:74
namespace f4m_1429b78f0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBackstabs;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strBackstabs();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strBackstabs()
{
    BSFixedString_ctor(&TESTrackedEvents_strBackstabs, "Backstabs");
    atexit_f(TESTrackedEvents_destroy_strBackstabs);
}
}   // namespace f4m_1429b78f0

// @f4 0x1429b7910
// TESTrackedEvents::`dynamic initializer for 'strBoSQuestsCompleted''   testrackedstats.cpp:58
namespace f4m_1429b7920 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBoSQuestsCompleted;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strBoSQuestsCompleted();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strBoSQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strBoSQuestsCompleted, "Brotherhood of Steel Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strBoSQuestsCompleted);
}
}   // namespace f4m_1429b7920

// @f4 0x1429b7940
// TESTrackedEvents::`dynamic initializer for 'strBobbleheadsCollected''   testrackedstats.cpp:40
namespace f4m_1429b7950 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBobbleheadsCollected;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strBobbleheadsCollected();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strBobbleheadsCollected()
{
    BSFixedString_ctor(&TESTrackedEvents_strBobbleheadsCollected, "Bobbleheads Collected");
    atexit_f(TESTrackedEvents_destroy_strBobbleheadsCollected);
}
}   // namespace f4m_1429b7950

// @f4 0x1429b7970
// TESTrackedEvents::`dynamic initializer for 'strBrightIdeas''   testrackedstats.cpp:50
namespace f4m_1429b7980 {
// Mangled ctor ??0BSFixedString@@QEAA@PEBD@Z binds from this exact name/signature.
struct BSFixedString {
    BSFixedString(const char* s) throw();
};

extern BSFixedString TESTrackedEvents_strBrightIdeas;
extern char TESTrackedEvents_destroy_strBrightIdeas;
extern void atexit_f(void*);

void TESTrackedEvents_init_strBrightIdeas()
{
    new (&TESTrackedEvents_strBrightIdeas) BSFixedString("Bright Ideas");
    atexit_f(&TESTrackedEvents_destroy_strBrightIdeas);
}
}   // namespace f4m_1429b7980

// @f4 0x1429b79a0
// TESTrackedEvents::`dynamic initializer for 'strBuildings''   testrackedstats.cpp:110
namespace f4m_1429b79b0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBuildings;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strBuildings();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strBuildings()
{
    BSFixedString_ctor(&TESTrackedEvents_strBuildings, "Buildings");
    atexit_f(TESTrackedEvents_destroy_strBuildings);
}
}   // namespace f4m_1429b79b0

// @f4 0x1429b79d0
// TESTrackedEvents::`dynamic initializer for 'strCapsFound''   testrackedstats.cpp:24
namespace f4m_1429b79e0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCapsFound;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCapsFound();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCapsFound()
{
    BSFixedString_ctor(&TESTrackedEvents_strCapsFound, "Caps Found");
    atexit_f(TESTrackedEvents_destroy_strCapsFound);
}
}   // namespace f4m_1429b79e0

// @f4 0x1429b7a00
// TESTrackedEvents::`dynamic initializer for 'strChemsCrafted''   testrackedstats.cpp:87
namespace f4m_1429b7a10 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strChemsCrafted;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strChemsCrafted();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strChemsCrafted()
{
    BSFixedString_ctor(&TESTrackedEvents_strChemsCrafted, "Chems Crafted");
    atexit_f(TESTrackedEvents_destroy_strChemsCrafted);
}
}   // namespace f4m_1429b7a10

// @f4 0x1429b7a30
// TESTrackedEvents::`dynamic initializer for 'strChemsTaken''   testrackedstats.cpp:33
namespace f4m_1429b7a40 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strChemsTaken;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strChemsTaken();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strChemsTaken()
{
    BSFixedString_ctor(&TESTrackedEvents_strChemsTaken, "Chems Taken");
    atexit_f(TESTrackedEvents_destroy_strChemsTaken);
}
}   // namespace f4m_1429b7a40

// @f4 0x1429b7a60
// TESTrackedEvents::`dynamic initializer for 'strChestsLooted''   testrackedstats.cpp:27
namespace f4m_1429b7a70 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strChestsLooted;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strChestsLooted();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strChestsLooted()
{
    BSFixedString_ctor(&TESTrackedEvents_strChestsLooted, "Chests Looted");
    atexit_f(TESTrackedEvents_destroy_strChestsLooted);
}
}   // namespace f4m_1429b7a70

// @f4 0x1429b7a90
// TESTrackedEvents::`dynamic initializer for 'strCombat''   testrackedstats.cpp:226
namespace f4m_1429b7aa0 {
class BSFixedString;

extern BSFixedString strCombat_f;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCombat();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCombat()
{
    BSFixedStringCS_ctor(&strCombat_f, "$Combat");
    atexit_f(TESTrackedEvents_destroy_strCombat);
}
}   // namespace f4m_1429b7aa0

// @f4 0x1429b7ac0
// TESTrackedEvents::`dynamic initializer for 'strComputersHacked''   testrackedstats.cpp:99
namespace f4m_1429b7ad0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strComputersHacked;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strComputersHacked();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strComputersHacked()
{
    BSFixedString_ctor(&TESTrackedEvents_strComputersHacked, "Computers Hacked");
    atexit_f(TESTrackedEvents_destroy_strComputersHacked);
}
}   // namespace f4m_1429b7ad0

// @f4 0x1429b7af0
// TESTrackedEvents::`dynamic initializer for 'strCoresEjected''   testrackedstats.cpp:49
namespace f4m_1429b7b00 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCoresEjected;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCoresEjected();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCoresEjected()
{
    BSFixedString_ctor(&TESTrackedEvents_strCoresEjected, "Cores Ejected");
    atexit_f(TESTrackedEvents_destroy_strCoresEjected);
}
}   // namespace f4m_1429b7b00

// @f4 0x1429b7b20
// TESTrackedEvents::`dynamic initializer for 'strCorpsesEaten''   testrackedstats.cpp:38
namespace f4m_1429b7b30 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCorpsesEaten;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCorpsesEaten();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCorpsesEaten()
{
    BSFixedString_ctor(&TESTrackedEvents_strCorpsesEaten, "Corpses Eaten");
    atexit_f(TESTrackedEvents_destroy_strCorpsesEaten);
}
}   // namespace f4m_1429b7b30

// @f4 0x1429b7b50
// TESTrackedEvents::`dynamic initializer for 'strCraftingCS''   testrackedstats.cpp:227
namespace f4m_1429b7b60 {
class BSFixedString;

extern BSFixedString strCraftingCS_f;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCraftingCS();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCraftingCS()
{
    BSFixedStringCS_ctor(&strCraftingCS_f, "$Crafting");
    atexit_f(TESTrackedEvents_destroy_strCraftingCS);
}
}   // namespace f4m_1429b7b60

// @f4 0x1429b7b80
// TESTrackedEvents::`dynamic initializer for 'strCreaturesKilled''   testrackedstats.cpp:66
namespace f4m_1429b7b90 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCreaturesKilled;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCreaturesKilled();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCreaturesKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strCreaturesKilled, "Creatures Killed");
    atexit_f(TESTrackedEvents_destroy_strCreaturesKilled);
}
}   // namespace f4m_1429b7b90

// @f4 0x1429b7bb0
// TESTrackedEvents::`dynamic initializer for 'strCreaturesKilledDLC03''   testrackedstats.cpp:67
namespace f4m_1429b7bc0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCreaturesKilledDLC03;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCreaturesKilledDLC03();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCreaturesKilledDLC03()
{
    BSFixedString_ctor(&TESTrackedEvents_strCreaturesKilledDLC03, "Creatures Killed DLC03");
    atexit_f(TESTrackedEvents_destroy_strCreaturesKilledDLC03);
}
}   // namespace f4m_1429b7bc0

// @f4 0x1429b7be0
// TESTrackedEvents::`dynamic initializer for 'strCreaturesKilledNukaWorld''   testrackedstats.cpp:82
namespace f4m_1429b7bf0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCreaturesKilledNukaWorld;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCreaturesKilledNukaWorld();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCreaturesKilledNukaWorld()
{
    BSFixedString_ctor(&TESTrackedEvents_strCreaturesKilledNukaWorld, "Nuka World Creatures Killed");
    atexit_f(TESTrackedEvents_destroy_strCreaturesKilledNukaWorld);
}
}   // namespace f4m_1429b7bf0

// @f4 0x1429b7c10
// TESTrackedEvents::`dynamic initializer for 'strCrime''   testrackedstats.cpp:228
namespace f4m_1429b7c20 {
class BSFixedString;

extern BSFixedString strCrime_f;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCrime();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCrime()
{
    BSFixedStringCS_ctor(&strCrime_f, "$Crime");
    atexit_f(TESTrackedEvents_destroy_strCrime);
}
}   // namespace f4m_1429b7c20

// @f4 0x1429b7c40
// TESTrackedEvents::`dynamic initializer for 'strCriticalStrikes''   testrackedstats.cpp:72
namespace f4m_1429b7c50 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCriticalStrikes;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strCriticalStrikes();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strCriticalStrikes()
{
    BSFixedString_ctor(&TESTrackedEvents_strCriticalStrikes, "Critical Strikes");
    atexit_f(TESTrackedEvents_destroy_strCriticalStrikes);
}
}   // namespace f4m_1429b7c50

// @f4 0x1429b7c70
// TESTrackedEvents::`dynamic initializer for 'strDLC01QuestsCompleted''   testrackedstats.cpp:62
namespace f4m_1429b7c80 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDLC01QuestsCompleted;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strDLC01QuestsCompleted();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strDLC01QuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strDLC01QuestsCompleted, "DLC01 Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strDLC01QuestsCompleted);
}
}   // namespace f4m_1429b7c80

// @f4 0x1429b7ca0
// TESTrackedEvents::`dynamic initializer for 'strDaysPassed''   testrackedstats.cpp:21
namespace f4m_1429b7cb0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDaysPassed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strDaysPassed();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strDaysPassed()
{
    BSFixedString_ctor(&TESTrackedEvents_strDaysPassed, "Days Passed");
    atexit_f(TESTrackedEvents_destroy_strDaysPassed);
}
}   // namespace f4m_1429b7cb0

// @f4 0x1429b7cd0
// TESTrackedEvents::`dynamic initializer for 'strDaysSurvived''   testrackedstats.cpp:52
namespace f4m_1429b7ce0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDaysSurvived;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strDaysSurvived();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strDaysSurvived()
{
    BSFixedString_ctor(&TESTrackedEvents_strDaysSurvived, "Days Survived");
    atexit_f(TESTrackedEvents_destroy_strDaysSurvived);
}
}   // namespace f4m_1429b7ce0

// @f4 0x1429b7d00
// TESTrackedEvents::`dynamic initializer for 'strDungeonsCleared''   testrackedstats.cpp:20
namespace f4m_1429b7d10 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDungeonsCleared;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strDungeonsCleared();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strDungeonsCleared()
{
    BSFixedString_ctor(&TESTrackedEvents_strDungeonsCleared, "Dungeons Cleared");
    atexit_f(TESTrackedEvents_destroy_strDungeonsCleared);
}
}   // namespace f4m_1429b7d10

// @f4 0x1429b7d30
// TESTrackedEvents::`dynamic initializer for 'strFatmanDeaths''   testrackedstats.cpp:105
namespace f4m_1429b7d40 {
// src: symbol map — BSFixedString::BSFixedString(char const *) at 0x141b41d40.
extern "C" void BSFixedString_ctor(void* self, const char* text);

// src: symbol map — atexit registration wrapper at 0x142936bcc.
extern "C" bool atexit_f(const void* callback);

// src: data addresses named by the claim's placeholders.
extern char TESTrackedEvents_strFatmanDeaths[];
extern char TESTrackedEvents_destroy_strFatmanDeaths[];

// src: reasoned name — dynamic initializer for the "Fatman Deaths" fixed string;
// it constructs the global name and hands its destructor to the atexit wrapper.
void InitFatmanDeathsName()
{
    BSFixedString_ctor(TESTrackedEvents_strFatmanDeaths, "Fatman Deaths");
    atexit_f(TESTrackedEvents_destroy_strFatmanDeaths);
}
}   // namespace f4m_1429b7d40

// @f4 0x1429b7d60
// TESTrackedEvents::`dynamic initializer for 'strFitsOfRage''   testrackedstats.cpp:77
namespace f4m_1429b7d70 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFitsOfRage;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strFitsOfRage();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strFitsOfRage()
{
    BSFixedString_ctor(&TESTrackedEvents_strFitsOfRage, "Fits of Rage");
    atexit_f(TESTrackedEvents_destroy_strFitsOfRage);
}
}   // namespace f4m_1429b7d70

// @f4 0x1429b7d90
// TESTrackedEvents::`dynamic initializer for 'strFood''   testrackedstats.cpp:112
namespace f4m_1429b7da0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFood;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strFood();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strFood()
{
    BSFixedString_ctor(&TESTrackedEvents_strFood, "Food");
    atexit_f(TESTrackedEvents_destroy_strFood);
}
}   // namespace f4m_1429b7da0

// @f4 0x1429b7dc0
// TESTrackedEvents::`dynamic initializer for 'strFoodCooked''   testrackedstats.cpp:88
namespace f4m_1429b7dd0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFoodCooked;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strFoodCooked();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strFoodCooked()
{
    BSFixedString_ctor(&TESTrackedEvents_strFoodCooked, "Food Cooked");
    atexit_f(TESTrackedEvents_destroy_strFoodCooked);
}
}   // namespace f4m_1429b7dd0

// @f4 0x1429b7df0
// TESTrackedEvents::`dynamic initializer for 'strFoodEaten''   testrackedstats.cpp:29
namespace f4m_1429b7e00 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFoodEaten;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strFoodEaten();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strFoodEaten()
{
    BSFixedString_ctor(&TESTrackedEvents_strFoodEaten, "Food Eaten");
    atexit_f(TESTrackedEvents_destroy_strFoodEaten);
}
}   // namespace f4m_1429b7e00

// @f4 0x1429b7e20
// TESTrackedEvents::`dynamic initializer for 'strFourLeafClovers''   testrackedstats.cpp:80
namespace f4m_1429b7e30 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFourLeafClovers;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strFourLeafClovers();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strFourLeafClovers()
{
    BSFixedString_ctor(&TESTrackedEvents_strFourLeafClovers, "Four Leaf Clovers");
    atexit_f(TESTrackedEvents_destroy_strFourLeafClovers);
}
}   // namespace f4m_1429b7e30

// @f4 0x1429b7e50
// TESTrackedEvents::`dynamic initializer for 'strFusionCoresConsumed''   testrackedstats.cpp:34
namespace f4m_1429b7e60 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFusionCoresConsumed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strFusionCoresConsumed();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strFusionCoresConsumed()
{
    BSFixedString_ctor(&TESTrackedEvents_strFusionCoresConsumed, "Fusion Cores Consumed");
    atexit_f(TESTrackedEvents_destroy_strFusionCoresConsumed);
}
}   // namespace f4m_1429b7e60

// @f4 0x1429b7e80
// TESTrackedEvents::`dynamic initializer for 'strGameDifficulty''   testrackedstats.cpp:106
namespace f4m_1429b7e90 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strGameDifficulty;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strGameDifficulty();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strGameDifficulty()
{
    BSFixedString_ctor(&TESTrackedEvents_strGameDifficulty, "Game Difficulty");
    atexit_f(TESTrackedEvents_destroy_strGameDifficulty);
}
}   // namespace f4m_1429b7e90

// @f4 0x1429b7eb0
// TESTrackedEvents::`dynamic initializer for 'strGeneral''   testrackedstats.cpp:224
namespace f4m_1429b7ec0 {
class BSFixedString;

extern BSFixedString strGeneral_f;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strGeneral();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strGeneral()
{
    BSFixedStringCS_ctor(&strGeneral_f, "$General");
    atexit_f(TESTrackedEvents_destroy_strGeneral);
}
}   // namespace f4m_1429b7ec0

// @f4 0x1429b7ee0
// TESTrackedEvents::`dynamic initializer for 'strGrandSlams''   testrackedstats.cpp:76
namespace f4m_1429b7ef0 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strGrandSlams;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strGrandSlams();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strGrandSlams()
{
    BSFixedString_ctor(&TESTrackedEvents_strGrandSlams, "Grand Slams");
    atexit_f(TESTrackedEvents_destroy_strGrandSlams);
}
}   // namespace f4m_1429b7ef0

// @f4 0x1429b7f10
// TESTrackedEvents::`dynamic initializer for 'strGrimReaperSprints''   testrackedstats.cpp:79
namespace f4m_1429b7f20 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strGrimReaperSprints;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strGrimReaperSprints();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strGrimReaperSprints()
{
    BSFixedString_ctor(&TESTrackedEvents_strGrimReaperSprints, "Grim Reaper Sprints");
    atexit_f(TESTrackedEvents_destroy_strGrimReaperSprints);
}
}   // namespace f4m_1429b7f20

// @f4 0x1429b7f40
// TESTrackedEvents::`dynamic initializer for 'strHappiness''   testrackedstats.cpp:114
namespace f4m_1429b7f50 {
extern unsigned char TESTrackedEvents_strHappiness[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void TESTrackedEvents_destroy_strHappiness();

void TESTrackedEvents_init_strHappiness()
{
    BSFixedString_ctor(TESTrackedEvents_strHappiness, "Happiness");
    atexit_f(TESTrackedEvents_destroy_strHappiness);
}
}   // namespace f4m_1429b7f50

// @f4 0x1429b7f70
// TESTrackedEvents::`dynamic initializer for 'strHoursSlept''   testrackedstats.cpp:22
namespace f4m_1429b7f80 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strHoursSlept;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void TESTrackedEvents_destroy_strHoursSlept();
extern int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strHoursSlept()
{
    BSFixedString_ctor(&TESTrackedEvents_strHoursSlept, "Hours Slept");
    atexit_f(TESTrackedEvents_destroy_strHoursSlept);
}
}   // namespace f4m_1429b7f80

// @f4 0x1429b7fa0
// TESTrackedEvents::`dynamic initializer for 'strHoursWaiting''   testrackedstats.cpp:23
namespace f4m_1429b7fb0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strHoursWaiting;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strHoursWaiting();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strHoursWaiting()
{
    BSFixedString_ctor(&TESTrackedEvents_strHoursWaiting, "Hours Waiting");
    atexit_f(TESTrackedEvents_destroy_strHoursWaiting);
}
}   // namespace f4m_1429b7fb0

// @f4 0x1429b7fd0
// TESTrackedEvents::`dynamic initializer for 'strInstQuestsCompleted''   testrackedstats.cpp:59
namespace f4m_1429b7fe0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strInstQuestsCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strInstQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strInstQuestsCompleted, "Institute Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strInstQuestsCompleted);
}
}   // namespace f4m_1429b7fe0

// @f4 0x1429b8000
// TESTrackedEvents::`dynamic initializer for 'strIntimidations''   testrackedstats.cpp:48
namespace f4m_1429b8010 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strIntimidations;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strIntimidations();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strIntimidations()
{
    BSFixedString_ctor(&TESTrackedEvents_strIntimidations, "Intimidations");
    atexit_f(TESTrackedEvents_destroy_strIntimidations);
}
}   // namespace f4m_1429b8010

// @f4 0x1429b8030
// TESTrackedEvents::`dynamic initializer for 'strInvestmentsMade''   testrackedstats.cpp:45
namespace f4m_1429b8040 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInvestmentsMade;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strInvestmentsMade();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strInvestmentsMade()
{
    BSFixedString_ctor(&TESTrackedEvents_strInvestmentsMade, "Investments Made");
    atexit_f(TESTrackedEvents_destroy_strInvestmentsMade);
}
}   // namespace f4m_1429b8040

// @f4 0x1429b8060
// TESTrackedEvents::`dynamic initializer for 'strItemsCraftedDLC03''   testrackedstats.cpp:94
namespace f4m_1429b8070 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsCraftedDLC03;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strItemsCraftedDLC03();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strItemsCraftedDLC03()
{
    BSFixedString_ctor(&TESTrackedEvents_strItemsCraftedDLC03, "Items Crafted DLC03");
    atexit_f(TESTrackedEvents_destroy_strItemsCraftedDLC03);
}
}   // namespace f4m_1429b8070

// @f4 0x1429b8090
// TESTrackedEvents::`dynamic initializer for 'strItemsScrapped''   testrackedstats.cpp:90
namespace f4m_1429b80a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsScrapped;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strItemsScrapped();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strItemsScrapped()
{
    BSFixedString_ctor(&TESTrackedEvents_strItemsScrapped, "Items Scrapped");
    atexit_f(TESTrackedEvents_destroy_strItemsScrapped);
}
}   // namespace f4m_1429b80a0

// @f4 0x1429b80c0
// TESTrackedEvents::`dynamic initializer for 'strItemsStolen''   testrackedstats.cpp:100
namespace f4m_1429b80d0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsStolen;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strItemsStolen();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strItemsStolen()
{
    BSFixedString_ctor(&TESTrackedEvents_strItemsStolen, "Items Stolen");
    atexit_f(TESTrackedEvents_destroy_strItemsStolen);
}
}   // namespace f4m_1429b80d0

// @f4 0x1429b80f0
// TESTrackedEvents::`dynamic initializer for 'strJunkCollected''   testrackedstats.cpp:26
namespace f4m_1429b8100 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strJunkCollected;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strJunkCollected();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strJunkCollected()
{
    BSFixedString_ctor(&TESTrackedEvents_strJunkCollected, "Junk Collected");
    atexit_f(TESTrackedEvents_destroy_strJunkCollected);
}
}   // namespace f4m_1429b8100

// @f4 0x1429b8120
// TESTrackedEvents::`dynamic initializer for 'strLegendaryEnemiesKilled''   testrackedstats.cpp:71
namespace f4m_1429b8130 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLegendaryEnemiesKilled;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strLegendaryEnemiesKilled();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strLegendaryEnemiesKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strLegendaryEnemiesKilled, "Legendary Enemies Killed");
    atexit_f(TESTrackedEvents_destroy_strLegendaryEnemiesKilled);
}
}   // namespace f4m_1429b8130

// @f4 0x1429b8150
// TESTrackedEvents::`dynamic initializer for 'strLocationsDiscovered''   testrackedstats.cpp:18
namespace f4m_1429b8160 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscovered;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strLocationsDiscovered();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strLocationsDiscovered()
{
    BSFixedString_ctor(&TESTrackedEvents_strLocationsDiscovered, "Locations Discovered");
    atexit_f(TESTrackedEvents_destroy_strLocationsDiscovered);
}
}   // namespace f4m_1429b8160

// @f4 0x1429b8180
// TESTrackedEvents::`dynamic initializer for 'strLocationsDiscoveredDLC03''   testrackedstats.cpp:19
namespace f4m_1429b8190 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscoveredDLC03;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strLocationsDiscoveredDLC03();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strLocationsDiscoveredDLC03()
{
    BSFixedString_ctor(&TESTrackedEvents_strLocationsDiscoveredDLC03, "DLC03 Locations Discovered");
    atexit_f(TESTrackedEvents_destroy_strLocationsDiscoveredDLC03);
}
}   // namespace f4m_1429b8190

// @f4 0x1429b81b0
// TESTrackedEvents::`dynamic initializer for 'strLocksPicked''   testrackedstats.cpp:97
namespace f4m_1429b81c0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocksPicked;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strLocksPicked();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strLocksPicked()
{
    BSFixedString_ctor(&TESTrackedEvents_strLocksPicked, "Locks Picked");
    atexit_f(TESTrackedEvents_destroy_strLocksPicked);
}
}   // namespace f4m_1429b81c0

// @f4 0x1429b81e0
// TESTrackedEvents::`dynamic initializer for 'strLog''   testrackedstats.cpp:230
namespace f4m_1429b81f0 {
extern unsigned char strLog_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void TESTrackedEvents_destroy_strLog();

void TESTrackedEvents_init_strLog()
{
    BSFixedStringCS_ctor(strLog_f, "$Log");
    atexit_f(TESTrackedEvents_destroy_strLog);
}
}   // namespace f4m_1429b81f0

// @f4 0x1429b8210
// TESTrackedEvents::`dynamic initializer for 'strMMQuestsCompleted''   testrackedstats.cpp:60
namespace f4m_1429b8220 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMMQuestsCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMMQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strMMQuestsCompleted, "Minutemen Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strMMQuestsCompleted);
}
}   // namespace f4m_1429b8220

// @f4 0x1429b8240
// TESTrackedEvents::`dynamic initializer for 'strMainQuestsCompleted''   testrackedstats.cpp:56
namespace f4m_1429b8250 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMainQuestsCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMainQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strMainQuestsCompleted, "Main Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strMainQuestsCompleted);
}
}   // namespace f4m_1429b8250

// @f4 0x1429b8270
// TESTrackedEvents::`dynamic initializer for 'strMinesDisarmed''   testrackedstats.cpp:36
namespace f4m_1429b8280 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinesDisarmed;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMinesDisarmed();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMinesDisarmed()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinesDisarmed, "Mines Disarmed");
    atexit_f(TESTrackedEvents_destroy_strMinesDisarmed);
}
}   // namespace f4m_1429b8280

// @f4 0x1429b82a0
// TESTrackedEvents::`dynamic initializer for 'strMinigameAtomicCommand''   testrackedstats.cpp:117
namespace f4m_1429b82b0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameAtomicCommand;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMinigameAtomicCommand();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMinigameAtomicCommand()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigameAtomicCommand, "HSAtomicCommand");
    atexit_f(TESTrackedEvents_destroy_strMinigameAtomicCommand);
}
}   // namespace f4m_1429b82b0

// @f4 0x1429b82d0
// TESTrackedEvents::`dynamic initializer for 'strMinigameAutomatron''   testrackedstats.cpp:122
namespace f4m_1429b82e0 {
struct FixedString;
extern FixedString TESTrackedEvents_strMinigameAutomatron;

void BSFixedString_ctor(FixedString* destination, const char* text);
void TESTrackedEvents_destroy_strMinigameAutomatron();
int atexit_f(void (*cleanup)());

int TESTrackedEvents_init_strMinigameAutomatron()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigameAutomatron, "HSAutomatron");
    return atexit_f(TESTrackedEvents_destroy_strMinigameAutomatron);
}
}   // namespace f4m_1429b82e0

// @f4 0x1429b8300
// TESTrackedEvents::`dynamic initializer for 'strMinigameGrognak''   testrackedstats.cpp:121
namespace f4m_1429b8310 {
extern void* TESTrackedEvents_strMinigameGrognak;                         // the cached "HSGrognak" string
void BSFixedString_ctor(void** str, const char* text);   // constructs the cached string
void TESTrackedEvents_destroy_strMinigameGrognak();                               // releases it at exit
int atexit_f(void (*func)());

// src: STRING "HSGrognak" (dynamic initializer of the cached string)
int InitHSGrognakString()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigameGrognak, "HSGrognak");
    return atexit_f(TESTrackedEvents_destroy_strMinigameGrognak);
}
}   // namespace f4m_1429b8310

// @f4 0x1429b8330
// TESTrackedEvents::`dynamic initializer for 'strMinigameJangles''   testrackedstats.cpp:120
namespace f4m_1429b8340 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameJangles;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMinigameJangles();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMinigameJangles()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigameJangles, "HSJangles");
    atexit_f(TESTrackedEvents_destroy_strMinigameJangles);
}
}   // namespace f4m_1429b8340

// @f4 0x1429b8360
// TESTrackedEvents::`dynamic initializer for 'strMinigamePipfall''   testrackedstats.cpp:119
namespace f4m_1429b8370 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigamePipfall;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMinigamePipfall();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMinigamePipfall()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigamePipfall, "HSPipfall");
    atexit_f(TESTrackedEvents_destroy_strMinigamePipfall);
}
}   // namespace f4m_1429b8370

// @f4 0x1429b8390
// TESTrackedEvents::`dynamic initializer for 'strMinigameRedMenace''   testrackedstats.cpp:116
namespace f4m_1429b83a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameRedMenace;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMinigameRedMenace();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMinigameRedMenace()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigameRedMenace, "HSRedMenace");
    atexit_f(TESTrackedEvents_destroy_strMinigameRedMenace);
}
}   // namespace f4m_1429b83a0

// @f4 0x1429b83c0
// TESTrackedEvents::`dynamic initializer for 'strMinigameZetaInvaders''   testrackedstats.cpp:118
namespace f4m_1429b83d0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameZetaInvaders;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMinigameZetaInvaders();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMinigameZetaInvaders()
{
    BSFixedString_ctor(&TESTrackedEvents_strMinigameZetaInvaders, "HSZetaInvaders");
    atexit_f(TESTrackedEvents_destroy_strMinigameZetaInvaders);
}
}   // namespace f4m_1429b83d0

// @f4 0x1429b83f0
// TESTrackedEvents::`dynamic initializer for 'strMiscObjectivesCompleted''   testrackedstats.cpp:55
namespace f4m_1429b8400 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMiscObjectivesCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMiscObjectivesCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMiscObjectivesCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strMiscObjectivesCompleted, "Misc Objectives Completed");
    atexit_f(TESTrackedEvents_destroy_strMiscObjectivesCompleted);
}
}   // namespace f4m_1429b8400

// @f4 0x1429b8420
// TESTrackedEvents::`dynamic initializer for 'strMoneyShots''   testrackedstats.cpp:78
namespace f4m_1429b8430 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMoneyShots;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMoneyShots();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMoneyShots()
{
    BSFixedString_ctor(&TESTrackedEvents_strMoneyShots, "Money Shots");
    atexit_f(TESTrackedEvents_destroy_strMoneyShots);
}
}   // namespace f4m_1429b8430

// @f4 0x1429b8450
// TESTrackedEvents::`dynamic initializer for 'strMostCapsCarried''   testrackedstats.cpp:25
namespace f4m_1429b8460 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMostCapsCarried;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMostCapsCarried();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMostCapsCarried()
{
    BSFixedString_ctor(&TESTrackedEvents_strMostCapsCarried, "Most Caps Carried");
    atexit_f(TESTrackedEvents_destroy_strMostCapsCarried);
}
}   // namespace f4m_1429b8460

// @f4 0x1429b8480
// TESTrackedEvents::`dynamic initializer for 'strMurders''   testrackedstats.cpp:102
namespace f4m_1429b8490 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMurders;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMurders();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMurders()
{
    BSFixedString_ctor(&TESTrackedEvents_strMurders, "Murders");
    atexit_f(TESTrackedEvents_destroy_strMurders);
}
}   // namespace f4m_1429b8490

// @f4 0x1429b84b0
// TESTrackedEvents::`dynamic initializer for 'strMysteriousStrangerVisits''   testrackedstats.cpp:44
namespace f4m_1429b84c0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMysteriousStrangerVisits;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strMysteriousStrangerVisits();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strMysteriousStrangerVisits()
{
    BSFixedString_ctor(&TESTrackedEvents_strMysteriousStrangerVisits, "Mysterious Stranger Visits");
    atexit_f(TESTrackedEvents_destroy_strMysteriousStrangerVisits);
}
}   // namespace f4m_1429b84c0

// @f4 0x1429b84e0
// TESTrackedEvents::`dynamic initializer for 'strNukaColaFlavorsCreated''   testrackedstats.cpp:95
namespace f4m_1429b84f0 {
extern const char* TESTrackedEvents_strNukaColaFlavorsCreated;

void BSFixedString_ctor(const char** storage, const char* text);
void TESTrackedEvents_destroy_strNukaColaFlavorsCreated();
int atexit_f(void (*cleanup)());

int TESTrackedEvents_init_strNukaColaFlavorsCreated()
{
    BSFixedString_ctor(&TESTrackedEvents_strNukaColaFlavorsCreated, "Nuka Cola Flavors Created");
    return atexit_f(TESTrackedEvents_destroy_strNukaColaFlavorsCreated);
}
}   // namespace f4m_1429b84f0

// @f4 0x1429b8510
// TESTrackedEvents::`dynamic initializer for 'strObjectsBuilt''   testrackedstats.cpp:91
namespace f4m_1429b8520 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strObjectsBuilt;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strObjectsBuilt();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strObjectsBuilt()
{
    BSFixedString_ctor(&TESTrackedEvents_strObjectsBuilt, "Objects Built");
    atexit_f(TESTrackedEvents_destroy_strObjectsBuilt);
}
}   // namespace f4m_1429b8520

// @f4 0x1429b8540
// TESTrackedEvents::`dynamic initializer for 'strPantsExploded''   testrackedstats.cpp:37
namespace f4m_1429b8550 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPantsExploded;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPantsExploded();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPantsExploded()
{
    BSFixedString_ctor(&TESTrackedEvents_strPantsExploded, "Pants Exploded");
    atexit_f(TESTrackedEvents_destroy_strPantsExploded);
}
}   // namespace f4m_1429b8550

// @f4 0x1429b8570
// TESTrackedEvents::`dynamic initializer for 'strParalyzingPunches''   testrackedstats.cpp:42
namespace f4m_1429b8580 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strParalyzingPunches;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strParalyzingPunches();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strParalyzingPunches()
{
    BSFixedString_ctor(&TESTrackedEvents_strParalyzingPunches, "Paralyzing Punches");
    atexit_f(TESTrackedEvents_destroy_strParalyzingPunches);
}
}   // namespace f4m_1429b8580

// @f4 0x1429b85a0
// TESTrackedEvents::`dynamic initializer for 'strPeople''   testrackedstats.cpp:109
namespace f4m_1429b85b0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeople;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPeople();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPeople()
{
    BSFixedString_ctor(&TESTrackedEvents_strPeople, "People");
    atexit_f(TESTrackedEvents_destroy_strPeople);
}
}   // namespace f4m_1429b85b0

// @f4 0x1429b85d0
// TESTrackedEvents::`dynamic initializer for 'strPeopleKilled''   testrackedstats.cpp:64
namespace f4m_1429b85e0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeopleKilled;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPeopleKilled();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPeopleKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strPeopleKilled, "People Killed");
    atexit_f(TESTrackedEvents_destroy_strPeopleKilled);
}
}   // namespace f4m_1429b85e0

// @f4 0x1429b8600
// TESTrackedEvents::`dynamic initializer for 'strPlantsHarvested''   testrackedstats.cpp:86
namespace f4m_1429b8610 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlantsHarvested;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPlantsHarvested();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPlantsHarvested()
{
    BSFixedString_ctor(&TESTrackedEvents_strPlantsHarvested, "Plants Harvested");
    atexit_f(TESTrackedEvents_destroy_strPlantsHarvested);
}
}   // namespace f4m_1429b8610

// @f4 0x1429b8630
// TESTrackedEvents::`dynamic initializer for 'strPlayedFutureRetroHolotape''   testrackedstats.cpp:123
namespace f4m_1429b8640 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPlayedFutureRetroHolotape();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPlayedFutureRetroHolotape()
{
    BSFixedString_ctor(&TESTrackedEvents_strPlayedFutureRetroHolotape, "PlayedFutureRetroHolotape");
    atexit_f(TESTrackedEvents_destroy_strPlayedFutureRetroHolotape);
}
}   // namespace f4m_1429b8640

// @f4 0x1429b8660
// TESTrackedEvents::`dynamic initializer for 'strPocketsPicked''   testrackedstats.cpp:98
namespace f4m_1429b8670 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPocketsPicked;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPocketsPicked();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPocketsPicked()
{
    BSFixedString_ctor(&TESTrackedEvents_strPocketsPicked, "Pockets Picked");
    atexit_f(TESTrackedEvents_destroy_strPocketsPicked);
}
}   // namespace f4m_1429b8670

// @f4 0x1429b8690
// TESTrackedEvents::`dynamic initializer for 'strPower''   testrackedstats.cpp:111
namespace f4m_1429b86a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPower;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strPower();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strPower()
{
    BSFixedString_ctor(&TESTrackedEvents_strPower, "Power");
    atexit_f(TESTrackedEvents_destroy_strPower);
}
}   // namespace f4m_1429b86a0

// @f4 0x1429b86c0
// TESTrackedEvents::`dynamic initializer for 'strQuest''   testrackedstats.cpp:225
namespace f4m_1429b86d0 {
extern unsigned char strQuest_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void TESTrackedEvents_destroy_strQuest();

void TESTrackedEvents_init_strQuest()
{
    BSFixedStringCS_ctor(strQuest_f, "$Quest");
    atexit_f(TESTrackedEvents_destroy_strQuest);
}
}   // namespace f4m_1429b86d0

// @f4 0x1429b86f0
// TESTrackedEvents::`dynamic initializer for 'strQuestsCompleted''   testrackedstats.cpp:54
namespace f4m_1429b8700 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strQuestsCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strQuestsCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strQuestsCompleted, "Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strQuestsCompleted);
}
}   // namespace f4m_1429b8700

// @f4 0x1429b8720
// TESTrackedEvents::`dynamic initializer for 'strRRQuestsCompleted''   testrackedstats.cpp:61
namespace f4m_1429b8730 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRRQuestsCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRRQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strRRQuestsCompleted, "Railroad Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strRRQuestsCompleted);
}
}   // namespace f4m_1429b8730

// @f4 0x1429b8750
// TESTrackedEvents::`dynamic initializer for 'strRadAwayTaken''   testrackedstats.cpp:32
namespace f4m_1429b8760 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRadAwayTaken();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRadAwayTaken()
{
    BSFixedString_ctor(&TESTrackedEvents_strRadAwayTaken, "RadAway Taken");
    atexit_f(TESTrackedEvents_destroy_strRadAwayTaken);
}
}   // namespace f4m_1429b8760

// @f4 0x1429b8780
// TESTrackedEvents::`dynamic initializer for 'strRadXTaken''   testrackedstats.cpp:31
namespace f4m_1429b8790 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadXTaken;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRadXTaken();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRadXTaken()
{
    BSFixedString_ctor(&TESTrackedEvents_strRadXTaken, "Rad-X Taken");
    atexit_f(TESTrackedEvents_destroy_strRadXTaken);
}
}   // namespace f4m_1429b8790

// @f4 0x1429b87b0
// TESTrackedEvents::`dynamic initializer for 'strRicochets''   testrackedstats.cpp:81
namespace f4m_1429b87c0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRicochets;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRicochets();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRicochets()
{
    BSFixedString_ctor(&TESTrackedEvents_strRicochets, "Ricochets");
    atexit_f(TESTrackedEvents_destroy_strRicochets);
}
}   // namespace f4m_1429b87c0

// @f4 0x1429b87e0
// TESTrackedEvents::`dynamic initializer for 'strRobotsDisabled''   testrackedstats.cpp:43
namespace f4m_1429b87f0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsDisabled;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRobotsDisabled();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRobotsDisabled()
{
    BSFixedString_ctor(&TESTrackedEvents_strRobotsDisabled, "Robots Disabled");
    atexit_f(TESTrackedEvents_destroy_strRobotsDisabled);
}
}   // namespace f4m_1429b87f0

// @f4 0x1429b8810
// TESTrackedEvents::`dynamic initializer for 'strRobotsImproved''   testrackedstats.cpp:93
namespace f4m_1429b8820 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsImproved;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRobotsImproved();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRobotsImproved()
{
    BSFixedString_ctor(&TESTrackedEvents_strRobotsImproved, "Robots Improved");
    atexit_f(TESTrackedEvents_destroy_strRobotsImproved);
}
}   // namespace f4m_1429b8820

// @f4 0x1429b8840
// TESTrackedEvents::`dynamic initializer for 'strRobotsKilled''   testrackedstats.cpp:68
namespace f4m_1429b8850 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsKilled;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strRobotsKilled();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strRobotsKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strRobotsKilled, "Robots Killed");
    atexit_f(TESTrackedEvents_destroy_strRobotsKilled);
}
}   // namespace f4m_1429b8850

// @f4 0x1429b8870
// TESTrackedEvents::`dynamic initializer for 'strSanctuary''   testrackedstats.cpp:229
namespace f4m_1429b8880 {
extern unsigned char strSanctuary_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void TESTrackedEvents_destroy_strSanctuary();

void TESTrackedEvents_init_strSanctuary()
{
    BSFixedStringCS_ctor(strSanctuary_f, "$Sanctuary");
    atexit_f(TESTrackedEvents_destroy_strSanctuary);
}
}   // namespace f4m_1429b8880

// @f4 0x1429b88a0
// TESTrackedEvents::`dynamic initializer for 'strSandmanKills''   testrackedstats.cpp:41
namespace f4m_1429b88b0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSandmanKills;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSandmanKills();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSandmanKills()
{
    BSFixedString_ctor(&TESTrackedEvents_strSandmanKills, "Sandman Kills");
    atexit_f(TESTrackedEvents_destroy_strSandmanKills);
}
}   // namespace f4m_1429b88b0

// @f4 0x1429b88d0
// TESTrackedEvents::`dynamic initializer for 'strSideQuestsCompleted''   testrackedstats.cpp:57
namespace f4m_1429b88e0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSideQuestsCompleted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSideQuestsCompleted()
{
    BSFixedString_ctor(&TESTrackedEvents_strSideQuestsCompleted, "Side Quests Completed");
    atexit_f(TESTrackedEvents_destroy_strSideQuestsCompleted);
}
}   // namespace f4m_1429b88e0

// @f4 0x1429b8900
// TESTrackedEvents::`dynamic initializer for 'strSkillBooksRead''   testrackedstats.cpp:28
namespace f4m_1429b8910 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSkillBooksRead;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSkillBooksRead();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSkillBooksRead()
{
    BSFixedString_ctor(&TESTrackedEvents_strSkillBooksRead, "Skill Books Read");
    atexit_f(TESTrackedEvents_destroy_strSkillBooksRead);
}
}   // namespace f4m_1429b8910

// @f4 0x1429b8930
// TESTrackedEvents::`dynamic initializer for 'strSneakAttacks''   testrackedstats.cpp:73
namespace f4m_1429b8940 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSneakAttacks;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSneakAttacks();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSneakAttacks()
{
    BSFixedString_ctor(&TESTrackedEvents_strSneakAttacks, "Sneak Attacks");
    atexit_f(TESTrackedEvents_destroy_strSneakAttacks);
}
}   // namespace f4m_1429b8940

// @f4 0x1429b8960
// TESTrackedEvents::`dynamic initializer for 'strSpeechSuccesses''   testrackedstats.cpp:39
namespace f4m_1429b8970 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSpeechSuccesses;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSpeechSuccesses();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSpeechSuccesses()
{
    BSFixedString_ctor(&TESTrackedEvents_strSpeechSuccesses, "Speech Successes");
    atexit_f(TESTrackedEvents_destroy_strSpeechSuccesses);
}
}   // namespace f4m_1429b8970

// @f4 0x1429b8990
// TESTrackedEvents::`dynamic initializer for 'strStimpaksTaken''   testrackedstats.cpp:30
namespace f4m_1429b89a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strStimpaksTaken();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strStimpaksTaken()
{
    BSFixedString_ctor(&TESTrackedEvents_strStimpaksTaken, "Stimpaks Taken");
    atexit_f(TESTrackedEvents_destroy_strStimpaksTaken);
}
}   // namespace f4m_1429b89a0

// @f4 0x1429b89c0
// TESTrackedEvents::`dynamic initializer for 'strSupplyLinesCreated''   testrackedstats.cpp:92
namespace f4m_1429b89d0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSupplyLinesCreated;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSupplyLinesCreated();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSupplyLinesCreated()
{
    BSFixedString_ctor(&TESTrackedEvents_strSupplyLinesCreated, "Supply Lines Created");
    atexit_f(TESTrackedEvents_destroy_strSupplyLinesCreated);
}
}   // namespace f4m_1429b89d0

// @f4 0x1429b89f0
// TESTrackedEvents::`dynamic initializer for 'strSurvivalDenied''   testrackedstats.cpp:107
namespace f4m_1429b8a00 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSurvivalDenied();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSurvivalDenied()
{
    BSFixedString_ctor(&TESTrackedEvents_strSurvivalDenied, "Survival Denied");
    atexit_f(TESTrackedEvents_destroy_strSurvivalDenied);
}
}   // namespace f4m_1429b8a00

// @f4 0x1429b8a20
// TESTrackedEvents::`dynamic initializer for 'strSurvivalLevelUps''   testrackedstats.cpp:51
namespace f4m_1429b8a30 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalLevelUps;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSurvivalLevelUps();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSurvivalLevelUps()
{
    BSFixedString_ctor(&TESTrackedEvents_strSurvivalLevelUps, "Survival Level-Ups");
    atexit_f(TESTrackedEvents_destroy_strSurvivalLevelUps);
}
}   // namespace f4m_1429b8a30

// @f4 0x1429b8a50
// TESTrackedEvents::`dynamic initializer for 'strSynthsKilled''   testrackedstats.cpp:69
namespace f4m_1429b8a60 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSynthsKilled;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strSynthsKilled();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strSynthsKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strSynthsKilled, "Synths Killed");
    atexit_f(TESTrackedEvents_destroy_strSynthsKilled);
}
}   // namespace f4m_1429b8a60

// @f4 0x1429b8a80
// TESTrackedEvents::`dynamic initializer for 'strTimesAddicted''   testrackedstats.cpp:35
namespace f4m_1429b8a90 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTimesAddicted;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strTimesAddicted();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strTimesAddicted()
{
    BSFixedString_ctor(&TESTrackedEvents_strTimesAddicted, "Times Addicted");
    atexit_f(TESTrackedEvents_destroy_strTimesAddicted);
}
}   // namespace f4m_1429b8a90

// @f4 0x1429b8ab0
// TESTrackedEvents::`dynamic initializer for 'strTrespasses''   testrackedstats.cpp:103
namespace f4m_1429b8ac0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTrespasses;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strTrespasses();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strTrespasses()
{
    BSFixedString_ctor(&TESTrackedEvents_strTrespasses, "Trespasses");
    atexit_f(TESTrackedEvents_destroy_strTrespasses);
}
}   // namespace f4m_1429b8ac0

// @f4 0x1429b8ae0
// TESTrackedEvents::`dynamic initializer for 'strTurretsKilled''   testrackedstats.cpp:70
namespace f4m_1429b8af0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTurretsKilled;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strTurretsKilled();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strTurretsKilled()
{
    BSFixedString_ctor(&TESTrackedEvents_strTurretsKilled, "Turrets Killed");
    atexit_f(TESTrackedEvents_destroy_strTurretsKilled);
}
}   // namespace f4m_1429b8af0

// @f4 0x1429b8b10
// TESTrackedEvents::`dynamic initializer for 'strWastelandWhispers''   testrackedstats.cpp:47
namespace f4m_1429b8b20 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWastelandWhispers;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strWastelandWhispers();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strWastelandWhispers()
{
    BSFixedString_ctor(&TESTrackedEvents_strWastelandWhispers, "Wasteland Whispers");
    atexit_f(TESTrackedEvents_destroy_strWastelandWhispers);
}
}   // namespace f4m_1429b8b20

// @f4 0x1429b8b40
// TESTrackedEvents::`dynamic initializer for 'strWater''   testrackedstats.cpp:113
namespace f4m_1429b8b50 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWater;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strWater();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strWater()
{
    BSFixedString_ctor(&TESTrackedEvents_strWater, "Water");
    atexit_f(TESTrackedEvents_destroy_strWater);
}
}   // namespace f4m_1429b8b50

// @f4 0x1429b8b70
// TESTrackedEvents::`dynamic initializer for 'strWeaponsDisarmed''   testrackedstats.cpp:75
namespace f4m_1429b8b80 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsDisarmed;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strWeaponsDisarmed();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strWeaponsDisarmed()
{
    BSFixedString_ctor(&TESTrackedEvents_strWeaponsDisarmed, "Weapons Disarmed");
    atexit_f(TESTrackedEvents_destroy_strWeaponsDisarmed);
}
}   // namespace f4m_1429b8b80

// @f4 0x1429b8ba0
// TESTrackedEvents::`dynamic initializer for 'strWeaponsImproved''   testrackedstats.cpp:84
namespace f4m_1429b8bb0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsImproved;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strWeaponsImproved();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strWeaponsImproved()
{
    BSFixedString_ctor(&TESTrackedEvents_strWeaponsImproved, "Weapons Improved");
    atexit_f(TESTrackedEvents_destroy_strWeaponsImproved);
}
}   // namespace f4m_1429b8bb0

// @f4 0x1429b8bd0
// TESTrackedEvents::`dynamic initializer for 'strWorkshopsUnlocked''   testrackedstats.cpp:89
namespace f4m_1429b8be0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWorkshopsUnlocked;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void TESTrackedEvents_destroy_strWorkshopsUnlocked();
int atexit_f(void (*cleanup)());

void TESTrackedEvents_init_strWorkshopsUnlocked()
{
    BSFixedString_ctor(&TESTrackedEvents_strWorkshopsUnlocked, "Workshops Unlocked");
    atexit_f(TESTrackedEvents_destroy_strWorkshopsUnlocked);
}
}   // namespace f4m_1429b8be0

// @f4 0x142b5c550
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatAnimalsFriended''
namespace f4m_142b5c560 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatAnimalsFriended;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatAnimalsFriended()
{
    TESTrackedEvents_sMiscStatAnimalsFriended.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatAnimalsFriended);
    Setting_dtor(&TESTrackedEvents_sMiscStatAnimalsFriended);
}
}   // namespace f4m_142b5c560

// @f4 0x142b5c590
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatAnimalsKilled''
namespace f4m_142b5c5a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatAnimalsKilled;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatAnimalsKilled()
{
    TESTrackedEvents_sMiscStatAnimalsKilled.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatAnimalsKilled);
    Setting_dtor(&TESTrackedEvents_sMiscStatAnimalsKilled);
}
}   // namespace f4m_142b5c5a0

// @f4 0x142b5c5d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatArmorImproved''
namespace f4m_142b5c5e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatArmorImproved;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatArmorImproved()
{
    TESTrackedEvents_sMiscStatArmorImproved.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatArmorImproved);
    Setting_dtor(&TESTrackedEvents_sMiscStatArmorImproved);
}
}   // namespace f4m_142b5c5e0

// @f4 0x142b5c610
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatAssaults''
namespace f4m_142b5c620 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatAssaults;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatAssaults()
{
    TESTrackedEvents_sMiscStatAssaults.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatAssaults);
    Setting_dtor(&TESTrackedEvents_sMiscStatAssaults);
}
}   // namespace f4m_142b5c620

// @f4 0x142b5c650
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatBackstabs''
namespace f4m_142b5c660 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBackstabs;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatBackstabs()
{
    TESTrackedEvents_sMiscStatBackstabs.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatBackstabs);
    Setting_dtor(&TESTrackedEvents_sMiscStatBackstabs);
}
}   // namespace f4m_142b5c660

// @f4 0x142b5c690
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatBoSQuestsCompleted''
namespace f4m_142b5c6a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBoSQuestsCompleted;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatBoSQuestsCompleted()
{
    TESTrackedEvents_sMiscStatBoSQuestsCompleted.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatBoSQuestsCompleted);
    Setting_dtor(&TESTrackedEvents_sMiscStatBoSQuestsCompleted);
}
}   // namespace f4m_142b5c6a0

// @f4 0x142b5c6d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatBobbleheadsCollected''
namespace f4m_142b5c6e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBobbleheadsCollected;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatBobbleheadsCollected()
{
    TESTrackedEvents_sMiscStatBobbleheadsCollected.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatBobbleheadsCollected);
    Setting_dtor(&TESTrackedEvents_sMiscStatBobbleheadsCollected);
}
}   // namespace f4m_142b5c6e0

// @f4 0x142b5c710
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatBrightIdeas''
namespace f4m_142b5c720 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBrightIdeas;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatBrightIdeas()
{
    TESTrackedEvents_sMiscStatBrightIdeas.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatBrightIdeas);
    Setting_dtor(&TESTrackedEvents_sMiscStatBrightIdeas);
}
}   // namespace f4m_142b5c720

// @f4 0x142b5c750
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatBuildings''
namespace f4m_142b5c760 {
struct GameSetting
{
    const void* dispatch;
};

struct GameSettingCollection
{
    virtual ~GameSettingCollection();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern const void* DAT_142c4a918;
extern GameSetting TESTrackedEvents_sMiscStatBuildings;
extern GameSettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void TESTrackedEvents_destroy_sMiscStatBuildings()
{
    TESTrackedEvents_sMiscStatBuildings.dispatch = &DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatBuildings);
    return Setting_dtor(&TESTrackedEvents_sMiscStatBuildings);
}
}   // namespace f4m_142b5c760

// @f4 0x142b5c790
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatCapsFound''
namespace f4m_142b5c7a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCapsFound;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatCapsFound()
{
    TESTrackedEvents_sMiscStatCapsFound.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatCapsFound);
    Setting_dtor(&TESTrackedEvents_sMiscStatCapsFound);
}
}   // namespace f4m_142b5c7a0

// @f4 0x142b5c7d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatChemsCrafted''
namespace f4m_142b5c7e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatChemsCrafted;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatChemsCrafted()
{
    TESTrackedEvents_sMiscStatChemsCrafted.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatChemsCrafted);
    Setting_dtor(&TESTrackedEvents_sMiscStatChemsCrafted);
}
}   // namespace f4m_142b5c7e0

// @f4 0x142b5c810
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatChemsTaken''
namespace f4m_142b5c820 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatChemsTaken;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatChemsTaken()
{
    TESTrackedEvents_sMiscStatChemsTaken.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatChemsTaken);
    Setting_dtor(&TESTrackedEvents_sMiscStatChemsTaken);
}
}   // namespace f4m_142b5c820

// @f4 0x142b5c850
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatChestsLooted''
namespace f4m_142b5c860 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatChestsLooted;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatChestsLooted()
{
    TESTrackedEvents_sMiscStatChestsLooted.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatChestsLooted);
    Setting_dtor(&TESTrackedEvents_sMiscStatChestsLooted);
}
}   // namespace f4m_142b5c860

// @f4 0x142b5c890
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatComputersHacked''
namespace f4m_142b5c8a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatComputersHacked;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatComputersHacked()
{
    TESTrackedEvents_sMiscStatComputersHacked.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatComputersHacked);
    Setting_dtor(&TESTrackedEvents_sMiscStatComputersHacked);
}
}   // namespace f4m_142b5c8a0

// @f4 0x142b5c8d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatCoresEjected''
namespace f4m_142b5c8e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCoresEjected;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatCoresEjected()
{
    TESTrackedEvents_sMiscStatCoresEjected.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatCoresEjected);
    Setting_dtor(&TESTrackedEvents_sMiscStatCoresEjected);
}
}   // namespace f4m_142b5c8e0

// @f4 0x142b5c910
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatCorpsesEaten''
namespace f4m_142b5c920 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCorpsesEaten;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatCorpsesEaten()
{
    TESTrackedEvents_sMiscStatCorpsesEaten.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatCorpsesEaten);
    Setting_dtor(&TESTrackedEvents_sMiscStatCorpsesEaten);
}
}   // namespace f4m_142b5c920

// @f4 0x142b5c950
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatCreaturesKilled''
namespace f4m_142b5c960 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCreaturesKilled;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatCreaturesKilled()
{
    TESTrackedEvents_sMiscStatCreaturesKilled.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatCreaturesKilled);
    Setting_dtor(&TESTrackedEvents_sMiscStatCreaturesKilled);
}
}   // namespace f4m_142b5c960

// @f4 0x142b5c990
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatCriticalStrikes''
namespace f4m_142b5c9a0 {
struct GameSetting
{
    const void* const* dispatch;
    uint64_t value;
    const char* name;
};

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern const void* const DAT_142c4a918[];
extern GameSetting TESTrackedEvents_sMiscStatCriticalStrikes;
extern GameSettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void TESTrackedEvents_destroy_sMiscStatCriticalStrikes()
{
    TESTrackedEvents_sMiscStatCriticalStrikes.dispatch = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatCriticalStrikes);
    Setting_dtor(&TESTrackedEvents_sMiscStatCriticalStrikes);
}
}   // namespace f4m_142b5c9a0

// @f4 0x142b5c9d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatDLC01QuestsCompleted''
namespace f4m_142b5c9e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDLC01QuestsCompleted;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatDLC01QuestsCompleted()
{
    TESTrackedEvents_sMiscStatDLC01QuestsCompleted.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
    Setting_dtor(&TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
}
}   // namespace f4m_142b5c9e0

// @f4 0x142b5ca10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatDaysPassed''
namespace f4m_142b5ca20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDaysPassed;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatDaysPassed()
{
    TESTrackedEvents_sMiscStatDaysPassed.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatDaysPassed);
    Setting_dtor(&TESTrackedEvents_sMiscStatDaysPassed);
}
}   // namespace f4m_142b5ca20

// @f4 0x142b5ca50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatDaysSurvived''
namespace f4m_142b5ca60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDaysSurvived;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatDaysSurvived()
{
    TESTrackedEvents_sMiscStatDaysSurvived.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatDaysSurvived);
    Setting_dtor(&TESTrackedEvents_sMiscStatDaysSurvived);
}
}   // namespace f4m_142b5ca60

// @f4 0x142b5ca90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatDungeonsCleared''
namespace f4m_142b5caa0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDungeonsCleared;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatDungeonsCleared()
{
    TESTrackedEvents_sMiscStatDungeonsCleared.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatDungeonsCleared);
    Setting_dtor(&TESTrackedEvents_sMiscStatDungeonsCleared);
}
}   // namespace f4m_142b5caa0

// @f4 0x142b5cad0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFatmanDeaths''
namespace f4m_142b5cae0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFatmanDeaths;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFatmanDeaths()
{
    TESTrackedEvents_sMiscStatFatmanDeaths.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFatmanDeaths);
    Setting_dtor(&TESTrackedEvents_sMiscStatFatmanDeaths);
}
}   // namespace f4m_142b5cae0

// @f4 0x142b5cb10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFitsOfRage''
namespace f4m_142b5cb20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFitsOfRage;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFitsOfRage()
{
    TESTrackedEvents_sMiscStatFitsOfRage.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFitsOfRage);
    Setting_dtor(&TESTrackedEvents_sMiscStatFitsOfRage);
}
}   // namespace f4m_142b5cb20

// @f4 0x142b5cb50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFood''
namespace f4m_142b5cb60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFood;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFood()
{
    TESTrackedEvents_sMiscStatFood.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFood);
    Setting_dtor(&TESTrackedEvents_sMiscStatFood);
}
}   // namespace f4m_142b5cb60

// @f4 0x142b5cb90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFoodCooked''
namespace f4m_142b5cba0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFoodCooked;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFoodCooked()
{
    TESTrackedEvents_sMiscStatFoodCooked.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFoodCooked);
    Setting_dtor(&TESTrackedEvents_sMiscStatFoodCooked);
}
}   // namespace f4m_142b5cba0

// @f4 0x142b5cbd0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFoodEaten''
namespace f4m_142b5cbe0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFoodEaten;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFoodEaten()
{
    TESTrackedEvents_sMiscStatFoodEaten.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFoodEaten);
    Setting_dtor(&TESTrackedEvents_sMiscStatFoodEaten);
}
}   // namespace f4m_142b5cbe0

// @f4 0x142b5cc10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFourLeafClovers''
namespace f4m_142b5cc20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFourLeafClovers;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFourLeafClovers()
{
    TESTrackedEvents_sMiscStatFourLeafClovers.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFourLeafClovers);
    Setting_dtor(&TESTrackedEvents_sMiscStatFourLeafClovers);
}
}   // namespace f4m_142b5cc20

// @f4 0x142b5cc50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatFusionCoresConsumed''
namespace f4m_142b5cc60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFusionCoresConsumed;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatFusionCoresConsumed()
{
    TESTrackedEvents_sMiscStatFusionCoresConsumed.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatFusionCoresConsumed);
    Setting_dtor(&TESTrackedEvents_sMiscStatFusionCoresConsumed);
}
}   // namespace f4m_142b5cc60

// @f4 0x142b5cc90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatGrandSlams''
namespace f4m_142b5cca0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatGrandSlams;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatGrandSlams()
{
    TESTrackedEvents_sMiscStatGrandSlams.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatGrandSlams);
    Setting_dtor(&TESTrackedEvents_sMiscStatGrandSlams);
}
}   // namespace f4m_142b5cca0

// @f4 0x142b5ccd0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatGrimReaperSprints''
namespace f4m_142b5cce0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatGrimReaperSprints;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatGrimReaperSprints()
{
    TESTrackedEvents_sMiscStatGrimReaperSprints.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatGrimReaperSprints);
    Setting_dtor(&TESTrackedEvents_sMiscStatGrimReaperSprints);
}
}   // namespace f4m_142b5cce0

// @f4 0x142b5cd10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatHappiness''
namespace f4m_142b5cd20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatHappiness;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatHappiness()
{
    TESTrackedEvents_sMiscStatHappiness.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatHappiness);
    Setting_dtor(&TESTrackedEvents_sMiscStatHappiness);
}
}   // namespace f4m_142b5cd20

// @f4 0x142b5cd50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatHoursSlept''
namespace f4m_142b5cd60 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatHoursSlept" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatHoursSlept;

void SettingDestructor_sMiscStatHoursSlept()
{
    TESTrackedEvents_sMiscStatHoursSlept = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatHoursSlept);

    Setting_dtor(&TESTrackedEvents_sMiscStatHoursSlept);
}
}   // namespace f4m_142b5cd60

// @f4 0x142b5cd90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatHoursWaiting''
namespace f4m_142b5cda0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatHoursWaiting" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatHoursWaiting;

void SettingDestructor_sMiscStatHoursWaiting()
{
    TESTrackedEvents_sMiscStatHoursWaiting = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatHoursWaiting);

    Setting_dtor(&TESTrackedEvents_sMiscStatHoursWaiting);
}
}   // namespace f4m_142b5cda0

// @f4 0x142b5cdd0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatInstQuestsCompleted''
namespace f4m_142b5cde0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatInstQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatInstQuestsCompleted;

void SettingDestructor_sMiscStatInstQuestsCompleted()
{
    TESTrackedEvents_sMiscStatInstQuestsCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatInstQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatInstQuestsCompleted);
}
}   // namespace f4m_142b5cde0

// @f4 0x142b5ce10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatIntimidations''
namespace f4m_142b5ce20 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatIntimidations" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatIntimidations;

void SettingDestructor_sMiscStatIntimidations()
{
    TESTrackedEvents_sMiscStatIntimidations = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatIntimidations);

    Setting_dtor(&TESTrackedEvents_sMiscStatIntimidations);
}
}   // namespace f4m_142b5ce20

// @f4 0x142b5ce50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatInvestmentsMade''
namespace f4m_142b5ce60 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatInvestmentsMade" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatInvestmentsMade;

void SettingDestructor_sMiscStatInvestmentsMade()
{
    TESTrackedEvents_sMiscStatInvestmentsMade = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatInvestmentsMade);

    Setting_dtor(&TESTrackedEvents_sMiscStatInvestmentsMade);
}
}   // namespace f4m_142b5ce60

// @f4 0x142b5ce90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatItemsScrapped''
namespace f4m_142b5cea0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatItemsScrapped" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatItemsScrapped;

void SettingDestructor_sMiscStatItemsScrapped()
{
    TESTrackedEvents_sMiscStatItemsScrapped = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatItemsScrapped);

    Setting_dtor(&TESTrackedEvents_sMiscStatItemsScrapped);
}
}   // namespace f4m_142b5cea0

// @f4 0x142b5ced0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatItemsStolen''
namespace f4m_142b5cee0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatItemsStolen" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatItemsStolen;

void SettingDestructor_sMiscStatItemsStolen()
{
    TESTrackedEvents_sMiscStatItemsStolen = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatItemsStolen);

    Setting_dtor(&TESTrackedEvents_sMiscStatItemsStolen);
}
}   // namespace f4m_142b5cee0

// @f4 0x142b5cf10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatJunkCollected''
namespace f4m_142b5cf20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatJunkCollected;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatJunkCollected()
{
    TESTrackedEvents_sMiscStatJunkCollected.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatJunkCollected);
    Setting_dtor(&TESTrackedEvents_sMiscStatJunkCollected);
}
}   // namespace f4m_142b5cf20

// @f4 0x142b5cf50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatLegendaryEnemiesKilled''
namespace f4m_142b5cf60 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatLegendaryEnemiesKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatLegendaryEnemiesKilled;

void SettingDestructor_sMiscStatLegendaryEnemiesKilled()
{
    TESTrackedEvents_sMiscStatLegendaryEnemiesKilled = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);
}
}   // namespace f4m_142b5cf60

// @f4 0x142b5cf90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatLocationsDiscovered''
namespace f4m_142b5cfa0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatLocationsDiscovered" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatLocationsDiscovered;

void SettingDestructor_sMiscStatLocationsDiscovered()
{
    TESTrackedEvents_sMiscStatLocationsDiscovered = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatLocationsDiscovered);

    Setting_dtor(&TESTrackedEvents_sMiscStatLocationsDiscovered);
}
}   // namespace f4m_142b5cfa0

// @f4 0x142b5cfd0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatLocksPicked''
namespace f4m_142b5cfe0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatLocksPicked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatLocksPicked;

void SettingDestructor_sMiscStatLocksPicked()
{
    TESTrackedEvents_sMiscStatLocksPicked = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatLocksPicked);

    Setting_dtor(&TESTrackedEvents_sMiscStatLocksPicked);
}
}   // namespace f4m_142b5cfe0

// @f4 0x142b5d010
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMMQuestsCompleted''
namespace f4m_142b5d020 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMMQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMMQuestsCompleted;

void SettingDestructor_sMiscStatMMQuestsCompleted()
{
    TESTrackedEvents_sMiscStatMMQuestsCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMMQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatMMQuestsCompleted);
}
}   // namespace f4m_142b5d020

// @f4 0x142b5d050
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMainQuestsCompleted''
namespace f4m_142b5d060 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMainQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMainQuestsCompleted;

void SettingDestructor_sMiscStatMainQuestsCompleted()
{
    TESTrackedEvents_sMiscStatMainQuestsCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMainQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatMainQuestsCompleted);
}
}   // namespace f4m_142b5d060

// @f4 0x142b5d090
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinesDisarmed''
namespace f4m_142b5d0a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinesDisarmed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinesDisarmed;

void SettingDestructor_sMiscStatMinesDisarmed()
{
    TESTrackedEvents_sMiscStatMinesDisarmed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinesDisarmed);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinesDisarmed);
}
}   // namespace f4m_142b5d0a0

// @f4 0x142b5d0d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigameAtomicCommand''
namespace f4m_142b5d0e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigameAtomicCommand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameAtomicCommand;

void SettingDestructor_sMiscStatMinigameAtomicCommand()
{
    TESTrackedEvents_sMiscStatMinigameAtomicCommand = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameAtomicCommand);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameAtomicCommand);
}
}   // namespace f4m_142b5d0e0

// @f4 0x142b5d110
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigameAutomatron''
namespace f4m_142b5d120 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigameAutomatron" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameAutomatron;

void SettingDestructor_sMiscStatMinigameAutomatron()
{
    TESTrackedEvents_sMiscStatMinigameAutomatron = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameAutomatron);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameAutomatron);
}
}   // namespace f4m_142b5d120

// @f4 0x142b5d150
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigameGrognak''
namespace f4m_142b5d160 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigameGrognak" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameGrognak;

void SettingDestructor_sMiscStatMinigameGrognak()
{
    TESTrackedEvents_sMiscStatMinigameGrognak = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameGrognak);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameGrognak);
}
}   // namespace f4m_142b5d160

// @f4 0x142b5d190
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigameJangles''
namespace f4m_142b5d1a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigameJangles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameJangles;

void SettingDestructor_sMiscStatMinigameJangles()
{
    TESTrackedEvents_sMiscStatMinigameJangles = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameJangles);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameJangles);
}
}   // namespace f4m_142b5d1a0

// @f4 0x142b5d1d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigamePipfall''
namespace f4m_142b5d1e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigamePipfall" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigamePipfall;

void SettingDestructor_sMiscStatMinigamePipfall()
{
    TESTrackedEvents_sMiscStatMinigamePipfall = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigamePipfall);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigamePipfall);
}
}   // namespace f4m_142b5d1e0

// @f4 0x142b5d210
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigameRedMenace''
namespace f4m_142b5d220 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigameRedMenace" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameRedMenace;

void SettingDestructor_sMiscStatMinigameRedMenace()
{
    TESTrackedEvents_sMiscStatMinigameRedMenace = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameRedMenace);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameRedMenace);
}
}   // namespace f4m_142b5d220

// @f4 0x142b5d250
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMinigameZetaInvaders''
namespace f4m_142b5d260 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMinigameZetaInvaders" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameZetaInvaders;

void SettingDestructor_sMiscStatMinigameZetaInvaders()
{
    TESTrackedEvents_sMiscStatMinigameZetaInvaders = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameZetaInvaders);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameZetaInvaders);
}
}   // namespace f4m_142b5d260

// @f4 0x142b5d290
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMiscObjectivesCompleted''
namespace f4m_142b5d2a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMiscObjectivesCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMiscObjectivesCompleted;

void SettingDestructor_sMiscStatMiscObjectivesCompleted()
{
    TESTrackedEvents_sMiscStatMiscObjectivesCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMiscObjectivesCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatMiscObjectivesCompleted);
}
}   // namespace f4m_142b5d2a0

// @f4 0x142b5d2d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMoneyShots''
namespace f4m_142b5d2e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMoneyShots" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMoneyShots;

void SettingDestructor_sMiscStatMoneyShots()
{
    TESTrackedEvents_sMiscStatMoneyShots = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMoneyShots);

    Setting_dtor(&TESTrackedEvents_sMiscStatMoneyShots);
}
}   // namespace f4m_142b5d2e0

// @f4 0x142b5d310
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMostCapsCarried''
namespace f4m_142b5d320 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMostCapsCarried" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMostCapsCarried;

void SettingDestructor_sMiscStatMostCapsCarried()
{
    TESTrackedEvents_sMiscStatMostCapsCarried = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMostCapsCarried);

    Setting_dtor(&TESTrackedEvents_sMiscStatMostCapsCarried);
}
}   // namespace f4m_142b5d320

// @f4 0x142b5d350
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMurders''
namespace f4m_142b5d360 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMurders" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMurders;

void SettingDestructor_sMiscStatMurders()
{
    TESTrackedEvents_sMiscStatMurders = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMurders);

    Setting_dtor(&TESTrackedEvents_sMiscStatMurders);
}
}   // namespace f4m_142b5d360

// @f4 0x142b5d390
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatMysteriousStrangerVisits''
namespace f4m_142b5d3a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatMysteriousStrangerVisits" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMysteriousStrangerVisits;

void SettingDestructor_sMiscStatMysteriousStrangerVisits()
{
    TESTrackedEvents_sMiscStatMysteriousStrangerVisits = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatMysteriousStrangerVisits);

    Setting_dtor(&TESTrackedEvents_sMiscStatMysteriousStrangerVisits);
}
}   // namespace f4m_142b5d3a0

// @f4 0x142b5d3d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatObjectsBuilt''
namespace f4m_142b5d3e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatObjectsBuilt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatObjectsBuilt;

void SettingDestructor_sMiscStatObjectsBuilt()
{
    TESTrackedEvents_sMiscStatObjectsBuilt = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatObjectsBuilt);

    Setting_dtor(&TESTrackedEvents_sMiscStatObjectsBuilt);
}
}   // namespace f4m_142b5d3e0

// @f4 0x142b5d410
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatPantsExploded''
namespace f4m_142b5d420 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatPantsExploded" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPantsExploded;

void SettingDestructor_sMiscStatPantsExploded()
{
    TESTrackedEvents_sMiscStatPantsExploded = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatPantsExploded);

    Setting_dtor(&TESTrackedEvents_sMiscStatPantsExploded);
}
}   // namespace f4m_142b5d420

// @f4 0x142b5d450
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatParalyzingPunches''
namespace f4m_142b5d460 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatParalyzingPunches" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatParalyzingPunches;

void SettingDestructor_sMiscStatParalyzingPunches()
{
    TESTrackedEvents_sMiscStatParalyzingPunches = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatParalyzingPunches);

    Setting_dtor(&TESTrackedEvents_sMiscStatParalyzingPunches);
}
}   // namespace f4m_142b5d460

// @f4 0x142b5d490
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatPeople''
namespace f4m_142b5d4a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatPeople" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPeople;

void SettingDestructor_sMiscStatPeople()
{
    TESTrackedEvents_sMiscStatPeople = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatPeople);

    Setting_dtor(&TESTrackedEvents_sMiscStatPeople);
}
}   // namespace f4m_142b5d4a0

// @f4 0x142b5d4d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatPeopleKilled''
namespace f4m_142b5d4e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatPeopleKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPeopleKilled;

void SettingDestructor_sMiscStatPeopleKilled()
{
    TESTrackedEvents_sMiscStatPeopleKilled = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatPeopleKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatPeopleKilled);
}
}   // namespace f4m_142b5d4e0

// @f4 0x142b5d510
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatPlantsHarvested''
namespace f4m_142b5d520 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatPlantsHarvested" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPlantsHarvested;

void SettingDestructor_sMiscStatPlantsHarvested()
{
    TESTrackedEvents_sMiscStatPlantsHarvested = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatPlantsHarvested);

    Setting_dtor(&TESTrackedEvents_sMiscStatPlantsHarvested);
}
}   // namespace f4m_142b5d520

// @f4 0x142b5d550
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatPocketsPicked''
namespace f4m_142b5d560 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatPocketsPicked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPocketsPicked;

void SettingDestructor_sMiscStatPocketsPicked()
{
    TESTrackedEvents_sMiscStatPocketsPicked = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatPocketsPicked);

    Setting_dtor(&TESTrackedEvents_sMiscStatPocketsPicked);
}
}   // namespace f4m_142b5d560

// @f4 0x142b5d590
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatPower''
namespace f4m_142b5d5a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatPower" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPower;

void SettingDestructor_sMiscStatPower()
{
    TESTrackedEvents_sMiscStatPower = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatPower);

    Setting_dtor(&TESTrackedEvents_sMiscStatPower);
}
}   // namespace f4m_142b5d5a0

// @f4 0x142b5d5d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatQuestsCompleted''
namespace f4m_142b5d5e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatQuestsCompleted;

void SettingDestructor_sMiscStatQuestsCompleted()
{
    TESTrackedEvents_sMiscStatQuestsCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatQuestsCompleted);
}
}   // namespace f4m_142b5d5e0

// @f4 0x142b5d610
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatRRQuestsCompleted''
namespace f4m_142b5d620 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatRRQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRRQuestsCompleted;

void SettingDestructor_sMiscStatRRQuestsCompleted()
{
    TESTrackedEvents_sMiscStatRRQuestsCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatRRQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatRRQuestsCompleted);
}
}   // namespace f4m_142b5d620

// @f4 0x142b5d650
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatRadAwayTaken''
namespace f4m_142b5d660 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatRadAwayTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRadAwayTaken;

void SettingDestructor_sMiscStatRadAwayTaken()
{
    TESTrackedEvents_sMiscStatRadAwayTaken = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatRadAwayTaken);

    Setting_dtor(&TESTrackedEvents_sMiscStatRadAwayTaken);
}
}   // namespace f4m_142b5d660

// @f4 0x142b5d690
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatRadXTaken''
namespace f4m_142b5d6a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatRadXTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRadXTaken;

void SettingDestructor_sMiscStatRadXTaken()
{
    TESTrackedEvents_sMiscStatRadXTaken = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatRadXTaken);

    Setting_dtor(&TESTrackedEvents_sMiscStatRadXTaken);
}
}   // namespace f4m_142b5d6a0

// @f4 0x142b5d6d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatRicochets''
namespace f4m_142b5d6e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatRicochets" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRicochets;

void SettingDestructor_sMiscStatRicochets()
{
    TESTrackedEvents_sMiscStatRicochets = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatRicochets);

    Setting_dtor(&TESTrackedEvents_sMiscStatRicochets);
}
}   // namespace f4m_142b5d6e0

// @f4 0x142b5d710
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatRobotsDisabled''
namespace f4m_142b5d720 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatRobotsDisabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRobotsDisabled;

void SettingDestructor_sMiscStatRobotsDisabled()
{
    TESTrackedEvents_sMiscStatRobotsDisabled = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatRobotsDisabled);

    Setting_dtor(&TESTrackedEvents_sMiscStatRobotsDisabled);
}
}   // namespace f4m_142b5d720

// @f4 0x142b5d750
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatRobotsKilled''
namespace f4m_142b5d760 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatRobotsKilled;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatRobotsKilled()
{
    TESTrackedEvents_sMiscStatRobotsKilled.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatRobotsKilled);
    Setting_dtor(&TESTrackedEvents_sMiscStatRobotsKilled);
}
}   // namespace f4m_142b5d760

// @f4 0x142b5d790
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSandmanKills''
namespace f4m_142b5d7a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSandmanKills" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSandmanKills;

void SettingDestructor_sMiscStatSandmanKills()
{
    TESTrackedEvents_sMiscStatSandmanKills = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSandmanKills);

    Setting_dtor(&TESTrackedEvents_sMiscStatSandmanKills);
}
}   // namespace f4m_142b5d7a0

// @f4 0x142b5d7d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSideQuestsCompleted''
namespace f4m_142b5d7e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSideQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSideQuestsCompleted;

void SettingDestructor_sMiscStatSideQuestsCompleted()
{
    TESTrackedEvents_sMiscStatSideQuestsCompleted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSideQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatSideQuestsCompleted);
}
}   // namespace f4m_142b5d7e0

// @f4 0x142b5d810
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSkillBooksRead''
namespace f4m_142b5d820 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSkillBooksRead" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSkillBooksRead;

void SettingDestructor_sMiscStatSkillBooksRead()
{
    TESTrackedEvents_sMiscStatSkillBooksRead = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSkillBooksRead);

    Setting_dtor(&TESTrackedEvents_sMiscStatSkillBooksRead);
}
}   // namespace f4m_142b5d820

// @f4 0x142b5d850
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSneakAttacks''
namespace f4m_142b5d860 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSneakAttacks" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSneakAttacks;

void SettingDestructor_sMiscStatSneakAttacks()
{
    TESTrackedEvents_sMiscStatSneakAttacks = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSneakAttacks);

    Setting_dtor(&TESTrackedEvents_sMiscStatSneakAttacks);
}
}   // namespace f4m_142b5d860

// @f4 0x142b5d890
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSpeechSuccesses''
namespace f4m_142b5d8a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSpeechSuccesses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSpeechSuccesses;

void SettingDestructor_sMiscStatSpeechSuccesses()
{
    TESTrackedEvents_sMiscStatSpeechSuccesses = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSpeechSuccesses);

    Setting_dtor(&TESTrackedEvents_sMiscStatSpeechSuccesses);
}
}   // namespace f4m_142b5d8a0

// @f4 0x142b5d8d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatStimpaksTaken''
namespace f4m_142b5d8e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatStimpaksTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatStimpaksTaken;

void SettingDestructor_sMiscStatStimpaksTaken()
{
    TESTrackedEvents_sMiscStatStimpaksTaken = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatStimpaksTaken);

    Setting_dtor(&TESTrackedEvents_sMiscStatStimpaksTaken);
}
}   // namespace f4m_142b5d8e0

// @f4 0x142b5d910
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSupplyLinesCreated''
namespace f4m_142b5d920 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSuppyLinesCreated" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSupplyLinesCreated;

void SettingDestructor_sMiscStatSuppyLinesCreated()
{
    TESTrackedEvents_sMiscStatSupplyLinesCreated = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSupplyLinesCreated);

    Setting_dtor(&TESTrackedEvents_sMiscStatSupplyLinesCreated);
}
}   // namespace f4m_142b5d920

// @f4 0x142b5d950
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSurvivalLevelUps''
namespace f4m_142b5d960 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSurvivalLevelUps" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSurvivalLevelUps;

void SettingDestructor_sMiscStatSurvivalLevelUps()
{
    TESTrackedEvents_sMiscStatSurvivalLevelUps = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSurvivalLevelUps);

    Setting_dtor(&TESTrackedEvents_sMiscStatSurvivalLevelUps);
}
}   // namespace f4m_142b5d960

// @f4 0x142b5d990
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatSynthsKilled''
namespace f4m_142b5d9a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatSynthsKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSynthsKilled;

void SettingDestructor_sMiscStatSynthsKilled()
{
    TESTrackedEvents_sMiscStatSynthsKilled = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatSynthsKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatSynthsKilled);
}
}   // namespace f4m_142b5d9a0

// @f4 0x142b5d9d0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatTimesAddicted''
namespace f4m_142b5d9e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatTimesAddicted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatTimesAddicted;

void SettingDestructor_sMiscStatTimesAddicted()
{
    TESTrackedEvents_sMiscStatTimesAddicted = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatTimesAddicted);

    Setting_dtor(&TESTrackedEvents_sMiscStatTimesAddicted);
}
}   // namespace f4m_142b5d9e0

// @f4 0x142b5da10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatTrespasses''
namespace f4m_142b5da20 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatTrespasses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatTrespasses;

void SettingDestructor_sMiscStatTrespasses()
{
    TESTrackedEvents_sMiscStatTrespasses = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatTrespasses);

    Setting_dtor(&TESTrackedEvents_sMiscStatTrespasses);
}
}   // namespace f4m_142b5da20

// @f4 0x142b5da50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatTurretsKilled''
namespace f4m_142b5da60 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatTurretsKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatTurretsKilled;

void SettingDestructor_sMiscStatTurretsKilled()
{
    TESTrackedEvents_sMiscStatTurretsKilled = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatTurretsKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatTurretsKilled);
}
}   // namespace f4m_142b5da60

// @f4 0x142b5da90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatWastelandWhispers''
namespace f4m_142b5daa0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatWastelandWhispers" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWastelandWhispers;

void SettingDestructor_sMiscStatWastelandWhispers()
{
    TESTrackedEvents_sMiscStatWastelandWhispers = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatWastelandWhispers);

    Setting_dtor(&TESTrackedEvents_sMiscStatWastelandWhispers);
}
}   // namespace f4m_142b5daa0

// @f4 0x142b5dad0
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatWater''
namespace f4m_142b5dae0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatWater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWater;

void SettingDestructor_sMiscStatWater()
{
    TESTrackedEvents_sMiscStatWater = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatWater);

    Setting_dtor(&TESTrackedEvents_sMiscStatWater);
}
}   // namespace f4m_142b5dae0

// @f4 0x142b5db10
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatWeaponsDisarmed''
namespace f4m_142b5db20 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatWeaponsDisarmed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWeaponsDisarmed;

void SettingDestructor_sMiscStatWeaponsDisarmed()
{
    TESTrackedEvents_sMiscStatWeaponsDisarmed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatWeaponsDisarmed);

    Setting_dtor(&TESTrackedEvents_sMiscStatWeaponsDisarmed);
}
}   // namespace f4m_142b5db20

// @f4 0x142b5db50
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatWeaponsImproved''
namespace f4m_142b5db60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatWeaponsImproved;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void TESTrackedEvents_destroy_sMiscStatWeaponsImproved()
{
    TESTrackedEvents_sMiscStatWeaponsImproved.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatWeaponsImproved);
    Setting_dtor(&TESTrackedEvents_sMiscStatWeaponsImproved);
}
}   // namespace f4m_142b5db60

// @f4 0x142b5db90
// TESTrackedEvents::`dynamic atexit destructor for 'sMiscStatWorkshopsUnlocked''
namespace f4m_142b5dba0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sMiscStatWorkshopsUnlocked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWorkshopsUnlocked;

void SettingDestructor_sMiscStatWorkshopsUnlocked()
{
    TESTrackedEvents_sMiscStatWorkshopsUnlocked = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sMiscStatWorkshopsUnlocked);

    Setting_dtor(&TESTrackedEvents_sMiscStatWorkshopsUnlocked);
}
}   // namespace f4m_142b5dba0

// @f4 0x142b5dbd0
// TESTrackedEvents::`dynamic atexit destructor for 'sPlayedFutureRetroHolotape''
namespace f4m_142b5dbe0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPlayedFutureRetroHolotape" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sPlayedFutureRetroHolotape;

void SettingDestructor_sPlayedFutureRetroHolotape()
{
    TESTrackedEvents_sPlayedFutureRetroHolotape = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESTrackedEvents_sPlayedFutureRetroHolotape);

    Setting_dtor(&TESTrackedEvents_sPlayedFutureRetroHolotape);
}
}   // namespace f4m_142b5dbe0

// @f4 0x142b5dc10
// TESTrackedEvents::`dynamic atexit destructor for 'strAnimalsFriended''
namespace f4m_142b5dc20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strAnimalsFriended;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strAnimalsFriended() { BSFixedString_dtor(&TESTrackedEvents_strAnimalsFriended); }
}   // namespace f4m_142b5dc20

// @f4 0x142b5dc20
// TESTrackedEvents::`dynamic atexit destructor for 'strAnimalsKilled''
namespace f4m_142b5dc30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strAnimalsKilled;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strAnimalsKilled() { BSFixedString_dtor(&TESTrackedEvents_strAnimalsKilled); }
}   // namespace f4m_142b5dc30

// @f4 0x142b5dc30
// TESTrackedEvents::`dynamic atexit destructor for 'strArmorImproved''
namespace f4m_142b5dc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strArmorImproved;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strArmorImproved() { BSFixedString_dtor(&TESTrackedEvents_strArmorImproved); }
}   // namespace f4m_142b5dc40

// @f4 0x142b5dc40
// TESTrackedEvents::`dynamic atexit destructor for 'strAssaults''
namespace f4m_142b5dc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strAssaults;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strAssaults() { BSFixedString_dtor(&TESTrackedEvents_strAssaults); }
}   // namespace f4m_142b5dc50

// @f4 0x142b5dc50
// TESTrackedEvents::`dynamic atexit destructor for 'strBackstabs''
namespace f4m_142b5dc60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBackstabs;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strBackstabs() { BSFixedString_dtor(&TESTrackedEvents_strBackstabs); }
}   // namespace f4m_142b5dc60

// @f4 0x142b5dc60
// TESTrackedEvents::`dynamic atexit destructor for 'strBoSQuestsCompleted''
namespace f4m_142b5dc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBoSQuestsCompleted;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strBoSQuestsCompleted() { BSFixedString_dtor(&TESTrackedEvents_strBoSQuestsCompleted); }
}   // namespace f4m_142b5dc70

// @f4 0x142b5dc70
// TESTrackedEvents::`dynamic atexit destructor for 'strBobbleheadsCollected''
namespace f4m_142b5dc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBobbleheadsCollected;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strBobbleheadsCollected() { BSFixedString_dtor(&TESTrackedEvents_strBobbleheadsCollected); }
}   // namespace f4m_142b5dc80

// @f4 0x142b5dc80
// TESTrackedEvents::`dynamic atexit destructor for 'strBrightIdeas''
namespace f4m_142b5dc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBrightIdeas;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strBrightIdeas_2() { BSFixedString_dtor(&TESTrackedEvents_strBrightIdeas); }
}   // namespace f4m_142b5dc90

// @f4 0x142b5dc90
// TESTrackedEvents::`dynamic atexit destructor for 'strBuildings''
namespace f4m_142b5dca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBuildings;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strBuildings() { BSFixedString_dtor(&TESTrackedEvents_strBuildings); }
}   // namespace f4m_142b5dca0

// @f4 0x142b5dca0
// TESTrackedEvents::`dynamic atexit destructor for 'strCapsFound''
namespace f4m_142b5dcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCapsFound;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCapsFound() { BSFixedString_dtor(&TESTrackedEvents_strCapsFound); }
}   // namespace f4m_142b5dcb0

// @f4 0x142b5dcb0
// TESTrackedEvents::`dynamic atexit destructor for 'strChemsCrafted''
namespace f4m_142b5dcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strChemsCrafted;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strChemsCrafted() { BSFixedString_dtor(&TESTrackedEvents_strChemsCrafted); }
}   // namespace f4m_142b5dcc0

// @f4 0x142b5dcc0
// TESTrackedEvents::`dynamic atexit destructor for 'strChemsTaken''
namespace f4m_142b5dcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strChemsTaken;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strChemsTaken() { BSFixedString_dtor(&TESTrackedEvents_strChemsTaken); }
}   // namespace f4m_142b5dcd0

// @f4 0x142b5dcd0
// TESTrackedEvents::`dynamic atexit destructor for 'strChestsLooted''
namespace f4m_142b5dce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strChestsLooted;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strChestsLooted() { BSFixedString_dtor(&TESTrackedEvents_strChestsLooted); }
}   // namespace f4m_142b5dce0

// @f4 0x142b5dce0
// TESTrackedEvents::`dynamic atexit destructor for 'strCombat''
namespace f4m_142b5dcf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCombat_f;
void BSFixedStringCS_dtor(void *object);

void TESTrackedEvents_destroy_strCombat() { BSFixedStringCS_dtor(&strCombat_f); }
}   // namespace f4m_142b5dcf0

// @f4 0x142b5dcf0
// TESTrackedEvents::`dynamic atexit destructor for 'strComputersHacked''
namespace f4m_142b5dd00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strComputersHacked;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strComputersHacked() { BSFixedString_dtor(&TESTrackedEvents_strComputersHacked); }
}   // namespace f4m_142b5dd00

// @f4 0x142b5dd00
// TESTrackedEvents::`dynamic atexit destructor for 'strCoresEjected''
namespace f4m_142b5dd10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCoresEjected;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCoresEjected() { BSFixedString_dtor(&TESTrackedEvents_strCoresEjected); }
}   // namespace f4m_142b5dd10

// @f4 0x142b5dd10
// TESTrackedEvents::`dynamic atexit destructor for 'strCorpsesEaten''
namespace f4m_142b5dd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCorpsesEaten;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCorpsesEaten() { BSFixedString_dtor(&TESTrackedEvents_strCorpsesEaten); }
}   // namespace f4m_142b5dd20

// @f4 0x142b5dd20
// TESTrackedEvents::`dynamic atexit destructor for 'strCraftingCS''
namespace f4m_142b5dd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCraftingCS_f;
void BSFixedStringCS_dtor(void *object);

void TESTrackedEvents_destroy_strCraftingCS() { BSFixedStringCS_dtor(&strCraftingCS_f); }
}   // namespace f4m_142b5dd30

// @f4 0x142b5dd30
// TESTrackedEvents::`dynamic atexit destructor for 'strCreaturesKilled''
namespace f4m_142b5dd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCreaturesKilled;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCreaturesKilled() { BSFixedString_dtor(&TESTrackedEvents_strCreaturesKilled); }
}   // namespace f4m_142b5dd40

// @f4 0x142b5dd40
// TESTrackedEvents::`dynamic atexit destructor for 'strCreaturesKilledDLC03''
namespace f4m_142b5dd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCreaturesKilledDLC03;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCreaturesKilledDLC03() { BSFixedString_dtor(&TESTrackedEvents_strCreaturesKilledDLC03); }
}   // namespace f4m_142b5dd50

// @f4 0x142b5dd50
// TESTrackedEvents::`dynamic atexit destructor for 'strCreaturesKilledNukaWorld''
namespace f4m_142b5dd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCreaturesKilledNukaWorld;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCreaturesKilledNukaWorld() { BSFixedString_dtor(&TESTrackedEvents_strCreaturesKilledNukaWorld); }
}   // namespace f4m_142b5dd60

// @f4 0x142b5dd60
// TESTrackedEvents::`dynamic atexit destructor for 'strCrime''
namespace f4m_142b5dd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCrime_f;
void BSFixedStringCS_dtor(void *object);

void TESTrackedEvents_destroy_strCrime() { BSFixedStringCS_dtor(&strCrime_f); }
}   // namespace f4m_142b5dd70

// @f4 0x142b5dd70
// TESTrackedEvents::`dynamic atexit destructor for 'strCriticalStrikes''
namespace f4m_142b5dd80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCriticalStrikes;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strCriticalStrikes() { BSFixedString_dtor(&TESTrackedEvents_strCriticalStrikes); }
}   // namespace f4m_142b5dd80

// @f4 0x142b5dd80
// TESTrackedEvents::`dynamic atexit destructor for 'strDLC01QuestsCompleted''
namespace f4m_142b5dd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDLC01QuestsCompleted;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strDLC01QuestsCompleted() { BSFixedString_dtor(&TESTrackedEvents_strDLC01QuestsCompleted); }
}   // namespace f4m_142b5dd90

// @f4 0x142b5dd90
// TESTrackedEvents::`dynamic atexit destructor for 'strDaysPassed''
namespace f4m_142b5dda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDaysPassed;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strDaysPassed() { BSFixedString_dtor(&TESTrackedEvents_strDaysPassed); }
}   // namespace f4m_142b5dda0

// @f4 0x142b5dda0
// TESTrackedEvents::`dynamic atexit destructor for 'strDaysSurvived''
namespace f4m_142b5ddb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDaysSurvived;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strDaysSurvived() { BSFixedString_dtor(&TESTrackedEvents_strDaysSurvived); }
}   // namespace f4m_142b5ddb0

// @f4 0x142b5ddb0
// TESTrackedEvents::`dynamic atexit destructor for 'strDungeonsCleared''
namespace f4m_142b5ddc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDungeonsCleared;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strDungeonsCleared() { BSFixedString_dtor(&TESTrackedEvents_strDungeonsCleared); }
}   // namespace f4m_142b5ddc0

// @f4 0x142b5ddc0
// TESTrackedEvents::`dynamic atexit destructor for 'strFatmanDeaths''
namespace f4m_142b5ddd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFatmanDeaths;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFatmanDeaths_2() { BSFixedString_dtor(&TESTrackedEvents_strFatmanDeaths); }
}   // namespace f4m_142b5ddd0

// @f4 0x142b5ddd0
// TESTrackedEvents::`dynamic atexit destructor for 'strFitsOfRage''
namespace f4m_142b5dde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFitsOfRage;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFitsOfRage() { BSFixedString_dtor(&TESTrackedEvents_strFitsOfRage); }
}   // namespace f4m_142b5dde0

// @f4 0x142b5dde0
// TESTrackedEvents::`dynamic atexit destructor for 'strFood''
namespace f4m_142b5ddf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFood;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFood() { BSFixedString_dtor(&TESTrackedEvents_strFood); }
}   // namespace f4m_142b5ddf0

// @f4 0x142b5ddf0
// TESTrackedEvents::`dynamic atexit destructor for 'strFoodCooked''
namespace f4m_142b5de00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFoodCooked;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFoodCooked() { BSFixedString_dtor(&TESTrackedEvents_strFoodCooked); }
}   // namespace f4m_142b5de00

// @f4 0x142b5de00
// TESTrackedEvents::`dynamic atexit destructor for 'strFoodEaten''
namespace f4m_142b5de10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFoodEaten;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFoodEaten() { BSFixedString_dtor(&TESTrackedEvents_strFoodEaten); }
}   // namespace f4m_142b5de10

// @f4 0x142b5de10
// TESTrackedEvents::`dynamic atexit destructor for 'strFourLeafClovers''
namespace f4m_142b5de20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFourLeafClovers;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFourLeafClovers() { BSFixedString_dtor(&TESTrackedEvents_strFourLeafClovers); }
}   // namespace f4m_142b5de20

// @f4 0x142b5de20
// TESTrackedEvents::`dynamic atexit destructor for 'strFusionCoresConsumed''
namespace f4m_142b5de30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFusionCoresConsumed;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strFusionCoresConsumed() { BSFixedString_dtor(&TESTrackedEvents_strFusionCoresConsumed); }
}   // namespace f4m_142b5de30

// @f4 0x142b5de30
// TESTrackedEvents::`dynamic atexit destructor for 'strGameDifficulty''
namespace f4m_142b5de40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strGameDifficulty;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strGameDifficulty() { BSFixedString_dtor(&TESTrackedEvents_strGameDifficulty); }
}   // namespace f4m_142b5de40

// @f4 0x142b5de40
// TESTrackedEvents::`dynamic atexit destructor for 'strGeneral''
namespace f4m_142b5de50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strGeneral_f;
void BSFixedStringCS_dtor(void *object);

void TESTrackedEvents_destroy_strGeneral() { BSFixedStringCS_dtor(&strGeneral_f); }
}   // namespace f4m_142b5de50

// @f4 0x142b5de50
// TESTrackedEvents::`dynamic atexit destructor for 'strGrandSlams''
namespace f4m_142b5de60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strGrandSlams;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strGrandSlams() { BSFixedString_dtor(&TESTrackedEvents_strGrandSlams); }
}   // namespace f4m_142b5de60

// @f4 0x142b5de60
// TESTrackedEvents::`dynamic atexit destructor for 'strGrimReaperSprints''
namespace f4m_142b5de70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strGrimReaperSprints;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strGrimReaperSprints() { BSFixedString_dtor(&TESTrackedEvents_strGrimReaperSprints); }
}   // namespace f4m_142b5de70

// @f4 0x142b5de70
// TESTrackedEvents::`dynamic atexit destructor for 'strHappiness''
namespace f4m_142b5de80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strHappiness;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strHappiness() { BSFixedString_dtor(&TESTrackedEvents_strHappiness); }
}   // namespace f4m_142b5de80

// @f4 0x142b5de80
// TESTrackedEvents::`dynamic atexit destructor for 'strHoursSlept''
namespace f4m_142b5de90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strHoursSlept;
void BSFixedString_dtor(void *object);

void TESTrackedEvents_destroy_strHoursSlept() { BSFixedString_dtor(&TESTrackedEvents_strHoursSlept); }
}   // namespace f4m_142b5de90

// @f4 0x142b5de90
// TESTrackedEvents::`dynamic atexit destructor for 'strHoursWaiting''
namespace f4m_142b5dea0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strHoursWaiting;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Hours Waiting" identifies the static released by TESTrackedEvents_destroy_strHoursWaiting.
void DestroyHoursWaitingString()
{
    BSFixedString_dtor(&TESTrackedEvents_strHoursWaiting);
}
}   // namespace f4m_142b5dea0

// @f4 0x142b5dea0
// TESTrackedEvents::`dynamic atexit destructor for 'strInstQuestsCompleted''
namespace f4m_142b5deb0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Institute Quests Completed" identifies the static released by TESTrackedEvents_destroy_strInstQuestsCompleted.
void DestroyInstituteQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strInstQuestsCompleted);
}
}   // namespace f4m_142b5deb0

// @f4 0x142b5deb0
// TESTrackedEvents::`dynamic atexit destructor for 'strIntimidations''
namespace f4m_142b5dec0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strIntimidations;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strIntimidations destroys the static string. The paired initializer constructs the "Intimidations" fixed string.
void DestroyIntimidationsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strIntimidations);
}
}   // namespace f4m_142b5dec0

// @f4 0x142b5dec0
// TESTrackedEvents::`dynamic atexit destructor for 'strInvestmentsMade''
namespace f4m_142b5ded0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInvestmentsMade;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Investments Made" identifies the static released by TESTrackedEvents_destroy_strInvestmentsMade.
void DestroyInvestmentsMadeString()
{
    BSFixedString_dtor(&TESTrackedEvents_strInvestmentsMade);
}
}   // namespace f4m_142b5ded0

// @f4 0x142b5ded0
// TESTrackedEvents::`dynamic atexit destructor for 'strItemsCraftedDLC03''
namespace f4m_142b5dee0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsCraftedDLC03;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Items Crafted DLC03" identifies the static released by TESTrackedEvents_destroy_strItemsCraftedDLC03.
void DestroyItemsCraftedDLC03String()
{
    BSFixedString_dtor(&TESTrackedEvents_strItemsCraftedDLC03);
}
}   // namespace f4m_142b5dee0

// @f4 0x142b5dee0
// TESTrackedEvents::`dynamic atexit destructor for 'strItemsScrapped''
namespace f4m_142b5def0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsScrapped;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Items Scrapped" identifies the static released by TESTrackedEvents_destroy_strItemsScrapped.
void DestroyItemsScrappedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strItemsScrapped);
}
}   // namespace f4m_142b5def0

// @f4 0x142b5def0
// TESTrackedEvents::`dynamic atexit destructor for 'strItemsStolen''
namespace f4m_142b5df00 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsStolen;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Items Stolen" identifies the static released by TESTrackedEvents_destroy_strItemsStolen.
void DestroyItemsStolenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strItemsStolen);
}
}   // namespace f4m_142b5df00

// @f4 0x142b5df00
// TESTrackedEvents::`dynamic atexit destructor for 'strJunkCollected''
namespace f4m_142b5df10 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strJunkCollected;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Junk Collected" identifies the static released by TESTrackedEvents_destroy_strJunkCollected.
void DestroyJunkCollectedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strJunkCollected);
}
}   // namespace f4m_142b5df10

// @f4 0x142b5df10
// TESTrackedEvents::`dynamic atexit destructor for 'strLegendaryEnemiesKilled''
namespace f4m_142b5df20 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLegendaryEnemiesKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Legendary Enemies Killed" identifies the static released by TESTrackedEvents_destroy_strLegendaryEnemiesKilled.
void DestroyLegendaryEnemiesKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLegendaryEnemiesKilled);
}
}   // namespace f4m_142b5df20

// @f4 0x142b5df20
// TESTrackedEvents::`dynamic atexit destructor for 'strLocationsDiscovered''
namespace f4m_142b5df30 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscovered;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Locations Discovered" identifies the static released by TESTrackedEvents_destroy_strLocationsDiscovered.
void DestroyLocationsDiscoveredString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLocationsDiscovered);
}
}   // namespace f4m_142b5df30

// @f4 0x142b5df30
// TESTrackedEvents::`dynamic atexit destructor for 'strLocationsDiscoveredDLC03''
namespace f4m_142b5df40 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscoveredDLC03;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "DLC03 Locations Discovered" identifies the static released by TESTrackedEvents_destroy_strLocationsDiscoveredDLC03.
void DestroyDLC03LocationsDiscoveredString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLocationsDiscoveredDLC03);
}
}   // namespace f4m_142b5df40

// @f4 0x142b5df40
// TESTrackedEvents::`dynamic atexit destructor for 'strLocksPicked''
namespace f4m_142b5df50 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocksPicked;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Locks Picked" identifies the static released by TESTrackedEvents_destroy_strLocksPicked.
void DestroyLocksPickedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLocksPicked);
}
}   // namespace f4m_142b5df50

// @f4 0x142b5df50
// TESTrackedEvents::`dynamic atexit destructor for 'strLog''
namespace f4m_142b5df60 {
void BSFixedStringCS_dtor(void* object);
extern char strLog_f;

void TESTrackedEvents_destroy_strLog()
{
    BSFixedStringCS_dtor(&strLog_f);
}
}   // namespace f4m_142b5df60

// @f4 0x142b5df60
// TESTrackedEvents::`dynamic atexit destructor for 'strMMQuestsCompleted''
namespace f4m_142b5df70 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Minutemen Quests Completed" identifies the static released by TESTrackedEvents_destroy_strMMQuestsCompleted.
void DestroyMinutemenQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMMQuestsCompleted);
}
}   // namespace f4m_142b5df70

// @f4 0x142b5df70
// TESTrackedEvents::`dynamic atexit destructor for 'strMainQuestsCompleted''
namespace f4m_142b5df80 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Main Quests Completed" identifies the static released by TESTrackedEvents_destroy_strMainQuestsCompleted.
void DestroyMainQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMainQuestsCompleted);
}
}   // namespace f4m_142b5df80

// @f4 0x142b5df80
// TESTrackedEvents::`dynamic atexit destructor for 'strMinesDisarmed''
namespace f4m_142b5df90 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinesDisarmed;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Mines Disarmed" identifies the static released by TESTrackedEvents_destroy_strMinesDisarmed.
void DestroyMinesDisarmedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinesDisarmed);
}
}   // namespace f4m_142b5df90

// @f4 0x142b5df90
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigameAtomicCommand''
namespace f4m_142b5dfa0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameAtomicCommand;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigameAtomicCommand destroys the static string. The paired initializer constructs the "HSAtomicCommand" fixed string.
void DestroyHSAtomicCommandString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameAtomicCommand);
}
}   // namespace f4m_142b5dfa0

// @f4 0x142b5dfa0
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigameAutomatron''
namespace f4m_142b5dfb0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameAutomatron;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigameAutomatron destroys the static string. The paired initializer constructs the "HSAutomatron" fixed string.
void DestroyHSAutomatronString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameAutomatron);
}
}   // namespace f4m_142b5dfb0

// @f4 0x142b5dfb0
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigameGrognak''
namespace f4m_142b5dfc0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameGrognak;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigameGrognak destroys the static string. The paired initializer constructs the "HSGrognak" fixed string.
void DestroyHSGrognakString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameGrognak);
}
}   // namespace f4m_142b5dfc0

// @f4 0x142b5dfc0
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigameJangles''
namespace f4m_142b5dfd0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameJangles;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigameJangles destroys the static string. The paired initializer constructs the "HSJangles" fixed string.
void DestroyHSJanglesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameJangles);
}
}   // namespace f4m_142b5dfd0

// @f4 0x142b5dfd0
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigamePipfall''
namespace f4m_142b5dfe0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigamePipfall;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigamePipfall destroys the static string. The paired initializer constructs the "HSPipfall" fixed string.
void DestroyHSPipfallString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigamePipfall);
}
}   // namespace f4m_142b5dfe0

// @f4 0x142b5dfe0
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigameRedMenace''
namespace f4m_142b5dff0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameRedMenace;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigameRedMenace destroys the static string. The paired initializer constructs the "HSRedMenace" fixed string.
void DestroyHSRedMenaceString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameRedMenace);
}
}   // namespace f4m_142b5dff0

// @f4 0x142b5dff0
// TESTrackedEvents::`dynamic atexit destructor for 'strMinigameZetaInvaders''
namespace f4m_142b5e000 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameZetaInvaders;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMinigameZetaInvaders destroys the static string. The paired initializer constructs the "HSZetaInvaders" fixed string.
void DestroyHSZetaInvadersString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameZetaInvaders);
}
}   // namespace f4m_142b5e000

// @f4 0x142b5e000
// TESTrackedEvents::`dynamic atexit destructor for 'strMiscObjectivesCompleted''
namespace f4m_142b5e010 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMiscObjectivesCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Misc Objectives Completed" identifies the static released by TESTrackedEvents_destroy_strMiscObjectivesCompleted.
void DestroyMiscObjectivesCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMiscObjectivesCompleted);
}
}   // namespace f4m_142b5e010

// @f4 0x142b5e010
// TESTrackedEvents::`dynamic atexit destructor for 'strMoneyShots''
namespace f4m_142b5e020 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMoneyShots;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Money Shots" identifies the static released by TESTrackedEvents_destroy_strMoneyShots.
void DestroyMoneyShotsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMoneyShots);
}
}   // namespace f4m_142b5e020

// @f4 0x142b5e020
// TESTrackedEvents::`dynamic atexit destructor for 'strMostCapsCarried''
namespace f4m_142b5e030 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMostCapsCarried;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Most Caps Carried" identifies the static released by TESTrackedEvents_destroy_strMostCapsCarried.
void DestroyMostCapsCarriedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMostCapsCarried);
}
}   // namespace f4m_142b5e030

// @f4 0x142b5e030
// TESTrackedEvents::`dynamic atexit destructor for 'strMurders''
namespace f4m_142b5e040 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMurders;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strMurders destroys the static string. The paired initializer constructs the "Murders" fixed string.
void DestroyMurdersString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMurders);
}
}   // namespace f4m_142b5e040

// @f4 0x142b5e040
// TESTrackedEvents::`dynamic atexit destructor for 'strMysteriousStrangerVisits''
namespace f4m_142b5e050 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMysteriousStrangerVisits;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Mysterious Stranger Visits" identifies the static released by TESTrackedEvents_destroy_strMysteriousStrangerVisits.
void DestroyMysteriousStrangerVisitsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMysteriousStrangerVisits);
}
}   // namespace f4m_142b5e050

// @f4 0x142b5e050
// TESTrackedEvents::`dynamic atexit destructor for 'strNukaColaFlavorsCreated''
namespace f4m_142b5e060 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strNukaColaFlavorsCreated;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Nuka Cola Flavors Created" identifies the static released by TESTrackedEvents_destroy_strNukaColaFlavorsCreated.
void DestroyNukaColaFlavorsCreatedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strNukaColaFlavorsCreated);
}
}   // namespace f4m_142b5e060

// @f4 0x142b5e060
// TESTrackedEvents::`dynamic atexit destructor for 'strObjectsBuilt''
namespace f4m_142b5e070 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strObjectsBuilt;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Objects Built" identifies the static released by TESTrackedEvents_destroy_strObjectsBuilt.
void DestroyObjectsBuiltString()
{
    BSFixedString_dtor(&TESTrackedEvents_strObjectsBuilt);
}
}   // namespace f4m_142b5e070

// @f4 0x142b5e070
// TESTrackedEvents::`dynamic atexit destructor for 'strPantsExploded''
namespace f4m_142b5e080 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPantsExploded;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Pants Exploded" identifies the static released by TESTrackedEvents_destroy_strPantsExploded.
void DestroyPantsExplodedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPantsExploded);
}
}   // namespace f4m_142b5e080

// @f4 0x142b5e080
// TESTrackedEvents::`dynamic atexit destructor for 'strParalyzingPunches''
namespace f4m_142b5e090 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strParalyzingPunches;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Paralyzing Punches" identifies the static released by TESTrackedEvents_destroy_strParalyzingPunches.
void DestroyParalyzingPunchesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strParalyzingPunches);
}
}   // namespace f4m_142b5e090

// @f4 0x142b5e090
// TESTrackedEvents::`dynamic atexit destructor for 'strPeople''
namespace f4m_142b5e0a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeople;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strPeople destroys the static string. The paired initializer constructs the "People" fixed string.
void DestroyPeopleString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPeople);
}
}   // namespace f4m_142b5e0a0

// @f4 0x142b5e0a0
// TESTrackedEvents::`dynamic atexit destructor for 'strPeopleKilled''
namespace f4m_142b5e0b0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "People Killed" identifies the static released by TESTrackedEvents_destroy_strPeopleKilled.
void DestroyPeopleKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPeopleKilled);
}
}   // namespace f4m_142b5e0b0

// @f4 0x142b5e0b0
// TESTrackedEvents::`dynamic atexit destructor for 'strPlantsHarvested''
namespace f4m_142b5e0c0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlantsHarvested;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Plants Harvested" identifies the static released by TESTrackedEvents_destroy_strPlantsHarvested.
void DestroyPlantsHarvestedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPlantsHarvested);
}
}   // namespace f4m_142b5e0c0

// @f4 0x142b5e0c0
// TESTrackedEvents::`dynamic atexit destructor for 'strPlayedFutureRetroHolotape''
namespace f4m_142b5e0d0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strPlayedFutureRetroHolotape destroys the static string. The paired initializer constructs the "PlayedFutureRetroHolotape" fixed string.
void DestroyPlayedFutureRetroHolotapeString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPlayedFutureRetroHolotape);
}
}   // namespace f4m_142b5e0d0

// @f4 0x142b5e0d0
// TESTrackedEvents::`dynamic atexit destructor for 'strPocketsPicked''
namespace f4m_142b5e0e0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPocketsPicked;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Pockets Picked" identifies the static released by TESTrackedEvents_destroy_strPocketsPicked.
void DestroyPocketsPickedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPocketsPicked);
}
}   // namespace f4m_142b5e0e0

// @f4 0x142b5e0e0
// TESTrackedEvents::`dynamic atexit destructor for 'strPower''
namespace f4m_142b5e0f0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPower;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strPower destroys the static string. The paired initializer constructs the "Power" fixed string.
void DestroyPowerString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPower);
}
}   // namespace f4m_142b5e0f0

// @f4 0x142b5e0f0
// TESTrackedEvents::`dynamic atexit destructor for 'strQuest''
namespace f4m_142b5e100 {
extern unsigned char strQuest_f[];
void BSFixedStringCS_dtor(void*);

void TESTrackedEvents_destroy_strQuest()
{
    BSFixedStringCS_dtor(strQuest_f);
}
}   // namespace f4m_142b5e100

// @f4 0x142b5e100
// TESTrackedEvents::`dynamic atexit destructor for 'strQuestsCompleted''
namespace f4m_142b5e110 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Quests Completed" identifies the static released by TESTrackedEvents_destroy_strQuestsCompleted.
void DestroyQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strQuestsCompleted);
}
}   // namespace f4m_142b5e110

// @f4 0x142b5e110
// TESTrackedEvents::`dynamic atexit destructor for 'strRRQuestsCompleted''
namespace f4m_142b5e120 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Railroad Quests Completed" identifies the static released by TESTrackedEvents_destroy_strRRQuestsCompleted.
void DestroyRailroadQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRRQuestsCompleted);
}
}   // namespace f4m_142b5e120

// @f4 0x142b5e120
// TESTrackedEvents::`dynamic atexit destructor for 'strRadAwayTaken''
namespace f4m_142b5e130 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "RadAway Taken" identifies the static released by TESTrackedEvents_destroy_strRadAwayTaken.
void DestroyRadAwayTakenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRadAwayTaken);
}
}   // namespace f4m_142b5e130

// @f4 0x142b5e130
// TESTrackedEvents::`dynamic atexit destructor for 'strRadXTaken''
namespace f4m_142b5e140 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadXTaken;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Rad-X Taken" is the initial value of the static released by TESTrackedEvents_destroy_strRadXTaken.
void DestroyRadXTakenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRadXTaken);
}
}   // namespace f4m_142b5e140

// @f4 0x142b5e140
// TESTrackedEvents::`dynamic atexit destructor for 'strRicochets''
namespace f4m_142b5e150 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRicochets;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strRicochets destroys the static string. The paired initializer constructs the "Ricochets" fixed string.
void DestroyRicochetsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRicochets);
}
}   // namespace f4m_142b5e150

// @f4 0x142b5e150
// TESTrackedEvents::`dynamic atexit destructor for 'strRobotsDisabled''
namespace f4m_142b5e160 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsDisabled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Robots Disabled" identifies the static released by TESTrackedEvents_destroy_strRobotsDisabled.
void DestroyRobotsDisabledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRobotsDisabled);
}
}   // namespace f4m_142b5e160

// @f4 0x142b5e160
// TESTrackedEvents::`dynamic atexit destructor for 'strRobotsImproved''
namespace f4m_142b5e170 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsImproved;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Robots Improved" identifies the static released by TESTrackedEvents_destroy_strRobotsImproved.
void DestroyRobotsImprovedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRobotsImproved);
}
}   // namespace f4m_142b5e170

// @f4 0x142b5e170
// TESTrackedEvents::`dynamic atexit destructor for 'strRobotsKilled''
namespace f4m_142b5e180 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Robots Killed" identifies the static released by TESTrackedEvents_destroy_strRobotsKilled.
void DestroyRobotsKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRobotsKilled);
}
}   // namespace f4m_142b5e180

// @f4 0x142b5e180
// TESTrackedEvents::`dynamic atexit destructor for 'strSanctuary''
namespace f4m_142b5e190 {
extern unsigned char strSanctuary_f[];
void BSFixedStringCS_dtor(void*);

void TESTrackedEvents_destroy_strSanctuary()
{
    BSFixedStringCS_dtor(strSanctuary_f);
}
}   // namespace f4m_142b5e190

// @f4 0x142b5e190
// TESTrackedEvents::`dynamic atexit destructor for 'strSandmanKills''
namespace f4m_142b5e1a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSandmanKills;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Sandman Kills" identifies the static released by TESTrackedEvents_destroy_strSandmanKills.
void DestroySandmanKillsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSandmanKills);
}
}   // namespace f4m_142b5e1a0

// @f4 0x142b5e1a0
// TESTrackedEvents::`dynamic atexit destructor for 'strSideQuestsCompleted''
namespace f4m_142b5e1b0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Side Quests Completed" identifies the static released by TESTrackedEvents_destroy_strSideQuestsCompleted.
void DestroySideQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSideQuestsCompleted);
}
}   // namespace f4m_142b5e1b0

// @f4 0x142b5e1b0
// TESTrackedEvents::`dynamic atexit destructor for 'strSkillBooksRead''
namespace f4m_142b5e1c0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSkillBooksRead;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Skill Books Read" identifies the static released by TESTrackedEvents_destroy_strSkillBooksRead.
void DestroySkillBooksReadString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSkillBooksRead);
}
}   // namespace f4m_142b5e1c0

// @f4 0x142b5e1c0
// TESTrackedEvents::`dynamic atexit destructor for 'strSneakAttacks''
namespace f4m_142b5e1d0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSneakAttacks;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Sneak Attacks" identifies the static released by TESTrackedEvents_destroy_strSneakAttacks.
void DestroySneakAttacksString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSneakAttacks);
}
}   // namespace f4m_142b5e1d0

// @f4 0x142b5e1d0
// TESTrackedEvents::`dynamic atexit destructor for 'strSpeechSuccesses''
namespace f4m_142b5e1e0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSpeechSuccesses;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Speech Successes" identifies the static released by TESTrackedEvents_destroy_strSpeechSuccesses.
void DestroySpeechSuccessesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSpeechSuccesses);
}
}   // namespace f4m_142b5e1e0

// @f4 0x142b5e1e0
// TESTrackedEvents::`dynamic atexit destructor for 'strStimpaksTaken''
namespace f4m_142b5e1f0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Stimpaks Taken" identifies the static released by TESTrackedEvents_destroy_strStimpaksTaken.
void DestroyStimpaksTakenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strStimpaksTaken);
}
}   // namespace f4m_142b5e1f0

// @f4 0x142b5e1f0
// TESTrackedEvents::`dynamic atexit destructor for 'strSupplyLinesCreated''
namespace f4m_142b5e200 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSupplyLinesCreated;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Supply Lines Created" identifies the static released by TESTrackedEvents_destroy_strSupplyLinesCreated.
void DestroySupplyLinesCreatedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSupplyLinesCreated);
}
}   // namespace f4m_142b5e200

// @f4 0x142b5e200
// TESTrackedEvents::`dynamic atexit destructor for 'strSurvivalDenied''
namespace f4m_142b5e210 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Survival Denied" identifies the static released by TESTrackedEvents_destroy_strSurvivalDenied.
void DestroySurvivalDeniedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSurvivalDenied);
}
}   // namespace f4m_142b5e210

// @f4 0x142b5e210
// TESTrackedEvents::`dynamic atexit destructor for 'strSurvivalLevelUps''
namespace f4m_142b5e220 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalLevelUps;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Survival Level-Ups" is the initial value of the static released by TESTrackedEvents_destroy_strSurvivalLevelUps.
void DestroySurvivalLevelUpsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSurvivalLevelUps);
}
}   // namespace f4m_142b5e220

// @f4 0x142b5e220
// TESTrackedEvents::`dynamic atexit destructor for 'strSynthsKilled''
namespace f4m_142b5e230 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Synths Killed" identifies the static released by TESTrackedEvents_destroy_strSynthsKilled.
void DestroySynthsKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSynthsKilled);
}
}   // namespace f4m_142b5e230

// @f4 0x142b5e230
// TESTrackedEvents::`dynamic atexit destructor for 'strTimesAddicted''
namespace f4m_142b5e240 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTimesAddicted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Times Addicted" identifies the static released by TESTrackedEvents_destroy_strTimesAddicted.
void DestroyTimesAddictedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strTimesAddicted);
}
}   // namespace f4m_142b5e240

// @f4 0x142b5e240
// TESTrackedEvents::`dynamic atexit destructor for 'strTrespasses''
namespace f4m_142b5e250 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTrespasses;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING TESTrackedEvents_destroy_strTrespasses destroys the static string. The paired initializer constructs the "Trespasses" fixed string.
void DestroyTrespassesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strTrespasses);
}
}   // namespace f4m_142b5e250

// @f4 0x142b5e250
// TESTrackedEvents::`dynamic atexit destructor for 'strTurretsKilled''
namespace f4m_142b5e260 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTurretsKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Turrets Killed" identifies the static released by TESTrackedEvents_destroy_strTurretsKilled.
void DestroyTurretsKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strTurretsKilled);
}
}   // namespace f4m_142b5e260

// @f4 0x142b5e260
// TESTrackedEvents::`dynamic atexit destructor for 'strWastelandWhispers''
namespace f4m_142b5e270 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWastelandWhispers;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Wasteland Whispers" identifies the static released by TESTrackedEvents_destroy_strWastelandWhispers.
void DestroyWastelandWhispersString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWastelandWhispers);
}
}   // namespace f4m_142b5e270

// @f4 0x142b5e270
// TESTrackedEvents::`dynamic atexit destructor for 'strWater''
namespace f4m_142b5e280 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWater;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Water" is the initial value of the static released by TESTrackedEvents_destroy_strWater.
void TESTrackedEvents_destroy_strWater()
{
    BSFixedString_dtor(&TESTrackedEvents_strWater);
}
}   // namespace f4m_142b5e280

// @f4 0x142b5e280
// TESTrackedEvents::`dynamic atexit destructor for 'strWeaponsDisarmed''
namespace f4m_142b5e290 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsDisarmed;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Weapons Disarmed" identifies the static released by TESTrackedEvents_destroy_strWeaponsDisarmed.
void DestroyWeaponsDisarmedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWeaponsDisarmed);
}
}   // namespace f4m_142b5e290

// @f4 0x142b5e290
// TESTrackedEvents::`dynamic atexit destructor for 'strWeaponsImproved''
namespace f4m_142b5e2a0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsImproved;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Weapons Improved" identifies the static released by TESTrackedEvents_destroy_strWeaponsImproved.
void DestroyWeaponsImprovedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWeaponsImproved);
}
}   // namespace f4m_142b5e2a0

// @f4 0x142b5e2a0
// TESTrackedEvents::`dynamic atexit destructor for 'strWorkshopsUnlocked''
namespace f4m_142b5e2b0 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWorkshopsUnlocked;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Workshops Unlocked" identifies the static released by TESTrackedEvents_destroy_strWorkshopsUnlocked.
void DestroyWorkshopsUnlockedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWorkshopsUnlocked);
}
}   // namespace f4m_142b5e2b0
