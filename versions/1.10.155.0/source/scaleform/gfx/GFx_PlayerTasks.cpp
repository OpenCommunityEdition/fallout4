#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_playertasks.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx {

MovieDefImpl *MoviePreloadTask::GetMoiveDefImpl() {
    return pDefImpl;
}

LoadQueueEntryMT::LoadQueueEntryMT(LoadQueueEntry *apLoadQueueEntry, MovieImpl *apMovieImpl) : pNext(0), pPrev(0), pMovieImpl(apMovieImpl),
                                   pQueueEntry(apLoadQueueEntry) {}

LoadQueueEntryMT::~LoadQueueEntryMT() {
    delete pQueueEntry;
}

void LoadQueueEntryMT::Cancel() {
    pQueueEntry->Canceled = true;
}

bool LoadVarsTask::GetData(String *apString, int *apValue, bool *apValue2) const {
    if (Done != 1)
        return false;
    *apString = Data;
    *apValue = FileLen;
    *apValue2 = Succeeded;
    return true;
}

}}  // namespace Scaleform::GFx
