#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> bAllowTransitionCells("bAllowTransitionCells:General", true);

DoorTeleportData::~DoorTeleportData() {
}

void DoorTeleportData::SetConnectedCellsPublic(TESObjectREFR *apDoorRef, bool abIsPublic) {
    if (apDoorRef) {
        TESObjectCELL *pcell = GetTeleportCell();
        if (pcell) {
            if (pcell->GetOwner()) {
                pcell->SetTempPublic(abIsPublic);
                pcell->SetWarnToLeave(false);
            }
        }
        TESObjectCELL *pObjectCELL = apDoorRef->GetParentCell();
        if (pObjectCELL) {
            if (pObjectCELL->GetOwner()) {
                pObjectCELL->SetTempPublic(abIsPublic);
                pObjectCELL->SetWarnToLeave(false);
            }
        }
    }
}

const NiPoint3 &DoorTeleportData::GetTeleportPosition() {
    return position;
}

const NiPoint3 &DoorTeleportData::GetTeleportRotation() {
    return rotation;
}

void DoorTeleportData::SetTeleportPosition(const NiPoint3 &aTeleportPos) {
    position = aTeleportPos;
}

void DoorTeleportData::SetTeleportRotation(const NiPoint3 &aTeleportRot) {
    rotation = aTeleportRot;
}

void DoorTeleportData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&position), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&rotation), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<bool *>(&cFlags), 1);
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hLinkedDoor);
}
