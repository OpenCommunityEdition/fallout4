#pragma once
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\savegame\\BGSSaveLoadGlobalData.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSaveLoadFile;

class BGSSaveLoadGlobalData {
public:
    enum GLOBAL_DATA {
        GLOBAL_DATA_INITIAL_START,
        GLOBAL_DATA_MISC_STATS = 0,
        GLOBAL_DATA_LOCATION,
        GLOBAL_DATA_TES,
        GLOBAL_DATA_GLOBALS,
        GLOBAL_DATA_CREATEDOBJECTS,
        GLOBAL_DATA_EFFECTS,
        GLOBAL_DATA_WEATHER,
        GLOBAL_DATA_AUDIO,
        GLOBAL_DATA_SKYCELLS,
        GLOBAL_DATA_INPUT_ENABLE,
        GLOBAL_DATA_STORYTELLER,
        GLOBAL_DATA_RESERVED_IDS,
        GLOBAL_DATA_INITIAL_END,
        GLOBAL_DATA_INITIAL_COUNT = 12,
        GLOBAL_DATA_STANDARD_START = 100,
        GLOBAL_DATA_PROCESS_LISTS = 100,
        GLOBAL_DATA_COMBAT,
        GLOBAL_DATA_INTERFACE,
        GLOBAL_DATA_ACTOR_CAUSES,
        GLOBAL_DATA_DETECTION_MANAGER,
        GLOBAL_DATA_LOCATION_METADATA,
        GLOBAL_DATA_QUESTSTATICDATA,
        GLOBAL_DATA_ATTRACTION_OBJECT_LOS,
        GLOBAL_DATA_ANIMATION,
        GLOBAL_DATA_PLAYER_CONTROLS,
        GLOBAL_DATA_STORY_EVENT_MANAGER,
        GLOBAL_DATA_INGREDIENT_SHARED,
        GLOBAL_DATA_MENU_CONTROLS,
        GLOBAL_DATA_MENU_TOPIC_MANAGER,
        GLOBAL_DATA_SCENE_FILLERS,
        GLOBAL_DATA_RANGE_FORMATIONS,
        GLOBAL_DATA_ANIM_OBJECTS,
        GLOBAL_DATA_RADIO_MANAGER,
        GLOBAL_DATA_STANDARD_END,
        GLOBAL_DATA_STANDARD_COUNT = 18,
        GLOBAL_DATA_FINAL_START = 1000,
        GLOBAL_DATA_TEMP_EFFECTS = 1000,
        GLOBAL_DATA_PAPYRUS,
        GLOBAL_DATA_ANIM_OBJECTS_ANIMATION,
        GLOBAL_DATA_TIMER,
        GLOBAL_DATA_SYNC_ANIM,
        GLOBAL_DATA_MAIN,
        GLOBAL_DATA_TES_TOPIC_INFO,
        GLOBAL_DATA_EXPLOSIONMANAGER,
        GLOBAL_DATA_FINAL_END,
        GLOBAL_DATA_FINAL_COUNT = 8,
    };

    static unsigned int SaveInitialGlobalData(BGSSaveLoadFile *apFile) {
        return SaveGlobalDataRange(apFile, GLOBAL_DATA_INITIAL_START, GLOBAL_DATA_INITIAL_END);
    }

    static unsigned int SaveStandardGlobalData(BGSSaveLoadFile *apFile) {
        return SaveGlobalDataRange(apFile, GLOBAL_DATA_STANDARD_START, GLOBAL_DATA_STANDARD_END);
    }

    static unsigned int SaveFinalGlobalData(BGSSaveLoadFile *apFile) {
        return SaveGlobalDataRange(apFile, GLOBAL_DATA_FINAL_START, GLOBAL_DATA_FINAL_END);
    }

    static unsigned int SaveGlobalDataRange(BGSSaveLoadFile *apFile, unsigned int auiStart, unsigned int auiEnd);
    static bool SaveGlobalData(unsigned int auiGlobalDataType, BGSSaveLoadFile *apSaveGameBuffer);
    static bool SaveGlobalData(unsigned int auiGlobalDataType, BGSSaveGameBuffer *apSaveGameBuffer);
    static bool LoadGlobalData(unsigned int apFile, BGSSaveLoadFile *auiCount);
    static bool LoadGlobalData(unsigned int apFile, BGSLoadGameBuffer *auiCount);
    static void LoadGlobalData(BGSSaveLoadFile *apFile, unsigned int auiCount);
    static void InitInitialGlobalData() { InitGlobalDataRange(0, 12); }
    static void InitStandardGlobalData() { InitGlobalDataRange(GLOBAL_DATA_STANDARD_START, GLOBAL_DATA_STANDARD_END); }
    static void InitGlobalDataRange(unsigned int auiStart, unsigned int auiEnd);
    static bool InitGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer);
    static void FinishLoadInitialGlobalData() { FinishLoadGlobalDataRange(0, 12); }

    static void FinishLoadStandardGlobalData() {
        FinishLoadGlobalDataRange(GLOBAL_DATA_STANDARD_START, GLOBAL_DATA_STANDARD_END);
    }

    static void FinishLoadFinalGlobalData() {
        FinishLoadGlobalDataRange(GLOBAL_DATA_FINAL_START, GLOBAL_DATA_FINAL_END);
    }

    static void FinishLoadGlobalDataRange(unsigned int auiStart, unsigned int auiEnd);
    static bool FinishLoadGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer);
    static bool RevertGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer, bool abFullRevert);
    static void RevertGlobalData(bool abFullRevert);
    static void RevertGlobalDataRange(unsigned int auiStart, unsigned int auiEnd, bool abFullRevert);

    static const char *GetGlobalDataName(unsigned int auiType) {
        BSASSERT(114, auiType < GLOBAL_DATA_FINAL_COUNT, "auiType < GLOBAL_DATA_FINAL_COUNT");
        if (auiType >= GLOBAL_DATA_FINAL_START)
            return pGlobalDataFinalNames[auiType - GLOBAL_DATA_FINAL_START];
        if (auiType >= GLOBAL_DATA_STANDARD_START)
            return pGlobalDataStandardNames[auiType - GLOBAL_DATA_STANDARD_START];
        return pGlobalDataInitialNames[auiType];
    }

protected:
    static void SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadLocationData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void SaveGlobals(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadGlobals(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertGlobals();
    static void SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadEffects(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertEffects();
    static const char *pGlobalDataInitialNames[12];
    static const char *pGlobalDataStandardNames[18];
    static const char *pGlobalDataFinalNames[8];
};
