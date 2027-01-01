#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESTexture.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

TESTexture::TESTexture() {
    TESTexture::InitializeDataComponent();
}

TESTexture::~TESTexture() {}

void TESTexture::InitializeDataComponent() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 42);
    TextureName = BSFixedString::QEmptyString();
}

void TESTexture::ClearDataComponent() {}

bool TESTexture::IsTextureChunk(CHUNK_ID aChunk) {
    return aChunk == ICON_ID;
}

void TESTexture::CopyComponent(BaseFormComponent *apCopyFC) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 111);
    TESTexture *pTexture = dynamic_cast<TESTexture *>(apCopyFC);
    if (pTexture)
        TextureName = pTexture->TextureName;
}

const char *TESTexture::GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFilename) const {
    return GetAsNormalFile(aOutFilename, TextureName.QString());
}

const char *TESTexture::GetDefaultPath() const {
    return "Textures\\";
}

unsigned int TESTexture::GetTextureNameLength(TESForm *apObj) {
    TESTexture *pTexture = dynamic_cast<TESTexture *>(apObj);
    if (pTexture)
        return pTexture->TextureName.QLength();
    return 0;
}

const char *TESTexture::GetTextureName(TESForm *apObj, TESObjectREFR *apRef) {
    TESTexture *pTexture = dynamic_cast<TESTexture *>(apObj);
    if (!pTexture) {
        const char *pIcon = TESBipedModelForm::GetIcon(apObj, apRef);
        return pIcon ? pIcon : "";
    }
    return pTexture->TextureName.QString();
}

const char *TESTexture::GetMessageIconName(TESForm *apObj, TESObjectREFR *apRef) {
    BGSMessageIcon *pMessageIcon = dynamic_cast<BGSMessageIcon *>(apObj);
    if (!pMessageIcon) {
        const char *pMessageIcon2 = TESBipedModelForm::GetMessageIcon(apObj, apRef);
        return pMessageIcon2 ? pMessageIcon2 : "";
    }
    return pMessageIcon->GetIcon()->TextureName.QString();
}
