#include "bsmain/bssegmentdatastorage.h"
#include "bsmain/bssubindextrishape.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"

const BSFixedString BSSegmentDataStorage::TagS("SEGDATA");

void BSSegmentDataStorage::ApplyTo(BSSubIndexTriShape *apTarget) const {
    apTarget->SetSegmentData(spSegmentData);
}

void BSSegmentDataStorage::Restore(BSSubIndexTriShape *apObject) {
    if (apObject) {
        NiExtraData *pExtraData = apObject->GetExtraData(TagS);
        if (pExtraData)
            apObject->SetSegmentData(static_cast<BSSegmentDataStorage *>(pExtraData)->spSegmentData);
    }
}

bool BSSegmentDataStorage::HasExtra(BSSubIndexTriShape *apObject) {
    return apObject->GetExtraData(TagS) != 0;
}

const BSSegmentDataStorage *BSSegmentDataStorage::Get(BSSubIndexTriShape *apObject) {
    return static_cast<const BSSegmentDataStorage *>(apObject->GetExtraData(TagS));
}

NiObject *BSSegmentDataStorage::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSSegmentDataStorage::CopyMembers(BSSegmentDataStorage *apSegmentDataStorage, NiCloningProcess &arCloningProcess) {}
