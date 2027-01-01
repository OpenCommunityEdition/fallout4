#include "bsmain/bssegmentdatastorage.h"
#include "bsmain/bssubindextrishape.h"

const BSSegmentDataStorage *BSSegmentDataStorage::Get(BSSubIndexTriShape *apObject) {
    return static_cast<const BSSegmentDataStorage *>(apObject->GetExtraData(TagS));
}
