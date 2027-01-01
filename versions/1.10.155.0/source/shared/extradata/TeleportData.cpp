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

void DoorTeleportData::Copy(DoorTeleportData *apCopy) {
    hLinkedDoor = apCopy->hLinkedDoor;
    pTransitionCell = apCopy->pTransitionCell;
    position = apCopy->position;
    rotation = apCopy->rotation;
    cFlags = apCopy->cFlags;
}

bool DoorTeleportData::Compare(DoorTeleportData *apCompare) {
    if (hLinkedDoor != apCompare->hLinkedDoor || pTransitionCell != apCompare->pTransitionCell || position.x != apCompare->position.x
        || position.y != apCompare->position.y || position.z != apCompare->position.z || rotation.x != apCompare->rotation.x
        || rotation.y != apCompare->rotation.y || rotation.z != apCompare->rotation.z)
        return true;
    if (cFlags != apCompare->cFlags)
        return true;
    return false;
}

void DoorTeleportData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&position, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&rotation, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&cFlags, 1, 1);
    apLoadGameBuffer->LoadFormID(hLinkedDoor);
}
