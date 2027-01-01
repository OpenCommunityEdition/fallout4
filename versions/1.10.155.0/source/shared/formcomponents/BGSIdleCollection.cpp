#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "game/ai/actor.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace LoadBGSIdleCollectionHelper {
void LoadIdleArray(TESFile *apFile, unsigned char acIdleCount, TESIdleForm **&arpIdleArray);
}

BGSIdleCollection::BGSIdleCollection() : cIdleFlags(0), cIdleCount(0), pIdleArray(0), fTimerCheckForIdle(0.0f) {}

BGSIdleCollection::~BGSIdleCollection() {
    BGSIdleCollection::ClearDataComponent();
}

void BGSIdleCollection::InitializeDataComponent() {
    cIdleFlags = 0;
    cIdleCount = 0;
    pIdleArray = 0;
    fTimerCheckForIdle = 0.0f;
}

void BGSIdleCollection::CopyComponent(BaseFormComponent *apCopyFC) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\BGSIdleCollection.cpp", 87);
    BGSIdleCollection *pcopy = dynamic_cast<BGSIdleCollection *>(apCopyFC);
    if (pcopy) {
        cIdleFlags = pcopy->cIdleFlags;

        delete[] pIdleArray;
        pIdleArray = nullptr;
        cIdleCount = 0;

        if (pcopy->cIdleCount) {
            pIdleArray = new TESIdleForm *[pcopy->cIdleCount];
            memcpy(pIdleArray, pcopy->pIdleArray, pcopy->cIdleCount * sizeof(TESIdleForm *));
            cIdleCount = pcopy->cIdleCount;
        }
        fTimerCheckForIdle = pcopy->fTimerCheckForIdle;
    }
}

void BGSIdleCollection::InitComponent(TESForm *apOwner) {
#ifdef BETAVERSION
    if (cIdleFlags & ICF_OLD_PICKCONDITIONS) {
        cIdleFlags &= ~ICF_OLD_PICKCONDITIONS;
        BSWARNING(WARN_MASTERFILE, "Idle collection on form '%s' (%08X) contains old condition pick type. Resetting to random.",
                  apOwner->GetFormEditorID(), apOwner->GetFormID());
    }
#endif

    for (unsigned int i = 0; i < cIdleCount; ++i) {
        unsigned int iid = *reinterpret_cast<unsigned int *>(&pIdleArray[i]);
        TESForm::AddCompileIndex(iid, apOwner->GetFile(-1));
        TESIdleForm *pidle = dynamic_cast<TESIdleForm *>(TESForm::GetFormByNumericID(iid));
        if (pidle) {
            if (pidle->CheckIdleEvent()) {
                pIdleArray[i] = pidle;
            } else {
                BSWARNING(WARN_MASTERFILE, "MBGSIdleCollection has an idle '%s' without an animation event on form '%s' (%08X).",
                          pidle->GetFormEditorID(), apOwner->GetFormEditorID(), apOwner->GetFormID());
                RemoveIdleAtIndex(i);
                --i;
            }
        } else {
            BSWARNING(WARN_MASTERFILE, "Unable to find Idle (%08X) on form '%s' (%08X).", iid, apOwner->GetFormEditorID(),
                      apOwner->GetFormID());
            RemoveIdleAtIndex(i);
            --i;
        }
    }
}

