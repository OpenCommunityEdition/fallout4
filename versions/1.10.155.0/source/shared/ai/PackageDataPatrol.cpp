#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/ai/packageeventaction.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void PACK_PATROL_DATA::Endian() {}

TESPatrolPackageData::TESPatrolPackageData() {
    bRepeatable = true;
    bStartAtNearestPoint = false;
}

TESPatrolPackageData::~TESPatrolPackageData() {
}

void TESPatrolPackageData::Copy(TESPackageData *apCopy, TESForm *) {
    TESPatrolPackageData *pcopy = dynamic_cast<TESPatrolPackageData *>(apCopy);
    if (pcopy) {
        bRepeatable = pcopy->bRepeatable;
        bStartAtNearestPoint = pcopy->bStartAtNearestPoint;
    }
}

void TESPatrolPackageData::InitItem(TESForm *) {
}

void TESPatrolPackageData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&bRepeatable, 1, 0);
    apSaveGameBuffer->SaveData(&bStartAtNearestPoint, 1, 0);
}

void TESPatrolPackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&bRepeatable, 1);
    apLoadGameBuffer->LoadData(&bStartAtNearestPoint, 1);
}

PatrolRefData::PatrolRefData() : fTimeAtRef(0.0f) {
}

PatrolRefData::~PatrolRefData() {
}

PatrolRefData::PatrolRefData(const REF_PATROL_DATA &aData) : fTimeAtRef(aData.fTimeAtRef) {
}

void PatrolRefData::InitItem(TESForm *apOwner) {
    OnPatrol.SetType(PEAT_PATROL);
    OnPatrol.InitItem(apOwner);
}

void PatrolRefData::Copy(PatrolRefData *apCopy) {
    fTimeAtRef = apCopy->fTimeAtRef;
    OnPatrol.Copy(&apCopy->OnPatrol);
}

bool PatrolRefData::Compare(PatrolRefData *apCompare) {
    PatrolRefData *a = this;
    PatrolRefData *b = apCompare;
    if (a->OnPatrol.Compare(&b->OnPatrol))
        return true;
    float lhs = a->fTimeAtRef;
    float rhs = b->fTimeAtRef;
    if (lhs != rhs)
        return true;
    return false;
}

TESTopicInfo *PatrolRefData::GetOnPatrolTopicInfo(TESObjectREFR *apSpeaker) const {
    return OnPatrol.GetTopicInfo(apSpeaker);
}
