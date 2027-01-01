#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/testexture.h"

void BGSMessageIcon::LoadMessageIcon(BGSMessageIcon *apIcon, TESFile *apFile) {
    TESTexture::LoadTextureChunk(&apIcon->Icon, apFile);
}
