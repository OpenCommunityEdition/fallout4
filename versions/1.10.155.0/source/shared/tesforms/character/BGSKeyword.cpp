#include "bscore/bstarray.h"
#include "game/magic/dispeleffect.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/character/bgskeyword.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/tesforms/character/bgskeyword.local.h"

namespace TESFormJSON { void ApplyValues(TESForm *, const Json::Value &); }
namespace TESFormJSON { void CollectValues(const TESForm *, Json::Value &); }
namespace TESFormJSON { void CollectMetaData(Json::Value &); }
#endif

BSTArray<BGSKeyword *, BSTArrayHeapAllocator> BGSKeyword::pTypedKeywordsA[19];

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

namespace {

#ifdef BETAVERSION
void BGSKeywordSerializer::DoApplyValues(BGSKeyword *apKeyword, const Json::Value &arRoot) {
    TESFormJSON::ApplyValues(apKeyword, arRoot);
}

void BGSKeywordSerializer::DoCollectValues(const BGSKeyword *apKeyword, Json::Value &arRoot) {
    TESFormJSON::CollectValues(apKeyword, arRoot);
}

void BGSKeywordSerializer::CollectMetaData(Json::Value &arRoot) {
    Json::Value kValue(Json::nullValue);
    TESFormJSON::CollectMetaData(arRoot);
}
#endif

}  // namespace

namespace BGSKeywordJSON {

#ifdef BETAVERSION
void ApplyValues(BGSKeyword *apKeyword, const Json::Value &arRoot) {
    TESFormJSON::ApplyValues(apKeyword, arRoot);
}

void CollectValues(const BGSKeyword *apKeyword, Json::Value &arRoot) {
    TESFormJSON::CollectValues(apKeyword, arRoot);
}

void BGSKeyword_MetaData(Json::Value &arRoot) {
    Json::Value kValue(Json::nullValue);
    TESFormJSON::CollectMetaData(arRoot);
}
#endif

}  // namespace BGSKeywordJSON
