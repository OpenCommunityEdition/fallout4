#include "bscore/memorycontexttracker.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/bgsidlemarker.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace LoadBGSIdleCollectionHelper {
void LoadIdleArray(TESFile *apFile, unsigned char acIdleCount, TESIdleForm **&arpIdleArray);
}

BGSIdleMarker::BGSIdleMarker() {
    SetFormType(IDLM_ID);
    pAnimArchType = 0;
    pFlavorAnim = 0;
}

BGSIdleMarker::~BGSIdleMarker() {}

#ifndef BETAVERSION
bool BGSIdleMarker::Load(TESFile *apFile) {
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk()) {
        switch (chunkid) {
        case EDID_ID: {
            AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\TESForms\\Character\\BGSIdleMarker.cpp", 86);
            MemoryManager::AutoScrapBuffer buffer(apFile->GetChunkSize(), 8);
            char *pMessage = static_cast<char *>(buffer.QPtr());
            apFile->GetChunkData(pMessage, apFile->GetChunkSize());
            SetFormEditorID(pMessage);
            break;
        }
        case VMAD_ID:
            LoadVMData(apFile);
            break;
        case OBND_ID:
            LoadObjectBound(apFile);
            break;
        case PTRN_ID:
            LoadPreviewTransform(apFile);
            break;
        case STCP_ID:
            LoadSoundTagComponent(apFile);
            break;
        case OBTE_ID:
        case OBML_ID:
        case OBLT_ID: {
            BGSMod::Template::Items *ptemplate = GetObjectTemplate();
            if (ptemplate)
                ptemplate->Load(apFile);
            break;
        }
        case MODL_ID:
        case MODT_ID:
            TESModel::LoadModelChunk(this, apFile);
            break;
        case KSIZ_ID:
            BGSKeywordForm::Load(apFile);
            break;
        case IDLF_ID:
            apFile->GetChunkData(&cIdleFlags, sizeof(cIdleFlags));
            break;
        case IDLC_ID: {
            AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\TESForms\\Character\\BGSIdleMarker.cpp", 89);
            if (apFile->GetChunkSize() == sizeof(cIdleCount)) {
                apFile->GetChunkData(&cIdleCount, sizeof(cIdleCount));
            } else {
                unsigned int icount = 0;
                apFile->GetChunkData(icount);
                cIdleCount = static_cast<unsigned char>(icount);
            }
            if (cIdleCount) {
                if (pIdleArray)
                    delete[] pIdleArray;
                pIdleArray = new TESIdleForm *[cIdleCount];
                memset(pIdleArray, 0, cIdleCount * sizeof(TESIdleForm *));
            }
            break;
        }
        case IDLA_ID:
            LoadBGSIdleCollectionHelper::LoadIdleArray(apFile, cIdleCount, pIdleArray);
            break;
        case IDLT_ID:
            apFile->GetChunkData(fTimerCheckForIdle);
            break;
        case PNAM_ID: {
            unsigned int uitmpID = 0;
            apFile->GetChunkData(uitmpID);
            pAnimArchType = reinterpret_cast<BGSKeyword *>(static_cast<size_t>(uitmpID));
            break;
        }
        case QNAM_ID: {
            unsigned int uitmpID = 0;
            apFile->GetChunkData(uitmpID);
            pFlavorAnim = reinterpret_cast<BGSKeyword *>(static_cast<size_t>(uitmpID));
            break;
        }
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}
#endif

void BGSIdleMarker::UnClone3D(TESObjectREFR *apRequester) {
    ClearRequesterHandle(apRequester);
}
