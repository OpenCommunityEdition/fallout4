#include "shared/formcomponents/bgsmod_template.h"

namespace BGSMod { namespace Template {

void Item::CopyNameTo(Item::Data &arDest) const {
    arDest.cKeywords = cKeywords;
    arDest.pNameKeywordA = pNameKeywordA;
}

}}  // namespace BGSMod::Template
