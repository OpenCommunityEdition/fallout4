#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/objects/bgslensflaresprite.h"

bool BGSLensFlareSprite::Load(TESFile *apFile) {
    if (apFile->GetTESChunk() == DNAM_ID)
        apFile->NextChunk();
    if (apFile->GetTESChunk() == FNAM_ID) {
        TESTexture::LoadTextureChunk(&SpriteTexture, apFile);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == LFSD_ID) {
        apFile->GetChunkDataStructStream(*reinterpret_cast<BGSLensFlareSpriteData *>(&Data));
        apFile->NextChunk();
    }
    return true;
}
