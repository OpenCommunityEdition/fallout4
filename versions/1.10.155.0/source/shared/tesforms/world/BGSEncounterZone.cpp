#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"

SettingT<GameSettingCollection> fLevelScalingMult("fLevelScalingMult", 0.6f);

BGSEncounterZone::~BGSEncounterZone() {}

void BGSEncounterZone::SetDetachTime(unsigned int aiVal) {
    GameData.iDetachTime = aiVal;
    AddChange(-2147483648);
}

void BGSEncounterZone::SetZoneLevel(unsigned short aiVal) {
    GameData.sZoneLevel = aiVal;
    AddChange(-2147483648);
}

void BGSEncounterZone::DetermineLevel() {
    if (GameData.sZoneLevel == 0) {
        GameData.sZoneLevel = GetCalcedZoneLevel();
        AddChange(-2147483648);
    }
}

bool BGSEncounterZone::GetLocationCleared() const {
    return Data.pLocation ? Data.pLocation->QLocationCleared() : false;
}

void BGSEncounterZone::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(2)) {
        unsigned char ctempFlags = Data.cFlags & 1;
        if (1 == 1)
            apSaveGameBuffer->SaveData(&ctempFlags, 1, 0);
        else
            apSaveGameBuffer->SaveDataEndian(&ctempFlags, 1, 1, 0);
    }
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(0x80000000))
        apSaveGameBuffer->SaveDataEndian(&GameData, 16, 1, 0);
}

void BGSEncounterZone::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(2)) {
        unsigned char ctempFlags = 0;
        apLoadGameBuffer->LoadData(&ctempFlags, 1);
    }
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(0x80000000))
        apLoadGameBuffer->LoadData(reinterpret_cast<bool *>(&GameData), 16);
}
