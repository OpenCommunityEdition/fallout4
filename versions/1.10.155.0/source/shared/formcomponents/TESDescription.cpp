#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesdescription.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgslocalizedstring.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#endif

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESDescription.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

DescriptionReplaceTagsFunc::DescriptionReplaceTagsFunc(const char *apBeginTagFormat, const char *apEndTagFormat) {
    pBeginTagFormat = apBeginTagFormat;
    pEndTagFormat = apEndTagFormat;
}

const char *DescriptionReplaceTagsFunc::operator()(const char *apString, const char *apString2, const char *apString3) {
    cBuffer.Set("", 0);
    cBuffer.SPrintF("%s%s%s", pBeginTagFormat, apString, pEndTagFormat);
    return cBuffer.QString();
}

}  // namespace

TESDescription::TESDescription() {
    uiFileOffset = 0;
    uiChunkOffset = 0;
}

void TESDescription::InitializeDataComponent() {
    uiFileOffset = 0;
    uiChunkOffset = 0;
}

void TESDescription::ClearDataComponent() {}

void TESDescription::LoadDescriptionData(TESDescription *apDesc, TESFile *apFile) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 113);
    if (apDesc && apFile) {
        apDesc->DescriptionText.LoadChunk(*apFile);
        apDesc->uiFileOffset = apFile->GetOffset();
        apDesc->uiChunkOffset = apFile->GetOffsetChunk();
    }
}

void TESDescription::CopyComponent(BaseFormComponent *apCopyFC) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 130);
    TESDescription *pDescription = dynamic_cast<TESDescription *>(apCopyFC);
    if (pDescription) {
        DescriptionText = pDescription->DescriptionText;
        uiFileOffset = pDescription->uiFileOffset;
        uiChunkOffset = pDescription->uiChunkOffset;
    }
}

void TESDescription::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString, const TESForm *apForm) const {
    if (TESDataHandler::QInstance().GetLoadingFiles())
        return;
    if (!apForm)
        apForm = dynamic_cast<const TESForm *>(this);
    LoadDescriptionFromFile(arOutString, apForm);
}

namespace TESDescriptionJSON {

#ifdef BETAVERSION
void ApplyValues(TESDescription *apDescription, const Json::Value &arRoot) {}
#endif

}  // namespace TESDescriptionJSON
