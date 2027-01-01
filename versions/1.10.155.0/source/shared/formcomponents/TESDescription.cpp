#include "bscore/bsstring.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesdescription.local.h"

namespace {

DescriptionReplaceTagsFunc::DescriptionReplaceTagsFunc(const char *apBeginTagFormat, const char *apEndTagFormat) {
    pBeginTagFormat = apBeginTagFormat;
    pEndTagFormat = apEndTagFormat;
}

}  // namespace

void TESDescription::ClearDataComponent() {}
