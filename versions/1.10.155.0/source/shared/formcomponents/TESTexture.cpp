#include "bscore/bsstring.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"

TESTexture::TESTexture() {
    TESTexture::InitializeDataComponent();
}

TESTexture::~TESTexture() {}

void TESTexture::ClearDataComponent() {}

bool TESTexture::IsTextureChunk(CHUNK_ID aChunk) {
    return aChunk == ICON_ID;
}

const char * TESTexture::GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFilename) const {
    return GetAsNormalFile(aOutFilename, TextureName.QString());
}

const char * TESTexture::GetDefaultPath() const {
    return "Textures\\";
}
