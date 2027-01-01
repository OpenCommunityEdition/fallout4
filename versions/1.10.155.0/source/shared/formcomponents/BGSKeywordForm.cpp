#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgskeywordform.local.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"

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

void BGSKeywordForm::InitComponent(TESForm *apOwner) {}

namespace {

FindKeywordFTor::FindKeywordFTor(const BGSKeyword *apKeyword) : pKeyword(apKeyword), uiIndex(0xFFFFFFFF), uiRunningIndex(0) {}

}  // namespace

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

IKeywordFormBase::~IKeywordFormBase() {}
