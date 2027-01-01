#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.local.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

BGSImpactDataSet::~BGSImpactDataSet() {}

namespace {

ImpactDataSetUtilFunctor::ImpactDataSetUtilFunctor(BSTHashMap<const BGSMaterialType *, BGSImpactData *,
                                                   BSTDefaultScatterTable> &arImpactMap) : rImpactMap(arImpactMap) {}

}  // namespace

BGSImpactData *BGSImpactDataSet::GetImpactData(unsigned int apType) {
    return GetImpactData(BGSMaterialType::GetMaterialFromID(apType));
}
