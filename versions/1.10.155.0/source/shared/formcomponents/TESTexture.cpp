#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/world/tesobjectrefr.h"

TESTexture::TESTexture() {
    TESTexture::InitializeDataComponent();
}

TESTexture::~TESTexture() {}

void TESTexture::ClearDataComponent() {}

bool TESTexture::IsTextureChunk(CHUNK_ID aChunk) {
    return aChunk == ICON_ID;
}

void TESTexture::CopyComponent(BaseFormComponent *apCopyFC) {
    AutoMemContext tempMemContext33(MC_GAME_FORMS, false, __FILE__, __LINE__);
    TESTexture *pcopy = dynamic_cast<TESTexture *>(apCopyFC);
    if (pcopy)
        TextureName = pcopy->TextureName;
}

const char *TESTexture::GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFilename) const {
    return GetAsNormalFile(aOutFilename, TextureName.QString());
}

const char *TESTexture::GetDefaultPath() const {
    return "Textures\\";
}

const char *TESTexture::GetTextureName(TESForm *apObj, TESObjectREFR *apRef) {
    TESTexture *ptexture = dynamic_cast<TESTexture *>(apObj);
    if (!ptexture) {
        const char *piconFilename = TESBipedModelForm::GetIcon(apObj, apRef);
        return piconFilename ? piconFilename : "";
    }
    return ptexture->TextureName.QString();
}
