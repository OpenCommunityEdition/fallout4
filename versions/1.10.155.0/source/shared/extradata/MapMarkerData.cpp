#include "shared/extradata/mapmarkerdata.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesfullname.h"

MapMarkerData::MapMarkerData() : cFlags(0), cOriginalFlags(0), sType(0) {}

MapMarkerData::~MapMarkerData() {}

bool MapMarkerData::Load(TESFile *apFile) {
    if (!apFile || apFile->GetTESChunk() != XMRK_ID || !apFile->NextChunk())
        return false;
    if (apFile->GetTESChunk() == FNAM_ID) {
        apFile->GetChunkData(&cFlags, 1);
        cOriginalFlags = cFlags;
        if (!apFile->NextChunk())
            return false;
    }
    if (apFile->GetTESChunk() != FULL_ID)
        return false;
    TESFullName::LoadFullNameChunk(&LocationName, apFile);
    if (!apFile->NextChunk() || apFile->GetTESChunk() != TNAM_ID)
        return false;
    apFile->GetChunkData(&sType, 2);
    return true;
}

bool MapMarkerData::GetVisible() const {
    if (cFlags & 1)
        return true;
    return false;
}

void MapMarkerData::SetVisible(bool abVal) {
    if (abVal)
        cFlags |= 1;
    else
        cFlags &= ~0x1;
}

bool MapMarkerData::GetTravelLoc() const {
    return (cFlags & 2) ? true : false;
}

void MapMarkerData::SetTravelLoc(bool abVal) {
    if (abVal)
        cFlags |= 2;
    else
        cFlags &= ~0x2;
}

bool MapMarkerData::GetHidden() const {
    return (cFlags & 4) ? true : false;
}

void MapMarkerData::SetHidden(bool abVal) {
    if (abVal)
        cFlags |= 4;
    else
        cFlags &= ~0x4;
}

MARKER_TYPE MapMarkerData::GetMarkerType() const {
    return static_cast<MARKER_TYPE>(sType);
}

void MapMarkerData::SetMarkerType(MARKER_TYPE aVal) {
    sType = static_cast<unsigned char>(aVal);
}
