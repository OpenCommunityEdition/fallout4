#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "shared/fileio/tesfile.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"

void BGSDirectionalAmbientLightingColors::Load(TESFile *apFile) {
    apFile->GetChunkData(this, 32);
}

bool BGSDirectionalAmbientLightingColors::Compare(const BGSDirectionalAmbientLightingColors &aComp) {
    return memcmp(this, &aComp, 32) != 0;
}
