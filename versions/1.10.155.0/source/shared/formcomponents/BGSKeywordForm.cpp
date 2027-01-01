#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"

namespace { unsigned int KeywordIndex(const BGSKeywordForm &, const BGSKeyword *); }

BGSKeywordForm::BGSKeywordForm() : pKeywordsA(0), uiNumKeywords(0) {}

void BGSKeywordForm::InitializeDataComponent() {}

void BGSKeywordForm::ClearDataComponent() {
    ClearAllKeywords();
}

void BGSKeywordForm::InitComponent(TESForm *apOwner) {}

void BGSKeywordForm::RemoveKeyword(BGSKeyword *apKeyword) {
    if (apKeyword) {
        unsigned int uiKeywordIndex = KeywordIndex(*this, apKeyword);
        if (uiKeywordIndex != 0xFFFFFFFF) {
            pKeywordsA[uiKeywordIndex] = pKeywordsA[uiNumKeywords + -1];
            --uiNumKeywords;
        }
    }
}

BGSKeywordForm * BGSKeywordForm::GetFormAsKeywordForm(TESForm *apForm) {
    return const_cast<BGSKeywordForm *>(GetFormAsKeywordFormConst(apForm));
}

IKeywordFormBase::~IKeywordFormBase() {}