void BGSIdleCollection::Load(TESFile *apFile) {
    CHUNK_ID chunkid = apFile->GetTESChunk();
    if (IsValidChunk(chunkid)) {
        switch (chunkid) {
        case IDLF_ID:
            apFile->GetChunkData(&cIdleFlags, sizeof(cIdleFlags));
            break;
        case IDLC_ID: {
            AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\BGSIdleCollection.cpp", 231);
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
        }
    }
}

bool BGSIdleCollection::IsValidChunk(CHUNK_ID aeChunk) {
    switch (aeChunk) {
    case IDLF_ID:
    case IDLA_ID:
    case IDLB_ID:
    case IDLC_ID:
    case IDLN_ID:
    case IDLT_ID:
        return true;
    default:
        return false;
    }
}

BGSIdleCollection::PICK_TYPE BGSIdleCollection::GetPickType() {
    return static_cast<BGSIdleCollection::PICK_TYPE>(cIdleFlags & 1);
}

void BGSIdleCollection::SetPickType(BGSIdleCollection::PICK_TYPE aeType) {
    cIdleFlags &= ~0x3;
    unsigned char flags = cIdleFlags;
    switch (aeType) {
    case SEQUENCE:
        flags |= 1;
        cIdleFlags = flags;
        break;
    default:
        break;
    }
}

void BGSIdleCollection::InsertIdleAtIndex(TESIdleForm *apIdle, unsigned int aiIndex) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\BGSIdleCollection.cpp", 284);
    if (apIdle) {
        if (!cIdleCount) {
            cIdleCount = 1;
            pIdleArray = new TESIdleForm *[1];
            pIdleArray[0] = apIdle;
        } else {
            ++cIdleCount;
            unsigned int max = cIdleCount - 1;
            if (aiIndex > max)
                aiIndex = max;

            TESIdleForm **parray = new TESIdleForm *[cIdleCount];
            if (aiIndex)
                memcpy(parray, pIdleArray, aiIndex * sizeof(TESIdleForm *));
            parray[aiIndex] = apIdle;
            unsigned int icopycount = cIdleCount - aiIndex - 1;
            if (icopycount)
                memcpy(&parray[aiIndex + 1], &pIdleArray[aiIndex], icopycount * sizeof(TESIdleForm *));
            delete[] pIdleArray;
            pIdleArray = parray;
        }
    }
}

void BGSIdleCollection::RemoveIdleAtIndex(unsigned int aiIndex) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\BGSIdleCollection.cpp", 333);
    if (aiIndex < cIdleCount) {
        if (cIdleCount == 1) {
            cIdleCount = 0;
            delete[] pIdleArray;
            pIdleArray = nullptr;
        } else {
            --cIdleCount;
            TESIdleForm **parray = new TESIdleForm *[cIdleCount];
            int icopycount = aiIndex;
            if (icopycount > 0)
                memcpy(parray, pIdleArray, icopycount * sizeof(TESIdleForm *));
            icopycount = cIdleCount - aiIndex;
            if (icopycount > 0)
                memcpy(&parray[aiIndex], &pIdleArray[aiIndex + 1], icopycount * sizeof(TESIdleForm *));
            delete[] pIdleArray;
            pIdleArray = parray;
        }
    }
}

void BGSIdleCollection::SwapIdles(unsigned int aiIndex1, unsigned int aiIndex2) {
    if (aiIndex1 < cIdleCount) {
        if (aiIndex2 < cIdleCount) {
            TESIdleForm *pIdleForm = pIdleArray[aiIndex1];
            pIdleArray[aiIndex1] = pIdleArray[aiIndex2];
            pIdleArray[aiIndex2] = pIdleForm;
        }
    }
}

bool BGSIdleCollection::HasIdleForActor(Actor *apActor, TESObjectREFR *apTargetRef) {
    bool bFound = !cIdleCount;
    if (apActor) {
        for (int i = 0; i < cIdleCount && !bFound; ++i) {
            TESIdleForm *pidle = pIdleArray[i];
            if (pidle && apActor->CanUseIdle(pidle)) {
                if (pidle->CheckConditions(apActor, apTargetRef, true))
                    bFound = true;
            }
        }
    }
    return bFound;
}

unsigned int BGSIdleCollection::GetIdlesForActor(Actor *apActor, TESObjectREFR *apTargetRef, BSScrapArray<TESIdleForm *> *apOutIdleArray) {
    unsigned int iidlecount = 0;
    while (apActor) {
        for (int i = 0; i < cIdleCount; ++i) {
            TESIdleForm *pidle = pIdleArray[i];
            if (!pidle)
                continue;
            if (!apActor->CanUseIdle(pidle))
                continue;
            if (!pidle->CheckConditions(apActor, apTargetRef, true))
                continue;
            if (apOutIdleArray) {
                unsigned int iindex = apOutIdleArray->QAllocSize();
                (*apOutIdleArray).Add(pidle);
            }
            ++iidlecount;
        }
        break;
    }
    return iidlecount;
}
