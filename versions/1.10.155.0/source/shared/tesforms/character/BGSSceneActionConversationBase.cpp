#include "bscore/bstarray.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"

void BGSSceneActionConversationBase::CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator> &aiCopyTo) {
    for (unsigned int i = 0; i < iHeadTrackTargetA.QSize(); ++i)
        aiCopyTo.Add(iHeadTrackTargetA[i]);
}
