#include "shared/extradata/mapmarkerdata.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesfullname.h"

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

bool MapMarkerData::Compare(MapMarkerData *apCompare) {
    if (LocationName.CompareComponent(&apCompare->LocationName))
        return true;
    unsigned char flag1 = cFlags;
    unsigned char flag2 = apCompare->cFlags;
    if (flag1 != flag2)
        return true;
    unsigned short type1 = sType;
    unsigned short type2 = apCompare->sType;
    if (type1 != type2)
        return true;
    return false;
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

void MapMarkerData::SetTravelLoc(bool abVal) {
    if (abVal)
        cFlags |= 2;
    else
        cFlags &= ~0x2;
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
