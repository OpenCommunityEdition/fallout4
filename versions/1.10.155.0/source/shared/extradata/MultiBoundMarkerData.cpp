#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/fileio/tesfile.h"

MultiBoundMarkerData::MultiBoundMarkerData() {
    HalfExtents = DefHalfExtents;
}

bool MultiBoundMarkerData::Load(TESFile *apFile) {
    if (apFile) {
        if (apFile->GetTESChunk() == XMBO_ID) {
            apFile->GetChunkData(this, 12);
            return true;
        }
    }
    return false;
}

bool MultiBoundMarkerData::Compare(MultiBoundMarkerData *apCompare) {
    if (apCompare && HalfExtents.x == apCompare->HalfExtents.x && HalfExtents.y == apCompare->HalfExtents.y
        && HalfExtents.z == apCompare->HalfExtents.z)
        return false;
    return true;
}

void MultiBoundMarkerData::Copy(MultiBoundMarkerData *apCopy) {
    if (apCopy)
        HalfExtents = apCopy->HalfExtents;
}

bool MultiBoundMarkerData::IsDefault() {
    return HalfExtents == DefHalfExtents;
}

NiNode *MultiBoundMarkerData::DrawMultiBound(MultiBoundMarkerData *apBound) {
    return 0;
}
