#include "bssystem/bsfixedstring.h"
#include "shared/tesforms/character/creaturesounds.h"

extern BSFixedString awakeTagC;

const BGSSoundDescriptorForm *CreatureSounds::PickCreatureSound(const BSFixedString &arTag, const BGSKeyword *apFilterKeyword) const {
    const BGSSoundDescriptorForm *presult = nullptr;
    const BGSSoundDescriptorForm *pbackupResult = nullptr;
    if (arTag == QAwakeTag()) {
        ConsciousLoopsA.ForEach([&](const CREATURE_SOUND &arSound) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (arSound.pFilterKeyword == apFilterKeyword) {
                presult = arSound.pSound;
                eresult = BSContainer::Stop;
            } else if (!pbackupResult && !arSound.pFilterKeyword) {
                // The sound without a keyword is for those who have no sound of their own.
                pbackupResult = arSound.pSound;
            }
            return eresult;
        });
    }
    return presult ? presult : pbackupResult;
}

const BSFixedString &CreatureSounds::QAwakeTag() {
    return awakeTagC;
}
