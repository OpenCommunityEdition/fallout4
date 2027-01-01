#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.local.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

namespace {

ImpactDataSetUtilFunctor::ImpactDataSetUtilFunctor(BSTHashMap<const BGSMaterialType *, BGSImpactData *, BSTDefaultScatterTable> &arImpactMap) : rImpactMap(arImpactMap) {}

}  // namespace
