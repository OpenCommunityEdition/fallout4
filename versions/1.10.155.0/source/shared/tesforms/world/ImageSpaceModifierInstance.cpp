#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/imagespacemodifierinstance.local.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

bool operator==(const BSFixedString &, const char *);

namespace {

ImageSpaceModifierFinder::ImageSpaceModifierFinder(const BSFixedString &arIModName) : pReturnModifier(0), rISModifierToFind(arIModName) {}

BSContainer::ForEachResult ImageSpaceModifierFinder::operator()(TESForm *apModifierToCompare) {
    if (apModifierToCompare && rISModifierToFind == apModifierToCompare->GetFormEditorID()) {
        pReturnModifier = static_cast<TESImageSpaceModifier *>(apModifierToCompare);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace
