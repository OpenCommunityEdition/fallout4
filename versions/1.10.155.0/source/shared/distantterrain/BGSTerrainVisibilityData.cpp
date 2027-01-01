#include "bscore/bsbitfield.h"
#include "shared/distantterrain/bgsterrainvisibilitydata.h"

BGSTerrainVisibilityData::BGSTerrainVisibilityData(BSBitField<BSBitFieldHeapAllocator> *pVisibilityBits) {
    pVisData = pVisibilityBits;
}
