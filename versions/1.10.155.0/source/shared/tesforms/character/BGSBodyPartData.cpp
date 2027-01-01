#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/memorymanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/tesobject.h"

BGSBodyPartData::~BGSBodyPartData() {
    ClearParts();
}

void BGSBodyPartData::InitializeData() {
    memset(pPartArray, 0, 208);
}

void BGSBodyPartData::ClearData() {
    ClearParts();
}

BGSBodyPart *BGSBodyPartData::GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const {
    if (aType >= BGSBodyPartDefs::LIMB_BEGIN && aType <= BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE)
        return pPartArray[aType];
    return 0;
}

void BGSBodyPartData::ClearParts() {
    for (unsigned int i = 0; i < 26; ++i) {
        BGSBodyPart *pBodyPart = pPartArray[i];
        delete pBodyPart;
        pPartArray[i] = 0;
    }
}

void BGSBodyPartData::QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arAutoQueuedResourceCollection, IO_TASK_PRIORITY aeIO_TASK_PRIORITY, QueuedFile *apQueuedFile, const TBO_InstanceData *apTBO_InstanceData) {
    for (unsigned int i = 0; i < 26; ++i) {
        if (pPartArray[i])
            pPartArray[i]->QueueModels(arAutoQueuedResourceCollection, aeIO_TASK_PRIORITY, apQueuedFile);
    }
}

void BGSBodyPartData::TestHavokLayer() {
    for (unsigned int i = 0; i < 26; ++i) {
        if (pPartArray[i])
            pPartArray[i]->TestHavokLayer();
    }
}
