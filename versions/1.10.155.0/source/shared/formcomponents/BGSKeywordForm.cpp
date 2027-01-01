#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgskeywordform.local.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsmod_property.h"

namespace { unsigned int KeywordIndex(const BGSKeywordForm &, const BGSKeyword *); }

BGSKeywordForm::BGSKeywordForm() : pKeywordsA(0), uiNumKeywords(0) {}

BGSKeywordForm::~BGSKeywordForm() {
    BGSKeyword **pData = pKeywordsA;
    if (pData)
        delete[] pData;
}

void BGSKeywordForm::InitializeDataComponent() {}

void BGSKeywordForm::ClearDataComponent() {
    ClearAllKeywords();
}

void BGSKeywordForm::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSKeywordForm *pcopy = dynamic_cast<BGSKeywordForm *>(apCopyFC);
    if (pcopy) {
        ClearAllKeywords();
        uiNumKeywords = pcopy->uiNumKeywords;
        if (uiNumKeywords) {
            pKeywordsA = new BGSKeyword *[uiNumKeywords];
            for (unsigned int i = 0; i < uiNumKeywords; ++i)
                pKeywordsA[i] = pcopy->pKeywordsA[i];
        }
    }
}

void BGSKeywordForm::InitComponent(TESForm *apOwner) {}

namespace {

FindKeywordFTor::FindKeywordFTor(const BGSKeyword *apKeyword) : pKeyword(apKeyword), uiIndex(0xFFFFFFFF), uiRunningIndex(0) {}

}  // namespace

const BGSKeywordForm *BGSKeywordForm::GetInstanceKeywordData(const TBO_InstanceData *apData) const {
    const BGSKeywordForm *pkeywords = apData ? apData->GetKeywordData() : nullptr;
    return pkeywords ? pkeywords : this;
}

void BGSKeywordForm::AddKeyword(BGSKeyword *apKeyword) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\BGSKeywordForm.cpp", 255);
    if (apKeyword && !ContainsKeyword(apKeyword)) {
        BGSKeyword **pnewkeywords = new BGSKeyword *[uiNumKeywords + 1];
        for (unsigned int i = 0; i < uiNumKeywords; ++i)
            pnewkeywords[i] = pKeywordsA[i];
        pnewkeywords[uiNumKeywords] = apKeyword;
        delete[] pKeywordsA;
        pKeywordsA = pnewkeywords;
        ++uiNumKeywords;
    }
}

void BGSKeywordForm::RemoveKeyword(BGSKeyword *apKeyword) {
    if (apKeyword) {
        unsigned int uiKeywordIndex = KeywordIndex(*this, apKeyword);
        if (uiKeywordIndex != 0xFFFFFFFF) {
            pKeywordsA[uiKeywordIndex] = pKeywordsA[uiNumKeywords + -1];
            --uiNumKeywords;
        }
    }
}

void BGSKeywordForm::ClearAllKeywords() {
    AutoMemContext tempMemContext34(MC_GAME_FORMS, false, __FILE__, __LINE__);
    BGSKeyword **block = pKeywordsA;
    if (block) {
        delete[] block;
        pKeywordsA = 0;
    }
    uiNumKeywords = 0;
}

BGSKeywordForm *BGSKeywordForm::GetFormAsKeywordForm(TESForm *apForm) {
    return const_cast<BGSKeywordForm *>(GetFormAsKeywordFormConst(apForm));
}

void BGSKeywordForm::ModKeywords(TBO_InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char) {
    TESForm *pform = arMod.GetForm(0);
    if (pform && pform->GetFormType() == KYWD_ID) {
        BGSKeyword *pkeyword = static_cast<BGSKeyword *>(pform);
        BGSKeywordForm *pkeywords = arData.GetKeywordData();
        if (!pkeywords && arMod.QOp() != BGSMod::Property::OP_REM) {
            arData.CreateKeywordData();
            pkeywords = arData.GetKeywordData();
            BGSKeywordForm *porigkeywords = GetFormAsKeywordForm(const_cast<TESBoundObject *>(apObj));
            if (porigkeywords) {
                pkeywords->CopyComponent(porigkeywords);
                if (apObj->GetFormType() == NPC__ID) {
                    TESRace *prace = static_cast<const TESNPC *>(apObj)->GetFormRace();
                    if (prace) {
                        prace->ForEachKeyword([=](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                            if (apKeyword)
                                pkeywords->AddKeyword(apKeyword);
                            return BSContainer::Continue;
                        });
                    }
                }
            }
        }
        if (pkeywords) {
            switch (arMod.QOp()) {
            case BGSMod::Property::OP_SET:
                pkeywords->ClearAllKeywords();
            case BGSMod::Property::OP_ADD:
                pkeywords->AddKeyword(pkeyword);
                break;
            case BGSMod::Property::OP_REM:
                pkeywords->RemoveKeyword(pkeyword);
                break;
            default:
                BSWARNING("Encountered invalid property operation for keyword.  Operation: %d.  Keyword form: %08X", arMod.QOp(),
                          pform->GetFormID());
                break;
            }
            if (pkeywords->IsEmpty())
                arData.DeleteKeywordData();
        }
    }
}

IKeywordFormBase::~IKeywordFormBase() {}
