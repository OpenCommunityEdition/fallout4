#include "bscore/bsttuple.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocation.local.h"
#include "shared/tesforms/world/bgslocationreftype.h"

RefTypeFlagCheckCounter::RefTypeFlagCheckCounter(BGSLocation *apLoc, BGSListForm *apTypeList, BGSLocationRefType *apType, SpecialRefMetaData::FLAG aeFlag, bool abValue, bool abIgnoreDisabled) : pOwnerLoc(apLoc), pSearchList(apTypeList), pSearchType(apType), eSearchFlag(aeFlag), bSearchValue(abValue), bIgnoreDisabled(abIgnoreDisabled), uiFoundCount(0), uiTotalCount(0) {}

unsigned int RefTypeFlagCheckCounter::QFoundCount() {
    return uiFoundCount;
}

unsigned int RefTypeFlagCheckCounter::QTotalCount() {
    return uiTotalCount;
}

KeywordDataFinder::KeywordDataFinder(BGSKeyword *apKeyword) : pKeyword(apKeyword), pFoundData(0) {}

BGSLocation::KEYWORD_DATA *KeywordDataFinder::QFoundData() {
    return pFoundData;
}

namespace {

void MakeLocPair(const BGSLocation &arLoc1, const BGSLocation &arLoc2, BSTTuple<unsigned int, unsigned int> &arPair) {
    if (arLoc1.GetFormID() > arLoc2.GetFormID()) {
        arPair.First = arLoc1.GetFormID();
        arPair.Second = arLoc2.GetFormID();
    } else {
        arPair.First = arLoc2.GetFormID();
        arPair.Second = arLoc1.GetFormID();
    }
}

}  // namespace
