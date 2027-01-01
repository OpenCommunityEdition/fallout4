#include "bscore/memorymanager.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/tesforms/character/bgskeyword.h"

BGSMod::Template::Items::~Items() {
    BGSMod::Template::Items::ClearDataComponent();
}

namespace BGSMod { namespace Template {

void Item::CopyNameTo(Item::Data &arDest) const {
    arDest.cKeywords = cKeywords;
    arDest.pNameKeywordA = pNameKeywordA;
}

}}  // namespace BGSMod::Template

void BGSMod::Template::Item::SetName(BGSMod::Template::Item::Data &arData) {
    BGSKeyword **pData = pNameKeywordA;
    cKeywords = 0;
    delete pData;
    pNameKeywordA = 0;
    unsigned char uiValue = arData.cKeywords;
    if (uiValue) {
        cKeywords = uiValue;
        pNameKeywordA = arData.pNameKeywordA;
        arData.pNameKeywordA = 0;
        arData.cKeywords = 0;
    }
}

void BGSMod::Template::Item::Data::CloneNameKeywords() {
    if (cKeywords) {
        BGSKeyword **pkws = pNameKeywordA;
        pNameKeywordA = reinterpret_cast<BGSKeyword **>(new void *[cKeywords]);
        for (unsigned int i = 0; i < cKeywords; ++i)
            pNameKeywordA[i] = pkws[i];
    }
}
