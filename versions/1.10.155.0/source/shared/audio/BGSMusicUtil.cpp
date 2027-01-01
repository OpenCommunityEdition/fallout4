#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmusic/bsimusictrack.h"

namespace BGSMusicUtil { bool QualifyTracks(const BSTArray<BSIMusicTrack *> &arSourceTracksA, BSScrapArray<unsigned int> &arQualifiedIndexesA, bool abExcludeIndex, unsigned int auiExcludedIndex); }

namespace BGSMusicUtil {

bool QualifyTracks(const BSTArray<BSIMusicTrack *> &arSourceTracksA, BSScrapArray<unsigned int> &arQualifiedIndexesA,
    bool abExcludeIndex, unsigned int auiExcludedIndex) {
    unsigned int uiindex = 0;
    bool bresult = false;
    for (BSIMusicTrack *ptrack : arSourceTracksA) {
        if ((!abExcludeIndex || uiindex != auiExcludedIndex) && ptrack->CanPlay()) {
            arQualifiedIndexesA.Add(uiindex);
            bresult = true;
        }
        ++uiindex;
    }
    return bresult;
}

bool PickRandomTrack(unsigned int &aruiResultTrack, const BSTArray<BSIMusicTrack *> &arSourceTracksA, bool abExcludeIndex,
    unsigned int auiExcludedIndex) {
    unsigned int capacity = arSourceTracksA.QSize();
    bool bresult = false;
    BSScrapArray<unsigned int> candidateIndexA(capacity);
    if (QualifyTracks(arSourceTracksA, candidateIndexA, abExcludeIndex, auiExcludedIndex)) {
        aruiResultTrack = candidateIndexA[RandomUnsignedInt(candidateIndexA.QSize())];
        bresult = true;
    }
    return bresult;
}

}  // namespace BGSMusicUtil
