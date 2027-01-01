#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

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
