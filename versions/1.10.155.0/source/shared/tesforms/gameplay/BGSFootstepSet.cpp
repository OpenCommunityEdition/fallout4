#include "bscore/bstarray.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/gameplay/bgsfootstep.h"
#include "shared/tesforms/gameplay/bgsfootstepset.h"

BGSFootstep *BGSFootstepSet::FindFootstep(unsigned int auiMode, const BSFixedString &arTag) const {
    BGSFootstep *preturnStep = nullptr;
    if (auiMode < 5) {
        EntriesA[auiMode].ForEach([&](BGSFootstep *apEntryStep) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (apEntryStep && apEntryStep->QTag() == arTag) {
                preturnStep = apEntryStep;
                eresult = BSContainer::Stop;
            }
            return eresult;
        });
    }
    return preturnStep;
}
