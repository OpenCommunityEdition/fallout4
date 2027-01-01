#include <string.h>
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_playertasks.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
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

bool Scaleform::GFx::LoadBinaryTask::GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *data, int *fileLen,
    bool *succeeded) const {
    if (Done != 1)
        return false;
    data->Resize(Data.GetSize());
    memcpy(data->GetDataPtr(), Data.GetDataPtr(), Data.GetSize());
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

bool Scaleform::GFx::LoadQueueEntryMT_LoadBinary::LoadFinished() {
    Scaleform::ArrayPOD<unsigned char, 2, ArrayDefaultPolicy> data;
    int fileLen;
    bool succeeded;
    bool btaskDone = pTask->GetData(&data, &fileLen, &succeeded);
    if (pQueueEntry->Canceled && btaskDone)
        return true;
    if (!btaskDone)
        return false;
    pMovieImpl->pASMovieRoot->ProcessLoadBinaryMT(pQueueEntry, pLoadStates, data, fileLen, succeeded);
    return true;
}
