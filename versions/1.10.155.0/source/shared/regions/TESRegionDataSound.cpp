#include "shared/regions/tesregiondatasound.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

bool TESRegionDataSound::SetMusicType(BGSMusicType *apType) {
    if (apType != pMusicType) {
        pMusicType = apType;
        return true;
    }
    return false;
}
