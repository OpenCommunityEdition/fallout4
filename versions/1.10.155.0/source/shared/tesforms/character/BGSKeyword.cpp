#include "bscore/bstarray.h"
#include "game/magic/dispeleffect.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/character/bgskeyword.h"

BGSKeyword::~BGSKeyword() {
    BGSKeyword::ClearData();
}

void BGSKeyword::InitializeData() {
    TESForm::InitializeData();
}

const char *BGSKeyword::GetDisplayName() const {
    return TESFullName::GetFullName(this);
}

BGSKeyword *BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KeywordType aeType, unsigned short aIndex) {
    if (aeType >= ComponentTechLevel && aeType <= DispelEffect && aIndex < pTypedKeywordsA[aeType].QSize())
        return pTypedKeywordsA[aeType][aIndex];
    return 0;
}

bool BGSKeyword::IsType(BGSKeyword::KeywordType aeType) const {
    return GetIndexForTypedKeyword(this, aeType) != 0xFFFF;
}
