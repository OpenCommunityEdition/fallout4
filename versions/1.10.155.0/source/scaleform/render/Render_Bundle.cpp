#include "scaleform/render/render_bundle.h"

namespace Scaleform { namespace Render {

BundleEntry *BundleEntryRangeMatcher::getLastEntry(unsigned __int64 aiValue) const {
    if (aiValue < LastEntryCount)
        return pLastEntries[aiValue];
    return 0;
}

void Bundle::UpdateMesh(BundleEntry *apBundleEntry) {}

}}  // namespace Scaleform::Render
