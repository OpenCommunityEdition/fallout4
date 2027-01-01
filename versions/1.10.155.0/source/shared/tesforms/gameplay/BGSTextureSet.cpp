#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Gameplay\\BGSTextureSet.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

void BGSTextureSet::InitItemImpl() {
    GetTexturesFromMaterial();
}

void BGSTextureSet::UnClone3D(TESObjectREFR *apRequester) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 285);
    ClearRequesterHandle(apRequester);
}

TESTexture *BGSTextureSet::GetTESTexture(BGSTextureSet::TexType aeType) {
    if (aeType < TEXTYPE_COUNT)
        return &TexturesA[aeType];
    return 0;
}

BSTextureSet *BGSTextureSet::GetAsShaderTextureSet() {
    if (this)
        return this;
    return 0;
}

BSShaderTextureSet *BGSTextureSet::CreateShaderTextureSet() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 339);
    BSShaderTextureSet *ptexset = new BSShaderTextureSet;
    for (int i = 0; i < 10; ++i) {
        BSShaderProperty::TextureTypeEnum type = static_cast<BSShaderProperty::TextureTypeEnum>(i);
        const char *pfilename = GetTextureFilename(type);
        if (pfilename && *pfilename) {
            char pfullfilename[260];
            BSstrcpy(pfullfilename, 260, "Data\\Textures\\");
            BSstrcat(pfullfilename, 260, pfilename);
            ptexset->SetTextureFilename(type, pfullfilename);
        }
    }
    return ptexset;
}

const char *BGSTextureSet::GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const {
    const char *pretval = 0;
    switch (aiType) {
    case BSShaderProperty::TEXTYPE_DIFFUSE:
        pretval = TexturesA[0].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_NORMAL:
        pretval = TexturesA[1].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_GLOW:
        pretval = TexturesA[2].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_HEIGHT:
        pretval = TexturesA[3].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_ENV:
        pretval = TexturesA[4].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_MULTILAYER:
        pretval = TexturesA[6].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_SMOOTHSPEC:
        pretval = TexturesA[7].GetTextureName();
        break;
    case BSShaderProperty::TEXTYPE_WRINKLES:
        pretval = TexturesA[5].GetTextureName();
        break;
    }
    if (pretval && !*pretval)
        pretval = 0;
    return pretval;
}

const BSFixedString &BGSTextureSet::GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum aiType) const {
    unsigned int uiretIndex;
    switch (aiType) {
    case BSShaderProperty::TEXTYPE_DIFFUSE:
        uiretIndex = 0;
        break;
    case BSShaderProperty::TEXTYPE_NORMAL:
        uiretIndex = 1;
        break;
    case BSShaderProperty::TEXTYPE_GLOW:
        uiretIndex = 2;
        break;
    case BSShaderProperty::TEXTYPE_HEIGHT:
        uiretIndex = 3;
        break;
    case BSShaderProperty::TEXTYPE_ENV:
        uiretIndex = 4;
        break;
    case BSShaderProperty::TEXTYPE_MULTILAYER:
        uiretIndex = 6;
        break;
    case BSShaderProperty::TEXTYPE_SMOOTHSPEC:
        uiretIndex = 7;
        break;
    case BSShaderProperty::TEXTYPE_WRINKLES:
        uiretIndex = 5;
        break;
    default:
        return BSFixedString::QEmptyString();
    }
    return TexturesA[uiretIndex].GetTextureNameFS();
}

#ifndef BETAVERSION
void BGSTextureSet::CreateNullTextureSet() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 534);
    if (!pNullTextureSet) {
        pNullTextureSet = new BGSTextureSet;
        pNullTextureSet->SetFormID(40, true);
        pNullTextureSet->SetFormEditorID("NullTextureSet");
        TESDataHandler::QInstance().AddFormToDataHandler(pNullTextureSet);
    }
}
#endif

void BGSTextureSet::ClearNullTextureSet() {
    pNullTextureSet = 0;
}

BGSTextureSet *BGSTextureSet::GetNullTextureSet() {
    return pNullTextureSet;
}
